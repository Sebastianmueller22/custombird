/*
 *	BIRD -- Routing Information Protocol (RIP)
 *
 *	(c) 1998--1999 Pavel Machek <pavel@ucw.cz>
 *	(c) 2004--2013 Ondrej Filip <feela@network.cz>
 *	(c) 2009--2015 Ondrej Zajicek <santiago@crfreenet.org>
 *	(c) 2009--2015 CZ.NIC z.s.p.o.
 *
 *	Can be freely distributed and used under the terms of the GNU GPL.
 */

#undef LOCAL_DEBUG

#include "rip.h"
#include "lib/mac.h"


#define RIP_CMD_REQUEST		1	/* want info */
#define RIP_CMD_RESPONSE	2	/* responding to request */

#define RIP_CMD_UPDATE_REQUEST	9
#define RIP_CMD_UPDATE_RESPONSE	10
#define RIP_CMD_UPDATE_ACK	11

#define RIP_BLOCK_LENGTH	20
#define RIP_PASSWD_LENGTH	16

#define RIP_AF_IPV4		2
#define RIP_AF_AUTH		0xffff

#define RIP_UPDATE_VERSION	1


/* RIP packet header */
struct rip_packet
{
  u8 command;
  u8 version;
  u16 unused;
};

/* Triggered RIP update header (RFC 2091) */
struct rip_update_hdr
{
  u8 version;
  u8 flush;
  u16 seqnum;
};

/* RTE block for RIPv2 */
struct rip_rte_block_v2
{
  u16 family;
  u16 tag;
  ip4_addr network;
  ip4_addr netmask;
  ip4_addr next_hop;
  u32 metric;
};

/* RTE block for RIPng */
struct rip_block_rte_ng
{
  ip6_addr prefix;
  u16 tag;
  u8 pxlen;
  u8 metric;
};

/* Authentication block for RIPv2 */
struct rip_block_auth
{
  u16 must_be_ffff;
  u16 auth_type;
  union {
    char password[16];
    struct {
      u16 packet_len;
      u8 key_id;
      u8 auth_len;
      u32 seq_num;
      u32 unused1;
      u32 unused2;
    };
  };
};

/* Authentication tail, RFC 4822 */
struct rip_auth_tail
{
  u16 must_be_ffff;
  u16 must_be_0001;
  byte auth_data[0];
};

/* Wire protocol format RTE block data -> later converted to rte and rip_entry */
struct rip_rte_block
{
  net_addr network_address;
  u32 metric;
  u16 tag;
  u16 no_adress_family;
  ip_addr next_hop;
};

static int
rip_send_ack(struct rip_proto *p, struct rip_iface *ifa, uint flush, uint seqnum);

#define DROP(DSC,VAL) do { err_dsc = DSC; err_val = VAL; goto drop; } while(0)
#define DROP1(DSC) do { err_dsc = DSC; goto drop; } while(0)
#define SKIP(DSC) do { err_dsc = DSC; goto skip; } while(0)

#define LOG_PKT(msg, args...) \
  log_rl(&p->log_pkt_tbf, L_REMOTE "%s: " msg, p->p.name, args)

#define LOG_PKT_AUTH(msg, args...) \
  log_rl(&p->log_pkt_tbf, L_AUTH "%s: " msg, p->p.name, args)

#define LOG_RTE(msg, args...) \
  log_rl(&p->log_rte_tbf, L_REMOTE "%s: " msg, p->p.name, args)


static inline void * rip_tx_buffer(struct rip_iface *ifa)
{ return ifa->sk->tbuf; }

static inline uint
rip_pkt_hdrlen(struct rip_iface *ifa)
{
  return sizeof(struct rip_packet) +
    (ifa->interface_config->demand_circuit ? sizeof(struct rip_update_hdr) : 0) +
    (ifa->interface_config->auth_type ? RIP_BLOCK_LENGTH : 0);
}

static inline struct rip_update_hdr *
rip_get_update_hdr(struct rip_packet *pkt)
{
  return (void *) ((byte *) pkt + sizeof(struct rip_packet));
}

static inline struct rip_block_auth *
rip_get_auth_block(struct rip_iface *ifa, struct rip_packet *pkt)
{
  return (void *) ((byte *) pkt + sizeof(struct rip_packet) +
		   (ifa->interface_config->demand_circuit ? sizeof(struct rip_update_hdr) : 0));
}


/**
 * rip_put_block - Populates a RIP block based on provided route information
 * @p: Pointer to the RIP protocol instance
 * @pos: Pointer to the position in the RIP packet where the block will be written
 * @rte: Pointer to the structure containing route information to be encoded
 *
 * This function encodes routing information from the @rte structure into the appropriate
 * RIP block format and writes it to the memory location specified by @pos. It handles
 * both RIPv2 (IPv4) and RIPng (IPv6) versions of the RIP protocol.
 *
 * For RIPv2, the function fills in fields such as Address Family, tag, network prefix,
 * subnet mask, next hop, and metric. When `rte->no_adress_family` is set, the Address Family field
 * is set to 0, indicating no specific address family in the block.
 *
 * For RIPng, the function sets the IPv6 prefix, prefix length, route tag, and metric
 * into the block, as these are the fields used in RIPng format.
 */
static inline void
rip_put_block(struct rip_proto *p, byte *pos, struct rip_rte_block *rte)
{
  if (rip_is_v2(p))
  {
    struct rip_rte_block_v2 *block = (void *) pos;
    block->family = rte->no_adress_family ? 0 : htons(RIP_AF_IPV4);
    block->tag = htons(rte->tag);
    block->network = ip4_hton(net4_prefix(&rte->network_address));
    block->netmask = ip4_hton(ip4_mkmask(net4_pxlen(&rte->network_address)));
    ip4_addr addr = ip4_hton(ipa_to_ip4(rte->next_hop));
    TRACE(D_PACKETS, "Converting next hop %I to addr %I4 in rip_put_block", rte->next_hop, addr);
    block->next_hop = ip4_hton(ipa_to_ip4(rte->next_hop));
    block->metric = htonl(rte->metric);
  }
  else /* RIPng */
  {
    struct rip_block_rte_ng *block = (void *) pos;
    block->prefix = ip6_hton(net6_prefix(&rte->network_address));
    block->tag = htons(rte->tag);
    block->pxlen = net6_pxlen(&rte->network_address);
    block->metric = rte->metric;
  }
}

