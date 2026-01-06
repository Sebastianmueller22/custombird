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

/**
 * DOC: Routing Information Protocol (RIP)
 *
 * The RIP protocol is implemented in two files: |rip.c| containing the protocol
 * logic, route management and the protocol glue with BIRD core, and |packets.c|
 * handling RIP packet processing, RX, TX and protocol sockets.
 *
 * Each instance of RIP is described by a structure &rip_proto, which contains
 * an internal RIP routing table, a list of protocol interfaces and the main
 * timer responsible for RIP routing table cleanup.
 *
 * RIP internal routing table contains incoming and outgoing routes. For each
 * network (represented by structure &rip_entry) there is one outgoing route
 * stored directly in &rip_entry and an one-way linked list of incoming routes
 * (structures &rip_rte). The list contains incoming routes from different RIP
 * neighbors, but only routes with the lowest metric are stored (i.e., all
 * stored incoming routes have the same metric).
 *
 * Note that RIP itself does not select outgoing route, that is done by the core
 * routing table. When a new incoming route is received, it is propagated to the
 * RIP table by rip_update_rte() and possibly stored in the list of incoming
 * routes. Then the change may be propagated to the core by rip_announce_rte().
 * The core selects the best route and propagate it to RIP by rip_rt_notify(),
 * which updates outgoing route part of &rip_entry and possibly triggers route
 * propagation by rip_trigger_update().
 *
 * RIP interfaces are represented by structures &rip_iface. A RIP interface
 * contains a per-interface socket, a list of associated neighbors, interface
 * configuration, and state information related to scheduled interface events
 * and running update sessions. RIP interfaces are added and removed based on
 * core interface notifications.
 *
 * There are two RIP interface events - regular updates and triggered updates.
 * Both are managed from the RIP interface timer (rip_iface_timer()). Regular
 * updates are called at fixed interval and propagate the whole routing table,
 * while triggered updates are scheduled by rip_trigger_update() due to some
 * routing table change and propagate only the routes modified since the time
 * they were scheduled. There are also unicast-destined requested updates, but
 * these are sent directly as a reaction to received RIP request message. The
 * update session is started by rip_send_table(). There may be at most one
 * active update session per interface, as the associated state (including the
 * fib iterator) is stored directly in &rip_iface structure.
 *
 * RIP neighbors are represented by structures &rip_neighbor. Compared to
 * neighbor handling in other routing protocols, RIP does not have explicit
 * neighbor discovery and adjacency maintenance, which makes the &rip_neighbor
 * related code a bit peculiar. RIP neighbors are interlinked with core neighbor
 * structures (&neighbor) and use core neighbor notifications to ensure that RIP
 * neighbors are timely removed. RIP neighbors are added based on received route
 * notifications and removed based on core neighbor and RIP interface events.
 *
 * RIP neighbors are linked by RIP routes and use counter to track the number of
 * associated routes, but when these RIP routes timeout, associated RIP neighbor
 * is still alive (with zero counter). When RIP neighbor is removed but still
 * has some associated routes, it is not freed, just changed to detached state
 * (core neighbors and RIP ifaces are unlinked), then during the main timer
 * cleanup phase the associated routes are removed and the &rip_neighbor
 * structure is finally freed.
 *
 * Supported standards:
 * RFC 1058 - RIPv1
 * RFC 2453 - RIPv2
 * RFC 2080 - RIPng
 * RFC 2091 - Triggered RIP for demand circuits
 * RFC 4822 - RIP cryptographic authentication
 */

#include <stdlib.h>

#include "rip.h"


static inline void rip_lock_neighbor(struct rip_neighbor *n);
static inline void rip_unlock_neighbor(struct rip_neighbor *n);
static inline int rip_iface_link_up(struct rip_iface *ifa);
static inline void rip_kick_timer(struct rip_proto *p);
static inline void rip_iface_kick_timer(struct rip_iface *ifa);
static void rip_iface_timer(timer *timer);
static void rip_trigger_update(struct rip_proto *p);


/*
 *	RIP routes
 */

/**
 * rip_add_rte - Add a new route entry to the RIP routing table
 * @p: RIP protocol instance containing the routing table
 * @rp: Pointer to the list of existing route entries
 * @src: Source route entry to be added
 *
 * Allocates memory for a new RIP route entry, initializes the entry with
 * data from the given source route (@src), and links it into the existing
 * route list pointed by @rp. Also increments the use count for the neighbor
 * associated with the route to prevent it from being prematurely released.
 *
 * @return Pointer to the newly created RIP route entry.
 */
static struct rip_rte *
rip_add_rte(struct rip_proto *p, struct rip_rte **rp, struct rip_rte *src)
{
  struct rip_rte *rt = sl_alloc(p->rte_slab);

  memcpy(rt, src, sizeof(struct rip_rte));
  rt->next = *rp;
  *rp = rt;

  rip_lock_neighbor(rt->from);

  return rt;
}

/**
 * rip_remove_rte - Remove a route entry from the RIP routing table
 * @p: RIP protocol instance (unused in this function)
 * @rp: Pointer to the pointer of the route entry to be removed
 *
 * Removes a given RIP route entry from the routing table. Unlocks the
 * neighbor associated with the route entry to decrement its use count.
 * Frees the memory allocated for the route entry and updates the list
 * pointer to skip the removed entry.
 */
static inline void
rip_remove_rte(struct rip_proto *p UNUSED, struct rip_rte **rp)
{
  struct rip_rte *rt = *rp;

  rip_unlock_neighbor(rt->from);

  *rp = rt->next;
  sl_free(rt);
}

static inline int rip_same_rte(struct rip_rte *a, struct rip_rte *b)
{ return a->metric == b->metric && a->tag == b->tag && ipa_equal(a->next_hop, b->next_hop); }

/**
 * did_rte_come_from_valid_interface - Validate a RIP route entry
 * @rt: Pointer to a RIP route entry
 *
 * Checks if the given RIP route entry is valid by ensuring that the
 * associated interface of the advertising router is not NULL. A valid
 * route entry must be associated with a functional interface.
 *
 * @return 1 if the route entry is valid, 0 otherwise.
 */
static inline int did_rte_come_from_valid_interface(struct rip_rte *rt)
{ return rt->from->associated_interface != NULL; }

struct rip_iface_adata {
  struct adata ad;
  struct iface *iface;
};


static struct rip_iface *
rip_find_iface(struct rip_proto *p, struct iface *what)
{
  struct rip_iface *ifa;

  WALK_LIST(ifa, p->iface_list)
    if (ifa->iface == what)
      return ifa;

  return NULL;
}

static void
rip_direct_knowledge_timeout(timer *timer)
{
  struct rip_entry *en = timer->data;

  // Clear the direct knowledge bit
  en->tag &= ~RIP_TAG_DIRECT_KNOWLEDGE_BIT;
  // Properly clean up the timer
  tm_stop(timer);
  rfree(timer);
  en->direct_knowledge_timer = NULL;
}

// Helper function to start the direct knowledge timer ONLY if not already started
static void
rip_start_direct_knowledge_timer(struct rip_proto *p, struct rip_entry *en)
{
  // Only start the timer if we don't have one running already
  if (!en->direct_knowledge_timer || !tm_active(en->direct_knowledge_timer))
  {
    if (en->direct_knowledge_timer)
    {
      rfree(en->direct_knowledge_timer);
      en->direct_knowledge_timer = NULL;
    }
    en->direct_knowledge_timer = tm_new_init(p -> p.pool, rip_direct_knowledge_timeout, en, 0, 0);
    tm_start(en->direct_knowledge_timer, 10 * 1000); // 10 seconds in milliseconds
  }
}

/**
 * rip_announce_rte - announce route from RIP routing table to the core
 * @p: RIP instance
 * @en: related network
 *
 * The function takes a list of incoming routes from @en, prepare appropriate
 * &rte for the core and propagate it by rte_update().
 */