static inline void
rip_put_next_hop(struct rip_proto *p UNUSED, byte *pos, struct rip_rte_block *rte)
{
  struct rip_block_rte_ng *block = (void *) pos;
  ip6_addr addr = ip6_hton(ipa_to_ip6(rte->next_hop));
  TRACE(D_PACKETS, "Converting next hop %I to addr %I6 in rip_put_next_hop", rte->next_hop, addr);
  block->prefix = ip6_hton(ipa_to_ip6(rte->next_hop));
  block->tag = 0;
  block->pxlen = 0;
  block->metric = 0xff;
}

/**
 * rip_get_block - Parses a RIP block for route information
 * @p: Pointer to the RIP protocol instance
 * @pos: Pointer to the current position in the RIP packet being parsed
 * @rte: Pointer to the structure where parsed route information will be stored
 *
 * This function parses a single RIP block from a RIP packet, extracting
 * information such as network address, prefix length, metric, and tag. It
 * determines whether the RIP protocol is RIPv2 (IPv4) or RIPng (IPv6) and
 * processes the block accordingly. For RIPv2, it also performs checks
 * against the Address Family field to skip authentication or invalid blocks.
 *
 * For RIPng, the function handles next hop blocks separately by setting the
 * next hop and skipping further processing if the block is identified as
 * such.
 *
 * The extracted information is populated into the `rte` structure. The
 * function returns whether the block contains valid route information (`1`)
 * or should be skipped (`0`).
 *
 * @return Returns `1` if the block contains valid route information, or `0` if the block should be skipped.
 */
static inline int
rip_get_block(struct rip_proto *p, byte *pos, struct rip_rte_block *rte)
{
  if (rip_is_v2(p))
  {
    struct rip_rte_block_v2 *block = (void *) pos;

    /* Skip blocks with strange AF, including authentication blocks */
    if (block->family != (rte->no_adress_family ? 0 : htons(RIP_AF_IPV4)))
      return 0;

    uint pxlen = ip4_masklen(ip4_ntoh(block->netmask));
    net_fill_ip4(&rte->network_address, ip4_ntoh(block->network), pxlen);
    rte->metric = ntohl(block->metric);
    rte->tag = ntohs(block->tag);
    ip_addr addr = ipa_from_ip4(ip4_ntoh(block->next_hop));
    TRACE(D_PACKETS, "Converting next hop %I to addr %I in rip_get_block", rte->next_hop, addr);
    rte->next_hop = ipa_from_ip4(ip4_ntoh(block->next_hop));

    return 1;
  }
  else /* RIPng */
  {
    struct rip_block_rte_ng *block = (void *) pos;

    /* Handle and skip next hop blocks */
    if (block->metric == 0xff)
    {
      ip_addr addr =  ipa_from_ip6(ip6_ntoh(block->prefix));
      TRACE(D_PACKETS, "Converting next hop %I to addr %I in rip_get_block 6", rte->next_hop, addr);
      rte->next_hop = ipa_from_ip6(ip6_ntoh(block->prefix));
      if (!ipa_is_link_local(rte->next_hop)) rte->next_hop = IPA_NONE;
      return 0;
    }

    uint pxlen = (block->pxlen <= IP6_MAX_PREFIX_LENGTH) ? block->pxlen : 255;
    net_fill_ip6(&rte->network_address, ip6_ntoh(block->prefix), pxlen);
    rte->metric = block->metric;
    rte->tag = ntohs(block->tag);
    /* rte->next_hop is deliberately kept unmodified */;

    return 1;
  }
}

static inline void
rip_update_csn(struct rip_proto *p UNUSED, struct rip_iface *ifa)
{
  /*
   * We update crypto sequence numbers at the beginning of update session to
   * avoid issues with packet reordering, so packets inside one update session
   * have the same CSN. We are using real time, but enforcing monotonicity.
   */
  if (ifa->interface_config->auth_type == RIP_AUTH_CRYPTO)
  {
    u32 now_real = (u32) (current_real_time() TO_S);
    ifa->last_crypto_sequence_number = (ifa->last_crypto_sequence_number < now_real) ? now_real : ifa->last_crypto_sequence_number + 1;
  }
}

static inline void
rip_fill_header(struct rip_iface *ifa, struct rip_packet *pkt, uint cmd)
{
  *pkt = (struct rip_packet) {
    .command = cmd,
    .version = ifa->interface_config->version
  };
}

/**
 * rip_fill_update_hdr - Fills the update header of a RIP packet
 * @pkt: Pointer to the RIP packet in which the update header will be filled
 * @flush: Value indicating whether the flush flag is set (non-zero to indicate flush)
 * @seqnum: Sequence number to be used in the update header
 *
 * This function populates the update header of the given RIP packet with
 * the specified version, flush flag, and sequence number. The `sequence_number` parameter
 * is converted to network byte order before being set in the header.
 *
 * This function is intended to be used for constructing RIP update packets
 * in scenarios such as sending update requests, responses, or acknowledgments.
 */
static inline void
rip_fill_update_hdr(struct rip_packet *pkt, uint flush, uint sequence_number)
{
  struct rip_update_hdr *hdr = rip_get_update_hdr(pkt);

  *hdr = (struct rip_update_hdr) {
    .version = RIP_UPDATE_VERSION,
    .flush = flush,
    .seqnum = htons(sequence_number)
  };
}

static void
rip_fill_authentication(struct rip_proto *p, struct rip_iface *ifa, struct rip_packet *pkt, uint *plen)
{
  struct rip_block_auth *auth = rip_get_auth_block(ifa, pkt);
  struct password_item *pass = password_find(ifa->interface_config->passwords, 0);

  if (!pass)
  {
    /* FIXME: This should not happen */
    log(L_ERR "%s: No suitable password found for authentication", p->p.name);
    memset(auth, 0, sizeof(struct rip_block_auth));
    return;
  }

  switch (ifa->interface_config->auth_type)
  {
  case RIP_AUTH_PLAIN:
    auth->must_be_ffff = htons(0xffff);
    auth->auth_type = htons(RIP_AUTH_PLAIN);
    strncpy(auth->password, pass->password, RIP_PASSWD_LENGTH);
    return;

  case RIP_AUTH_CRYPTO:
    auth->must_be_ffff = htons(0xffff);
    auth->auth_type = htons(RIP_AUTH_CRYPTO);
    auth->packet_len = htons(*plen);
    auth->key_id = pass->id;
    auth->auth_len = mac_type_length(pass->alg);
    auth->seq_num = ifa->crypt_sequence_number_ready ? htonl(ifa->last_crypto_sequence_number) : 0;
    auth->unused1 = 0;
    auth->unused2 = 0;
    ifa->crypt_sequence_number_ready = 1;

    if (pass->alg < ALG_HMAC)
      auth->auth_len += sizeof(struct rip_auth_tail);

    /*
     * Note that RFC 4822 is unclear whether auth_len should cover whole
     * authentication trailer or just auth_data length.
     *
     * FIXME: We should use just auth_data length by default. Currently we put
     * the whole auth trailer length in keyed hash case to keep old behavior,
     * but we put just auth_data length in the new HMAC case. Note that Quagga
     * has config option for this.
     *
     * Crypto sequence numbers are increased by sender in rip_update_csn().
     * First CSN should be zero, this is handled by crypt_sequence_number_ready.
     */

    struct rip_auth_tail *tail = (void *) ((byte *) pkt + *plen);
    tail->must_be_ffff = htons(0xffff);
    tail->must_be_0001 = htons(0x0001);

    uint auth_len = mac_type_length(pass->alg);
    *plen += sizeof(struct rip_auth_tail) + auth_len;

    /* Append key for keyed hash, append padding for HMAC (RFC 4822 2.5) */
    if (pass->alg < ALG_HMAC)
      strncpy(tail->auth_data, pass->password, auth_len);
    else
      memset32(tail->auth_data, HMAC_MAGIC, auth_len / 4);

    mac_fill(pass->alg, pass->password, pass->length,
	     (byte *) pkt, *plen, tail->auth_data);
    return;

  default:
    bug("Unknown authentication type");
  }
}

static int
rip_check_authentication(struct rip_proto *p, struct rip_iface *ifa, struct rip_packet *pkt, uint *plen, uint hdr_len, struct rip_neighbor *n)
{
  struct rip_block_auth *auth = (void *) ((byte *) pkt + hdr_len);
  struct password_item *pass = NULL;
  const char *err_dsc = NULL;
  uint err_val = 0;
  uint auth_type = 0;

  /* Check for authentication entry */
  if ((*plen >= (hdr_len + sizeof(struct rip_block_auth))) &&
      (auth->must_be_ffff == htons(0xffff)))
    auth_type = ntohs(auth->auth_type);

  if (auth_type != ifa->interface_config->auth_type)
    DROP("authentication method mismatch", auth_type);

  switch (auth_type)
  {
  case RIP_AUTH_NONE:
    return 1;

  case RIP_AUTH_PLAIN:
    pass = password_find_by_value(ifa->interface_config->passwords, auth->password, RIP_PASSWD_LENGTH);
    if (!pass)
      DROP1("wrong password");

    return 1;

  case RIP_AUTH_CRYPTO:
    pass = password_find_by_id(ifa->interface_config->passwords, auth->key_id);
    if (!pass)
      DROP("no suitable password found", auth->key_id);

    uint data_len = ntohs(auth->packet_len);
    uint auth_len = mac_type_length(pass->alg);
    uint auth_len2 = sizeof(struct rip_auth_tail) + auth_len;

    /*
     * Ideally, first check should be check for internal consistency:
     *   (data_len + sizeof(struct rip_auth_tail) + auth->auth_len) != *plen
     *
     * Second one should check expected code length:
     *   auth->auth_len != auth_len
     *
     * But as auth->auth_len has two interpretations, we simplify this
     */

    if (data_len + auth_len2 != *plen)
      DROP("packet length mismatch", *plen);

    /* Warning: two interpretations of auth_len field */
    if ((auth->auth_len != auth_len) && (auth->auth_len != auth_len2))
      DROP("wrong authentication length", auth->auth_len);

    struct rip_auth_tail *tail = (void *) ((byte *) pkt + data_len);
    if ((tail->must_be_ffff != htons(0xffff)) || (tail->must_be_0001 != htons(0x0001)))
      DROP1("authentication trailer is missing");

    /* Accept higher sequence number, or zero if connectivity is lost */
    /* FIXME: sequence number must be password/SA specific */
    u32 rcv_csn = ntohl(auth->seq_num);
    if ((rcv_csn < n->last_crypto_sequence_number) && (rcv_csn || n->number_of_routes_linking_the_neighbor))
    {
      /* We want to report both new and old CSN */
      LOG_PKT_AUTH("Authentication failed for %I on %s - "
		   "lower sequence number (rcv %u, old %u)",
		   n->nbr->addr, ifa->iface->name, rcv_csn, n->last_crypto_sequence_number);
      return 0;
    }

    byte *auth_data = alloca(auth_len);
    memcpy(auth_data, tail->auth_data, auth_len);

    /* Append key for keyed hash, append padding for HMAC (RFC 4822 2.5) */
    if (pass->alg < ALG_HMAC)
      strncpy(tail->auth_data, pass->password, auth_len);
    else
      memset32(tail->auth_data, HMAC_MAGIC, auth_len / 4);

    if (!mac_verify(pass->alg, pass->password, pass->length,
		    (byte *) pkt, *plen, auth_data))
      DROP("wrong authentication code", pass->id);

    *plen = data_len;
    n->last_crypto_sequence_number = rcv_csn;

    return 1;
  }

drop:
  LOG_PKT_AUTH("Authentication failed for %I on %s - %s (%u)",
	       n->nbr->addr, ifa->iface->name, err_dsc, err_val);

  return 0;
}