static void
rip_announce_rte(struct rip_proto *p, struct rip_entry *en)
{
  struct rip_rte *rt = en->routes;

  TRACE(D_EVENTS, "Processing routes for %N, initial route %s",
      en->n.addr, rt ? "present" : "null");

  
  TRACE(D_EVENTS, "Route %s valid according to did_rte_come_from_valid_interface",
      rt && did_rte_come_from_valid_interface(rt) ? "is" : "is not");

  /* Find first valid route entry from the list */
  while (rt && !did_rte_come_from_valid_interface(rt)) {
    TRACE(D_EVENTS, "We are looping loie");
    rt = rt->next;
  }

  TRACE(D_EVENTS, "Processing routes for %N, route is now %s",
      en->n.addr, rt ? "present" : "null");
  
  if (rt) {
    /* Update: Create base route attributes structure */
    rta a0 = {
      .pref = p->p.main_channel->preference, /* Set route preference from protocol settings */
      .source = RTS_RIP, /* Mark this as a RIP route */
      .scope = SCOPE_UNIVERSE, /* Global route scope */
      .dest = RTD_UNICAST, /* Unicast destination type */
    };

    TRACE(D_EVENTS, "We alive 1");
    u8 rt_metric = rt->metric; /* Store route's metric */
    u16 rt_tag = rt->tag; /* Store route's tag */

    if (p->ecmp) {
      /* Handle Equal-Cost Multi-Path (ECMP) routing */
      struct nexthop *nhs = NULL; /* Initialize next hop list */
      int num = 0; /* Counter for number of next hops */

      /* Iterate through all valid routes up to ECMP limit */
      for (rt = en->routes; rt && (num < p->ecmp); rt = rt->next) {
        if (!did_rte_come_from_valid_interface(rt))
          continue;

        /* Allocate and initialize new next hop entry */
        struct nexthop *nh = allocz(sizeof(struct nexthop));

        /* Set next hop gateway, interface and weight */
        nh->gw = rt->next_hop;
        nh->iface = rt->from->associated_interface->iface;
        nh->weight = rt->from->associated_interface->interface_config->ecmp_weight;

        /* Add to next hop list */
        nexthop_insert(&nhs, nh);
        num++;

      }

      TRACE(D_EVENTS, "We alive 2");
      /* Set next hops in route attributes */
      a0.nh = *nhs;
    } else {
      /* Single-path route: Set source and next hop information */
      a0.from = rt->from->nbr->addr;
      a0.nh.gw = rt->next_hop;
      a0.nh.iface = rt->from->associated_interface->iface;
      TRACE(D_EVENTS, "We alive 3");
    }

    /* Create extended attributes block */
    struct {
      ea_list l; /* Extended attribute list header */
      eattr e[3]; /* Array of 3 extended attributes */
      struct rip_iface_adata riad; /* Interface-specific data */
    } ea_block = {
          .l = {.count = 3,}, /* Set count of attributes */
          .e = {
            {
              /* Metric attribute */
              .id = EA_RIP_METRIC,
              .type = EAF_TYPE_INT,
              .u.data = rt_metric,
            },
            {
              /* Tag attribute */
              .id = EA_RIP_TAG,
              .type = EAF_TYPE_INT,
              .u.data = rt_tag,
            },
            {
              /* Interface attribute */
              .id = EA_RIP_FROM,
              .type = EAF_TYPE_IFACE,
              .u.ptr = &ea_block.riad.ad,
            }
          },
          .riad = {
            /* Interface data initialization */
            .ad = {.length = sizeof(struct rip_iface_adata) - sizeof(struct adata)},
            .iface = a0.nh.iface,
          },
        };
    TRACE(D_EVENTS, "We alive 4");
    a0.eattrs = &ea_block.l; /* Link attributes to route */

    /* Create and update route in routing table */
    rta *a = rta_lookup(&a0); /* Look up route attributes */
    rte *e = rte_get_temp(a, p->p.main_source); /* Create temporary route entry */
    TRACE(D_EVENTS, "We alive 5");



    rte_update(&p->p, en->n.addr, e); /* Update routing table */
    TRACE(D_EVENTS, "We alive 6");
  } else {
    /* No valid route - withdraw the route from routing table */
    TRACE(D_EVENTS, "Withdrawing route to %N", en->n.addr);
    rte_update(&p->p, en->n.addr, NULL);
  }
}

/**
 * is_neighbor_up - Check if a RIP neighbor is operationally up
 * @n: RIP neighbor to be checked
 *
 * Determines if the specified RIP neighbor (@n) is in an operational state
 * ("up") based on several conditions. If Bidirectional
 * Forwarding Detection (BFD) is enabled for the neighbor, its state is used as the primary
 * determinant. If BFD is not enabled, the fallback check considers whether the neighbor
 * has been seen within a time threshold.
 *
 * @return 1 if the neighbor is operationally up, 0 otherwise.
 */
int is_neighbor_up(struct rip_proto *p, struct rip_neighbor *n) {
  btime now = 0;

  /* First verify it's not null */
  if (!n) {
    TRACE(D_EVENTS, "Neighbor check failed - null neighbor");
    return 0;
  }

  /* If BFD is enabled, prefer that */
  if (n->bfd_req) {
    TRACE(D_EVENTS, "Using BFD state for neighbor %I: %s",
          n->nbr->addr, n->bfd_req->state == BFD_STATE_UP ? "UP" : "DOWN");
    return n->bfd_req->state == BFD_STATE_UP;
  }

  /* Fallback to last seen check */
  now = current_time();
  /* Consider down if haven't seen for X seconds (adjust threshold as needed) */
  btime time_since_last_seen = now - n->last_seen;
  int is_up = time_since_last_seen < 30 S_; /* example: 3 minutes */

  TRACE(D_EVENTS, "Checking last seen time for neighbor %I: %t ago, status: %s",
        n->nbr->addr, time_since_last_seen, is_up ? "UP" : "DOWN");

  return is_up;
}

ip_addr is_directly_connected(struct rip_proto *p, const net_addr *destination) {
  struct rip_neighbor *n;
  struct iface *iface;

  TRACE(D_EVENTS, "Checking directly connected neighbors for network %N", destination);

  WALK_LIST(iface, p->iface_list) {
    TRACE(D_EVENTS, "Scanning interface %s for direct neighbors", iface->name);

    WALK_LIST(n, iface->neighbors) {
      ip_addr nbr_ip = n->nbr->addr;

      if (n->nbr == NULL) {
        TRACE(D_EVENTS, "Skipping invalid neighbor entry on %s", iface->name);
        continue;
      }

      TRACE(D_EVENTS, "Checking neighbor %I on %s", nbr_ip, iface->name);

      // Check if neighbor's IP address falls within the destination network
      if (ipa_in_netX(nbr_ip, destination)) {
        TRACE(D_EVENTS, "Found direct neighbor %I in network %N on interface %s",
              nbr_ip, destination, iface->name);
        return nbr_ip; // Found a direct neighbor in this network
      }
    }
  }

  TRACE(D_EVENTS, "No direct neighbors found in network %N", destination);
  return IPA_NONE; // No neighbors found in this network
}

/**
 * handle_infinity_bit - Handle the state of a routing entry in case of changes in
 *                       neighbor connectivity or metric values in RIP protocol.
 * @p: RIP protocol instance containing the routing and interface state.
 * @en: Pointer to the RIP entry to be evaluated and updated.
 *
 * This function determines the connectivity status of a routing entry by checking
 * if a neighbor is directly connected or reachable, and updates the validity,
 * attributes, and associated route accordingly. If changes are detected, it
 * triggers updates to propagate changes in the routing table. Depending on whether
 * the neighbor is reachable or not, the function updates the state and attributes
 * such as metric, next-hop, and validity. Direct knowledge timers and attributes
 * specific to RIP are also updated as needed.
 *
 * @return 1 if the entry state was changed; 0 otherwise.
 */
int handle_infinity_bit(struct rip_proto *p, struct rip_entry *en, struct rip_rte *new) {
  int changed = 0;
  const ip_addr neighbor_ip = is_directly_connected(p, en->n.addr);
  struct iface *iface;
  struct rip_neighbor *neighbor = NULL;
  struct rip_iface *neighbor_iface = NULL;

  TRACE(D_EVENTS, "Handling infinity bit for entry %N", en->n.addr);

  WALK_LIST(iface, p->iface_list) {
    neighbor_iface = rip_find_iface(p, iface);
    neighbor = rip_get_neighbor(p, &neighbor_ip, neighbor_iface);
    if (neighbor)
      break;
  }
  //TODO: what about the case where if bit is known? changed =0 !

  if (ipa_equal(neighbor_ip, IPA_NONE) || neighbor == NULL || !is_neighbor_up(p, neighbor)) {
    TRACE(D_EVENTS, "No valid direct neighbor found for %N, marking as stale", en->n.addr);

    while (en->routes)
      rip_remove_rte(p, &en->routes);
    rip_add_rte(p, &en->routes, new);
    en->valid = RIP_ENTRY_STALE;
    en->tag = new->tag;
    changed = 1;
    en->changed = current_time();

    TRACE(D_EVENTS, "Entry %N marked as stale, triggering update", en->n.addr);
    rip_trigger_update(p);
  } else {
    TRACE(D_EVENTS, "Found direct neighbor %I for %N, updating route", neighbor_ip, en->n.addr);

    en->tag = RIP_TAG_DIRECT_KNOWLEDGE_BIT;
    changed = 1;
    en->metric = 1;
    en->changed = current_time();
    en->from = neighbor_iface ? neighbor_iface->iface : NULL;
    en->next_hop = en->iface->addr4->ip;
    en->valid = RIP_ENTRY_VALID;
    //TODO: potential bug source expires
    new->metric = 1;
    new->from = neighbor;
    new->next_hop = neighbor_ip;
    new->tag = RIP_TAG_DIRECT_KNOWLEDGE_BIT;
    rip_add_rte(p, &en->routes, new);

    TRACE(D_EVENTS, "Starting direct knowledge timer for %N", en->n.addr);
    rip_start_direct_knowledge_timer(p, en);

    TRACE(D_EVENTS, "Route updated for %N, triggering update", en->n.addr);
    rip_trigger_update(p);
  }

  TRACE(D_EVENTS, "Infinity bit handling complete for %N, changed: %d", en->n.addr, changed);
  return changed;
}

/**
 * handle_direct_knowledge_bit - Handle updates related to the direct knowledge bit in RIP routes
 * @p: RIP protocol instance managing the routing table
 * @en: Existing RIP entry to be updated
 * @new: New RIP route entry with updated information
 *
 * Processes a new RIP route entry (@new) flagged with the direct knowledge bit
 * and updates the corresponding existing entry (@en). If the direct knowledge
 * bit is set in the new entry but not in the existing entry, the existing
 * entry is updated to reflect the new information. All associated routes in
 * the existing entry are replaced with the new route, and necessary timers and
 * update triggers are started. If the direct knowledge bit is set in both the
 * new and existing entries, the new route is added or merged into the existing
 * entry if it has a better or matching metric.
 *
 * @return Non-zero value if the entry was changed, 0 otherwise.
 */