/**
 * rip_send_to - Sends a RIP packet to the specified destination
 * @p: RIP protocol context
 * @ifa: RIP interface instance
 * @pkt: RIP packet to be sent
 * @plen: Length of the packet in bytes
 * @dst: Destination IP address
 *
 * This function prepares and sends a RIP packet through the specified RIP interface
 * to the intended destination. If the interface has authentication enabled, the
 * packet is first processed to include the necessary authentication details. The
 * function then sends the packet using the associated socket of the interface.
 *
 * @return 0 on successful transmission, a negative value on error.
 */
static inline int
rip_send_to(struct rip_proto *p, struct rip_iface *ifa, struct rip_packet *pkt, uint plen, ip_addr dst)
{
  if (ifa->interface_config->auth_type)
    rip_fill_authentication(p, ifa, pkt, &plen);

  return sk_send_to(ifa->sk, plen, dst, 0);
}

/**
 * rip_kick_retransmission_timer - Activates the retransmission timer for a RIP interface
 * @ifa: RIP interface instance
 *
 * This function checks if the retransmission timer associated with the given RIP
 * interface is currently active. If the timer is not already active, it starts the
 * timer with the configured retransmission interval specified in the interface's
 * configuration. This mechanism is typically used to handle retransmissions in cases
 * where responses or acknowledgments are expected within a time limit.
 */
static inline void
rip_kick_retransmission_timer(struct rip_iface *ifa)
{
  if (! tm_active(ifa->rxmt_timer))
    tm_start(ifa->rxmt_timer, ifa->interface_config->rxmt_time);
}


void
rip_send_request(struct rip_proto *p, struct rip_iface *ifa)
{
  // Get a transmission buffer for the interface
  struct rip_packet *pkt = rip_tx_buffer(ifa);
  // Calculate position after packet header
  byte *pos = (byte *) pkt + rip_pkt_hdrlen(ifa);

  rip_fill_header(ifa, pkt, RIP_CMD_REQUEST);

  // Special handling for demand circuit mode
  if (ifa->interface_config->demand_circuit)
  {
    pkt->command = RIP_CMD_UPDATE_REQUEST;
    rip_fill_update_hdr(pkt, 0, 0);

    /* Must be acknowledged by update response */
    // Mark that request is pending and needs acknowledgment
    ifa->req_pending = 1;
    rip_kick_retransmission_timer(ifa);
  }

  // Create a RIP block requesting all routes
  struct rip_rte_block b = { .no_adress_family = 1, .metric = p->infinity };
  rip_put_block(p, pos, &b);
  pos += RIP_BLOCK_LENGTH;

  // Update crypto sequence number if needed
  rip_update_csn(p, ifa);

  TRACE(D_PACKETS, "Sending request via %s", ifa->iface->name);
  rip_send_to(p, ifa, pkt, pos - (byte *) pkt, ifa->addr);
}


/**
 * rip_receive_request - Handles an incoming RIP request packet for a specific interface
 * @p: RIP protocol instance
 * @ifa: Interface receiving the request
 * @pkt: Pointer to the received RIP packet
 * @plen: Length of the received packet
 * @from: Neighbor from which the request was received
 *
 * This function processes a received RIP request packet. It verifies the packet's
 * structure and ensures that it contains a valid RIP block. Specific conditions
 * are handled, such as cases with an infinity metric or zero IPv6 prefixes for RIPng.
 * If the interface is currently active in transmitting updates or is configured as
 * passive, no response is generated. Otherwise, it triggers the sending of the full
 * routing table to the requesting neighbor.
 */
static void
rip_receive_request(struct rip_proto *p, struct rip_iface *ifa, struct rip_packet *pkt, uint plen, struct rip_neighbor *from)
{
  TRACE(D_PACKETS, "Request received from %I on %s", from->nbr->addr, ifa->iface->name);

  byte *pos = (byte *) pkt + rip_pkt_hdrlen(ifa);

  /* We expect one regular block */
  if (plen != (rip_pkt_hdrlen(ifa) + RIP_BLOCK_LENGTH))
    return;

  struct rip_rte_block b = { .no_adress_family = 1 };

  if (!rip_get_block(p, pos, &b))
    return;

  /* Special case - infinity metric, for RIPng also zero prefix */
  if ((b.metric != p->infinity) ||
      (rip_is_ng(p) && !net_zero_ip6((net_addr_ip6 *) &b.network_address)))
    return;

  /* We do nothing if TX is already active */
  if (ifa->tx_active)
  {
    TRACE(D_EVENTS, "Skipping request from %I on %s, TX is busy", from->nbr->addr, ifa->iface->name);
    return;
  }

  if (!ifa->interface_config->passive)
    rip_send_table(p, ifa, from->nbr->addr, 0);
}


/**
 * rip_send_response - Sends a RIP response packet for the given interface
 * @p: RIP protocol instance
 * @interface: Interface through which the response is to be sent
 *
 * This function prepares a RIP response packet by iterating through the routing
 * table and adding appropriate entries to the packet. It handles triggered updates,
 * stale entries, and ensures that there is sufficient space for the entries in the
 * packet. For demand circuits, it may handle queued transmissions and header
 * adjustments. The packet is then transmitted via the specified interface, and
 * it accounts for acknowledgements or retransmissions if required.
 *
 * @return: 0 if no response is sent or no active updates, otherwise the result
 *          of transmitting the packet.
 */
static int
rip_send_response(struct rip_proto *p, struct rip_iface *interface) {
  if (!interface->tx_active)
    return 0;

  /* In demand circuit mode, we may wait for ACK */
  if (interface->tx_pending)
    return 0;

  struct rip_packet *rip_packet = rip_tx_buffer(interface);

  byte *position = (byte *) rip_packet + rip_pkt_hdrlen(interface);
  byte *maximum = (byte *) rip_packet + interface->tx_plen -
                  (rip_is_v2(p) ? RIP_BLOCK_LENGTH : 2 * RIP_BLOCK_LENGTH);
  ip_addr last_next_hop = IPA_NONE;
  btime now_ = current_time();
  int send = 0;

  TRACE(D_PACKETS, "%s: Starting RIP response preparation on %s", p->p.name, interface->iface->name);

  rip_fill_header(interface, rip_packet, RIP_CMD_RESPONSE);

  if (interface->interface_config->demand_circuit) {
    rip_packet->command = RIP_CMD_UPDATE_RESPONSE;
    rip_fill_update_hdr(rip_packet, interface->tx_flush, interface->tx_seqnum);
    TRACE(D_PACKETS, "%s: Demand circuit mode - using UPDATE_RESPONSE, seqnum %d",
          p->p.name, interface->tx_seqnum);
  }

  uint table_size = 0;
  FIB_ITERATE_START(&p->internal_routing_table, &interface->tx_fit, struct rip_entry, en) {
      table_size++;
      /* Dummy entries */
      if (!en->valid)
        goto next_entry;
      /* Stale entries that should be removed */
      if ((en->valid == RIP_ENTRY_STALE) &&
          ((en->changed + interface->interface_config->garbage_time) <= now_))
        goto next_entry;

      /* Triggered updates */
      if (en->changed < interface->tx_changed)
        goto next_entry;

      /* Not enough space for current entry */
      if (position > maximum) {
        TRACE(D_PACKETS, "%s: Packet buffer full - sending partial update", p->p.name);
        FIB_ITERATE_PUT(&interface->tx_fit);
        goto send_pkt;
      }

      struct rip_rte_block rte = {
        .metric = en->metric,
        .tag = en->tag
      };

      net_copy(&rte.network_address, en->n.addr);

      if (en->iface == interface->iface)
        TRACE(D_PACKETS, "Assigning next hop to %I, previously was", en->next_hop);
        rte.next_hop = en->next_hop;

      if (rip_is_v2(p) && (interface->interface_config->version == RIP_V1)) {
        TRACE(D_PACKETS, "We ran into this config version bullshit");
        /* Skipping subnets (i.e. not hosts, classful networks or default route) */
        if (ip4_masklen(ip4_class_mask(net4_prefix(&rte.network_address))) != rte.network_address.pxlen)
          goto next_entry;

        rte.tag = 0;
        rte.network_address.pxlen = 0;
        rte.next_hop = IPA_NONE;
      }

      TRACE(D_PACKETS, "    %N -> %I metric %d", &rte.network_address, rte.next_hop, rte.metric);

      /* RIPng next hop entry */
      if (rip_is_ng(p) && !ipa_equal(rte.next_hop, last_next_hop)) {
        TRACE(D_PACKETS, "last next hop is new next hop");
        last_next_hop = rte.next_hop;
        rip_put_next_hop(p, position, &rte);
        position += RIP_BLOCK_LENGTH;
      }

      rip_put_block(p, position, &rte);
      position += RIP_BLOCK_LENGTH;
      send = 1;

    next_entry: ;
    }
  FIB_ITERATE_END;

  if (send) {
    FIB_ITERATE_PUT_END(&interface->tx_fit);
    goto send_pkt;
  }
  TRACE(D_PACKETS, "%s: Internal routing table size: %u", p->p.name, table_size);
  /* Do not send empty packet */
  TRACE(D_PACKETS, "%s: No routes to send - canceling TX session", p->p.name);
  interface->tx_active = 0;

  /* Unlink second iterator */
  FIB_ITERATE_UNLINK(&interface->tx_ack_done, &p->internal_routing_table);

  return 0;

send_pkt:

  /* Waiting for ack or timeout */
  if (interface->interface_config->demand_circuit) {
    interface->tx_pending = 1;
    rip_kick_retransmission_timer(interface);
    TRACE(D_PACKETS, "%s: Demand circuit mode - waiting for ACK", p->p.name);
  }

  TRACE(D_PACKETS, "%s: Sending response via %s - %d bytes", p->p.name,
        interface->iface->name, (int)(position - (byte *) rip_packet));
  return rip_send_to(p, interface, rip_packet, position - (byte *) rip_packet, interface->tx_addr);
}

/**
 * rip_send_table - RIP interface timer hook
 * @p: RIP instance
 * @ifa: RIP interface
 * @addr: destination IP address
 * @changed: time limit for triggered updates
 *
 * The function activates an update session and starts sending routing update
 * packets (using rip_send_response()). The session may be finished during the
 * call or may continue in rip_tx_hook() until all appropriate routes are
 * transmitted. Note that there may be at most one active update session per
 * interface, the function will terminate the old active session before
 * activating the new one.
 */
void
rip_send_table(struct rip_proto *p, struct rip_iface *ifa, ip_addr addr, btime changed) {
  TRACE(D_PACKETS, "%s: Opening TX session on %s to %I", p->p.name, ifa->iface->name, addr);

  if (ifa->tx_active) {
    TRACE(D_PACKETS, "%s: Resetting active TX session on %s", p->p.name, ifa->iface->name);
  }
  rip_reset_tx_session(p, ifa);

  ifa->tx_active = 1;
  ifa->tx_addr = addr;
  ifa->tx_changed = changed;
  FIB_ITERATE_INIT(&ifa->tx_fit, &p->internal_routing_table);
  FIB_ITERATE_INIT(&ifa->tx_ack_done, &p->internal_routing_table);

  if (ifa->interface_config->demand_circuit) {
    ifa->tx_flush = !changed;
    TRACE(D_PACKETS, "%s: Demand circuit active on %s - flush mode %d",
          p->p.name, ifa->iface->name, ifa->tx_flush);
  }

  TRACE(D_PACKETS, "%s: Updating crypto sequence number for %s", p->p.name, ifa->iface->name);
  rip_update_csn(p, ifa);

  int sent = 0;
  while (rip_send_response(p, ifa) > 0)
    sent++;

  TRACE(D_PACKETS, "%s: Finished TX session on %s - sent %d response packets",
        p->p.name, ifa->iface->name, sent);
}

static void
rip_tx_hook(sock *sk)
{
  struct rip_iface *ifa = sk->data;
  struct rip_proto *p = ifa->rip;

  DBG("RIP: TX hook called (iface %s, src %I, dst %I)\n",
      sk->iface->name, sk->saddr, sk->daddr);

  while (rip_send_response(p, ifa) > 0)
    ;
}