int handle_direct_knowledge_bit(struct rip_proto *p, struct rip_entry *en, struct rip_rte *new) {
  int changed = 0;

  TRACE(D_EVENTS, "Processing direct knowledge bit for entry %N", en->n.addr);

  if (new->tag & RIP_TAG_DIRECT_KNOWLEDGE_BIT && !en->tag & RIP_TAG_DIRECT_KNOWLEDGE_BIT) {
    TRACE(D_EVENTS, "New direct knowledge received for %N", en->n.addr);

    //failure was known but not invalidated yet or it wasn't known
    en->valid = RIP_ENTRY_VALID;
    en->tag = new->tag;
    en->metric = new->metric;

    TRACE(D_EVENTS, "Removing existing routes for %N", en->n.addr);
    while (en->routes)
      rip_remove_rte(p, &en->routes);

    TRACE(D_EVENTS, "Adding new route with metric %d for %N", new->metric, en->n.addr);
    rip_add_rte(p, &en->routes, new);
    en->changed = current_time();
    changed = 1;

    TRACE(D_EVENTS, "Starting direct knowledge timer for %N", en->n.addr);
    rip_start_direct_knowledge_timer(p, en);

    TRACE(D_EVENTS, "Triggering update for direct knowledge change on %N", en->n.addr);
    rip_trigger_update(p);
  } else if (new->tag & RIP_TAG_DIRECT_KNOWLEDGE_BIT && en->tag & RIP_TAG_DIRECT_KNOWLEDGE_BIT) {
    TRACE(D_EVENTS, "Processing updated direct knowledge for existing entry %N", en->n.addr);

    //direct knowledge already arrived, check if this new route is better or same, then add it to the routes
    if (new->metric < en->metric) {
      TRACE(D_EVENTS, "Better metric received (%d < %d) for %N, replacing routes",
            new->metric, en->metric, en->n.addr);

      while (en->routes)
        rip_remove_rte(p, &en->routes);
      en->metric = new->metric;
      changed = 1;
      rip_add_rte(p, &en->routes, new);
    } else if (!en->routes || new->metric == en->routes->metric) {
      TRACE(D_EVENTS, "Adding equal cost route (metric %d) for %N", new->metric, en->n.addr);
      rip_add_rte(p, &en->routes, new);
      changed = 1;
    }
  }

  if (changed) {
    TRACE(D_EVENTS, "Direct knowledge update completed for %N, changes applied", en->n.addr);
  } else {
    TRACE(D_EVENTS, "No changes required for direct knowledge update on %N", en->n.addr);
  }

  return changed;
}


/**
 * handle_route_update_based_on_tag - Handles the update of a RIP route entry based on the route tag.
 * @p: RIP protocol instance managing the routing operations.
 * @en: Pointer to the existing route entry in the internal routing table.
 * @new: Pointer to the new route entry to be processed.
 *
 * This function processes a new RIP route entry based on specific tag conditions
 * (e.g., infinity bit or direct knowledge bit). It updates the existing entry's
 * validity, tag, metric, and associated routes as necessary. For direct knowledge
 * routes, additional procedures like starting a timer and triggering updates may
 * also be initiated.
 *
 * @return Non-zero if the route entry was updated, otherwise zero.
 */
int handle_route_update_based_on_tag(struct rip_proto *p, struct rip_entry *en, struct rip_rte * new){
  int changed = 0;
  // new infinity bit coming in0
  //TODO: jump in here only if the old entry does NOT yet have an infinity bit
  TRACE(D_EVENTS, "old entry has tag: tag=0x%04x", en->tag);
  if ((new->tag & RIP_TAG_INFINITY_BIT) && !(en->tag & RIP_TAG_INFINITY_BIT)) {
    TRACE(D_EVENTS, "New infinity bit received for %N", en->n.addr);
    // no direct knowledge yet and its new
    TRACE(D_EVENTS, "old entry has tag: tag=0x%04x", en->tag);
    TRACE(D_EVENTS, "New infinity bit received for %N, marking as stale", en->n.addr);
    changed = handle_infinity_bit(p, en, new);
  }
  // new direct knowledge bit coming in
  if (new->tag & RIP_TAG_DIRECT_KNOWLEDGE_BIT) {
    changed = handle_direct_knowledge_bit(p, en, new);
  }
  return changed;
}

/**
 * rip_update_rte - enter a route update to RIP routing table
 * @p: RIP instance
 * @addr: network address
 * @new: a &rip_rte representing the new route
 *
 * The function is called by the RIP packet processing code whenever it receives
 * a reachable route. The appropriate routing table entry is found and the list
 * of incoming routes is updated. Eventually, the change is also propagated to
 * the core by rip_announce_rte().
 */
void
rip_update_rte(struct rip_proto *p, net_addr *n, struct rip_rte *new) {
  struct rip_entry *en = fib_get(&p->internal_routing_table, n);
  struct rip_rte *rt;
  struct rip_rte **rp = &en->routes;
  int changed = 0;

  TRACE(D_EVENTS, "Starting route update for network %N, with next hop %I", n, new->next_hop);

  changed = handle_route_update_based_on_tag(p, en, new);
  TRACE(D_EVENTS, "Tag-based update for %N completed, changed: %d", n, changed);
  TRACE(D_EVENTS, "Tag condition check: infinity_bit=%d, direct_knowledge_bit=%d, tag=0x%04x",
        (en->tag & RIP_TAG_INFINITY_BIT) ? 1 : 0,
        (en->tag & RIP_TAG_DIRECT_KNOWLEDGE_BIT) ? 1 : 0,
        en->tag);
  if (!(en->tag & RIP_TAG_INFINITY_BIT) && !(en->tag & RIP_TAG_DIRECT_KNOWLEDGE_BIT)) {

  TRACE(D_EVENTS, "Processing regular route update for %N", n);

    /* If the new route is better, remove all current routes */
    if (en->routes && new->metric < en->routes->metric) {
      TRACE(D_EVENTS, "New route has better metric (%d < %d), removing existing routes for %N",
            new->metric, en->routes->metric, n);
      while (en->routes)
        rip_remove_rte(p, &en->routes);
    }

    /* Find the old route (also set rp for later) */
    for (rp = &en->routes; rt = *rp; rp = &rt->next) {
      if (rt->from == new->from) {
        TRACE(D_EVENTS, "Found existing route from same neighbor for %N", n);
        if (rip_same_rte(rt, new)) {
          TRACE(D_EVENTS, "Route unchanged for %N, updating expiry time", n);
          rt->expires = new->expires;
          return;
        }

        /* Remove the old route */
        TRACE(D_EVENTS, "Removing old route from neighbor for %N", n);
        rip_remove_rte(p, rp);
        changed = 1;
        break;
      }
    }
    /* If the new route is optimal, add it to the list */
    if (!en->routes || new->metric == en->routes->metric) {
      TRACE(D_EVENTS, "Adding new %s route for %N with metric %d",
            en->routes ? "equal-cost" : "optimal", n, new->metric);
      rip_add_rte(p, rp, new);
      changed = 1;
    }
  }

  /* Announce change if on relevant position (the first or any for ECMP) */
  if (changed && (rp == &en->routes || p->ecmp) && !(en->tag & RIP_TAG_INFINITY_BIT)) {
    TRACE(D_EVENTS, "Announcing route change for %N (first route or ECMP enabled)", n);
    rip_announce_rte(p, en);
  }
}



/**
 * rip_rt_notify - Handle routing table notifications for RIP
 * @P: Protocol instance (RIP)
 * @ch: Related channel (unused)
 * @net: Network entry indicating the route
 * @new: New route entry
 * @old: Old route entry (unused)
 *
 * Updates or withdraws a route in the internal RIP routing table based
 * on the changes described in @new and @old. Validates metrics and tags
 * extracted from the new route, handles the conversion of the new or removed
 * route into an internal RIP entry, and triggers updates if the route metric
 * changes.
 */
static void
rip_rt_notify(struct proto *P, struct channel *ch UNUSED, struct network *net, struct rte *new,
	      struct rte *old UNUSED)
{
  struct rip_proto *p = (struct rip_proto *) P;
  struct rip_entry *en;
  int old_metric;

  if (new)
  {
    /* Update */
    u32 rt_tag = ea_get_int(new->attrs->eattrs, EA_RIP_TAG, 0);
    u32 rt_metric = ea_get_int(new->attrs->eattrs, EA_RIP_METRIC, 1);
    const eattr *rie = ea_find(new->attrs->eattrs, EA_RIP_FROM);
    struct iface *rt_from = rie ? ((struct rip_iface_adata *) rie->u.ptr)->iface : NULL;

    if (rt_tag > 0xffff)
    {
      log(L_WARN "%s: Invalid rip_tag value %u for route %N",
	  p->p.name, rt_tag, net->n.addr);
      rt_metric = p->infinity;
      rt_tag = RIP_TAG_INFINITY_BIT;
    }

    /*
     * Note that we accept exported routes with infinity metric (this could
     * happen if rip_metric is modified in filters). Such entry has infinity
     * metric but is RIP_ENTRY_VALID and therefore is not subject to garbage
     * collection.
     */

    en = fib_get(&p->internal_routing_table, net->n.addr);

    old_metric = en->valid ? en->metric : -1;

    en->valid = RIP_ENTRY_VALID;
    en->metric = rt_metric;
    en->tag = rt_tag;
    en->from = (new->src->proto == P) ? rt_from : NULL;
    en->iface = new->attrs->nh.iface;
    TRACE(D_EVENTS, "New en created with next hop %I", new->attrs->nh.gw);
    // en->next_hop = !ipa_equal(new->attrs->nh.gw,IPA_NONE)? new->attrs->nh.gw : net_prefix(net->n.addr);
    en->next_hop = new->attrs->nh.gw;
  }
  else
  {
    /* Withdraw */
    en = fib_find(&p->internal_routing_table, net->n.addr);

    if (!en || en->valid != RIP_ENTRY_VALID)
      return;

    old_metric = en->metric;

    en->valid = RIP_ENTRY_STALE;
    en->metric = p->infinity;
    en->tag = RIP_TAG_INFINITY_BIT;
    en->from = NULL;
    en->iface = NULL;
    TRACE(D_EVENTS, "Entry withdrawn!!!!");
    en->next_hop = IPA_NONE;
  }