static void
rip_err_hook(sock *sk, int err)
{
  struct rip_iface *ifa = sk->data;
  struct rip_proto *p = ifa->rip;

  log(L_ERR "%s: Socket error on %s: %M", p->p.name, ifa->iface->name, err);

  rip_reset_tx_session(p, ifa);
}

/**
 * rip_receive_response - Processes a RIP response packet and updates routing information
 * @p: Pointer to the RIP protocol instance
 * @ifa: Pointer to the RIP interface structure receiving the response
 * @pkt: Pointer to the RIP packet received
 * @plen: Length of the RIP packet in bytes
 * @from: Pointer to the RIP neighbor structure representing the source of the response
 *
 * This function handles incoming RIP response packets, updates the routing table based
 * on the information provided in the packet, and manages neighbor and route state.
 * For RIP update-response commands, it acknowledges receipt, processes associated flush operations,
 * and updates routes. It also validates and normalizes route entries, ensuring their compliance with
 * protocol requirements. Routes that exceed the protocol's 'infinity' metric are withdrawn.
 * Invalid or malformed route entries are skipped, and relevant warnings may be logged.
 */
static void
rip_receive_response(struct rip_proto *p, struct rip_iface *ifa, struct rip_packet *pkt, uint plen,
                     struct rip_neighbor *from) {
  struct rip_rte_block rte = {};
  const char *err_dsc = NULL;

  TRACE(D_PACKETS, "Response received from %I on %s", from->nbr->addr, ifa->iface->name);

  byte *pos = (byte *) pkt + rip_pkt_hdrlen(ifa);
  byte *end = (byte *) pkt + plen;

  btime expires = current_time() + ifa->interface_config->timeout_time;

  if (pkt->command == RIP_CMD_UPDATE_RESPONSE) {
    struct rip_update_hdr *hdr = rip_get_update_hdr(pkt);
    TRACE(D_PACKETS, "Processing update response - flush: %u, seqnum: %u", hdr->flush, ntohs(hdr->seqnum));
    rip_send_ack(p, ifa, hdr->flush, ntohs(hdr->seqnum));
    expires = TIME_INFINITY;

    /* Handle flush bit */
    if (hdr->flush) {
      TRACE(D_EVENTS, "Flush bit set - clearing routes from %I", from->nbr->addr);
      /* Flush old routes */
      rip_flush_table(p, from);

      /* Acknowledge pending request */
      ifa->req_pending = 0;
    }
  }

  for (; pos < end; pos += RIP_BLOCK_LENGTH) {
    /* Find next regular RTE */
    if (!rip_get_block(p, pos, &rte))
      continue;

    if (rip_is_v2(p) && (pkt->version == RIP_V1)) {
      if (ifa->interface_config->check_zero && (rte.tag || rte.network_address.pxlen || ipa_nonzero(rte.next_hop))) {
        TRACE(D_PACKETS, "RIPv1 zero-check failed");
        SKIP("RIPv1 reserved field is nonzero");
      }

      rte.tag = 0;
      rte.network_address.pxlen = ip4_masklen(ip4_class_mask(net4_prefix(&rte.network_address)));
      rte.next_hop = IPA_NONE;
    }

    if (rte.network_address.pxlen == 255) {
      TRACE(D_PACKETS, "Invalid prefix length");
      SKIP("invalid prefix length");
    }

    net_normalize(&rte.network_address);

    int c = net_classify(&rte.network_address);
    if ((c < 0) || !(c & IADDR_HOST) || ((c & IADDR_SCOPE_MASK) <= SCOPE_LINK)) {
      TRACE(D_PACKETS, "Invalid prefix classification");
      SKIP("invalid prefix");
    }

    if (ipa_nonzero(rte.next_hop)) {
      neighbor *nbr = neigh_find(&p->p, rte.next_hop, ifa->iface, 0);
      if (nbr) {
        TRACE(D_ROUTES, "Found neighbor: %I (scope %d)", nbr->addr, nbr->scope);
      }
      //TODO: this hella weird, I didn't do this seems buggy....
      if (!nbr || (nbr->scope <= 0)) {
        TRACE(D_PACKETS, "Invalid next hop %I", rte.next_hop);
        rte.next_hop = IPA_NONE;
      }
    }

    rte.metric += ifa->interface_config->metric;

    TRACE(D_ROUTES, "Processing route nexthop or from %I metric %d tag %d",
          ipa_nonzero(rte.next_hop) ? rte.next_hop : from->nbr->addr,
          rte.metric,
          rte.tag);

    if (!ipa_nonzero(rte.next_hop)) {
      TRACE(D_ROUTES, "No valid next hop, will be from instead");
    }

    struct rip_rte new = {
      .from = from,
      .next_hop = ipa_nonzero(rte.next_hop) ? rte.next_hop : from->nbr->addr,
      .metric = rte.metric,
      .tag = rte.tag,
      .expires = expires
    };
    // from nbr -> addr is null.......
    TRACE(D_ROUTES, "Updating rte from %s", from->nbr->addr);
    rip_update_rte(p, &rte.network_address, &new);
    continue;

  skip:
    LOG_RTE("Ignoring route %N received from %I - %s",
            &rte.network_address, from->nbr->addr, err_dsc);
  }
}

/**
 * rip_send_flush - Sends a RIP update flush message for a given interface
 * @p: Pointer to the RIP protocol instance
 * @ifa: Pointer to the RIP interface for which the flush is being sent
 *
 * This function is used to send a flush update message for a RIP interface.
 * It ensures that pending responses are handled before proceeding. The flush
 * message is sent under the assumption that the associated interface is going
 * down, and no acknowledgments are expected for this operation.
 *
 * The function updates the sequence number for the interface and prepares
 * an update response packet with the appropriate headers and configuration
 * before sending it to the destination address defined for the interface.
 *
 * @return Returns 0 if a response is pending and no flush is executed. Otherwise,
 * returns the result of the actual packet sending via the interface.
 */
int
rip_send_flush(struct rip_proto *p, struct rip_iface *ifa)
{
  /* Caller should handle cleanup of pending response */
  if (ifa->tx_pending)
    return 0;

  struct rip_packet *pkt = rip_tx_buffer(ifa);

  rip_fill_header(ifa, pkt, RIP_CMD_UPDATE_RESPONSE);
  rip_fill_update_hdr(pkt, 1, ifa->tx_seqnum);

  /* We suppose that iface is going down, so we do not expect ACK */
  ifa->tx_seqnum++;

  TRACE(D_PACKETS, "Sending response via %s", ifa->iface->name);
  return rip_send_to(p, ifa, pkt, rip_pkt_hdrlen(ifa), ifa->tx_addr);
}


static int
rip_send_ack(struct rip_proto *p, struct rip_iface *ifa, uint flush, uint seqnum)
{
  struct rip_packet *pkt = rip_tx_buffer(ifa);

  rip_fill_header(ifa, pkt, RIP_CMD_UPDATE_ACK);
  rip_fill_update_hdr(pkt, flush, seqnum);

  TRACE(D_PACKETS, "Sending acknowledge via %s", ifa->iface->name);
  return rip_send_to(p, ifa, pkt, rip_pkt_hdrlen(ifa), ifa->tx_addr);
}

static void
rip_receive_ack(struct rip_proto *p, struct rip_iface *ifa, struct rip_packet *pkt, uint plen UNUSED, struct rip_neighbor *from)
{
  TRACE(D_PACKETS, "Acknowledge received from %I on %s", from->nbr->addr, ifa->iface->name);

  struct rip_update_hdr *hdr = rip_get_update_hdr(pkt);
  uint seqnum = ntohs(hdr->seqnum);

  if (! ifa->tx_active || ! ifa->tx_pending)
  {
    LOG_PKT("Bad acknowledge packet from %I via %s - no pending response",
	    from->nbr->addr, ifa->iface->name);
    return;
  }

  if (seqnum != ifa->tx_seqnum)
  {
    LOG_PKT("Bad acknowledge packet from %I via %s - "
	    "mismatched sequence number (rcv %u, old %u)",
	    from->nbr->addr, ifa->iface->name, seqnum, (uint) ifa->tx_seqnum);
    return;
  }

  /* Move acked position */
  FIB_ITERATE_COPY(&ifa->tx_ack_done, &ifa->tx_fit, &p->internal_routing_table);

  /* Packet is no longer pending */
  ifa->tx_pending = 0;
  ifa->tx_seqnum++;

  /* Next one does not have flush bit */
  ifa->tx_flush = 0;

  rip_send_response(p, ifa);
}

/**
 * rip_rxmt_timeout - RIP retransmission timer hook
 * @t: timer
 *
 * In Demand Circuit mode, update packets must be acknowledged to ensure
 * reliability. If they are not acknowledged, we need to retransmit them.
 */
void
rip_rxmt_timeout(timer *t)
{
  struct rip_iface *ifa = t->data;
  struct rip_proto *p = ifa->rip;

  if (ifa->req_pending)
    rip_send_request(p, ifa);

  if (ifa->tx_pending)
  {
    /* Revert to acked position */
    FIB_ITERATE_COPY(&ifa->tx_fit, &ifa->tx_ack_done, &p->internal_routing_table);

    /* Packet is no longer pending */
    ifa->tx_pending = 0;
    ifa->tx_seqnum++;

    rip_send_response(p, ifa);
  }
}


/**
 * rip_rx_hook - Processes received RIP packets and performs necessary handling
 * @sk: Pointer to the socket structure that received the packet
 * @len: Length of the received packet
 *
 * This function implements the packet receiving hook for the RIP protocol. It evaluates
 * the incoming packet on various parameters, such as source address, packet length, version,
 * TTL, and other header fields, to ensure the packet adheres to protocol requirements.
 * Invalid packets are dropped with appropriate error logging.
 *
 * Valid packets are further processed based on their RIP command type. Depending on the
 * command, the function invokes handlers for requests, responses, or acknowledgments.
 * For update packets, additional validations and header processing are performed.
 *
 * The function also ensures basic security checks, such as TTL security and authentication,
 * if configured. Neighbor information is updated upon successfully processing a packet.
 *
 * @return 1 if the packet is processed successfully or ignored, otherwise the packet is dropped.
 */