  /* Activate triggered updates */
  if (en->metric != old_metric || (en->tag & RIP_TAG_INFINITY_BIT))
  {
    en->changed = current_time();
    rip_trigger_update(p);
  }
}


/**
 * rip_withdraw_rte - enter a route withdraw to RIP routing table
 * @p: RIP instance
 * @addr: network address
 * @from: a &rip_neighbor propagating the withdraw
 *
 * The function is called by the RIP packet processing code whenever it receives
 * an unreachable route. The incoming route for given network from nbr @from is
 * removed. Eventually, the change is also propagated by rip_announce_rte().
 */
void
rip_withdraw_rte(struct rip_proto *p, net_addr *n, struct rip_neighbor *from)
{
  struct rip_entry *en = fib_find(&p->internal_routing_table, n);
  struct rip_rte *rt, **rp;

  if (!en)
    return;

  /* Find the old route */
  for (rp = &en->routes; rt = *rp; rp = &rt->next)
    if (rt->from == from)
      break;

  if (!rt)
    return;

  /* Remove the old route */
  rip_remove_rte(p, rp);

  /* Announce change if on relevant position */
  if (rp == &en->routes || p->ecmp)
    rip_announce_rte(p, en);
}

/**
 * rip_flush_table - flush routes associated with a specific RIP neighbor
 * @p: RIP protocol instance containing the routing table
 * @n: RIP neighbor whose associated routes are to be flushed
 *
 * This function iterates over the internal routing table of the RIP instance,
 * identifies routes associated with the specified neighbor @n with an expiration
 * time of TIME_INFINITY, and sets their expiration time based on the configured
 * timeout of the associated interface. This ensures that routes linked to the
 * neighbor are properly scheduled for expiration.
 */
void
rip_flush_table(struct rip_proto *p, struct rip_neighbor *n)
{
  btime expires = current_time() + n->associated_interface->interface_config->timeout_time;

  FIB_WALK(&p->internal_routing_table, struct rip_entry, en)
  {
    if (en->direct_knowledge_timer)
    {
      tm_stop(en->direct_knowledge_timer);
      rfree(en->direct_knowledge_timer);
      en->direct_knowledge_timer = NULL;
    }

    for (struct rip_rte *e = en->routes; e; e = e->next)
      if ((e->from == n) && (e->expires == TIME_INFINITY))
	e->expires = expires;
  }
  FIB_WALK_END;
}




/*
 *	RIP neighbors
 */





/**
 * rip_get_neighbor - retrieves or creates a RIP neighbor for a given address and interface
 * @p: RIP protocol instance
 * @a: IP address of the neighbor
 * @ifa: RIP interface associated with the neighbor
 *
 * This function searches for an existing neighbor associated with the specified
 * IP address (@a) and RIP interface (@ifa). If a neighbor is found and is valid,
 * it returns that neighbor. Otherwise, it creates a new RIP neighbor, initializes
 * its properties, associates it with the given interface, and adds it to the
 * neighbor list of the interface.
 *
 * @return Pointer to the existing or newly created RIP neighbor, or NULL if the
 *         neighbor cannot be created or is invalid.
 */
struct rip_neighbor *
rip_get_neighbor(struct rip_proto *p, const ip_addr *a, struct rip_iface *ifa)
{
  TRACE(D_EVENTS, "Looking up neighbor %I on interface %s", *a, ifa ? ifa->iface->name : "(null)");

  if (ipa_equal(*a, IPA_NONE)) {
    TRACE(D_EVENTS, "Invalid neighbor address (IPA_NONE)");
    return NULL;
  }

  neighbor *nbr = neigh_find(&p->p, *a, ifa->iface, 0);

  if (!nbr) {
    TRACE(D_EVENTS, "Neighbor %I not found", *a);
    return NULL;
  }

  if (nbr->scope == SCOPE_HOST) {
    TRACE(D_EVENTS, "Neighbor %I has host scope, ignoring", *a);
    return NULL;
  }

  if (!rip_iface_link_up(ifa)) {
    TRACE(D_EVENTS, "Interface %s is down", ifa->iface->name);
    return NULL;
  }

  if (nbr->data) {
    TRACE(D_EVENTS, "Found existing neighbor %I on %s", *a, ifa->iface->name);
    return nbr->data;
  }

  TRACE(D_EVENTS, "Creating new neighbor %I on %s", *a, ifa->iface->name);

  struct rip_neighbor *n = mb_allocz(p->p.pool, sizeof(struct rip_neighbor));
  n->associated_interface = ifa;
  n->nbr = nbr;
  nbr->data = n;
  n->last_crypto_sequence_number = nbr->aux;

  TRACE(D_EVENTS, "Initialized new neighbor %I with sequence number %u", *a, n->last_crypto_sequence_number);

  add_tail(&ifa->neigh_list, NODE n);

  return n;
}

/**
 * rip_remove_neighbor - finalize and remove a RIP neighbor
 * @p: RIP instance
 * @n: RIP neighbor to be removed
 *
 * This function removes a neighbor from the RIP protocol instance and cleans up
 * its related resources. It resets neighbor-specific data, such as its assigned
 * interface, BFD request, and stored data references. If the neighbor is no longer
 * associated with any routes, it is freed. Related routes will be separately
 * handled during the rip_timer execution. The function also ensures that timers
 * dependent on the neighbor are triggered as needed.
 */
static void
rip_remove_neighbor(struct rip_proto *p, struct rip_neighbor *n) {
  neighbor *nbr = n->nbr;
  int changed = 0;

  TRACE(D_EVENTS, "Starting neighbor removal procedure for %I", nbr->addr);

  // Update routing table entries for removed neighbor
  FIB_WALK(&p->internal_routing_table, struct rip_entry, en) {
      if (en->next_hop.addr == nbr->addr.addr) {
        TRACE(D_EVENTS, "Found route via removed neighbor: %N", en->n.addr);

        // Log state changes
        TRACE(D_EVENTS, "Marking route %N as stale (old state: %d)", en->n.addr, en->valid);
        en->valid = RIP_ENTRY_STALE;

        TRACE(D_EVENTS, "Setting infinity metric for route %N (old metric: %d)", en->n.addr, en->metric);
        en->metric = p->infinity;

        TRACE(D_EVENTS, "Setting infinity tag for route %N (old tag: %d)", en->n.addr, en->tag);
        en->tag = RIP_TAG_INFINITY_BIT;

        // Clear route attributes
        en->from = NULL;
        en->iface = NULL;
        en->next_hop = IPA_NONE;

        // Create new route entry with infinity settings
        struct rip_rte new = {
          .next = NULL,
          .tag = RIP_TAG_INFINITY_BIT,
          .metric = p->infinity,
          .from = NULL,
          .next_hop = IPA_NONE,
        };

        // Remove existing routes
        TRACE(D_EVENTS, "Removing existing routes for %N", en->n.addr);
        while (en->routes)
          rip_remove_rte(p, &en->routes);

        // Add new infinity route
        TRACE(D_EVENTS, "Adding infinity route for %N", en->n.addr);
        rip_add_rte(p, &en->routes, &new);
        changed = 1;
      }
    }
  FIB_WALK_END;

  if (changed) {
    TRACE(D_EVENTS, "Triggering routing table update due to neighbor removal");
    rip_trigger_update(p);
  }

  TRACE(D_EVENTS, "Removing neighbor %I on %s", nbr->addr, nbr->ifreq->name);

  // Remove from neighbor list
  TRACE(D_EVENTS, "Unlinking neighbor from interface list");
  rem_node(NODE n);

  // Clear neighbor associations
  n->associated_interface = NULL;
  n->nbr = NULL;
  nbr->data = NULL;
  nbr->aux = n->last_crypto_sequence_number;

  // Clean up BFD resources
  if (n->bfd_req) {
    TRACE(D_EVENTS, "Freeing BFD request for neighbor %I", nbr->addr);
    rfree(n->bfd_req);
    n->bfd_req = NULL;
  }

  n->last_seen = 0;

  // Free neighbor structure if no routes reference it
  if (!n->number_of_routes_linking_the_neighbor) {
    TRACE(D_EVENTS, "No routes reference neighbor %I, freeing structure", nbr->addr);
    mb_free(n);
  } else {
    TRACE(D_EVENTS, "Neighbor %I still referenced by %d routes", nbr->addr, n->number_of_routes_linking_the_neighbor);
  }
}

static inline void
rip_lock_neighbor(struct rip_neighbor *n)
{
  n->number_of_routes_linking_the_neighbor++;
}

static inline void
rip_unlock_neighbor(struct rip_neighbor *n)
{
  n->number_of_routes_linking_the_neighbor--;

  if (!n->nbr && !n->number_of_routes_linking_the_neighbor)
    mb_free(n);
}

/**
 * rip_neigh_notify - Notify about changes in a RIP neighbor
 * @nbr: Neighbor instance
 *
 * This function processes changes in the provided neighbor and determines
 * whether to remove the neighbor based on its scope and the link state
 * of the associated RIP interface. If conditions are met (e.g., the
 * neighbor is no longer in an active scope or its associated interface
 * link is down), the neighbor is removed using the rip_remove_neighbor() function.
 */