static int
rip_rx_hook(sock *sk, uint len)
{
//TODO: this is a socket packet handling algorithm. If the packet is changed maybe the sanity checks here will fail.
struct rip_iface *ifa = sk->data;
struct rip_proto *p = ifa->rip;
const char *err_dsc = NULL;
uint err_val = 0;

  TRACE(D_PACKETS, "Received packet from %I on %s", sk->saddr, ifa->iface->name);

if (sk->lifindex != sk->iface->index) {
  LOG_PKT("Packet ignored - interface index mismatch (expected %d, got %d)",
          sk->iface->index, sk->lifindex);
  return 1;
}

DBG("RIP: RX hook called (iface %s, src %I, dst %I)\n",
    sk->iface->name, sk->faddr, sk->laddr);

/* Silently ignore my own packets */
if (ipa_equal(sk->faddr, sk->saddr)) {
  LOG_PKT("Ignoring own packet from %I", sk->faddr);
  return 1;
}

if (rip_is_ng(p) && !ipa_is_link_local(sk->faddr)) {
  LOG_PKT("Invalid source address %I - not link local", sk->faddr);
  DROP1("wrong src address");
}

struct rip_neighbor *n = rip_get_neighbor(p, &sk->faddr, ifa);

if (!n) {
  LOG_PKT("Packet from unknown neighbor %I", sk->faddr);
  DROP1("not from neighbor");
}

if ((ifa->interface_config->ttl_security == 1) && (sk->rcv_ttl < 255)) {
  LOG_PKT("TTL security check failed - received TTL %d", sk->rcv_ttl);
  DROP("wrong TTL", sk->rcv_ttl);
}

if (sk->fport != sk->dport) {
  LOG_PKT("Invalid source port %d, expected %d", sk->fport, sk->dport);
  DROP("wrong src port", sk->fport);
}

if (len < sizeof(struct rip_packet)) {
  LOG_PKT("Packet too short - length %d, minimum %d", len, sizeof(struct rip_packet));
  DROP("too short", len);
}

if (sk->flags & SKF_TRUNCATED) {
  LOG_PKT("Received truncated packet of length %d", len);
  DROP("truncated", len);
}

struct rip_packet *pkt = (struct rip_packet *) sk->rbuf;
uint pkt_len = len;
uint hdr_len = sizeof(struct rip_packet);
uint update_msg = 0;

  if (!pkt->version || (ifa->interface_config->version_only && (pkt->version != ifa->interface_config->version)))
    DROP("wrong version", pkt->version);

  /* Update packets (RFC 2091) have additional header even before auth data */
  if ((pkt->command == RIP_CMD_UPDATE_REQUEST) ||
      (pkt->command == RIP_CMD_UPDATE_RESPONSE) ||
      (pkt->command == RIP_CMD_UPDATE_ACK))
  {
    hdr_len += sizeof(struct rip_update_hdr);

    if (len < hdr_len) {
      LOG_PKT("Update packet too short - len: %u, required: %u", len, hdr_len);
      DROP("too short", len);
    }

    struct rip_update_hdr *hdr = rip_get_update_hdr(pkt);

    if (hdr->version != RIP_UPDATE_VERSION) {
      LOG_PKT("Wrong update header version - version: %u, expected: %u",
              hdr->version, RIP_UPDATE_VERSION);
      DROP("wrong update header version", hdr->version);
    }

    if (hdr->flush > 1) {
      LOG_PKT("Invalid flush value in update header - flush: %u", hdr->flush);
      DROP("wrong flush value", hdr->flush);
    }

    update_msg = 1;
  }

  /* rip_check_authentication() has its own error logging */
  if (rip_is_v2(p) && !rip_check_authentication(p, ifa, pkt, &pkt_len, hdr_len, n))
    return 1;

  if ((pkt_len - hdr_len) % RIP_BLOCK_LENGTH) {
    LOG_PKT("Invalid packet length - total: %u, header: %u, block size: %u",
            pkt_len, hdr_len, RIP_BLOCK_LENGTH);
    DROP("invalid length", pkt_len);
  }

  if (update_msg != ifa->interface_config->demand_circuit) {
    LOG_PKT("Demand circuit mode mismatch - msg: %u, config: %u",
            update_msg, ifa->interface_config->demand_circuit);
    DROP("demand circuit mode mismatch", update_msg);
  }

  n->last_seen = current_time();
  rip_update_bfd(p, n);

  switch (pkt->command) {
    case RIP_CMD_REQUEST:
    case RIP_CMD_UPDATE_REQUEST:
      rip_receive_request(p, ifa, pkt, pkt_len, n);
    break;

  case RIP_CMD_RESPONSE:
  case RIP_CMD_UPDATE_RESPONSE:
     rip_receive_response(p, ifa, pkt, pkt_len, n);
    break;

  case RIP_CMD_UPDATE_ACK:
    rip_receive_ack(p, ifa, pkt, pkt_len, n);
    break;

  default:
    DROP("unknown command", pkt->command);
  }
  return 1;

drop:
  LOG_PKT("Bad packet from %I via %s - %s (%u)",
	  sk->faddr, sk->iface->name, err_dsc, err_val);

  return 1;
}

int
rip_open_socket(struct rip_iface *ifa) {
  struct rip_proto *p = ifa->rip;

  TRACE(D_PACKETS, "%s: Opening RIP socket on interface %s", p->p.name, ifa->iface->name);

  TRACE(D_PACKETS, "Creating socket %s for %s", rip_is_v2(p) ? "RIPv2" : "RIPng", ifa->iface->name);

  sock *sk = sk_new(p->p.pool);
  sk->type = SK_UDP;
  sk->subtype = rip_is_v2(p) ? SK_IPV4 : SK_IPV6;
  sk->sport = ifa->interface_config->port;
  sk->dport = ifa->interface_config->port;
  sk->iface = ifa->iface;
  sk->saddr = rip_is_v2(p) ? ifa->iface->addr4->ip : ifa->iface->llv6->ip;
  sk->vrf = p->p.vrf;

  TRACE(D_PACKETS, "Socket settings - interface: %s, port: %d, protocol: %s",
        ifa->iface->name, ifa->interface_config->port,
        rip_is_v2(p) ? "IPv4" : "IPv6");

  sk->rx_hook = rip_rx_hook;
  sk->tx_hook = rip_tx_hook;
  sk->err_hook = rip_err_hook;
  sk->data = ifa;

  sk->tos = ifa->interface_config->tx_tos;
  sk->priority = ifa->interface_config->tx_priority;
  sk->ttl = ifa->interface_config->ttl_security ? 255 : 1;
  sk->flags = SKF_LADDR_RX | ((ifa->interface_config->ttl_security == 1) ? SKF_TTL_RX : 0);

  /* sk->rbsize and sk->tbsize are handled in rip_iface_update_buffers() */

  if (sk_open(sk) < 0)
    goto err;

  if (ifa->interface_config->mode == RIP_IM_MULTICAST) {
    TRACE(D_PACKETS, "%s: Setting up multicast on interface %s", p->p.name, ifa->iface->name);

    if (sk_setup_multicast(sk) < 0)
      goto err;

    if (sk_join_group(sk, ifa->addr) < 0)
      goto err;
  } else /* Broadcast */
  {
    TRACE(D_PACKETS, "%s: Setting up broadcast on interface %s", p->p.name, ifa->iface->name);

    if (sk_setup_broadcast(sk) < 0)
      goto err;

    if (ipa_zero(ifa->addr)) {
      sk->err = "Missing broadcast address";
      goto err;
    }
  }

  TRACE(D_PACKETS, "%s: Successfully opened RIP socket on interface %s", p->p.name, ifa->iface->name);
  ifa->sk = sk;
  return 1;

err:
  TRACE(D_PACKETS, "%s: Failed to open RIP socket on interface %s - %s",
        p->p.name, ifa->iface->name, sk->err);
  sk_log_error(sk, p->p.name);
  rfree(sk);
  return 0;
}