static void
rip_neigh_notify(struct neighbor *nbr)
{
  struct rip_proto *p = (struct rip_proto *) nbr->proto;
  struct rip_neighbor *n = nbr->data;

  if (!n)
    return;

  /*
   * We assume that rip_neigh_notify() is called before rip_if_notify() for
   * IF_CHANGE_DOWN and therefore n->ifa is still valid. We have no such
   * ordering assumption for IF_CHANGE_LINK, so we test link state of the
   * underlying iface instead of just rip_iface state.
   */
  if ((nbr->scope <= 0) || !rip_iface_link_up(n->associated_interface)) {
    TRACE(D_EVENTS, "Removing neighbor %I with scope %d and link state %d",
          nbr->addr, nbr->scope, rip_iface_link_up(n->associated_interface));
    rip_remove_neighbor(p, n);
  }
}

/**
 * rip_bfd_notify - handle BFD notification for a RIP neighbor
 * @req: BFD request containing notification data
 *
 * The function processes a BFD (Bidirectional Forwarding Detection) notification
 * indicating the state of a session with a RIP neighbor. If the session is down,
 * it logs the event and removes the neighbor from the RIP instance.
 */
static void
rip_bfd_notify(struct bfd_request *req)
{
  struct rip_neighbor *n = req->data;
  struct rip_proto *p = n->associated_interface->rip;

  if (req->down)
  {
    TRACE(D_EVENTS, "BFD session down for nbr %I on %s",
	  n->nbr->addr, n->associated_interface->iface->name);
    rip_remove_neighbor(p, n);
  }
}

/**
 * rip_update_bfd - manage BFD sessions for a RIP neighbor
 * @p: RIP protocol instance
 * @n: RIP neighbor instance
 *
 * This function enables or disables a BFD (Bidirectional Forwarding Detection) session
 * for a given RIP neighbor. If BFD is enabled in the interface configuration and the
 * neighbor has been recently seen, it creates a BFD session if it does not already exist.
 * Conversely, it removes an existing BFD session if BFD usage is no longer required.
 */
void
rip_update_bfd(struct rip_proto *p, struct rip_neighbor *n)
{
  int use_bfd = n->associated_interface->interface_config->bfd && n->last_seen;

  if (use_bfd && !n->bfd_req)
  {
    /*
     * For RIPv2, use the same address as rip_open_socket(). For RIPng, neighbor
     * should contain an address from the same prefix, thus also link-local. It
     * may cause problems if two link-local addresses are assigned to one iface.
     */
    ip_addr saddr = rip_is_v2(p) ? n->associated_interface->sk->saddr : n->nbr->ifa->ip;
    n->bfd_req = bfd_request_session(p->p.pool, n->nbr->addr, saddr,
				     n->nbr->iface, p->p.vrf,
				     rip_bfd_notify, n, NULL);
  }

  if (!use_bfd && n->bfd_req)
  {
    rfree(n->bfd_req);
    n->bfd_req = NULL;
  }
}


/*
 *	RIP interfaces
 */

static void
rip_iface_start(struct rip_iface *ifa)
{
  struct rip_proto *p = ifa->rip;

  TRACE(D_EVENTS, "Starting interface %s", ifa->iface->name);

  if (! ifa->interface_config->demand_circuit)
  {
    ifa->next_regular = current_time() + (random() % ifa->interface_config->update_time) + 100 MS;
    tm_set(ifa->timer, ifa->next_regular);
  }
  else
  {
    ifa->next_regular = TIME_INFINITY;
  }

  ifa->up = 1;

  if (ifa->interface_config->passive)
    return;

  rip_send_request(p, ifa);
  rip_send_table(p, ifa, ifa->addr, 0);
}

/**
 * rip_iface_stop - Stop a RIP interface and perform cleanup
 * @ifa: The RIP interface to be stopped
 *
 * Disables and resets the specified RIP interface by stopping timers, clearing
 * pending updates, and removing neighbors associated with the interface. This method
 * is invoked when transitioning the interface from an active to an inactive state.
 * It ensures all resources and states related to the interface are properly cleaned
 * up, including sending a flush message if operating in demand circuit mode
 * and not in passive state.
 */
static void
rip_iface_stop(struct rip_iface *ifa) {
  struct rip_proto *p = ifa->rip;
  struct rip_neighbor *n;

  TRACE(D_EVENTS, "Stopping interface %s", ifa->iface->name);

  rip_reset_tx_session(p, ifa);

  ifa->next_regular = 0;
  ifa->next_triggered = 0;
  ifa->want_triggered = 0;

  if (ifa->tx_pending)
    ifa->tx_seqnum++;

  ifa->tx_pending = 0;
  ifa->req_pending = 0;

  /* Log flush message for demand circuit interfaces */
  if (ifa->interface_config->demand_circuit && !ifa->interface_config->passive) {
    TRACE(D_EVENTS, "Sending flush message on demand circuit interface %s", ifa->iface->name);
    rip_send_flush(p, ifa);
  }

  /* Log neighbor cleanup */
  TRACE(D_EVENTS, "Starting neighbor cleanup on interface %s", ifa->iface->name);
  WALK_LIST_FIRST(n, ifa->neigh_list) {
    TRACE(D_EVENTS, "Removing neighbor %I from interface %s",
          n->nbr ? n->nbr->addr : IPA_NONE, ifa->iface->name);
    rip_remove_neighbor(p, n);
  }

  tm_stop(ifa->timer);
  tm_stop(ifa->rxmt_timer);
  ifa->up = 0;
}

/**
 * rip_iface_link_up - check if a RIP interface link is active
 * @ifa: RIP interface to check
 *
 * This function checks whether the specified RIP interface link is considered
 * active. The link is considered active if link checks are not enforced
 * (`check_link` is false) or if the underlying interface's flags indicate
 * an active link (`IF_LINK_UP` is set).
 *
 * @return Non-zero (true) if the link is active, 0 (false) otherwise.
 */
static inline int
rip_iface_link_up(struct rip_iface *ifa)
{
  return !ifa->interface_config->check_link || (ifa->iface->flags & IF_LINK_UP);
}

/**
 * rip_iface_update_state - update the operational state of a RIP interface
 * @ifa: the RIP interface to be updated
 *
 * This function evaluates the current state of the interface by checking
 * if the interface is linked and operational. If the new state differs from
 * the existing one, the function either activates or deactivates the RIP
 * interface accordingly.
 */
static void
rip_iface_update_state(struct rip_iface *ifa)
{
  int up = ifa->sk && rip_iface_link_up(ifa);

  if (up == ifa->up)
    return;

  if (up)
    rip_iface_start(ifa);
  else
    rip_iface_stop(ifa);
}

static void
rip_iface_update_buffers(struct rip_iface *ifa)
{
  if (!ifa->sk)
    return;

  uint rbsize = ifa->interface_config->rx_buffer ?: ifa->iface->mtu;
  uint tbsize = ifa->interface_config->tx_length ?: ifa->iface->mtu;
  rbsize = MAX(rbsize, tbsize);

  sk_set_rbsize(ifa->sk, rbsize);
  sk_set_tbsize(ifa->sk, tbsize);

  uint headers = (rip_is_v2(ifa->rip) ? IP4_HEADER_LENGTH : IP6_HEADER_LENGTH) + UDP_HEADER_LENGTH;
  ifa->tx_plen = tbsize - headers;

  if (ifa->interface_config->auth_type == RIP_AUTH_CRYPTO)
    ifa->tx_plen -= RIP_AUTH_TAIL_LENGTH + max_mac_length(ifa->interface_config->passwords);
}

static inline void
rip_iface_update_bfd(struct rip_iface *ifa)
{
  struct rip_proto *p = ifa->rip;
  struct rip_neighbor *n;

  WALK_LIST(n, ifa->neigh_list)
    rip_update_bfd(p, n);
}


static void
rip_iface_locked(struct object_lock *lock)
{
  struct rip_iface *ifa = lock->data;
  struct rip_proto *p = ifa->rip;

  if (!rip_open_socket(ifa))
  {
    log(L_ERR "%s: Cannot open socket for %s", p->p.name, ifa->iface->name);
    return;
  }

  rip_iface_update_buffers(ifa);
  rip_iface_update_state(ifa);
}



/**
 * rip_add_iface - adds a configured interface to the RIP protocol instance
 * @p: RIP protocol instance
 * @iface: network interface to be added
 * @ic: configuration data for the specified interface
 *
 * This function initializes the RIP-specific interface structure,
 * sets up its properties and timers, and registers it with the
 * RIP protocol instance. Additionally, it acquires a transport lock
 * for the interface to manage UDP communication.
 */
static void
rip_add_iface(struct rip_proto *p, struct iface *iface, struct rip_iface_config *ic)
{
  struct rip_iface *ifa;

  TRACE(D_EVENTS, "Adding interface %s", iface->name);

  ifa = mb_allocz(p->p.pool, sizeof(struct rip_iface));
  ifa->rip = p;
  ifa->iface = iface;
  ifa->interface_config = ic;

  if (ipa_nonzero(ic->address))
    ifa->addr = ic->address;
  else if (ic->mode == RIP_IM_MULTICAST)
    ifa->addr = rip_is_v2(p) ? IP4_RIP_ROUTERS : IP6_RIP_ROUTERS;
  else /* Broadcast */
    ifa->addr = iface->addr4->brd;
  /*
   * The above is just a workaround for BSD as it can't send broadcasts
   * to 255.255.255.255. BSD systems need the network broadcast address instead.
   */

  init_list(&ifa->neigh_list);

  add_tail(&p->iface_list, NODE ifa);

  ifa->timer = tm_new_init(p->p.pool, rip_iface_timer, ifa, 0, 0);
  ifa->rxmt_timer = tm_new_init(p->p.pool, rip_rxmt_timeout, ifa, 0, 0);

  struct object_lock *lock = olock_new(p->p.pool);
  lock->type = OBJLOCK_UDP;
  lock->port = ic->port;
  lock->iface = iface;
  lock->data = ifa;
  lock->hook = rip_iface_locked;
  ifa->lock = lock;

  olock_acquire(lock);
}

static void
rip_remove_iface(struct rip_proto *p, struct rip_iface *ifa)
{
  rip_iface_stop(ifa);

  TRACE(D_EVENTS, "Removing interface %s", ifa->iface->name);

  rem_node(NODE ifa);

  rfree(ifa->sk);
  rfree(ifa->lock);
  rfree(ifa->timer);

  mb_free(ifa);
}

static int
rip_reconfigure_iface(struct rip_proto *p, struct rip_iface *ifa, struct rip_iface_config *new)
{
  struct rip_iface_config *old = ifa->interface_config;

  /* Change of these options would require to reset the iface socket */
  if ((new->mode != old->mode) ||
      (new->port != old->port) ||
      (new->tx_tos != old->tx_tos) ||
      (new->tx_priority != old->tx_priority) ||
      (new->ttl_security != old->ttl_security) ||
      (new->demand_circuit != old->demand_circuit))
    return 0;

  TRACE(D_EVENTS, "Reconfiguring interface %s", ifa->iface->name);

  ifa->interface_config = new;

  rip_iface_update_buffers(ifa);

  if ((! ifa->interface_config->demand_circuit) &&
      (ifa->next_regular > (current_time() + new->update_time)))
    ifa->next_regular = current_time() + (random() % new->update_time) + 100 MS;

  if (ifa->up && new->demand_circuit && (new->passive != old->passive))
  {
    if (new->passive)
      rip_send_flush(p, ifa);
    else
    {
      rip_send_request(p, ifa);
      rip_send_table(p, ifa, ifa->addr, 0);
    }
  }

  if (new->check_link != old->check_link)
    rip_iface_update_state(ifa);

  if (new->bfd != old->bfd)
    rip_iface_update_bfd(ifa);

  if (ifa->up)
    rip_iface_kick_timer(ifa);

  return 1;
}

static void
rip_reconfigure_ifaces(struct rip_proto *p, struct rip_config *cf)
{
  struct iface *iface;

  WALK_LIST(iface, iface_list)
  {
    if (p->p.vrf_set && !if_in_vrf(iface, p->p.vrf))
      continue;

    if (!(iface->flags & IF_UP))
      continue;

    /* Ignore ifaces without appropriate address */
    if (rip_is_v2(p) ? !iface->addr4 : !iface->llv6)
      continue;

    struct rip_iface *ifa = rip_find_iface(p, iface);
    struct rip_iface_config *ic = (void *) iface_patt_find(&cf->patt_list, iface, NULL);

    if (ifa && ic)
    {
      if (rip_reconfigure_iface(p, ifa, ic))
	continue;

      /* Hard restart */
      log(L_INFO "%s: Restarting interface %s", p->p.name, ifa->iface->name);
      rip_remove_iface(p, ifa);
      rip_add_iface(p, iface, ic);
    }

    if (ifa && !ic)
      rip_remove_iface(p, ifa);

    if (!ifa && ic)
      rip_add_iface(p, iface, ic);
  }
}

/**
 * rip_if_notify - Handle interface state changes for RIP protocol
 * @P: Protocol instance
 * @flags: Flags indicating the type of change (e.g., interface up/down, address changes, etc.)
 * @iface: Interface undergoing the change
 *
 * This function processes state notifications for interfaces related to the RIP protocol.
 * It handles interface addition, removal, or updates based on specified flags. If the interface
 * meets certain conditions (e.g., appropriate state or address), it initiates the corresponding
 * configuration or cleanup actions. It also updates internal buffers or states when
 * notified of changes like MTU or link status.
 */
static void
rip_if_notify(struct proto *P, unsigned flags, struct iface *iface)
{
  struct rip_proto *p = (void *) P;
  struct rip_config *cf = (void *) P->cf;
  struct rip_iface *ifa = rip_find_iface(p, iface);

  if (iface->flags & IF_IGNORE)
    return;

  /* Add, remove or restart interface */
  if (flags & (IF_CHANGE_UPDOWN | (rip_is_v2(p) ? IF_CHANGE_ADDR4 : IF_CHANGE_LLV6)))
  {
    if (ifa)
      // we remove the interface, maybe to restart it later
      rip_remove_iface(p, ifa);

    if (!(iface->flags & IF_UP))
      return;

    /* Ignore ifaces without appropriate address */
    if (rip_is_v2(p) ? !iface->addr4 : !iface->llv6)
      return;

    struct rip_iface_config *ic = (void *) iface_patt_find(&cf->patt_list, iface, NULL);
    if (ic)
      rip_add_iface(p, iface, ic);

    return;
  }

  if (!ifa)
    return;

  if (flags & IF_CHANGE_MTU)
    rip_iface_update_buffers(ifa);

  if (flags & IF_CHANGE_LINK)
    rip_iface_update_state(ifa);
}


/*
 *	RIP timer events
 */

/**
 * rip_timer - RIP main timer hook
 * @t: timer
 *
 * The RIP main timer is responsible for routing table maintenance. Invalid or
 * expired routes (&rip_rte) are removed and garbage collection of stale routing
 * table entries (&rip_entry) is done. Changes are propagated to core tables,
 * route reload is also done here. Note that garbage collection uses a maximal
 * GC time, while interfaces maintain an illusion of per-interface GC times in
 * rip_send_response().
 *
 * Keeping incoming routes and the selected outgoing route are two independent
 * functions, therefore after garbage collection some entries now considered
 * invalid (RIP_ENTRY_DUMMY) still may have non-empty list of incoming routes,
 * while some valid entries (representing an outgoing route) may have that list
 * empty.
 *
 * The main timer is not scheduled periodically but it uses the time of the
 * current next event and the minimal interval of any possible event to compute
 * the time of the next run.
 */
static void
rip_timer(timer *t)
{
  struct rip_proto *p = t->data;
  struct rip_config *cf = (void *) (p->p.cf);
  struct rip_iface *ifa;
  struct rip_neighbor *n, *nn;
  struct fib_iterator fit;
  btime now_ = current_time(); // Get current time
  btime next = now_ + MIN(cf->min_timeout_time, cf->max_garbage_time); // Calculate next timer interval
  btime expires = 0;

  TRACE(D_EVENTS, "Main timer fired");

  FIB_ITERATE_INIT(&fit, &p->internal_routing_table);

loop:
  FIB_ITERATE_START(&p->internal_routing_table, &fit, struct rip_entry, en) {
      struct rip_rte *rt, **rp;
      int changed = 0;

      /* Checking received routes for timeout and for dead neighbors */
      for (rp = &en->routes; rt = *rp; /* rp = &rt->next */) {
        // Remove route if invalid or expired
        if (!did_rte_come_from_valid_interface(rt) || (rt->expires <= now_)) {
          TRACE(D_EVENTS, "Rte invalid, removing and setting infinity bit for next hop %I", rt->next_hop);
          //TODO: This just removes, then announces it to the base. If I just set the bit here, it would never reach the neighbors.
          rip_remove_rte(p, rp);
          changed = 1;
          continue;
        }
        next = MIN(next, rt->expires); // Update next timer interval
        rp = &rt->next;
      }

      /* Propagating eventual change */
      if (changed || p->route_reload_is_scheduled) {
        /*
         * Restart iteration due to potential changes from propagation:
         * rip_announce_rte() -> nest table change ->
         * rip_rt_notify() -> internal_routing_table change
         */

        FIB_ITERATE_PUT_NEXT(&fit, &p->internal_routing_table);
        rip_announce_rte(p, en);
        goto loop;
      }
      TRACE(D_EVENTS, "We arrived here, checking if entry is stale. Stale state is %I", en->valid);
      /* Checking stale entries for garbage collection timeout */
      if (en->valid == RIP_ENTRY_STALE) {
        // Calculate expiration time for stale entry
        expires = en->changed + cf->max_garbage_time;
        TRACE(D_EVENTS, "Last changed at %t", en->changed);
        TRACE(D_EVENTS, "Entry is stale, expires in %t", expires);
        TRACE(D_EVENTS, "Now is %t", now_);

        if (expires <= now_) {
          en->valid = 0; // Entry expired, mark as invalid
          /*remove all routes, otherwise the en is not removed. We propagated the infinity bit for the duration of the
           RIP_ENTRY_STALE state */
          TRACE(D_EVENTS, "Removing all routes for entry %I", en);
          while (en->routes)
            rip_remove_rte(p, &en->routes);
        } else
          next = MIN(next, expires); // Update next timer interval
      }

      /* Remove empty nodes */
      if (!en->valid && !en->routes) {
        TRACE(D_EVENTS, "Removing invalid entry");
        FIB_ITERATE_PUT(&fit);
        rip_announce_rte(p, en);
        fib_delete(&p->internal_routing_table, en);
        goto loop;
      }
    }
  FIB_ITERATE_END;

  p->route_reload_is_scheduled = 0;

  /* Handling neighbor expiration */
  WALK_LIST(ifa, p->iface_list) {
    /* No expiration for demand circuit ifaces */
    if (ifa->interface_config->demand_circuit)
      continue;

    // Check and handle expired neighbors
    WALK_LIST_DELSAFE(n, nn, ifa->neigh_list)
      if (n->last_seen) {
        expires = n->last_seen + n->associated_interface->interface_config->timeout_time;

        TRACE(D_EVENTS, "Checking neighbor %I on %s: last seen %t ago, expires in %t",
              n->nbr->addr, ifa->iface->name,
              now_ - n->last_seen,
              expires - now_);

        if (expires <= now_) {
          TRACE(D_EVENTS, "Removing expired neighbor %I on %s: timeout after %t",
                n->nbr->addr, ifa->iface->name,
                now_ - n->last_seen);
          rip_remove_neighbor(p, n); // Remove expired neighbor
        } else {
          TRACE(D_EVENTS, "Keeping neighbor %I on %s: next check in %t",
                n->nbr->addr, ifa->iface->name,
                expires - now_);
          next = MIN(next, expires); // Update next timer interval
        }
      }
  }

  // Schedule next timer run, minimum 100ms interval
  tm_start(p->timer, MAX(next - now_, 100 MS));
}

/**
 * rip_kick_timer - Schedule the RIP protocol timer if necessary
 * @p: RIP protocol instance containing the timer
 *
 * Checks if the expiration time of the defined protocol timer is more than
 * 100 milliseconds in the future. If so, it schedules the timer to expire
 * in 100 milliseconds, ensuring the timer is appropriately re-triggered
 * when needed.
 */
static inline void
rip_kick_timer(struct rip_proto *p)
{
  if ((p->timer->expires > (current_time() + 100 MS)))
    tm_start(p->timer, 100 MS);
}

/**
 * rip_iface_timer - RIP interface timer hook
 * @t: timer
 *
 * RIP interface timers are responsible for scheduling both regular and
 * triggered updates. Fixed, delay-independent period is used for regular
 * updates, while minimal separating interval is enforced for triggered updates.
 * The function also ensures that a new update is not started when the old one
 * is still running.
 */
static void
rip_iface_timer(timer *t)
{
  struct rip_iface *ifa = t->data;
  struct rip_proto *p = ifa->rip;
  btime now_ = current_time();
  btime period = ifa->interface_config->update_time;

  if (ifa->interface_config->passive)
    return;

  TRACE(D_EVENTS, "Interface timer fired for %s", ifa->iface->name);

  if (ifa->tx_active)
  {
    tm_start(ifa->timer, 100 MS);
    return;
  }

  if (now_ >= ifa->next_regular)
  {
    /* Send regular update, set timer for next period (or following one if necessay) */
    TRACE(D_EVENTS, "Sending regular updates for %s", ifa->iface->name);
    rip_send_table(p, ifa, ifa->addr, 0);
    ifa->next_regular += period * (1 + ((now_ - ifa->next_regular) / period));
    ifa->want_triggered = 0;
    p->triggered = 0;
  }
  else if (ifa->want_triggered && (now_ >= ifa->next_triggered))
  {
    /* Send triggered update, enforce interval between triggered updates */
    TRACE(D_EVENTS, "Sending triggered updates for %s", ifa->iface->name);
    rip_send_table(p, ifa, ifa->addr, ifa->want_triggered);
    ifa->next_triggered = now_ + MIN(5 S, period / 2);
    ifa->want_triggered = 0;
    p->triggered = 0;
  }

  if (ifa->want_triggered && (ifa->next_triggered < ifa->next_regular))
    tm_set(ifa->timer, ifa->next_triggered);
  else if (ifa->next_regular != TIME_INFINITY)
    tm_set(ifa->timer, ifa->next_regular);
}


static inline void
rip_iface_kick_timer(struct rip_iface *ifa)
{
  if ((! tm_active(ifa->timer)) || (ifa->timer->expires > (current_time() + 100 MS)))
    tm_start(ifa->timer, 100 MS);
}

/**
 * rip_trigger_update - Schedule triggered updates for RIP interfaces
 * @p: Pointer to the RIP protocol instance
 *
 * Ensures that triggered updates are scheduled for all active RIP interfaces
 * that are not already scheduled. For each eligible interface, marks it as
 * wanting triggered updates by setting its `want_triggered` field to the
 * current time, and activates its timer to handle the update. The `triggered`
 * field of the RIP protocol instance (@p) is set to indicate that triggered
 * updates are active.
 */
static void
rip_trigger_update(struct rip_proto *p)
{
  if (p->triggered)
    return;

  struct rip_iface *ifa;
  WALK_LIST(ifa, p->iface_list)
  {
    /* Interface not active */
    if (!ifa->up)
      continue;

    /* Already scheduled */
    if (ifa->want_triggered)
      continue;

    TRACE(D_EVENTS, "Scheduling triggered updates for %s", ifa->iface->name);
    ifa->want_triggered = current_time();
    rip_iface_kick_timer(ifa);
    p->triggered = 1;
  }
}


/*
 *	RIP protocol glue
 */

/**
 * rip_reload_routes - Schedule a reload of routes in the RIP protocol
 * @C: Pointer to the channel associated with the protocol instance
 *
 * This function schedules a route reload for the specified RIP protocol
 * instance if such a reload has not already been scheduled. It ensures that
 * the appropriate timer is set to handle the reload in the future.
 */
static void
rip_reload_routes(struct channel *C)
{
  struct rip_proto *p = (struct rip_proto *) C->proto;

  if (p->route_reload_is_scheduled)
    return;

  TRACE(D_EVENTS, "Scheduling route reload");
  p->route_reload_is_scheduled = 1;
  rip_kick_timer(p);
}

static u32
rip_rte_igp_metric(struct rte *rt)
{
  return ea_get_int(rt->attrs->eattrs, EA_RIP_METRIC, IGP_METRIC_UNKNOWN);
}

static int
rip_rte_better(struct rte *new, struct rte *old)
{
  return rip_rte_igp_metric(new) < rip_rte_igp_metric(old);
}

static void
rip_postconfig(struct proto_config *CF)
{
  // struct rip_config *cf = (void *) CF;

  /* Define default channel */
  if (! proto_cf_main_channel(CF))
    channel_config_new(NULL, net_label[CF->net_type], CF->net_type, CF);
}

/**
 * rip_init - Initialize a new RIP protocol instance
 * @CF: Pointer to the protocol configuration structure
 *
 * Creates and initializes a new RIP protocol instance based on the provided
 * configuration structure (@CF). It allocates a new protocol instance, sets
 * up its main communication channel, and binds appropriate notification and
 * route handling functions to it.
 *
 * @return Pointer to the newly initialized RIP protocol instance.
 */
static struct proto *
rip_init(struct proto_config *CF)
{
  struct proto *P = proto_new(CF);

  P->main_channel = proto_add_channel(P, proto_cf_main_channel(CF));

  P->if_notify = rip_if_notify;
  P->rt_notify = rip_rt_notify;
  P->neigh_notify = rip_neigh_notify;
  P->reload_routes = rip_reload_routes;
  P->rte_better = rip_rte_better;
  P->rte_igp_metric = rip_rte_igp_metric;

  return P;
}

/**
 * rip_start - Initialize and start the RIP protocol instance
 * @P: Pointer to the generic protocol structure representing the RIP instance
 *
 * Initializes internal data structures and resources needed by the RIP
 * protocol instance, including lists, timers, memory pools, and configuration
 * settings. Sets up protocol-specific attributes, such as support for RIP
 * version 2, Equal-Cost Multi-Path (ECMP) routing, and timeout parameters.
 * Starts a timer for periodic operations and transitions the protocol to
 * the "up" state.
 *
 * @return Protocol state transition result, typically PS_UP to indicate the
 * protocol has successfully started.
 */
static int
rip_start(struct proto *P)
{
  struct rip_proto *p = (void *) P;
  struct rip_config *cf = (void *) (P->cf);

  init_list(&p->iface_list);
  fib_init(&p->internal_routing_table, P->pool, cf->rip2 ? NET_IP4 : NET_IP6,
	   sizeof(struct rip_entry), OFFSETOF(struct rip_entry, n), 0, NULL);
  p->rte_slab = sl_new(P->pool, sizeof(struct rip_rte));
  p->timer = tm_new_init(P->pool, rip_timer, p, 0, 0);

  p->rip2 = cf->rip2;
  p->ecmp = cf->ecmp;
  p->infinity = cf->infinity;
  p->triggered = 0;

  p->log_pkt_tbf = (struct tbf){ .rate = 1, .burst = 5 };
  p->log_rte_tbf = (struct tbf){ .rate = 4, .burst = 20 };

  tm_start(p->timer, MIN(cf->min_timeout_time, cf->max_garbage_time));

  return PS_UP;
}

/**
 * rip_shutdown - Shut down the RIP protocol instance
 * @P: Protocol instance to be shut down
 *
 * Cleans up the RIP protocol instance by iterating through its list of
 * interfaces, stopping each active interface. Logs a shutdown request and
 * returns the protocol state as down (PS_DOWN).
 *
 * @return Protocol state PS_DOWN indicating the protocol has been shut down.
 */
static int
rip_shutdown(struct proto *P)
{
  struct rip_proto *p = (void *) P;

  TRACE(D_EVENTS, "Shutdown requested");

  struct rip_iface *ifa;
  WALK_LIST(ifa, p->iface_list)
    rip_iface_stop(ifa);

  return PS_DOWN;
}

static int
rip_reconfigure(struct proto *P, struct proto_config *CF)
{
  struct rip_proto *p = (void *) P;
  struct rip_config *new = (void *) CF;
  // struct rip_config *old = (void *) (P->cf);

  if (new->rip2 != p->rip2)
    return 0;

  if (new->infinity != p->infinity)
    return 0;

  if (!proto_configure_channel(P, &P->main_channel, proto_cf_main_channel(CF)))
    return 0;

  TRACE(D_EVENTS, "Reconfiguring");

  p->p.cf = CF;
  p->ecmp = new->ecmp;
  rip_reconfigure_ifaces(p, new);

  p->route_reload_is_scheduled = 1;
  rip_kick_timer(p);

  return 1;
}

/**
 * rip_get_route_info - Retrieve and format route-specific information
 * @rte: Pointer to the route entry for which information is to be retrieved
 * @buf: Pointer to a buffer where the formatted route information will be stored
 *
 * Extracts specific attributes from the given route entry (@rte), including
 * the metric and tag, and formats them into a human-readable string to be
 * stored in the provided buffer (@buf). The metric is obtained by extracting
 * the EA_RIP_METRIC attribute, and the tag is derived from the EA_RIP_TAG
 * attribute. Adds preference and metric values to the buffer and appends the
 * tag, if present.
 */
static void
rip_get_route_info(rte *rte, byte *buf)
{
  struct rip_proto *p = (struct rip_proto *) rte->src->proto;
  u32 rt_metric = ea_get_int(rte->attrs->eattrs, EA_RIP_METRIC, p->infinity);
  u32 rt_tag = ea_get_int(rte->attrs->eattrs, EA_RIP_TAG, 0);

  buf += bsprintf(buf, " (%d/%d)", rte->attrs->pref, rt_metric);

  if (rt_tag)
    bsprintf(buf, " [%04x]", rt_tag);
}

/**
 * rip_get_attr - Convert RIP dynamic attribute to a human-readable format
 * @a: Pointer to the attribute structure containing the dynamic attribute
 * @buf: Buffer to store the formatted attribute string
 * @buflen: Length of the provided buffer
 *
 * Depending on the attribute ID from @a, this function formats the attribute
 * as a string and writes it into the provided buffer @buf. Supported attributes
 * include metric (EA_RIP_METRIC), tag (EA_RIP_TAG), and source (EA_RIP_FROM).
 *
 * If the attribute ID is EA_RIP_METRIC or EA_RIP_TAG, the function returns GA_FULL
 * after filling in the formatted string. For EA_RIP_FROM, the function returns
 * GA_HIDDEN, indicating that the attribute is recognized but not visible. For
 * unrecognized attribute IDs, the function returns GA_UNKNOWN.
 *
 * @return GA_FULL if the attribute was formatted successfully, GA_HIDDEN for
 * attributes that should remain hidden, or GA_UNKNOWN for unrecognized attributes.
 */
static int
rip_get_attr(const eattr *a, byte *buf, int buflen UNUSED)
{
  switch (a->id)
  {
  case EA_RIP_METRIC:
    bsprintf(buf, "metric: %d", a->u.data);
    return GA_FULL;

  case EA_RIP_TAG:
    bsprintf(buf, "tag: %04x", a->u.data);
    return GA_FULL;

  case EA_RIP_FROM:
    return GA_HIDDEN;

  default:
    return GA_UNKNOWN;
  }
}

void
rip_show_interfaces(struct proto *P, const char *iff)
{
  struct rip_proto *p = (void *) P;
  struct rip_iface *ifa = NULL;
  struct rip_neighbor *n = NULL;

  if (p->p.proto_state != PS_UP)
  {
    cli_msg(-1021, "%s: is not up", p->p.name);
    return;
  }

  cli_msg(-1021, "%s:", p->p.name);
  cli_msg(-1021, "%-10s %-6s %6s %6s %7s",
	  "Interface", "State", "Metric", "Nbrs", "Timer");

  WALK_LIST(ifa, p->iface_list)
  {
    if (iff && !patmatch(iff, ifa->iface->name))
      continue;

    int nbrs = 0;
    WALK_LIST(n, ifa->neigh_list)
      if (n->last_seen)
	nbrs++;

    btime now_ = current_time();
    btime timer = ((ifa->next_regular < TIME_INFINITY) && (ifa->next_regular > now_)) ?
      (ifa->next_regular - now_) : 0;
    cli_msg(-1021, "%-10s %-6s %6u %6u %7t",
	    ifa->iface->name, (ifa->up ? "Up" : "Down"), ifa->interface_config->metric, nbrs, timer);
  }
}


/**
 * rip_show_neighbors - Display neighbor information for a specified RIP protocol
 * @P: Pointer to the protocol instance (generic protocol structure)
 * @iff: Optional interface filter string; if NULL, all interfaces are displayed
 *
 * Outputs a list of RIP neighbors associated with the protocol instance (@P).
 * If the protocol is not in the "PS_UP" state, a message indicating the protocol
 * is not operational is shown, and the function exits. Otherwise, it iterates
 * over all interfaces and neighbors, filtering by the provided interface name
 * (@iff) if specified. For each valid neighbor, details such as IP address,
 * interface name, metric, the number of routes through the neighbor, and the
 * time since the neighbor was last seen are shown.
 */
void
rip_show_neighbors(struct proto *P, const char *iff)
{
  struct rip_proto *p = (void *) P;
  struct rip_iface *ifa = NULL;
  struct rip_neighbor *n = NULL;

  if (p->p.proto_state != PS_UP)
  {
    cli_msg(-1022, "%s: is not up", p->p.name);
    return;
  }

  cli_msg(-1022, "%s:", p->p.name);
  cli_msg(-1022, "%-25s %-10s %6s %6s %7s",
	  "IP address", "Interface", "Metric", "Routes", "Seen");

  WALK_LIST(ifa, p->iface_list)
  {
    if (iff && !patmatch(iff, ifa->iface->name))
      continue;

    WALK_LIST(n, ifa->neigh_list)
    {
      if (!n->last_seen)
	continue;

      btime timer = current_time() - n->last_seen;
      cli_msg(-1022, "%-25I %-10s %6u %6u %7t",
	      n->nbr->addr, ifa->iface->name, ifa->interface_config->metric, n->number_of_routes_linking_the_neighbor, timer);
    }
  }
}

/**
 * rip_dump - Dumps the state of the RIP routing protocol instance
 * @P: Protocol instance to be dumped, casted to RIP protocol
 * @dreq: Dump request structure containing additional dump parameters
 *
 * Iterates over the internal RIP routing table and interface list,
 * outputting information about routing entries and interfaces. This includes
 * details such as destination address, next hop, validity, metric, entry age,
 * and interface properties like name, address, and operational status.
 *
 * This is primarily used for debugging and monitoring the RIP protocol state.
 */
static void
rip_dump(struct proto *P, struct dump_request *dreq)
{
  struct rip_proto *p = (struct rip_proto *) P;
  struct rip_iface *ifa;
  int i;

  i = 0;
  FIB_WALK(&p->internal_routing_table, struct rip_entry, en)
  {
    RDUMP("RIP: entry #%d: %N via %I dev %s valid %d metric %d age %t\n",
	  i++, en->n.addr, en->next_hop, en->iface ? en->iface->name : "(null)",
	  en->valid, en->metric, current_time() - en->changed);

    for (struct rip_rte *e = en->routes; e; e = e->next)
      RDUMP("RIP:   via %I metric %d expires %t\n",
	    e->next_hop, e->metric, e->expires - current_time());
  }
  FIB_WALK_END;

  i = 0;
  WALK_LIST(ifa, p->iface_list)
  {
    RDUMP("RIP: interface #%d: %s, %I, up = %d, busy = %d\n",
	  i++, ifa->iface->name, ifa->sk ? ifa->sk->daddr : IPA_NONE,
	  ifa->up, ifa->tx_active);
  }
}


/**
 * proto_rip - Protocol descriptor for the RIP (Routing Information Protocol)
 *
 * Describes the properties, configuration sizes, and callback functions
 * for the RIP protocol. This descriptor is used to define and manage
 * instances of the RIP protocol within the routing framework.
 *
 * Fields:
 * - @name: Name of the protocol ("RIP").
 * - @template: Template for automatically generating unique protocol instance names.
 * - @class: Machine-readable protocol class (PROTOCOL_RIP).
 * - @preference: Default preference value for RIP protocol routes.
 * - @channel_mask: Types of channels supported by this protocol (NB_IP for both IPv4 and IPv6).
 * - @proto_size: Size of the data structure representing a RIP protocol instance.
 * - @config_size: Size of the configuration data structure for a RIP protocol instance.
 * - @postconfig: Callback executed after configuring each RIP protocol instance.
 * - @init: Callback for initializing a new RIP protocol instance.
 * - @dump: Callback for dumping debugging information about the RIP instance.
 * - @start: Callback to start a RIP protocol instance.
 * - @shutdown: Callback to shut down a RIP protocol instance.
 * - @reconfigure: Callback to reconfigure an active RIP protocol instance with a new configuration.
 * - @get_route_info: Callback to retrieve information about a specific route for debugging.
 * - @get_attr: Callback to retrieve human-readable details about specific dynamic attributes.
 */
struct protocol proto_rip = {
  .name =		"RIP",
  .template =		"rip%d",
  .class =		PROTOCOL_RIP,
  .preference =		DEF_PREF_RIP,
  .channel_mask =	NB_IP,
  .proto_size =		sizeof(struct rip_proto),
  .config_size =	sizeof(struct rip_config),
  .postconfig =		rip_postconfig,
  .init =		rip_init,
  .dump =		rip_dump,
  .start =		rip_start,
  .shutdown =		rip_shutdown,
  .reconfigure =	rip_reconfigure,
  .get_route_info =	rip_get_route_info,
  .get_attr =		rip_get_attr,
};

void
rip_build(void)
{
  proto_build(&proto_rip);
}
