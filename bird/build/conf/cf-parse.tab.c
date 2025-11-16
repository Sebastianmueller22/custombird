/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1


/* Substitute the variable and function names.  */
#define yyparse         cf_parse
#define yylex           cf_lex
#define yyerror         cf_error
#define yydebug         cf_debug
#define yynerrs         cf_nerrs
#define yylval          cf_lval
#define yychar          cf_char

/* First part of user prologue.  */
#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"

#line 9 "/home/kern/bird/bird/conf/confbase.Y"
/* Headers from /home/kern/bird/bird/conf/confbase.Y */

#define PARSER 1

#include "nest/bird.h"
#include "conf/conf.h"
#include "lib/resource.h"
#include "lib/socket.h"
#include "lib/timer.h"
#include "lib/string.h"
#include "nest/protocol.h"
#include "nest/iface.h"
#include "nest/route.h"
#include "nest/bfd.h"
#include "nest/cli.h"
#include "filter/filter.h"

/* FIXME: Turn on YYERROR_VERBOSE and work around lots of bison bugs? */

/* Defines from /home/kern/bird/bird/conf/confbase.Y */

static void
check_u16(uint val)
{
  if (val > 0xFFFF)
    cf_error("Value %u out of range (0-65535)", val);
}

#define cf_assert(cond, ...) do { if (!(cond)) cf_error(__VA_ARGS__); } while (0)
static inline void cf_assert_symbol(const struct symbol *sym, uint class) {
  switch (class) {
    case SYM_PROTO: cf_assert(sym->class == SYM_PROTO, "Protocol name required"); break;
    case SYM_TEMPLATE: cf_assert(sym->class == SYM_TEMPLATE, "Protocol template name required"); break;
    case SYM_FUNCTION: cf_assert(sym->class == SYM_FUNCTION, "Function name required"); break;
    case SYM_FILTER: cf_assert(sym->class == SYM_FILTER, "Filter name required"); break;
    case SYM_TABLE: cf_assert(sym->class == SYM_TABLE, "Table name required"); break;
    case SYM_ATTRIBUTE: cf_assert(sym->class == SYM_ATTRIBUTE, "Custom attribute name required"); break;
    case SYM_MPLS_DOMAIN: cf_assert(sym->class == SYM_MPLS_DOMAIN, "MPLS domain name required"); break;
    case SYM_MPLS_RANGE: cf_assert(sym->class == SYM_MPLS_RANGE, "MPLS range name required"); break;
    case SYM_VARIABLE: cf_assert((sym->class & ~0xff) == SYM_VARIABLE, "Variable name required"); break;
    case SYM_CONSTANT: cf_assert((sym->class & ~0xff) == SYM_CONSTANT, "Constant name required"); break;
    default: bug("This shall not happen");
  }
}

static inline const char *
cf_type_name(enum f_type type)
{
  /* There is already f_type_name(), but this uses names more suited
     to configuration error messages */
  switch (type)
  {
  case T_INT:		return "Number";
  case T_BOOL:		return "Boolean";
  case T_IP:		return "IP address";
  case T_NET:		return "Network";
  case T_STRING:	return "String";
  case T_BYTESTRING:	return "Bytestring";
  default:		return "???";
  }
}

static inline void
cf_assert_type(const struct f_val val, enum f_type type)
{
  if (val.type != type)
    cf_error("%s expected", cf_type_name(type));
}


#line 9 "/home/kern/bird/bird/conf/flowspec.Y"
/* Headers from /home/kern/bird/bird/conf/flowspec.Y */

#define PARSER 1

#include "nest/bird.h"
#include "lib/flowspec.h"


/* Defines from /home/kern/bird/bird/conf/flowspec.Y */

struct flow_builder *this_flow;


#line 11 "/home/kern/bird/bird/filter/config.Y"
/* Headers from /home/kern/bird/bird/filter/config.Y */

#include "filter/f-inst.h"
#include "filter/data.h"

/* Defines from /home/kern/bird/bird/filter/config.Y */

static inline u32 pair(u32 a, u32 b) { return (a << 16) | b; }
static inline u32 pair_a(u32 p) { return p >> 16; }
static inline u32 pair_b(u32 p) { return p & 0xFFFF; }

static struct symbol *this_function;
static struct sym_scope *this_for_scope;

static struct f_method_scope {
  struct f_inst *object;
  struct sym_scope *main;
  struct sym_scope scope;
} f_method_scope_stack[32];
static int f_method_scope_pos = -1;

#define FM  (f_method_scope_stack[f_method_scope_pos])

static inline void f_method_call_start(struct f_inst *object)
{
  if (object->type == T_VOID)
    cf_error("Can't infer type to properly call a method, please assign the value to a variable");
  if (++f_method_scope_pos >= (int) ARRAY_SIZE(f_method_scope_stack))
    cf_error("Too many nested method calls");

  struct sym_scope *scope = f_type_method_scope(object->type);
  if (!scope)
    cf_error("No methods defined for type %s", f_type_name(object->type));

  FM = (struct f_method_scope) {
    .object = object,
    .main = new_config->current_scope,
    .scope = {
      .next = global_root_scope,
      .hash = scope->hash,
      .active = 1,
      .block = 1,
      .readonly = 1,
    },
  };
  new_config->current_scope = &FM.scope;
}

static inline void f_method_call_args(void)
{
  ASSERT_DIE(FM.scope.active);
  FM.scope.active = 0;

  new_config->current_scope = FM.main;
}

static inline void f_method_call_end(void)
{
  ASSERT_DIE(f_method_scope_pos >= 0);
  if (FM.scope.active) {
    ASSERT_DIE(&FM.scope == new_config->current_scope);
    new_config->current_scope = FM.main;

    FM.scope.active = 0;
  }

  f_method_scope_pos--;
}

static int
f_new_var(struct sym_scope *s)
{
  /*
   * - A variable is an offset on vstack from vbase.
   * - Vbase is set on filter start / function call.
   * - Scopes contain (non-frame) block scopes inside filter/function scope
   * - Each scope knows number of vars in that scope
   * - Offset is therefore a sum of 'slots' up to filter/function scope
   * - New variables are added on top of vstk, so intermediate values cannot
   *   be there during FI_VAR_INIT. I.e. no 'var' inside 'term'.
   * - Also, each f_line must always have its scope, otherwise a variable may
   *   be defined but not initialized if relevant f_line is not executed.
   */

  int offset = s->slots++;

  while (s->block)
  {
    s = s->next;
    ASSERT(s);
    offset += s->slots;
  }

  if (offset >= 0xff)
    cf_error("Too many variables, at most 255 allowed");

  return offset;
}

/*
 * Sets and their items are during parsing handled as lists, linked
 * through left ptr. The first item in a list also contains a pointer
 * to the last item in a list (right ptr). For convenience, even items
 * are handled as one-item lists. Lists are merged by f_merge_items().
 */
static int
f_valid_set_type(int type)
{
  switch (type)
  {
  case T_INT:
  case T_PAIR:
  case T_QUAD:
  case T_ENUM:
  case T_IP:
  case T_EC:
  case T_LC:
  case T_RD:
    return 1;

  default:
    return 0;
  }
}

static inline struct f_tree *
f_new_item(struct f_val from, struct f_val to)
{
  struct f_tree *t = f_new_tree();
  t->right = t;
  t->from = from;
  t->to = to;
  return t;
}

static inline struct f_tree *
f_merge_items(struct f_tree *a, struct f_tree *b)
{
  if (!a) return b;
  a->right->left = b;
  a->right = b->right;
  b->right = NULL;
  return a;
}

static inline struct f_tree *
f_new_pair_item(int fa, int ta, int fb, int tb)
{
  check_u16(fa);
  check_u16(ta);
  check_u16(fb);
  check_u16(tb);

  if ((ta < fa) || (tb < fb))
    cf_error( "From value cannot be higher that To value in pair sets");

  struct f_tree *t = f_new_tree();
  t->right = t;
  t->from.type = t->to.type = T_PAIR;
  t->from.val.i = pair(fa, fb);
  t->to.val.i = pair(ta, tb);
  return t;
}

static inline struct f_tree *
f_new_pair_set(int fa, int ta, int fb, int tb)
{
  check_u16(fa);
  check_u16(ta);
  check_u16(fb);
  check_u16(tb);

  if ((ta < fa) || (tb < fb))
    cf_error( "From value cannot be higher that To value in pair sets");

  struct f_tree *lst = NULL;
  int i;

  for (i = fa; i <= ta; i++)
    lst = f_merge_items(lst, f_new_pair_item(i, i, fb, tb));

  return lst;
}

#define CC_ALL 0xFFFF
#define EC_ALL 0xFFFFFFFF
#define LC_ALL 0xFFFFFFFF

static struct f_tree *
f_new_ec_item(u32 kind, u32 ipv4_used, u32 key, u32 vf, u32 vt)
{
  u64 fm, to;

  if ((kind != EC_GENERIC) && (ipv4_used || (key >= 0x10000))) {
    check_u16(vf);
    if (vt == EC_ALL)
      vt = 0xFFFF;
    else
      check_u16(vt);
  }

  if (kind == EC_GENERIC) {
    fm = ec_generic(key, vf);
    to = ec_generic(key, vt);
  }
  else if (ipv4_used) {
    fm = ec_ip4(kind, key, vf);
    to = ec_ip4(kind, key, vt);
  }
  else if (key < 0x10000) {
    fm = ec_as2(kind, key, vf);
    to = ec_as2(kind, key, vt);
  }
  else {
    fm = ec_as4(kind, key, vf);
    to = ec_as4(kind, key, vt);
  }

  struct f_tree *t = f_new_tree();
  t->right = t;
  t->from.type = t->to.type = T_EC;
  t->from.val.ec = fm;
  t->to.val.ec = to;
  return t;
}

static struct f_tree *
f_new_lc_item(u32 f1, u32 t1, u32 f2, u32 t2, u32 f3, u32 t3)
{
  struct f_tree *t = f_new_tree();
  t->right = t;
  t->from.type = t->to.type = T_LC;
  t->from.val.lc = (lcomm) {f1, f2, f3};
  t->to.val.lc = (lcomm) {t1, t2, t3};
  return t;
}

static inline struct f_inst *
f_const_empty(enum f_type t)
{
  switch (t) {
    case T_PATH:
    case T_CLIST:
    case T_ECLIST:
    case T_LCLIST:
      return f_new_inst(FI_CONSTANT, (struct f_val) {
	.type = t,
	.val.ad = &null_adata,
      });
    case T_ROUTE:
      return f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_ROUTE });
    default:
      return f_new_inst(FI_CONSTANT, (struct f_val) {});
  }
}

/*
 * Remove all new lines and doubled whitespaces
 * and convert all tabulators to spaces
 * and return a copy of string
 */
char *
assert_copy_expr(const char *start, size_t len)
{
  /* XXX: Allocates maybe a little more memory than we really finally need */
  char *str = cfg_alloc(len + 1);

  char *dst = str;
  const char *src = start - 1;
  const char *end = start + len;
  while (++src < end)
  {
    if (*src == '\n')
      continue;

    /* Skip doubled whitespaces */
    if (src != start)
    {
      const char *prev = src - 1;
      if ((*src == ' ' || *src == '\t') && (*prev == ' ' || *prev == '\t'))
	continue;
    }

    if (*src == '\t')
      *dst = ' ';
    else
      *dst = *src;

    dst++;
  }
  *dst = '\0';

  return str;
}

/*
 * assert_done - create f_instruction of bt_assert
 * @expr: expression in bt_assert()
 * @start: pointer to first char of test expression
 * @end: pointer to the last char of test expression
 */
static struct f_inst *
assert_done(struct f_inst *expr, const char *start, const char *end)
{
  return f_new_inst(FI_ASSERT, expr,
    (end >= start) ?
      assert_copy_expr(start, end - start + 1)
    : "???");
}

static struct f_inst *
f_lval_getter(struct f_lval *lval)
{
  switch (lval->type) {
    case F_LVAL_VARIABLE:	return f_new_inst(FI_VAR_GET, lval->sym);
    case F_LVAL_SA:		return f_new_inst(FI_RTA_GET, lval->rte, lval->sa);
    case F_LVAL_EA:		return f_new_inst(FI_EA_GET, lval->rte, lval->da);
    default:			bug("Unknown lval type");
  }
}

static struct f_inst *
f_lval_setter(struct f_lval *lval, struct f_inst *expr)
{
  switch (lval->type) {
    case F_LVAL_VARIABLE:	return f_new_inst(FI_VAR_SET, expr, lval->sym);
    case F_LVAL_SA:		return f_new_inst(FI_RTA_SET, expr, lval->sa);
    case F_LVAL_EA:		return f_new_inst(FI_EA_SET, expr, lval->da);
    default:			bug("Unknown lval type");
  }
}

static struct f_inst *
assert_assign(struct f_lval *lval, struct f_inst *expr, const char *start, const char *end)
{
  struct f_inst *setter = f_lval_setter(lval, expr),
		*getter = f_lval_getter(lval);

  struct f_inst *checker = f_new_inst(FI_EQ, expr, getter);
  setter->next = checker;

  return assert_done(setter, start, end);
}

#line 10 "/home/kern/bird/bird/nest/config.Y"
/* Headers from /home/kern/bird/bird/nest/config.Y */

#include "nest/rt-dev.h"
#include "nest/password.h"
#include "nest/cmds.h"
#include "nest/mpls.h"
#include "lib/lists.h"
#include "lib/mac.h"

/* Defines from /home/kern/bird/bird/nest/config.Y */

static struct rtable_config *this_table;
static struct proto_config *this_proto;
static struct channel_config *this_channel;
static struct iface_patt *this_ipatt;
static struct iface_patt_node *this_ipn;
/* static struct roa_table_config *this_roa_table; */
static list *this_p_list;
static struct password_item *this_p_item;
static int password_id;
static struct bfd_options *this_bfd_opts;

static void
iface_patt_check(void)
{
  struct iface_patt_node *pn;

  WALK_LIST(pn, this_ipatt->ipn_list)
    if (!pn->pattern || pn->prefix.type)
      cf_error("Interface name/mask expected, not IP prefix");
}

static inline void
init_password_list(void)
{
   if (!this_p_list) {
      this_p_list = cfg_allocz(sizeof(list));
      init_list(this_p_list);
      password_id = 1;
   }
}

static inline void
init_password(const void *key, uint length, uint id)
{
   this_p_item = cfg_allocz(sizeof (struct password_item));
   this_p_item->password = key;
   this_p_item->length = length;
   this_p_item->genfrom = 0;
   this_p_item->gento = TIME_INFINITY;
   this_p_item->accfrom = 0;
   this_p_item->accto = TIME_INFINITY;
   this_p_item->id = id;
   this_p_item->alg = ALG_UNDEFINED;
   add_tail(this_p_list, &this_p_item->n);
}

static inline void
reset_passwords(void)
{
  this_p_list = NULL;
}

static inline list *
get_passwords(void)
{
  list *rv = this_p_list;
  this_p_list = NULL;
  return rv;
}

static inline void
init_bfd_opts(struct bfd_options **opts)
{
  cf_check_bfd(1);

  if (! *opts)
    *opts = bfd_new_options();
}

static inline void
open_bfd_opts(struct bfd_options **opts)
{
  init_bfd_opts(opts);
  this_bfd_opts = *opts;
}

static inline void
close_bfd_opts(void)
{
  this_bfd_opts = NULL;
}

static void
proto_postconfig(void)
{
  CALL(this_proto->protocol->postconfig, this_proto);
  this_channel = NULL;
  this_proto = NULL;
}


#define DIRECT_CFG ((struct rt_dev_config *) this_proto)

#line 10 "/home/kern/bird/bird/nest/mpls.Y"
/* Headers from /home/kern/bird/bird/nest/mpls.Y */

#include "nest/mpls.h"

/* Defines from /home/kern/bird/bird/nest/mpls.Y */

static struct mpls_domain_config *this_mpls_domain;
static struct mpls_range_config *this_mpls_range;

#define MPLS_CC ((struct mpls_channel_config *) this_channel)

#line 11 "/home/kern/bird/bird/proto/aggregator/config.Y"
/* Headers from /home/kern/bird/bird/proto/aggregator/config.Y */

#include "proto/aggregator/aggregator.h"

/* Defines from /home/kern/bird/bird/proto/aggregator/config.Y */

#define AGGREGATOR_CFG ((struct aggregator_config *) this_proto)
#define AGGR_ITEM_ALLOC ((struct aggr_item_node *) cfg_allocz(sizeof(struct aggr_item_node)))


#line 8 "/home/kern/bird/bird/proto/bfd/config.Y"
/* Headers from /home/kern/bird/bird/proto/bfd/config.Y */

#include "proto/bfd/bfd.h"

/* Defines from /home/kern/bird/bird/proto/bfd/config.Y */

#define BFD_CFG ((struct bfd_config *) this_proto)
#define BFD_IFACE ((struct bfd_iface_config *) this_ipatt)
#define BFD_NEIGHBOR this_bfd_neighbor

static struct bfd_neighbor *this_bfd_neighbor;

extern struct bfd_config *bfd_cf;

#line 13 "/home/kern/bird/bird/proto/babel/config.Y"
/* Headers from /home/kern/bird/bird/proto/babel/config.Y */

#include "proto/babel/babel.h"
#include "nest/iface.h"

/* Defines from /home/kern/bird/bird/proto/babel/config.Y */

#define BABEL_CFG ((struct babel_config *) this_proto)
#define BABEL_IFACE ((struct babel_iface_config *) this_ipatt)

#line 9 "/home/kern/bird/bird/proto/bgp/config.Y"
/* Headers from /home/kern/bird/bird/proto/bgp/config.Y */

#include "proto/bgp/bgp.h"

/* Defines from /home/kern/bird/bird/proto/bgp/config.Y */

#define BGP_CFG ((struct bgp_config *) this_proto)
#define BGP_CC ((struct bgp_channel_config *) this_channel)

static struct ao_config *this_ao_key;
static struct ao_config **next_ao_key;

#line 10 "/home/kern/bird/bird/proto/l3vpn/config.Y"
/* Headers from /home/kern/bird/bird/proto/l3vpn/config.Y */

#include "proto/l3vpn/l3vpn.h"


/* Defines from /home/kern/bird/bird/proto/l3vpn/config.Y */

#define L3VPN_CFG ((struct l3vpn_config *) this_proto)

static void
f_tree_only_rt(struct f_tree *t)
{
  /* Parsed degenerate trees have link to the last node in t->right */
  t->right = NULL;

  while (t)
  {
    uint type1 = t->from.val.ec >> 48;
    uint type2 = t->to.val.ec >> 48;
    ASSERT(type1 == type2);

    if (!ec_type_is_rt(type1))
      cf_error("Extended community is not route target");

    ASSERT(!t->right);
    t = t->left;
  }
}


#line 10 "/home/kern/bird/bird/proto/mrt/config.Y"
/* Headers from /home/kern/bird/bird/proto/mrt/config.Y */

#include "proto/mrt/mrt.h"

/* Defines from /home/kern/bird/bird/proto/mrt/config.Y */

#define MRT_CFG ((struct mrt_config *) this_proto)

#line 9 "/home/kern/bird/bird/proto/ospf/config.Y"
/* Headers from /home/kern/bird/bird/proto/ospf/config.Y */

#include "proto/ospf/ospf.h"

/* Defines from /home/kern/bird/bird/proto/ospf/config.Y */

#define OSPF_CFG ((struct ospf_config *) this_proto)
#define OSPF_PATT ((struct ospf_iface_patt *) this_ipatt)

static struct ospf_area_config *this_area;
static struct nbma_node *this_nbma;
static list *this_nets;
static struct area_net_config *this_pref;
static struct ospf_stubnet_config *this_stubnet;

static inline int ospf_cfg_is_v2(void) { return OSPF_CFG->ospf2; }
static inline int ospf_cfg_is_v3(void) { return ! OSPF_CFG->ospf2; }

static void
ospf_iface_finish(void)
{
  struct ospf_iface_patt *ip = OSPF_PATT;

  if (ip->deadint == 0)
    ip->deadint = ip->deadc * ip->helloint;

  if (ip->waitint == 0)
    ip->waitint = ip->deadc * ip->helloint;

  ip->passwords = get_passwords();

  if (ospf_cfg_is_v2() && (ip->autype == OSPF_AUTH_CRYPT) && (ip->helloint < 5))
    cf_warn("Hello or poll interval less that 5 makes cryptographic authenication prone to replay attacks");

  if ((ip->autype == OSPF_AUTH_NONE) && (ip->passwords != NULL))
    cf_warn("Password option without authentication option does not make sense");

  if (ip->passwords)
  {
    struct password_item *pass;
    WALK_LIST(pass, *ip->passwords)
    {
      if (pass->alg && (ip->autype != OSPF_AUTH_CRYPT))
	cf_error("Password algorithm option requires cryptographic authentication");

      /* Set default OSPF crypto algorithms */
      if (!pass->alg && (ip->autype == OSPF_AUTH_CRYPT))
	pass->alg = ospf_cfg_is_v2() ? ALG_MD5 : ALG_HMAC_SHA256;

      if (ospf_cfg_is_v3() && ip->autype && (pass->alg < ALG_HMAC))
	cf_error("Keyed hash algorithms are not allowed, use HMAC algorithms");
    }
  }
}

static void
ospf_area_finish(void)
{
  if ((this_area->areaid == 0) && (this_area->type != OPT_E))
    cf_error("Backbone area cannot be stub/NSSA");

  if (this_area->summary && (this_area->type == OPT_E))
    cf_error("Only stub/NSSA areas can use summary propagation");

  if (this_area->default_nssa && ((this_area->type != OPT_N) || ! this_area->summary))
    cf_error("Only NSSA areas with summary propagation can use NSSA default route");

  if ((this_area->default_cost & LSA_EXT3_EBIT) && ! this_area->default_nssa)
    cf_error("Only NSSA default route can use type 2 metric");
}

static void
ospf_proto_finish(void)
{
  struct ospf_config *cf = OSPF_CFG;
  struct ospf_area_config *ac;
  struct ospf_iface_patt *ic;

  /* Define default channel */
  if (! proto_cf_main_channel(this_proto))
  {
    uint net_type = this_proto->net_type = ospf_cfg_is_v2() ? NET_IP4 : NET_IP6;
    channel_config_new(NULL, net_label[net_type], net_type, this_proto);
  }

  /* Propagate global instance ID to interfaces */
  if (cf->instance_id_set)
  {
    WALK_LIST(ac, cf->area_list)
      WALK_LIST(ic, ac->patt_list)
	if (!ic->instance_id_set)
	{ ic->instance_id = cf->instance_id; ic->instance_id_set = 1; }

    WALK_LIST(ic, cf->vlink_list)
      if (!ic->instance_id_set)
      { ic->instance_id = cf->instance_id; ic->instance_id_set = 1; }
  }

  if (ospf_cfg_is_v3())
  {
    uint ipv4 = (this_proto->net_type == NET_IP4);
    uint base = (ipv4 ? 64 : 0) + (cf->af_mc ? 32 : 0);

    /* RFC 5838 - OSPFv3-AF */
    if (cf->af_ext)
    {
      /* RFC 5838 2.1 - instance IDs based on AFs */
      WALK_LIST(ac, cf->area_list)
	WALK_LIST(ic, ac->patt_list)
	{
	  if (!ic->instance_id_set)
	    ic->instance_id = base;
	  else if (ic->instance_id >= 128)
	    cf_warn("Instance ID %d from unassigned/private range", ic->instance_id);
	  else if ((ic->instance_id < base) || (ic->instance_id >= (base + 32)))
	    cf_error("Instance ID %d invalid for given channel type", ic->instance_id);
	}

      /* RFC 5838 2.8 - vlinks limited to IPv6 unicast */
      if ((ipv4 || cf->af_mc) && !EMPTY_LIST(cf->vlink_list))
	cf_error("Vlinks not supported in AFs other than IPv6 unicast");
    }
    else
    {
      if (ipv4 || cf->af_mc)
	cf_error("Different channel type");
    }
  }

  if (EMPTY_LIST(cf->area_list))
    cf_error("No configured areas in OSPF");

  int areano = 0;
  int backbone = 0;
  int nssa = 0;
  WALK_LIST(ac, cf->area_list)
  {
    areano++;
    if (ac->areaid == 0)
      backbone = 1;
    if (ac->type == OPT_N)
      nssa = 1;
  }

  cf->abr = areano > 1;

  /* Route export or NSSA translation (RFC 3101 3.1) */
  cf->asbr = (proto_cf_main_channel(this_proto)->out_filter != FILTER_REJECT) || (nssa && cf->abr);

  if (cf->abr && !backbone)
  {
    struct ospf_area_config *ac = cfg_allocz(sizeof(struct ospf_area_config));
    ac->type = OPT_E; /* Backbone is non-stub */
    add_head(&cf->area_list, NODE ac);
    init_list(&ac->patt_list);
    init_list(&ac->net_list);
    init_list(&ac->enet_list);
    init_list(&ac->stubnet_list);
  }

  if (!cf->abr && !EMPTY_LIST(cf->vlink_list))
    cf_error("Vlinks cannot be used on single area router");

  if (cf->asbr && (areano == 1) && (this_area->type == 0))
    cf_error("ASBR must be in non-stub area");
}

static inline void
ospf_check_defcost(int cost)
{
  if ((cost <= 0) || (cost >= LSINFINITY))
   cf_error("Default cost must be in range 1-%u", LSINFINITY-1);
}

static inline void
ospf_check_auth(void)
{
  if (ospf_cfg_is_v3())
    cf_error("Plaintext authentication not supported in OSPFv3");
}


#line 9 "/home/kern/bird/bird/proto/perf/config.Y"
/* Headers from /home/kern/bird/bird/proto/perf/config.Y */

#include "filter/filter.h"
#include "proto/perf/perf.h"

/* Defines from /home/kern/bird/bird/proto/perf/config.Y */

#define PERF_CFG ((struct perf_config *) this_proto)

#line 9 "/home/kern/bird/bird/proto/pipe/config.Y"
/* Headers from /home/kern/bird/bird/proto/pipe/config.Y */

#include "proto/pipe/pipe.h"

/* Defines from /home/kern/bird/bird/proto/pipe/config.Y */

#define PIPE_CFG ((struct pipe_config *) this_proto)

#line 10 "/home/kern/bird/bird/proto/radv/config.Y"
/* Headers from /home/kern/bird/bird/proto/radv/config.Y */

#include "proto/radv/radv.h"

/* Defines from /home/kern/bird/bird/proto/radv/config.Y */

#define RADV_CFG ((struct radv_config *) this_proto)
#define RADV_IFACE ((struct radv_iface_config *) this_ipatt)
#define RADV_PREFIX this_radv_prefix
#define RADV_RDNSS (&this_radv_rdnss)
#define RADV_DNSSL (&this_radv_dnssl)

static struct radv_prefix_config *this_radv_prefix;
static struct radv_rdnss_config this_radv_rdnss;
static struct radv_dnssl_config this_radv_dnssl;
static list radv_dns_list;	/* Used by radv_rdnss and radv_dnssl */
static u8 radv_mult_val;	/* Used by radv_mult for second return value */

static inline void
radv_add_to_custom_list(list *l, int type, const struct adata *payload)
{
  if (type < 0 || type > 255) cf_error("RA cusom type must be in range 0-255");
  struct radv_custom_config *cf = cfg_allocz(sizeof(struct radv_custom_config));
  add_tail(l, NODE cf);
  cf->type = type;
  cf->payload = payload;
}

#line 12 "/home/kern/bird/bird/proto/rip/config.Y"
/* Headers from /home/kern/bird/bird/proto/rip/config.Y */

#include "proto/rip/rip.h"
#include "nest/iface.h"

/* Defines from /home/kern/bird/bird/proto/rip/config.Y */

#define RIP_CFG ((struct rip_config *) this_proto)
#define RIP_IFACE ((struct rip_iface_config *) this_ipatt)

static inline int rip_cfg_is_v2(void) { return RIP_CFG->rip2; }
static inline int rip_cfg_is_ng(void) { return ! RIP_CFG->rip2; }

static inline void
rip_check_auth(void)
{
  if (rip_cfg_is_ng())
    cf_error("Authentication not supported in RIPng");
}


#line 9 "/home/kern/bird/bird/proto/rpki/config.Y"
/* Headers from /home/kern/bird/bird/proto/rpki/config.Y */

#include "proto/rpki/rpki.h"

/* Defines from /home/kern/bird/bird/proto/rpki/config.Y */

#define RPKI_CFG ((struct rpki_config *) this_proto)
#define RPKI_TR_TCP_CFG ((struct rpki_tr_tcp_config *) RPKI_CFG->tr_config.spec)
#define RPKI_TR_SSH_CFG ((struct rpki_tr_ssh_config *) RPKI_CFG->tr_config.spec)

static void
rpki_check_unused_hostname(void)
{
  if (RPKI_CFG->hostname != NULL)
    cf_error("Only one cache server per protocol allowed");
}

static void
rpki_check_unused_transport(void)
{
  if (RPKI_CFG->tr_config.spec != NULL)
    cf_error("At the most one transport per protocol allowed");
}

#line 9 "/home/kern/bird/bird/proto/static/config.Y"
/* Headers from /home/kern/bird/bird/proto/static/config.Y */

#include "proto/static/static.h"

/* Defines from /home/kern/bird/bird/proto/static/config.Y */

#define STATIC_CFG ((struct static_config *) this_proto)
static struct static_route *this_srt, *this_snh;
static struct f_inst *this_srt_cmds, *this_srt_last_cmd;
static uint this_srt_aspa_max;

static struct static_route *
static_nexthop_new(void)
{
  struct static_route *nh = this_srt;

  if (this_snh)
  {
    /* Additional next hop */
    nh = cfg_allocz(sizeof(struct static_route));
    nh->net = this_srt->net;
    this_snh->mp_next = nh;
  }

  nh->dest = RTD_UNICAST;
  nh->mp_head = this_srt;
  return nh;
};

static void
static_route_finish(void)
{
  if (net_type_match(this_srt->net, NB_DEST) == !this_srt->dest)
    cf_error("Unexpected or missing nexthop/type");

  this_srt->cmds = f_linearize(this_srt_cmds, 0);
}

#line 9 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
/* Headers from /home/kern/bird/bird/sysdep/linux/netlink.Y */

#line 9 "/home/kern/bird/bird/sysdep/unix/config.Y"
/* Headers from /home/kern/bird/bird/sysdep/unix/config.Y */

#include "sysdep/unix/unix.h"
#include <stdio.h>

/* Defines from /home/kern/bird/bird/sysdep/unix/config.Y */

static struct log_config *this_log;
static struct cli_config *this_cli_config;

#line 9 "/home/kern/bird/bird/sysdep/unix/krt.Y"
/* Headers from /home/kern/bird/bird/sysdep/unix/krt.Y */

#include "sysdep/unix/krt.h"

/* Defines from /home/kern/bird/bird/sysdep/unix/krt.Y */

#define THIS_KRT ((struct krt_config *) this_proto)
#define THIS_KIF ((struct kif_config *) this_proto)
#define KIF_IFACE ((struct kif_iface_config *) this_ipatt)

static void
kif_set_preferred(ip_addr ip)
{
  if (ipa_is_ip4(ip))
    KIF_IFACE->pref_v4 = ip;
  else if (!ipa_is_link_local(ip))
    KIF_IFACE->pref_v6 = ip;
  else
    KIF_IFACE->pref_ll = ip;
}

#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"

#line 1072 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "cf-parse.tab.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* "end of file"  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_QUIT = 3,                       /* QUIT  */
  YYSYMBOL_EXIT = 4,                       /* EXIT  */
  YYSYMBOL_HELP = 5,                       /* HELP  */
  YYSYMBOL_END = 6,                        /* END  */
  YYSYMBOL_CLI_MARKER = 7,                 /* CLI_MARKER  */
  YYSYMBOL_INVALID_TOKEN = 8,              /* INVALID_TOKEN  */
  YYSYMBOL_ELSECOL = 9,                    /* ELSECOL  */
  YYSYMBOL_DDOT = 10,                      /* DDOT  */
  YYSYMBOL_GEQ = 11,                       /* GEQ  */
  YYSYMBOL_LEQ = 12,                       /* LEQ  */
  YYSYMBOL_NEQ = 13,                       /* NEQ  */
  YYSYMBOL_AND = 14,                       /* AND  */
  YYSYMBOL_OR = 15,                        /* OR  */
  YYSYMBOL_IMP = 16,                       /* IMP  */
  YYSYMBOL_PO = 17,                        /* PO  */
  YYSYMBOL_PC = 18,                        /* PC  */
  YYSYMBOL_NUM = 19,                       /* NUM  */
  YYSYMBOL_ENUM_TOKEN = 20,                /* ENUM_TOKEN  */
  YYSYMBOL_IP4 = 21,                       /* IP4  */
  YYSYMBOL_IP6 = 22,                       /* IP6  */
  YYSYMBOL_VPN_RD = 23,                    /* VPN_RD  */
  YYSYMBOL_CF_SYM_KNOWN = 24,              /* CF_SYM_KNOWN  */
  YYSYMBOL_CF_SYM_UNDEFINED = 25,          /* CF_SYM_UNDEFINED  */
  YYSYMBOL_CF_SYM_METHOD_BARE = 26,        /* CF_SYM_METHOD_BARE  */
  YYSYMBOL_CF_SYM_METHOD_ARGS = 27,        /* CF_SYM_METHOD_ARGS  */
  YYSYMBOL_TEXT = 28,                      /* TEXT  */
  YYSYMBOL_BYTETEXT = 29,                  /* BYTETEXT  */
  YYSYMBOL_PREFIX_DUMMY = 30,              /* PREFIX_DUMMY  */
  YYSYMBOL_31_ = 31,                       /* '='  */
  YYSYMBOL_32_ = 32,                       /* '<'  */
  YYSYMBOL_33_ = 33,                       /* '>'  */
  YYSYMBOL_34_ = 34,                       /* '~'  */
  YYSYMBOL_NMA = 35,                       /* NMA  */
  YYSYMBOL_36_ = 36,                       /* '+'  */
  YYSYMBOL_37_ = 37,                       /* '-'  */
  YYSYMBOL_38_ = 38,                       /* '*'  */
  YYSYMBOL_39_ = 39,                       /* '/'  */
  YYSYMBOL_40_ = 40,                       /* '%'  */
  YYSYMBOL_41_ = 41,                       /* '!'  */
  YYSYMBOL_42_ = 42,                       /* '.'  */
  YYSYMBOL_DEFINE = 43,                    /* DEFINE  */
  YYSYMBOL_ON = 44,                        /* ON  */
  YYSYMBOL_OFF = 45,                       /* OFF  */
  YYSYMBOL_YES = 46,                       /* YES  */
  YYSYMBOL_NO = 47,                        /* NO  */
  YYSYMBOL_S = 48,                         /* S  */
  YYSYMBOL_MS = 49,                        /* MS  */
  YYSYMBOL_US = 50,                        /* US  */
  YYSYMBOL_PORT = 51,                      /* PORT  */
  YYSYMBOL_VPN = 52,                       /* VPN  */
  YYSYMBOL_MPLS = 53,                      /* MPLS  */
  YYSYMBOL_FROM = 54,                      /* FROM  */
  YYSYMBOL_MAX = 55,                       /* MAX  */
  YYSYMBOL_AS = 56,                        /* AS  */
  YYSYMBOL_57_ = 57,                       /* ';'  */
  YYSYMBOL_58_ = 58,                       /* '('  */
  YYSYMBOL_59_ = 59,                       /* ')'  */
  YYSYMBOL_FLOW4 = 60,                     /* FLOW4  */
  YYSYMBOL_FLOW6 = 61,                     /* FLOW6  */
  YYSYMBOL_DST = 62,                       /* DST  */
  YYSYMBOL_SRC = 63,                       /* SRC  */
  YYSYMBOL_PROTO = 64,                     /* PROTO  */
  YYSYMBOL_NEXT = 65,                      /* NEXT  */
  YYSYMBOL_HEADER = 66,                    /* HEADER  */
  YYSYMBOL_DPORT = 67,                     /* DPORT  */
  YYSYMBOL_SPORT = 68,                     /* SPORT  */
  YYSYMBOL_ICMP = 69,                      /* ICMP  */
  YYSYMBOL_TYPE = 70,                      /* TYPE  */
  YYSYMBOL_CODE = 71,                      /* CODE  */
  YYSYMBOL_TCP = 72,                       /* TCP  */
  YYSYMBOL_FLAGS = 73,                     /* FLAGS  */
  YYSYMBOL_LENGTH = 74,                    /* LENGTH  */
  YYSYMBOL_DSCP = 75,                      /* DSCP  */
  YYSYMBOL_DONT_FRAGMENT = 76,             /* DONT_FRAGMENT  */
  YYSYMBOL_IS_FRAGMENT = 77,               /* IS_FRAGMENT  */
  YYSYMBOL_FIRST_FRAGMENT = 78,            /* FIRST_FRAGMENT  */
  YYSYMBOL_LAST_FRAGMENT = 79,             /* LAST_FRAGMENT  */
  YYSYMBOL_FRAGMENT = 80,                  /* FRAGMENT  */
  YYSYMBOL_LABEL = 81,                     /* LABEL  */
  YYSYMBOL_OFFSET = 82,                    /* OFFSET  */
  YYSYMBOL_83_ = 83,                       /* ','  */
  YYSYMBOL_84_ = 84,                       /* '{'  */
  YYSYMBOL_85_ = 85,                       /* '}'  */
  YYSYMBOL_IN = 86,                        /* IN  */
  YYSYMBOL_FUNCTION = 87,                  /* FUNCTION  */
  YYSYMBOL_PRINT = 88,                     /* PRINT  */
  YYSYMBOL_PRINTN = 89,                    /* PRINTN  */
  YYSYMBOL_UNSET = 90,                     /* UNSET  */
  YYSYMBOL_RETURN = 91,                    /* RETURN  */
  YYSYMBOL_ACCEPT = 92,                    /* ACCEPT  */
  YYSYMBOL_REJECT = 93,                    /* REJECT  */
  YYSYMBOL_ERROR = 94,                     /* ERROR  */
  YYSYMBOL_INT = 95,                       /* INT  */
  YYSYMBOL_BOOL = 96,                      /* BOOL  */
  YYSYMBOL_IP = 97,                        /* IP  */
  YYSYMBOL_PREFIX = 98,                    /* PREFIX  */
  YYSYMBOL_RD = 99,                        /* RD  */
  YYSYMBOL_PAIR = 100,                     /* PAIR  */
  YYSYMBOL_QUAD = 101,                     /* QUAD  */
  YYSYMBOL_EC = 102,                       /* EC  */
  YYSYMBOL_LC = 103,                       /* LC  */
  YYSYMBOL_ENUM = 104,                     /* ENUM  */
  YYSYMBOL_SET = 105,                      /* SET  */
  YYSYMBOL_STRING = 106,                   /* STRING  */
  YYSYMBOL_BYTESTRING = 107,               /* BYTESTRING  */
  YYSYMBOL_BGPMASK = 108,                  /* BGPMASK  */
  YYSYMBOL_BGPPATH = 109,                  /* BGPPATH  */
  YYSYMBOL_CLIST = 110,                    /* CLIST  */
  YYSYMBOL_ECLIST = 111,                   /* ECLIST  */
  YYSYMBOL_LCLIST = 112,                   /* LCLIST  */
  YYSYMBOL_IF = 113,                       /* IF  */
  YYSYMBOL_THEN = 114,                     /* THEN  */
  YYSYMBOL_ELSE = 115,                     /* ELSE  */
  YYSYMBOL_CASE = 116,                     /* CASE  */
  YYSYMBOL_FOR = 117,                      /* FOR  */
  YYSYMBOL_DO = 118,                       /* DO  */
  YYSYMBOL_TRUE = 119,                     /* TRUE  */
  YYSYMBOL_FALSE = 120,                    /* FALSE  */
  YYSYMBOL_RT = 121,                       /* RT  */
  YYSYMBOL_RO = 122,                       /* RO  */
  YYSYMBOL_UNKNOWN = 123,                  /* UNKNOWN  */
  YYSYMBOL_GENERIC = 124,                  /* GENERIC  */
  YYSYMBOL_GW = 125,                       /* GW  */
  YYSYMBOL_NET = 126,                      /* NET  */
  YYSYMBOL_SOURCE = 127,                   /* SOURCE  */
  YYSYMBOL_SCOPE = 128,                    /* SCOPE  */
  YYSYMBOL_DEST = 129,                     /* DEST  */
  YYSYMBOL_IFNAME = 130,                   /* IFNAME  */
  YYSYMBOL_IFINDEX = 131,                  /* IFINDEX  */
  YYSYMBOL_WEIGHT = 132,                   /* WEIGHT  */
  YYSYMBOL_GW_MPLS = 133,                  /* GW_MPLS  */
  YYSYMBOL_GW_MPLS_STACK = 134,            /* GW_MPLS_STACK  */
  YYSYMBOL_ONLINK = 135,                   /* ONLINK  */
  YYSYMBOL_PREFERENCE = 136,               /* PREFERENCE  */
  YYSYMBOL_ROA_CHECK = 137,                /* ROA_CHECK  */
  YYSYMBOL_ASPA_CHECK = 138,               /* ASPA_CHECK  */
  YYSYMBOL_DEFINED = 139,                  /* DEFINED  */
  YYSYMBOL_ADD = 140,                      /* ADD  */
  YYSYMBOL_DELETE = 141,                   /* DELETE  */
  YYSYMBOL_RESET = 142,                    /* RESET  */
  YYSYMBOL_PREPEND = 143,                  /* PREPEND  */
  YYSYMBOL_EMPTY = 144,                    /* EMPTY  */
  YYSYMBOL_FILTER = 145,                   /* FILTER  */
  YYSYMBOL_WHERE = 146,                    /* WHERE  */
  YYSYMBOL_EVAL = 147,                     /* EVAL  */
  YYSYMBOL_ATTRIBUTE = 148,                /* ATTRIBUTE  */
  YYSYMBOL_FROM_HEX = 149,                 /* FROM_HEX  */
  YYSYMBOL_BT_ASSERT = 150,                /* BT_ASSERT  */
  YYSYMBOL_BT_TEST_SUITE = 151,            /* BT_TEST_SUITE  */
  YYSYMBOL_BT_CHECK_ASSIGN = 152,          /* BT_CHECK_ASSIGN  */
  YYSYMBOL_BT_TEST_SAME = 153,             /* BT_TEST_SAME  */
  YYSYMBOL_FORMAT = 154,                   /* FORMAT  */
  YYSYMBOL_155_ = 155,                     /* ':'  */
  YYSYMBOL_156_ = 156,                     /* '['  */
  YYSYMBOL_157_ = 157,                     /* ']'  */
  YYSYMBOL_158_ = 158,                     /* '?'  */
  YYSYMBOL_ROUTER = 159,                   /* ROUTER  */
  YYSYMBOL_ID = 160,                       /* ID  */
  YYSYMBOL_HOSTNAME = 161,                 /* HOSTNAME  */
  YYSYMBOL_PROTOCOL = 162,                 /* PROTOCOL  */
  YYSYMBOL_TEMPLATE = 163,                 /* TEMPLATE  */
  YYSYMBOL_DISABLED = 164,                 /* DISABLED  */
  YYSYMBOL_DEBUG = 165,                    /* DEBUG  */
  YYSYMBOL_ALL = 166,                      /* ALL  */
  YYSYMBOL_DIRECT = 167,                   /* DIRECT  */
  YYSYMBOL_INTERFACE = 168,                /* INTERFACE  */
  YYSYMBOL_IMPORT = 169,                   /* IMPORT  */
  YYSYMBOL_EXPORT = 170,                   /* EXPORT  */
  YYSYMBOL_NONE = 171,                     /* NONE  */
  YYSYMBOL_VRF = 172,                      /* VRF  */
  YYSYMBOL_DEFAULT = 173,                  /* DEFAULT  */
  YYSYMBOL_TABLE = 174,                    /* TABLE  */
  YYSYMBOL_TABLES = 175,                   /* TABLES  */
  YYSYMBOL_STATES = 176,                   /* STATES  */
  YYSYMBOL_ROUTES = 177,                   /* ROUTES  */
  YYSYMBOL_FILTERS = 178,                  /* FILTERS  */
  YYSYMBOL_IPV4 = 179,                     /* IPV4  */
  YYSYMBOL_IPV6 = 180,                     /* IPV6  */
  YYSYMBOL_VPN4 = 181,                     /* VPN4  */
  YYSYMBOL_VPN6 = 182,                     /* VPN6  */
  YYSYMBOL_ROA4 = 183,                     /* ROA4  */
  YYSYMBOL_ROA6 = 184,                     /* ROA6  */
  YYSYMBOL_SADR = 185,                     /* SADR  */
  YYSYMBOL_ASPA = 186,                     /* ASPA  */
  YYSYMBOL_RECEIVE = 187,                  /* RECEIVE  */
  YYSYMBOL_LIMIT = 188,                    /* LIMIT  */
  YYSYMBOL_ACTION = 189,                   /* ACTION  */
  YYSYMBOL_WARN = 190,                     /* WARN  */
  YYSYMBOL_BLOCK = 191,                    /* BLOCK  */
  YYSYMBOL_RESTART = 192,                  /* RESTART  */
  YYSYMBOL_DISABLE = 193,                  /* DISABLE  */
  YYSYMBOL_KEEP = 194,                     /* KEEP  */
  YYSYMBOL_FILTERED = 195,                 /* FILTERED  */
  YYSYMBOL_RPKI = 196,                     /* RPKI  */
  YYSYMBOL_PASSWORD = 197,                 /* PASSWORD  */
  YYSYMBOL_KEY = 198,                      /* KEY  */
  YYSYMBOL_PASSIVE = 199,                  /* PASSIVE  */
  YYSYMBOL_TO = 200,                       /* TO  */
  YYSYMBOL_EVENTS = 201,                   /* EVENTS  */
  YYSYMBOL_PACKETS = 202,                  /* PACKETS  */
  YYSYMBOL_PROTOCOLS = 203,                /* PROTOCOLS  */
  YYSYMBOL_CHANNELS = 204,                 /* CHANNELS  */
  YYSYMBOL_INTERFACES = 205,               /* INTERFACES  */
  YYSYMBOL_ALGORITHM = 206,                /* ALGORITHM  */
  YYSYMBOL_KEYED = 207,                    /* KEYED  */
  YYSYMBOL_HMAC = 208,                     /* HMAC  */
  YYSYMBOL_MD5 = 209,                      /* MD5  */
  YYSYMBOL_SHA1 = 210,                     /* SHA1  */
  YYSYMBOL_SHA256 = 211,                   /* SHA256  */
  YYSYMBOL_SHA384 = 212,                   /* SHA384  */
  YYSYMBOL_SHA512 = 213,                   /* SHA512  */
  YYSYMBOL_BLAKE2S128 = 214,               /* BLAKE2S128  */
  YYSYMBOL_BLAKE2S256 = 215,               /* BLAKE2S256  */
  YYSYMBOL_BLAKE2B256 = 216,               /* BLAKE2B256  */
  YYSYMBOL_BLAKE2B512 = 217,               /* BLAKE2B512  */
  YYSYMBOL_PRIMARY = 218,                  /* PRIMARY  */
  YYSYMBOL_STATS = 219,                    /* STATS  */
  YYSYMBOL_COUNT = 220,                    /* COUNT  */
  YYSYMBOL_COMMANDS = 221,                 /* COMMANDS  */
  YYSYMBOL_PREEXPORT = 222,                /* PREEXPORT  */
  YYSYMBOL_NOEXPORT = 223,                 /* NOEXPORT  */
  YYSYMBOL_EXPORTED = 224,                 /* EXPORTED  */
  YYSYMBOL_GENERATE = 225,                 /* GENERATE  */
  YYSYMBOL_BGP = 226,                      /* BGP  */
  YYSYMBOL_PASSWORDS = 227,                /* PASSWORDS  */
  YYSYMBOL_DESCRIPTION = 228,              /* DESCRIPTION  */
  YYSYMBOL_RELOAD = 229,                   /* RELOAD  */
  YYSYMBOL_OUT = 230,                      /* OUT  */
  YYSYMBOL_MRTDUMP = 231,                  /* MRTDUMP  */
  YYSYMBOL_MESSAGES = 232,                 /* MESSAGES  */
  YYSYMBOL_RESTRICT = 233,                 /* RESTRICT  */
  YYSYMBOL_MEMORY = 234,                   /* MEMORY  */
  YYSYMBOL_IGP_METRIC = 235,               /* IGP_METRIC  */
  YYSYMBOL_CLASS = 236,                    /* CLASS  */
  YYSYMBOL_TIMEFORMAT = 237,               /* TIMEFORMAT  */
  YYSYMBOL_ISO = 238,                      /* ISO  */
  YYSYMBOL_SHORT = 239,                    /* SHORT  */
  YYSYMBOL_LONG = 240,                     /* LONG  */
  YYSYMBOL_ROUTE = 241,                    /* ROUTE  */
  YYSYMBOL_BASE = 242,                     /* BASE  */
  YYSYMBOL_LOG = 243,                      /* LOG  */
  YYSYMBOL_GRACEFUL = 244,                 /* GRACEFUL  */
  YYSYMBOL_WAIT = 245,                     /* WAIT  */
  YYSYMBOL_CHECK = 246,                    /* CHECK  */
  YYSYMBOL_LINK = 247,                     /* LINK  */
  YYSYMBOL_SORTED = 248,                   /* SORTED  */
  YYSYMBOL_TRIE = 249,                     /* TRIE  */
  YYSYMBOL_MIN = 250,                      /* MIN  */
  YYSYMBOL_SETTLE = 251,                   /* SETTLE  */
  YYSYMBOL_TIME = 252,                     /* TIME  */
  YYSYMBOL_GC = 253,                       /* GC  */
  YYSYMBOL_THRESHOLD = 254,                /* THRESHOLD  */
  YYSYMBOL_PERIOD = 255,                   /* PERIOD  */
  YYSYMBOL_MPLS_LABEL = 256,               /* MPLS_LABEL  */
  YYSYMBOL_MPLS_POLICY = 257,              /* MPLS_POLICY  */
  YYSYMBOL_MPLS_CLASS = 258,               /* MPLS_CLASS  */
  YYSYMBOL_ASPA_PROVIDERS = 259,           /* ASPA_PROVIDERS  */
  YYSYMBOL_IPV4_MC = 260,                  /* IPV4_MC  */
  YYSYMBOL_IPV4_MPLS = 261,                /* IPV4_MPLS  */
  YYSYMBOL_IPV6_MC = 262,                  /* IPV6_MC  */
  YYSYMBOL_IPV6_MPLS = 263,                /* IPV6_MPLS  */
  YYSYMBOL_IPV6_SADR = 264,                /* IPV6_SADR  */
  YYSYMBOL_VPN4_MC = 265,                  /* VPN4_MC  */
  YYSYMBOL_VPN4_MPLS = 266,                /* VPN4_MPLS  */
  YYSYMBOL_VPN6_MC = 267,                  /* VPN6_MC  */
  YYSYMBOL_VPN6_MPLS = 268,                /* VPN6_MPLS  */
  YYSYMBOL_PRI = 269,                      /* PRI  */
  YYSYMBOL_SEC = 270,                      /* SEC  */
  YYSYMBOL_NET_TYPE = 271,                 /* NET_TYPE  */
  YYSYMBOL_RTS = 272,                      /* RTS  */
  YYSYMBOL_RTD = 273,                      /* RTD  */
  YYSYMBOL_ROA = 274,                      /* ROA  */
  YYSYMBOL_AF = 275,                       /* AF  */
  YYSYMBOL_SHOW = 276,                     /* SHOW  */
  YYSYMBOL_STATUS = 277,                   /* STATUS  */
  YYSYMBOL_SUMMARY = 278,                  /* SUMMARY  */
  YYSYMBOL_SYMBOLS = 279,                  /* SYMBOLS  */
  YYSYMBOL_DUMP = 280,                     /* DUMP  */
  YYSYMBOL_RESOURCES = 281,                /* RESOURCES  */
  YYSYMBOL_SOCKETS = 282,                  /* SOCKETS  */
  YYSYMBOL_AO = 283,                       /* AO  */
  YYSYMBOL_KEYS = 284,                     /* KEYS  */
  YYSYMBOL_NEIGHBORS = 285,                /* NEIGHBORS  */
  YYSYMBOL_ATTRIBUTES = 286,               /* ATTRIBUTES  */
  YYSYMBOL_ECHO = 287,                     /* ECHO  */
  YYSYMBOL_ENABLE = 288,                   /* ENABLE  */
  YYSYMBOL_DOMAIN = 289,                   /* DOMAIN  */
  YYSYMBOL_RANGE = 290,                    /* RANGE  */
  YYSYMBOL_STATIC = 291,                   /* STATIC  */
  YYSYMBOL_DYNAMIC = 292,                  /* DYNAMIC  */
  YYSYMBOL_START = 293,                    /* START  */
  YYSYMBOL_POLICY = 294,                   /* POLICY  */
  YYSYMBOL_AGGREGATE = 295,                /* AGGREGATE  */
  YYSYMBOL_RANGES = 296,                   /* RANGES  */
  YYSYMBOL_AGGREGATOR = 297,               /* AGGREGATOR  */
  YYSYMBOL_PEER = 298,                     /* PEER  */
  YYSYMBOL_MERGE = 299,                    /* MERGE  */
  YYSYMBOL_BY = 300,                       /* BY  */
  YYSYMBOL_BABEL = 301,                    /* BABEL  */
  YYSYMBOL_METRIC = 302,                   /* METRIC  */
  YYSYMBOL_RXCOST = 303,                   /* RXCOST  */
  YYSYMBOL_HELLO = 304,                    /* HELLO  */
  YYSYMBOL_UPDATE = 305,                   /* UPDATE  */
  YYSYMBOL_WIRED = 306,                    /* WIRED  */
  YYSYMBOL_WIRELESS = 307,                 /* WIRELESS  */
  YYSYMBOL_BUFFER = 308,                   /* BUFFER  */
  YYSYMBOL_PRIORITY = 309,                 /* PRIORITY  */
  YYSYMBOL_HOP = 310,                      /* HOP  */
  YYSYMBOL_BABEL_METRIC = 311,             /* BABEL_METRIC  */
  YYSYMBOL_ENTRIES = 312,                  /* ENTRIES  */
  YYSYMBOL_RANDOMIZE = 313,                /* RANDOMIZE  */
  YYSYMBOL_MAC = 314,                      /* MAC  */
  YYSYMBOL_PERMISSIVE = 315,               /* PERMISSIVE  */
  YYSYMBOL_EXTENDED = 316,                 /* EXTENDED  */
  YYSYMBOL_TUNNEL = 317,                   /* TUNNEL  */
  YYSYMBOL_RTT = 318,                      /* RTT  */
  YYSYMBOL_DECAY = 319,                    /* DECAY  */
  YYSYMBOL_SEND = 320,                     /* SEND  */
  YYSYMBOL_TIMESTAMPS = 321,               /* TIMESTAMPS  */
  YYSYMBOL_COST = 322,                     /* COST  */
  YYSYMBOL_DELAY = 323,                    /* DELAY  */
  YYSYMBOL_PREFER = 324,                   /* PREFER  */
  YYSYMBOL_NATIVE = 325,                   /* NATIVE  */
  YYSYMBOL_BFD = 326,                      /* BFD  */
  YYSYMBOL_IDLE = 327,                     /* IDLE  */
  YYSYMBOL_RX = 328,                       /* RX  */
  YYSYMBOL_TX = 329,                       /* TX  */
  YYSYMBOL_INTERVAL = 330,                 /* INTERVAL  */
  YYSYMBOL_MULTIPLIER = 331,               /* MULTIPLIER  */
  YYSYMBOL_ADDRESS = 332,                  /* ADDRESS  */
  YYSYMBOL_MULTIHOP = 333,                 /* MULTIHOP  */
  YYSYMBOL_NEIGHBOR = 334,                 /* NEIGHBOR  */
  YYSYMBOL_DEV = 335,                      /* DEV  */
  YYSYMBOL_LOCAL = 336,                    /* LOCAL  */
  YYSYMBOL_AUTHENTICATION = 337,           /* AUTHENTICATION  */
  YYSYMBOL_SIMPLE = 338,                   /* SIMPLE  */
  YYSYMBOL_METICULOUS = 339,               /* METICULOUS  */
  YYSYMBOL_STRICT = 340,                   /* STRICT  */
  YYSYMBOL_BIND = 341,                     /* BIND  */
  YYSYMBOL_ZERO = 342,                     /* ZERO  */
  YYSYMBOL_UDP6 = 343,                     /* UDP6  */
  YYSYMBOL_CHECKSUM = 344,                 /* CHECKSUM  */
  YYSYMBOL_SESSIONS = 345,                 /* SESSIONS  */
  YYSYMBOL_HOLD = 346,                     /* HOLD  */
  YYSYMBOL_CONNECT = 347,                  /* CONNECT  */
  YYSYMBOL_RETRY = 348,                    /* RETRY  */
  YYSYMBOL_KEEPALIVE = 349,                /* KEEPALIVE  */
  YYSYMBOL_STARTUP = 350,                  /* STARTUP  */
  YYSYMBOL_VIA = 351,                      /* VIA  */
  YYSYMBOL_SELF = 352,                     /* SELF  */
  YYSYMBOL_PATH = 353,                     /* PATH  */
  YYSYMBOL_FORGET = 354,                   /* FORGET  */
  YYSYMBOL_AFTER = 355,                    /* AFTER  */
  YYSYMBOL_BGP_PATH = 356,                 /* BGP_PATH  */
  YYSYMBOL_BGP_LOCAL_PREF = 357,           /* BGP_LOCAL_PREF  */
  YYSYMBOL_BGP_MED = 358,                  /* BGP_MED  */
  YYSYMBOL_BGP_ORIGIN = 359,               /* BGP_ORIGIN  */
  YYSYMBOL_BGP_NEXT_HOP = 360,             /* BGP_NEXT_HOP  */
  YYSYMBOL_BGP_ATOMIC_AGGR = 361,          /* BGP_ATOMIC_AGGR  */
  YYSYMBOL_BGP_AGGREGATOR = 362,           /* BGP_AGGREGATOR  */
  YYSYMBOL_BGP_COMMUNITY = 363,            /* BGP_COMMUNITY  */
  YYSYMBOL_BGP_EXT_COMMUNITY = 364,        /* BGP_EXT_COMMUNITY  */
  YYSYMBOL_BGP_LARGE_COMMUNITY = 365,      /* BGP_LARGE_COMMUNITY  */
  YYSYMBOL_RR = 366,                       /* RR  */
  YYSYMBOL_RS = 367,                       /* RS  */
  YYSYMBOL_CLIENT = 368,                   /* CLIENT  */
  YYSYMBOL_CLUSTER = 369,                  /* CLUSTER  */
  YYSYMBOL_AS4 = 370,                      /* AS4  */
  YYSYMBOL_ADVERTISE = 371,                /* ADVERTISE  */
  YYSYMBOL_CAPABILITIES = 372,             /* CAPABILITIES  */
  YYSYMBOL_OLDER = 373,                    /* OLDER  */
  YYSYMBOL_MISSING = 374,                  /* MISSING  */
  YYSYMBOL_LLADDR = 375,                   /* LLADDR  */
  YYSYMBOL_DROP = 376,                     /* DROP  */
  YYSYMBOL_IGNORE = 377,                   /* IGNORE  */
  YYSYMBOL_ENHANCED = 378,                 /* ENHANCED  */
  YYSYMBOL_REFRESH = 379,                  /* REFRESH  */
  YYSYMBOL_INTERPRET = 380,                /* INTERPRET  */
  YYSYMBOL_COMMUNITIES = 381,              /* COMMUNITIES  */
  YYSYMBOL_BGP_ORIGINATOR_ID = 382,        /* BGP_ORIGINATOR_ID  */
  YYSYMBOL_BGP_CLUSTER_LIST = 383,         /* BGP_CLUSTER_LIST  */
  YYSYMBOL_IGP = 384,                      /* IGP  */
  YYSYMBOL_GATEWAY = 385,                  /* GATEWAY  */
  YYSYMBOL_RECURSIVE = 386,                /* RECURSIVE  */
  YYSYMBOL_MED = 387,                      /* MED  */
  YYSYMBOL_TTL = 388,                      /* TTL  */
  YYSYMBOL_SECURITY = 389,                 /* SECURITY  */
  YYSYMBOL_DETERMINISTIC = 390,            /* DETERMINISTIC  */
  YYSYMBOL_SECONDARY = 391,                /* SECONDARY  */
  YYSYMBOL_ALLOW = 392,                    /* ALLOW  */
  YYSYMBOL_PATHS = 393,                    /* PATHS  */
  YYSYMBOL_AWARE = 394,                    /* AWARE  */
  YYSYMBOL_SETKEY = 395,                   /* SETKEY  */
  YYSYMBOL_CONFEDERATION = 396,            /* CONFEDERATION  */
  YYSYMBOL_MEMBER = 397,                   /* MEMBER  */
  YYSYMBOL_MULTICAST = 398,                /* MULTICAST  */
  YYSYMBOL_LIVED = 399,                    /* LIVED  */
  YYSYMBOL_STALE = 400,                    /* STALE  */
  YYSYMBOL_IBGP = 401,                     /* IBGP  */
  YYSYMBOL_EBGP = 402,                     /* EBGP  */
  YYSYMBOL_MANDATORY = 403,                /* MANDATORY  */
  YYSYMBOL_INTERNAL = 404,                 /* INTERNAL  */
  YYSYMBOL_EXTERNAL = 405,                 /* EXTERNAL  */
  YYSYMBOL_SETS = 406,                     /* SETS  */
  YYSYMBOL_NAME = 407,                     /* NAME  */
  YYSYMBOL_DIGITS = 408,                   /* DIGITS  */
  YYSYMBOL_BGP_AIGP = 409,                 /* BGP_AIGP  */
  YYSYMBOL_AIGP = 410,                     /* AIGP  */
  YYSYMBOL_ORIGINATE = 411,                /* ORIGINATE  */
  YYSYMBOL_ENFORCE = 412,                  /* ENFORCE  */
  YYSYMBOL_FIRST = 413,                    /* FIRST  */
  YYSYMBOL_FREE = 414,                     /* FREE  */
  YYSYMBOL_VALIDATE = 415,                 /* VALIDATE  */
  YYSYMBOL_ROLE = 416,                     /* ROLE  */
  YYSYMBOL_ROLES = 417,                    /* ROLES  */
  YYSYMBOL_PROVIDER = 418,                 /* PROVIDER  */
  YYSYMBOL_CUSTOMER = 419,                 /* CUSTOMER  */
  YYSYMBOL_RS_SERVER = 420,                /* RS_SERVER  */
  YYSYMBOL_RS_CLIENT = 421,                /* RS_CLIENT  */
  YYSYMBOL_REQUIRE = 422,                  /* REQUIRE  */
  YYSYMBOL_BGP_OTC = 423,                  /* BGP_OTC  */
  YYSYMBOL_GLOBAL = 424,                   /* GLOBAL  */
  YYSYMBOL_RECV = 425,                     /* RECV  */
  YYSYMBOL_SINGLE = 426,                   /* SINGLE  */
  YYSYMBOL_DOUBLE = 427,                   /* DOUBLE  */
  YYSYMBOL_SECRET = 428,                   /* SECRET  */
  YYSYMBOL_DEPRECATED = 429,               /* DEPRECATED  */
  YYSYMBOL_PREFERRED = 430,                /* PREFERRED  */
  YYSYMBOL_CMAC = 431,                     /* CMAC  */
  YYSYMBOL_AES128 = 432,                   /* AES128  */
  YYSYMBOL_CEASE = 433,                    /* CEASE  */
  YYSYMBOL_HIT = 434,                      /* HIT  */
  YYSYMBOL_ADMINISTRATIVE = 435,           /* ADMINISTRATIVE  */
  YYSYMBOL_SHUTDOWN = 436,                 /* SHUTDOWN  */
  YYSYMBOL_CONFIGURATION = 437,            /* CONFIGURATION  */
  YYSYMBOL_CHANGE = 438,                   /* CHANGE  */
  YYSYMBOL_DECONFIGURED = 439,             /* DECONFIGURED  */
  YYSYMBOL_CONNECTION = 440,               /* CONNECTION  */
  YYSYMBOL_REJECTED = 441,                 /* REJECTED  */
  YYSYMBOL_COLLISION = 442,                /* COLLISION  */
  YYSYMBOL_OF = 443,                       /* OF  */
  YYSYMBOL_ASPA_CHECK_UPSTREAM = 444,      /* ASPA_CHECK_UPSTREAM  */
  YYSYMBOL_ASPA_CHECK_DOWNSTREAM = 445,    /* ASPA_CHECK_DOWNSTREAM  */
  YYSYMBOL_L3VPN = 446,                    /* L3VPN  */
  YYSYMBOL_TARGET = 447,                   /* TARGET  */
  YYSYMBOL_DISTINGUISHER = 448,            /* DISTINGUISHER  */
  YYSYMBOL_MRT = 449,                      /* MRT  */
  YYSYMBOL_FILENAME = 450,                 /* FILENAME  */
  YYSYMBOL_ALWAYS = 451,                   /* ALWAYS  */
  YYSYMBOL_V2 = 452,                       /* V2  */
  YYSYMBOL_V3 = 453,                       /* V3  */
  YYSYMBOL_OSPF = 454,                     /* OSPF  */
  YYSYMBOL_OSPF_METRIC1 = 455,             /* OSPF_METRIC1  */
  YYSYMBOL_OSPF_METRIC2 = 456,             /* OSPF_METRIC2  */
  YYSYMBOL_OSPF_TAG = 457,                 /* OSPF_TAG  */
  YYSYMBOL_OSPF_ROUTER_ID = 458,           /* OSPF_ROUTER_ID  */
  YYSYMBOL_AREA = 459,                     /* AREA  */
  YYSYMBOL_RFC1583COMPAT = 460,            /* RFC1583COMPAT  */
  YYSYMBOL_STUB = 461,                     /* STUB  */
  YYSYMBOL_TICK = 462,                     /* TICK  */
  YYSYMBOL_COST2 = 463,                    /* COST2  */
  YYSYMBOL_RETRANSMIT = 464,               /* RETRANSMIT  */
  YYSYMBOL_TRANSMIT = 465,                 /* TRANSMIT  */
  YYSYMBOL_DEAD = 466,                     /* DEAD  */
  YYSYMBOL_BROADCAST = 467,                /* BROADCAST  */
  YYSYMBOL_BCAST = 468,                    /* BCAST  */
  YYSYMBOL_NONBROADCAST = 469,             /* NONBROADCAST  */
  YYSYMBOL_NBMA = 470,                     /* NBMA  */
  YYSYMBOL_POINTOPOINT = 471,              /* POINTOPOINT  */
  YYSYMBOL_PTP = 472,                      /* PTP  */
  YYSYMBOL_POINTOMULTIPOINT = 473,         /* POINTOMULTIPOINT  */
  YYSYMBOL_PTMP = 474,                     /* PTMP  */
  YYSYMBOL_CRYPTOGRAPHIC = 475,            /* CRYPTOGRAPHIC  */
  YYSYMBOL_ELIGIBLE = 476,                 /* ELIGIBLE  */
  YYSYMBOL_POLL = 477,                     /* POLL  */
  YYSYMBOL_NETWORKS = 478,                 /* NETWORKS  */
  YYSYMBOL_HIDDEN = 479,                   /* HIDDEN  */
  YYSYMBOL_VIRTUAL = 480,                  /* VIRTUAL  */
  YYSYMBOL_ONLY = 481,                     /* ONLY  */
  YYSYMBOL_LARGE = 482,                    /* LARGE  */
  YYSYMBOL_NORMAL = 483,                   /* NORMAL  */
  YYSYMBOL_STUBNET = 484,                  /* STUBNET  */
  YYSYMBOL_TAG = 485,                      /* TAG  */
  YYSYMBOL_LSADB = 486,                    /* LSADB  */
  YYSYMBOL_ECMP = 487,                     /* ECMP  */
  YYSYMBOL_NSSA = 488,                     /* NSSA  */
  YYSYMBOL_TRANSLATOR = 489,               /* TRANSLATOR  */
  YYSYMBOL_STABILITY = 490,                /* STABILITY  */
  YYSYMBOL_LSID = 491,                     /* LSID  */
  YYSYMBOL_INSTANCE = 492,                 /* INSTANCE  */
  YYSYMBOL_REAL = 493,                     /* REAL  */
  YYSYMBOL_NETMASK = 494,                  /* NETMASK  */
  YYSYMBOL_LSA = 495,                      /* LSA  */
  YYSYMBOL_SUPPRESSION = 496,              /* SUPPRESSION  */
  YYSYMBOL_RFC5838 = 497,                  /* RFC5838  */
  YYSYMBOL_PE = 498,                       /* PE  */
  YYSYMBOL_TOPOLOGY = 499,                 /* TOPOLOGY  */
  YYSYMBOL_STATE = 500,                    /* STATE  */
  YYSYMBOL_PERF = 501,                     /* PERF  */
  YYSYMBOL_EXP = 502,                      /* EXP  */
  YYSYMBOL_REPEAT = 503,                   /* REPEAT  */
  YYSYMBOL_MODE = 504,                     /* MODE  */
  YYSYMBOL_PIPE = 505,                     /* PIPE  */
  YYSYMBOL_RADV = 506,                     /* RADV  */
  YYSYMBOL_RA = 507,                       /* RA  */
  YYSYMBOL_SOLICITED = 508,                /* SOLICITED  */
  YYSYMBOL_UNICAST = 509,                  /* UNICAST  */
  YYSYMBOL_MANAGED = 510,                  /* MANAGED  */
  YYSYMBOL_OTHER = 511,                    /* OTHER  */
  YYSYMBOL_CONFIG = 512,                   /* CONFIG  */
  YYSYMBOL_LINGER = 513,                   /* LINGER  */
  YYSYMBOL_MTU = 514,                      /* MTU  */
  YYSYMBOL_REACHABLE = 515,                /* REACHABLE  */
  YYSYMBOL_RETRANS = 516,                  /* RETRANS  */
  YYSYMBOL_TIMER = 517,                    /* TIMER  */
  YYSYMBOL_CURRENT = 518,                  /* CURRENT  */
  YYSYMBOL_VALID = 519,                    /* VALID  */
  YYSYMBOL_MULT = 520,                     /* MULT  */
  YYSYMBOL_LIFETIME = 521,                 /* LIFETIME  */
  YYSYMBOL_SKIP = 522,                     /* SKIP  */
  YYSYMBOL_AUTONOMOUS = 523,               /* AUTONOMOUS  */
  YYSYMBOL_RDNSS = 524,                    /* RDNSS  */
  YYSYMBOL_DNSSL = 525,                    /* DNSSL  */
  YYSYMBOL_NS = 526,                       /* NS  */
  YYSYMBOL_TRIGGER = 527,                  /* TRIGGER  */
  YYSYMBOL_SENSITIVE = 528,                /* SENSITIVE  */
  YYSYMBOL_LOW = 529,                      /* LOW  */
  YYSYMBOL_MEDIUM = 530,                   /* MEDIUM  */
  YYSYMBOL_HIGH = 531,                     /* HIGH  */
  YYSYMBOL_PROPAGATE = 532,                /* PROPAGATE  */
  YYSYMBOL_RA_PREFERENCE = 533,            /* RA_PREFERENCE  */
  YYSYMBOL_RA_LIFETIME = 534,              /* RA_LIFETIME  */
  YYSYMBOL_CUSTOM = 535,                   /* CUSTOM  */
  YYSYMBOL_OPTION = 536,                   /* OPTION  */
  YYSYMBOL_VALUE = 537,                    /* VALUE  */
  YYSYMBOL_NG = 538,                       /* NG  */
  YYSYMBOL_RIP = 539,                      /* RIP  */
  YYSYMBOL_INFINITY = 540,                 /* INFINITY  */
  YYSYMBOL_TIMEOUT = 541,                  /* TIMEOUT  */
  YYSYMBOL_GARBAGE = 542,                  /* GARBAGE  */
  YYSYMBOL_VERSION = 543,                  /* VERSION  */
  YYSYMBOL_SPLIT = 544,                    /* SPLIT  */
  YYSYMBOL_HORIZON = 545,                  /* HORIZON  */
  YYSYMBOL_POISON = 546,                   /* POISON  */
  YYSYMBOL_REVERSE = 547,                  /* REVERSE  */
  YYSYMBOL_PLAINTEXT = 548,                /* PLAINTEXT  */
  YYSYMBOL_DEMAND = 549,                   /* DEMAND  */
  YYSYMBOL_CIRCUIT = 550,                  /* CIRCUIT  */
  YYSYMBOL_RIP_METRIC = 551,               /* RIP_METRIC  */
  YYSYMBOL_RIP_TAG = 552,                  /* RIP_TAG  */
  YYSYMBOL_REMOTE = 553,                   /* REMOTE  */
  YYSYMBOL_BIRD = 554,                     /* BIRD  */
  YYSYMBOL_PRIVATE = 555,                  /* PRIVATE  */
  YYSYMBOL_PUBLIC = 556,                   /* PUBLIC  */
  YYSYMBOL_SSH = 557,                      /* SSH  */
  YYSYMBOL_TRANSPORT = 558,                /* TRANSPORT  */
  YYSYMBOL_USER = 559,                     /* USER  */
  YYSYMBOL_EXPIRE = 560,                   /* EXPIRE  */
  YYSYMBOL_PROHIBIT = 561,                 /* PROHIBIT  */
  YYSYMBOL_BLACKHOLE = 562,                /* BLACKHOLE  */
  YYSYMBOL_UNREACHABLE = 563,              /* UNREACHABLE  */
  YYSYMBOL_TRANSIT = 564,                  /* TRANSIT  */
  YYSYMBOL_PROVIDERS = 565,                /* PROVIDERS  */
  YYSYMBOL_KERNEL = 566,                   /* KERNEL  */
  YYSYMBOL_NETLINK = 567,                  /* NETLINK  */
  YYSYMBOL_KRT_PREFSRC = 568,              /* KRT_PREFSRC  */
  YYSYMBOL_KRT_REALM = 569,                /* KRT_REALM  */
  YYSYMBOL_KRT_SCOPE = 570,                /* KRT_SCOPE  */
  YYSYMBOL_KRT_MTU = 571,                  /* KRT_MTU  */
  YYSYMBOL_KRT_WINDOW = 572,               /* KRT_WINDOW  */
  YYSYMBOL_KRT_RTT = 573,                  /* KRT_RTT  */
  YYSYMBOL_KRT_RTTVAR = 574,               /* KRT_RTTVAR  */
  YYSYMBOL_KRT_SSTHRESH = 575,             /* KRT_SSTHRESH  */
  YYSYMBOL_KRT_CWND = 576,                 /* KRT_CWND  */
  YYSYMBOL_KRT_ADVMSS = 577,               /* KRT_ADVMSS  */
  YYSYMBOL_KRT_REORDERING = 578,           /* KRT_REORDERING  */
  YYSYMBOL_KRT_HOPLIMIT = 579,             /* KRT_HOPLIMIT  */
  YYSYMBOL_KRT_INITCWND = 580,             /* KRT_INITCWND  */
  YYSYMBOL_KRT_RTO_MIN = 581,              /* KRT_RTO_MIN  */
  YYSYMBOL_KRT_INITRWND = 582,             /* KRT_INITRWND  */
  YYSYMBOL_KRT_QUICKACK = 583,             /* KRT_QUICKACK  */
  YYSYMBOL_KRT_CONGCTL = 584,              /* KRT_CONGCTL  */
  YYSYMBOL_KRT_FASTOPEN_NO_COOKIE = 585,   /* KRT_FASTOPEN_NO_COOKIE  */
  YYSYMBOL_KRT_LOCK_MTU = 586,             /* KRT_LOCK_MTU  */
  YYSYMBOL_KRT_LOCK_WINDOW = 587,          /* KRT_LOCK_WINDOW  */
  YYSYMBOL_KRT_LOCK_RTT = 588,             /* KRT_LOCK_RTT  */
  YYSYMBOL_KRT_LOCK_RTTVAR = 589,          /* KRT_LOCK_RTTVAR  */
  YYSYMBOL_KRT_LOCK_SSTHRESH = 590,        /* KRT_LOCK_SSTHRESH  */
  YYSYMBOL_KRT_LOCK_CWND = 591,            /* KRT_LOCK_CWND  */
  YYSYMBOL_KRT_LOCK_ADVMSS = 592,          /* KRT_LOCK_ADVMSS  */
  YYSYMBOL_KRT_LOCK_REORDERING = 593,      /* KRT_LOCK_REORDERING  */
  YYSYMBOL_KRT_LOCK_HOPLIMIT = 594,        /* KRT_LOCK_HOPLIMIT  */
  YYSYMBOL_KRT_LOCK_INITCWND = 595,        /* KRT_LOCK_INITCWND  */
  YYSYMBOL_KRT_LOCK_RTO_MIN = 596,         /* KRT_LOCK_RTO_MIN  */
  YYSYMBOL_KRT_LOCK_INITRWND = 597,        /* KRT_LOCK_INITRWND  */
  YYSYMBOL_KRT_LOCK_QUICKACK = 598,        /* KRT_LOCK_QUICKACK  */
  YYSYMBOL_KRT_LOCK_CONGCTL = 599,         /* KRT_LOCK_CONGCTL  */
  YYSYMBOL_KRT_LOCK_FASTOPEN_NO_COOKIE = 600, /* KRT_LOCK_FASTOPEN_NO_COOKIE  */
  YYSYMBOL_KRT_FEATURE_ECN = 601,          /* KRT_FEATURE_ECN  */
  YYSYMBOL_KRT_FEATURE_ALLFRAG = 602,      /* KRT_FEATURE_ALLFRAG  */
  YYSYMBOL_KRT_SSTRESH = 603,              /* KRT_SSTRESH  */
  YYSYMBOL_KRT_LOCK_SSTRESH = 604,         /* KRT_LOCK_SSTRESH  */
  YYSYMBOL_SYSLOG = 605,                   /* SYSLOG  */
  YYSYMBOL_STDERR = 606,                   /* STDERR  */
  YYSYMBOL_UDP = 607,                      /* UDP  */
  YYSYMBOL_CLI = 608,                      /* CLI  */
  YYSYMBOL_TRACE = 609,                    /* TRACE  */
  YYSYMBOL_INFO = 610,                     /* INFO  */
  YYSYMBOL_WARNING = 611,                  /* WARNING  */
  YYSYMBOL_AUTH = 612,                     /* AUTH  */
  YYSYMBOL_FATAL = 613,                    /* FATAL  */
  YYSYMBOL_BUG = 614,                      /* BUG  */
  YYSYMBOL_LATENCY = 615,                  /* LATENCY  */
  YYSYMBOL_WATCHDOG = 616,                 /* WATCHDOG  */
  YYSYMBOL_THREADS = 617,                  /* THREADS  */
  YYSYMBOL_CONFIGURE = 618,                /* CONFIGURE  */
  YYSYMBOL_SOFT = 619,                     /* SOFT  */
  YYSYMBOL_CONFIRM = 620,                  /* CONFIRM  */
  YYSYMBOL_UNDO = 621,                     /* UNDO  */
  YYSYMBOL_DOWN = 622,                     /* DOWN  */
  YYSYMBOL_PERSIST = 623,                  /* PERSIST  */
  YYSYMBOL_SCAN = 624,                     /* SCAN  */
  YYSYMBOL_LEARN = 625,                    /* LEARN  */
  YYSYMBOL_DEVICE = 626,                   /* DEVICE  */
  YYSYMBOL_KRT_SOURCE = 627,               /* KRT_SOURCE  */
  YYSYMBOL_KRT_METRIC = 628,               /* KRT_METRIC  */
  YYSYMBOL_YYACCEPT = 629,                 /* $accept  */
  YYSYMBOL_cli_cmd = 630,                  /* cli_cmd  */
  YYSYMBOL_cmd_QUIT = 631,                 /* cmd_QUIT  */
  YYSYMBOL_cmd_EXIT = 632,                 /* cmd_EXIT  */
  YYSYMBOL_cmd_HELP = 633,                 /* cmd_HELP  */
  YYSYMBOL_config = 634,                   /* config  */
  YYSYMBOL_conf_entries = 635,             /* conf_entries  */
  YYSYMBOL_conf = 636,                     /* conf  */
  YYSYMBOL_definition = 637,               /* definition  */
  YYSYMBOL_conf_expr = 638,                /* conf_expr  */
  YYSYMBOL_symbol = 639,                   /* symbol  */
  YYSYMBOL_symbol_known = 640,             /* symbol_known  */
  YYSYMBOL_expr = 641,                     /* expr  */
  YYSYMBOL_expr_us = 642,                  /* expr_us  */
  YYSYMBOL_bool = 643,                     /* bool  */
  YYSYMBOL_ipa = 644,                      /* ipa  */
  YYSYMBOL_ipa_scope = 645,                /* ipa_scope  */
  YYSYMBOL_pxlen4 = 646,                   /* pxlen4  */
  YYSYMBOL_net_ip4_ = 647,                 /* net_ip4_  */
  YYSYMBOL_net_ip6_ = 648,                 /* net_ip6_  */
  YYSYMBOL_net_ip6_sadr_ = 649,            /* net_ip6_sadr_  */
  YYSYMBOL_net_vpn4_ = 650,                /* net_vpn4_  */
  YYSYMBOL_net_vpn6_ = 651,                /* net_vpn6_  */
  YYSYMBOL_net_roa4_ = 652,                /* net_roa4_  */
  YYSYMBOL_net_roa6_ = 653,                /* net_roa6_  */
  YYSYMBOL_net_mpls_ = 654,                /* net_mpls_  */
  YYSYMBOL_net_aspa_ = 655,                /* net_aspa_  */
  YYSYMBOL_net_ip_ = 656,                  /* net_ip_  */
  YYSYMBOL_net_vpn_ = 657,                 /* net_vpn_  */
  YYSYMBOL_net_roa_ = 658,                 /* net_roa_  */
  YYSYMBOL_net_ = 659,                     /* net_  */
  YYSYMBOL_net_ip4 = 660,                  /* net_ip4  */
  YYSYMBOL_net_ip6 = 661,                  /* net_ip6  */
  YYSYMBOL_net_ip = 662,                   /* net_ip  */
  YYSYMBOL_net_any = 663,                  /* net_any  */
  YYSYMBOL_label_stack_start = 664,        /* label_stack_start  */
  YYSYMBOL_label_stack = 665,              /* label_stack  */
  YYSYMBOL_text = 666,                     /* text  */
  YYSYMBOL_opttext = 667,                  /* opttext  */
  YYSYMBOL_time = 668,                     /* time  */
  YYSYMBOL_bytestring = 669,               /* bytestring  */
  YYSYMBOL_bytestring_expr = 670,          /* bytestring_expr  */
  YYSYMBOL_idval = 671,                    /* idval  */
  YYSYMBOL_net_or_ipa = 672,               /* net_or_ipa  */
  YYSYMBOL_text_or_ipa = 673,              /* text_or_ipa  */
  YYSYMBOL_bytestring_or_text = 674,       /* bytestring_or_text  */
  YYSYMBOL_flow_num_op = 675,              /* flow_num_op  */
  YYSYMBOL_flow_logic_op = 676,            /* flow_logic_op  */
  YYSYMBOL_flow_num_type_ = 677,           /* flow_num_type_  */
  YYSYMBOL_flow_num_type = 678,            /* flow_num_type  */
  YYSYMBOL_flow_flag_type = 679,           /* flow_flag_type  */
  YYSYMBOL_flow_frag_type = 680,           /* flow_frag_type  */
  YYSYMBOL_flow_srcdst = 681,              /* flow_srcdst  */
  YYSYMBOL_flow_num_opts = 682,            /* flow_num_opts  */
  YYSYMBOL_flow_num_opt_ext_expr = 683,    /* flow_num_opt_ext_expr  */
  YYSYMBOL_flow_num_opt_ext = 684,         /* flow_num_opt_ext  */
  YYSYMBOL_flow_bmk_opts = 685,            /* flow_bmk_opts  */
  YYSYMBOL_flow_neg = 686,                 /* flow_neg  */
  YYSYMBOL_flow_frag_val = 687,            /* flow_frag_val  */
  YYSYMBOL_flow_frag_opts = 688,           /* flow_frag_opts  */
  YYSYMBOL_flow4_item = 689,               /* flow4_item  */
  YYSYMBOL_flow6_item = 690,               /* flow6_item  */
  YYSYMBOL_flow4_opts = 691,               /* flow4_opts  */
  YYSYMBOL_flow6_opts = 692,               /* flow6_opts  */
  YYSYMBOL_flow_builder_init = 693,        /* flow_builder_init  */
  YYSYMBOL_flow_builder_set_ipv4 = 694,    /* flow_builder_set_ipv4  */
  YYSYMBOL_flow_builder_set_ipv6 = 695,    /* flow_builder_set_ipv6  */
  YYSYMBOL_net_flow4_ = 696,               /* net_flow4_  */
  YYSYMBOL_net_flow6_ = 697,               /* net_flow6_  */
  YYSYMBOL_net_flow_ = 698,                /* net_flow_  */
  YYSYMBOL_KEYWORD = 699,                  /* KEYWORD  */
  YYSYMBOL_enum_type = 700,                /* enum_type  */
  YYSYMBOL_filter_def = 701,               /* filter_def  */
  YYSYMBOL_702_1 = 702,                    /* $@1  */
  YYSYMBOL_filter_eval = 703,              /* filter_eval  */
  YYSYMBOL_custom_attr = 704,              /* custom_attr  */
  YYSYMBOL_bt_test_suite = 705,            /* bt_test_suite  */
  YYSYMBOL_bt_test_same = 706,             /* bt_test_same  */
  YYSYMBOL_type = 707,                     /* type  */
  YYSYMBOL_function_argsn = 708,           /* function_argsn  */
  YYSYMBOL_function_args = 709,            /* function_args  */
  YYSYMBOL_function_vars = 710,            /* function_vars  */
  YYSYMBOL_function_type = 711,            /* function_type  */
  YYSYMBOL_filter_body = 712,              /* filter_body  */
  YYSYMBOL_filter = 713,                   /* filter  */
  YYSYMBOL_714_2 = 714,                    /* $@2  */
  YYSYMBOL_where_filter = 715,             /* where_filter  */
  YYSYMBOL_function_body = 716,            /* function_body  */
  YYSYMBOL_function_def = 717,             /* function_def  */
  YYSYMBOL_718_3 = 718,                    /* $@3  */
  YYSYMBOL_719_4 = 719,                    /* $@4  */
  YYSYMBOL_cmds = 720,                     /* cmds  */
  YYSYMBOL_cmds_scoped = 721,              /* cmds_scoped  */
  YYSYMBOL_722_5 = 722,                    /* $@5  */
  YYSYMBOL_cmd_var = 723,                  /* cmd_var  */
  YYSYMBOL_cmd_prep = 724,                 /* cmd_prep  */
  YYSYMBOL_cmds_int = 725,                 /* cmds_int  */
  YYSYMBOL_fipa = 726,                     /* fipa  */
  YYSYMBOL_set_atom0 = 727,                /* set_atom0  */
  YYSYMBOL_set_atom = 728,                 /* set_atom  */
  YYSYMBOL_switch_atom = 729,              /* switch_atom  */
  YYSYMBOL_cnum = 730,                     /* cnum  */
  YYSYMBOL_pair_item = 731,                /* pair_item  */
  YYSYMBOL_ec_kind = 732,                  /* ec_kind  */
  YYSYMBOL_ec_item = 733,                  /* ec_item  */
  YYSYMBOL_lc_item = 734,                  /* lc_item  */
  YYSYMBOL_set_item = 735,                 /* set_item  */
  YYSYMBOL_switch_item = 736,              /* switch_item  */
  YYSYMBOL_ec_items = 737,                 /* ec_items  */
  YYSYMBOL_set_items = 738,                /* set_items  */
  YYSYMBOL_switch_items = 739,             /* switch_items  */
  YYSYMBOL_fprefix = 740,                  /* fprefix  */
  YYSYMBOL_fprefix_set = 741,              /* fprefix_set  */
  YYSYMBOL_switch_body = 742,              /* switch_body  */
  YYSYMBOL_bgp_path_expr = 743,            /* bgp_path_expr  */
  YYSYMBOL_bgp_path = 744,                 /* bgp_path  */
  YYSYMBOL_bgp_path_tail = 745,            /* bgp_path_tail  */
  YYSYMBOL_constant = 746,                 /* constant  */
  YYSYMBOL_constructor = 747,              /* constructor  */
  YYSYMBOL_var_list_r = 748,               /* var_list_r  */
  YYSYMBOL_var_list = 749,                 /* var_list  */
  YYSYMBOL_function_call = 750,            /* function_call  */
  YYSYMBOL_symbol_value = 751,             /* symbol_value  */
  YYSYMBOL_static_attr = 752,              /* static_attr  */
  YYSYMBOL_term_dot_method = 753,          /* term_dot_method  */
  YYSYMBOL_754_6 = 754,                    /* $@6  */
  YYSYMBOL_method_name_cont = 755,         /* method_name_cont  */
  YYSYMBOL_756_7 = 756,                    /* $@7  */
  YYSYMBOL_term = 757,                     /* term  */
  YYSYMBOL_term_bs = 758,                  /* term_bs  */
  YYSYMBOL_break_command = 759,            /* break_command  */
  YYSYMBOL_var = 760,                      /* var  */
  YYSYMBOL_for_var = 761,                  /* for_var  */
  YYSYMBOL_cmd = 762,                      /* cmd  */
  YYSYMBOL_763_8 = 763,                    /* $@8  */
  YYSYMBOL_764_9 = 764,                    /* $@9  */
  YYSYMBOL_765_10 = 765,                   /* $@10  */
  YYSYMBOL_766_11 = 766,                   /* $@11  */
  YYSYMBOL_get_cf_position = 767,          /* get_cf_position  */
  YYSYMBOL_lvalue = 768,                   /* lvalue  */
  YYSYMBOL_rtrid = 769,                    /* rtrid  */
  YYSYMBOL_hostname_override = 770,        /* hostname_override  */
  YYSYMBOL_gr_opts = 771,                  /* gr_opts  */
  YYSYMBOL_net_type_base = 772,            /* net_type_base  */
  YYSYMBOL_net_type = 773,                 /* net_type  */
  YYSYMBOL_table = 774,                    /* table  */
  YYSYMBOL_table_start = 775,              /* table_start  */
  YYSYMBOL_table_sorted = 776,             /* table_sorted  */
  YYSYMBOL_table_opt = 777,                /* table_opt  */
  YYSYMBOL_table_opts = 778,               /* table_opts  */
  YYSYMBOL_table_opt_list = 779,           /* table_opt_list  */
  YYSYMBOL_proto_start = 780,              /* proto_start  */
  YYSYMBOL_proto_name = 781,               /* proto_name  */
  YYSYMBOL_proto_item = 782,               /* proto_item  */
  YYSYMBOL_channel_start = 783,            /* channel_start  */
  YYSYMBOL_channel_item_ = 784,            /* channel_item_  */
  YYSYMBOL_channel_item = 785,             /* channel_item  */
  YYSYMBOL_channel_opts = 786,             /* channel_opts  */
  YYSYMBOL_channel_opt_list = 787,         /* channel_opt_list  */
  YYSYMBOL_channel_end = 788,              /* channel_end  */
  YYSYMBOL_proto_channel = 789,            /* proto_channel  */
  YYSYMBOL_rtable = 790,                   /* rtable  */
  YYSYMBOL_imexport = 791,                 /* imexport  */
  YYSYMBOL_limit_action = 792,             /* limit_action  */
  YYSYMBOL_limit_spec = 793,               /* limit_spec  */
  YYSYMBOL_debug_default = 794,            /* debug_default  */
  YYSYMBOL_timeformat_base = 795,          /* timeformat_base  */
  YYSYMBOL_timeformat_which = 796,         /* timeformat_which  */
  YYSYMBOL_timeformat_spec = 797,          /* timeformat_spec  */
  YYSYMBOL_iface_patt_node_init = 798,     /* iface_patt_node_init  */
  YYSYMBOL_iface_patt_node_body = 799,     /* iface_patt_node_body  */
  YYSYMBOL_iface_negate = 800,             /* iface_negate  */
  YYSYMBOL_iface_patt_node = 801,          /* iface_patt_node  */
  YYSYMBOL_iface_patt_list = 802,          /* iface_patt_list  */
  YYSYMBOL_iface_patt_list_nopx = 803,     /* iface_patt_list_nopx  */
  YYSYMBOL_iface_patt_init = 804,          /* iface_patt_init  */
  YYSYMBOL_iface_patt = 805,               /* iface_patt  */
  YYSYMBOL_tos = 806,                      /* tos  */
  YYSYMBOL_proto = 807,                    /* proto  */
  YYSYMBOL_dev_proto_start = 808,          /* dev_proto_start  */
  YYSYMBOL_dev_proto = 809,                /* dev_proto  */
  YYSYMBOL_dev_iface_init = 810,           /* dev_iface_init  */
  YYSYMBOL_dev_iface_patt = 811,           /* dev_iface_patt  */
  YYSYMBOL_debug_mask = 812,               /* debug_mask  */
  YYSYMBOL_debug_list = 813,               /* debug_list  */
  YYSYMBOL_debug_flag = 814,               /* debug_flag  */
  YYSYMBOL_mrtdump_mask = 815,             /* mrtdump_mask  */
  YYSYMBOL_mrtdump_list = 816,             /* mrtdump_list  */
  YYSYMBOL_mrtdump_flag = 817,             /* mrtdump_flag  */
  YYSYMBOL_password_list = 818,            /* password_list  */
  YYSYMBOL_password_list_body = 819,       /* password_list_body  */
  YYSYMBOL_password_items = 820,           /* password_items  */
  YYSYMBOL_password_item = 821,            /* password_item  */
  YYSYMBOL_pass_key = 822,                 /* pass_key  */
  YYSYMBOL_password_item_begin = 823,      /* password_item_begin  */
  YYSYMBOL_password_item_params = 824,     /* password_item_params  */
  YYSYMBOL_password_algorithm = 825,       /* password_algorithm  */
  YYSYMBOL_password_item_end = 826,        /* password_item_end  */
  YYSYMBOL_bfd_opts = 827,                 /* bfd_opts  */
  YYSYMBOL_cmd_SHOW_STATUS = 828,          /* cmd_SHOW_STATUS  */
  YYSYMBOL_cmd_SHOW_MEMORY = 829,          /* cmd_SHOW_MEMORY  */
  YYSYMBOL_cmd_SHOW_PROTOCOLS = 830,       /* cmd_SHOW_PROTOCOLS  */
  YYSYMBOL_cmd_SHOW_PROTOCOLS_ALL = 831,   /* cmd_SHOW_PROTOCOLS_ALL  */
  YYSYMBOL_optproto = 832,                 /* optproto  */
  YYSYMBOL_cmd_SHOW_INTERFACES = 833,      /* cmd_SHOW_INTERFACES  */
  YYSYMBOL_cmd_SHOW_INTERFACES_SUMMARY = 834, /* cmd_SHOW_INTERFACES_SUMMARY  */
  YYSYMBOL_cmd_SHOW_ROUTE = 835,           /* cmd_SHOW_ROUTE  */
  YYSYMBOL_r_args = 836,                   /* r_args  */
  YYSYMBOL_r_args_for = 837,               /* r_args_for  */
  YYSYMBOL_r_args_for_val = 838,           /* r_args_for_val  */
  YYSYMBOL_export_mode = 839,              /* export_mode  */
  YYSYMBOL_channel_sym = 840,              /* channel_sym  */
  YYSYMBOL_channel_arg = 841,              /* channel_arg  */
  YYSYMBOL_cmd_SHOW_SYMBOLS = 842,         /* cmd_SHOW_SYMBOLS  */
  YYSYMBOL_sym_args = 843,                 /* sym_args  */
  YYSYMBOL_cmd_DUMP_RESOURCES = 844,       /* cmd_DUMP_RESOURCES  */
  YYSYMBOL_cmd_DUMP_SOCKETS = 845,         /* cmd_DUMP_SOCKETS  */
  YYSYMBOL_cmd_DUMP_AO_KEYS = 846,         /* cmd_DUMP_AO_KEYS  */
  YYSYMBOL_cmd_DUMP_EVENTS = 847,          /* cmd_DUMP_EVENTS  */
  YYSYMBOL_cmd_DUMP_INTERFACES = 848,      /* cmd_DUMP_INTERFACES  */
  YYSYMBOL_cmd_DUMP_NEIGHBORS = 849,       /* cmd_DUMP_NEIGHBORS  */
  YYSYMBOL_cmd_DUMP_ATTRIBUTES = 850,      /* cmd_DUMP_ATTRIBUTES  */
  YYSYMBOL_cmd_DUMP_ROUTES = 851,          /* cmd_DUMP_ROUTES  */
  YYSYMBOL_cmd_DUMP_PROTOCOLS = 852,       /* cmd_DUMP_PROTOCOLS  */
  YYSYMBOL_cmd_DUMP_FILTER_ALL = 853,      /* cmd_DUMP_FILTER_ALL  */
  YYSYMBOL_cmd_EVAL = 854,                 /* cmd_EVAL  */
  YYSYMBOL_cmd_ECHO = 855,                 /* cmd_ECHO  */
  YYSYMBOL_echo_mask = 856,                /* echo_mask  */
  YYSYMBOL_echo_size = 857,                /* echo_size  */
  YYSYMBOL_cmd_DISABLE = 858,              /* cmd_DISABLE  */
  YYSYMBOL_cmd_ENABLE = 859,               /* cmd_ENABLE  */
  YYSYMBOL_cmd_RESTART = 860,              /* cmd_RESTART  */
  YYSYMBOL_cmd_RELOAD = 861,               /* cmd_RELOAD  */
  YYSYMBOL_cmd_RELOAD_IN = 862,            /* cmd_RELOAD_IN  */
  YYSYMBOL_cmd_RELOAD_OUT = 863,           /* cmd_RELOAD_OUT  */
  YYSYMBOL_cmd_DEBUG = 864,                /* cmd_DEBUG  */
  YYSYMBOL_debug_args = 865,               /* debug_args  */
  YYSYMBOL_cmd_MRTDUMP = 866,              /* cmd_MRTDUMP  */
  YYSYMBOL_cmd_RESTRICT = 867,             /* cmd_RESTRICT  */
  YYSYMBOL_cmd_TIMEFORMAT = 868,           /* cmd_TIMEFORMAT  */
  YYSYMBOL_proto_patt = 869,               /* proto_patt  */
  YYSYMBOL_proto_patt2 = 870,              /* proto_patt2  */
  YYSYMBOL_dynamic_attr = 871,             /* dynamic_attr  */
  YYSYMBOL_mpls_domain = 872,              /* mpls_domain  */
  YYSYMBOL_mpls_domain_start = 873,        /* mpls_domain_start  */
  YYSYMBOL_mpls_domain_opt = 874,          /* mpls_domain_opt  */
  YYSYMBOL_mpls_domain_opts = 875,         /* mpls_domain_opts  */
  YYSYMBOL_mpls_domain_opt_list = 876,     /* mpls_domain_opt_list  */
  YYSYMBOL_mpls_domain_end = 877,          /* mpls_domain_end  */
  YYSYMBOL_mpls_range = 878,               /* mpls_range  */
  YYSYMBOL_mpls_range_start = 879,         /* mpls_range_start  */
  YYSYMBOL_mpls_range_opt = 880,           /* mpls_range_opt  */
  YYSYMBOL_mpls_range_opts = 881,          /* mpls_range_opts  */
  YYSYMBOL_mpls_range_opt_list = 882,      /* mpls_range_opt_list  */
  YYSYMBOL_mpls_range_end = 883,           /* mpls_range_end  */
  YYSYMBOL_mpls_channel = 884,             /* mpls_channel  */
  YYSYMBOL_mpls_channel_start = 885,       /* mpls_channel_start  */
  YYSYMBOL_mpls_label_policy = 886,        /* mpls_label_policy  */
  YYSYMBOL_mpls_channel_opt = 887,         /* mpls_channel_opt  */
  YYSYMBOL_mpls_channel_opts = 888,        /* mpls_channel_opts  */
  YYSYMBOL_mpls_channel_opt_list = 889,    /* mpls_channel_opt_list  */
  YYSYMBOL_mpls_channel_end = 890,         /* mpls_channel_end  */
  YYSYMBOL_891_12 = 891,                   /* $@12  */
  YYSYMBOL_show_mpls_ranges_args = 892,    /* show_mpls_ranges_args  */
  YYSYMBOL_cmd_SHOW_MPLS_RANGES = 893,     /* cmd_SHOW_MPLS_RANGES  */
  YYSYMBOL_aggregator_proto_start = 894,   /* aggregator_proto_start  */
  YYSYMBOL_aggregator_proto_item = 895,    /* aggregator_proto_item  */
  YYSYMBOL_896_13 = 896,                   /* $@13  */
  YYSYMBOL_aggregator_proto_opts = 897,    /* aggregator_proto_opts  */
  YYSYMBOL_aggregator_proto = 898,         /* aggregator_proto  */
  YYSYMBOL_aggr_list = 899,                /* aggr_list  */
  YYSYMBOL_aggr_item = 900,                /* aggr_item  */
  YYSYMBOL_babel_proto_start = 901,        /* babel_proto_start  */
  YYSYMBOL_babel_proto_item = 902,         /* babel_proto_item  */
  YYSYMBOL_babel_proto_opts = 903,         /* babel_proto_opts  */
  YYSYMBOL_babel_proto = 904,              /* babel_proto  */
  YYSYMBOL_babel_iface_start = 905,        /* babel_iface_start  */
  YYSYMBOL_babel_iface_finish = 906,       /* babel_iface_finish  */
  YYSYMBOL_babel_iface_item = 907,         /* babel_iface_item  */
  YYSYMBOL_babel_iface_opts = 908,         /* babel_iface_opts  */
  YYSYMBOL_babel_iface_opt_list = 909,     /* babel_iface_opt_list  */
  YYSYMBOL_babel_iface = 910,              /* babel_iface  */
  YYSYMBOL_cmd_SHOW_BABEL_INTERFACES = 911, /* cmd_SHOW_BABEL_INTERFACES  */
  YYSYMBOL_cmd_SHOW_BABEL_NEIGHBORS = 912, /* cmd_SHOW_BABEL_NEIGHBORS  */
  YYSYMBOL_cmd_SHOW_BABEL_ENTRIES = 913,   /* cmd_SHOW_BABEL_ENTRIES  */
  YYSYMBOL_cmd_SHOW_BABEL_ROUTES = 914,    /* cmd_SHOW_BABEL_ROUTES  */
  YYSYMBOL_bfd_proto_start = 915,          /* bfd_proto_start  */
  YYSYMBOL_bfd_proto_item = 916,           /* bfd_proto_item  */
  YYSYMBOL_bfd_proto_opts = 917,           /* bfd_proto_opts  */
  YYSYMBOL_bfd_proto = 918,                /* bfd_proto  */
  YYSYMBOL_bfd_accept_item = 919,          /* bfd_accept_item  */
  YYSYMBOL_bfd_accept = 920,               /* bfd_accept  */
  YYSYMBOL_bfd_iface_start = 921,          /* bfd_iface_start  */
  YYSYMBOL_bfd_iface_finish = 922,         /* bfd_iface_finish  */
  YYSYMBOL_bfd_iface_item = 923,           /* bfd_iface_item  */
  YYSYMBOL_bfd_auth_type = 924,            /* bfd_auth_type  */
  YYSYMBOL_bfd_iface_opts = 925,           /* bfd_iface_opts  */
  YYSYMBOL_bfd_iface_opt_list = 926,       /* bfd_iface_opt_list  */
  YYSYMBOL_bfd_iface = 927,                /* bfd_iface  */
  YYSYMBOL_bfd_multihop = 928,             /* bfd_multihop  */
  YYSYMBOL_bfd_neigh_iface = 929,          /* bfd_neigh_iface  */
  YYSYMBOL_bfd_neigh_local = 930,          /* bfd_neigh_local  */
  YYSYMBOL_bfd_neigh_multihop = 931,       /* bfd_neigh_multihop  */
  YYSYMBOL_bfd_neighbor = 932,             /* bfd_neighbor  */
  YYSYMBOL_bfd_item = 933,                 /* bfd_item  */
  YYSYMBOL_bfd_items = 934,                /* bfd_items  */
  YYSYMBOL_bfd_opts_start = 935,           /* bfd_opts_start  */
  YYSYMBOL_bfd_opts_end = 936,             /* bfd_opts_end  */
  YYSYMBOL_cmd_SHOW_BFD_SESSIONS = 937,    /* cmd_SHOW_BFD_SESSIONS  */
  YYSYMBOL_bfd_show_sessions_args = 938,   /* bfd_show_sessions_args  */
  YYSYMBOL_bgp_proto_start = 939,          /* bgp_proto_start  */
  YYSYMBOL_bgp_loc_opts = 940,             /* bgp_loc_opts  */
  YYSYMBOL_bgp_nbr_opts = 941,             /* bgp_nbr_opts  */
  YYSYMBOL_bgp_cease_mask = 942,           /* bgp_cease_mask  */
  YYSYMBOL_bgp_cease_list = 943,           /* bgp_cease_list  */
  YYSYMBOL_bgp_cease_flag = 944,           /* bgp_cease_flag  */
  YYSYMBOL_bgp_auth_type = 945,            /* bgp_auth_type  */
  YYSYMBOL_bgp_role_name = 946,            /* bgp_role_name  */
  YYSYMBOL_bgp_proto = 947,                /* bgp_proto  */
  YYSYMBOL_948_14 = 948,                   /* $@14  */
  YYSYMBOL_949_15 = 949,                   /* $@15  */
  YYSYMBOL_bgp_afi = 950,                  /* bgp_afi  */
  YYSYMBOL_tcp_ao_key_start = 951,         /* tcp_ao_key_start  */
  YYSYMBOL_tcp_ao_key_opt = 952,           /* tcp_ao_key_opt  */
  YYSYMBOL_tcp_ao_algorithm = 953,         /* tcp_ao_algorithm  */
  YYSYMBOL_tcp_ao_key_opts = 954,          /* tcp_ao_key_opts  */
  YYSYMBOL_tcp_ao_key_end = 955,           /* tcp_ao_key_end  */
  YYSYMBOL_tcp_ao_key = 956,               /* tcp_ao_key  */
  YYSYMBOL_tcp_ao_keys = 957,              /* tcp_ao_keys  */
  YYSYMBOL_tcp_ao_key_list = 958,          /* tcp_ao_key_list  */
  YYSYMBOL_959_16 = 959,                   /* $@16  */
  YYSYMBOL_tcp_ao_end = 960,               /* tcp_ao_end  */
  YYSYMBOL_bgp_channel_start = 961,        /* bgp_channel_start  */
  YYSYMBOL_bgp_nh = 962,                   /* bgp_nh  */
  YYSYMBOL_bgp_llnh = 963,                 /* bgp_llnh  */
  YYSYMBOL_bgp_lladdr = 964,               /* bgp_lladdr  */
  YYSYMBOL_bgp_channel_item = 965,         /* bgp_channel_item  */
  YYSYMBOL_bgp_channel_opts = 966,         /* bgp_channel_opts  */
  YYSYMBOL_bgp_channel_opt_list = 967,     /* bgp_channel_opt_list  */
  YYSYMBOL_bgp_channel_end = 968,          /* bgp_channel_end  */
  YYSYMBOL_bgp_proto_channel = 969,        /* bgp_proto_channel  */
  YYSYMBOL_l3vpn_channel_start = 970,      /* l3vpn_channel_start  */
  YYSYMBOL_l3vpn_channel = 971,            /* l3vpn_channel  */
  YYSYMBOL_l3vpn_proto_start = 972,        /* l3vpn_proto_start  */
  YYSYMBOL_l3vpn_proto_item = 973,         /* l3vpn_proto_item  */
  YYSYMBOL_l3vpn_proto_opts = 974,         /* l3vpn_proto_opts  */
  YYSYMBOL_l3vpn_proto = 975,              /* l3vpn_proto  */
  YYSYMBOL_l3vpn_targets = 976,            /* l3vpn_targets  */
  YYSYMBOL_mrt_proto_start = 977,          /* mrt_proto_start  */
  YYSYMBOL_mrt_proto_item = 978,           /* mrt_proto_item  */
  YYSYMBOL_mrt_proto_opts = 979,           /* mrt_proto_opts  */
  YYSYMBOL_mrt_proto = 980,                /* mrt_proto  */
  YYSYMBOL_cmd_MRT_DUMP = 981,             /* cmd_MRT_DUMP  */
  YYSYMBOL_mrt_dump_args = 982,            /* mrt_dump_args  */
  YYSYMBOL_ospf_variant = 983,             /* ospf_variant  */
  YYSYMBOL_ospf_proto_start = 984,         /* ospf_proto_start  */
  YYSYMBOL_ospf_proto = 985,               /* ospf_proto  */
  YYSYMBOL_ospf_af_mc = 986,               /* ospf_af_mc  */
  YYSYMBOL_ospf_channel_start = 987,       /* ospf_channel_start  */
  YYSYMBOL_ospf_channel = 988,             /* ospf_channel  */
  YYSYMBOL_ospf_proto_item = 989,          /* ospf_proto_item  */
  YYSYMBOL_ospf_area_start = 990,          /* ospf_area_start  */
  YYSYMBOL_ospf_area = 991,                /* ospf_area  */
  YYSYMBOL_ospf_area_opts = 992,           /* ospf_area_opts  */
  YYSYMBOL_ospf_area_item = 993,           /* ospf_area_item  */
  YYSYMBOL_994_17 = 994,                   /* $@17  */
  YYSYMBOL_995_18 = 995,                   /* $@18  */
  YYSYMBOL_ospf_stubnet = 996,             /* ospf_stubnet  */
  YYSYMBOL_ospf_stubnet_start = 997,       /* ospf_stubnet_start  */
  YYSYMBOL_ospf_stubnet_opts = 998,        /* ospf_stubnet_opts  */
  YYSYMBOL_ospf_stubnet_item = 999,        /* ospf_stubnet_item  */
  YYSYMBOL_ospf_vlink = 1000,              /* ospf_vlink  */
  YYSYMBOL_ospf_vlink_opts = 1001,         /* ospf_vlink_opts  */
  YYSYMBOL_ospf_vlink_item = 1002,         /* ospf_vlink_item  */
  YYSYMBOL_ospf_vlink_start = 1003,        /* ospf_vlink_start  */
  YYSYMBOL_ospf_iface_item = 1004,         /* ospf_iface_item  */
  YYSYMBOL_pref_list = 1005,               /* pref_list  */
  YYSYMBOL_pref_item = 1006,               /* pref_item  */
  YYSYMBOL_pref_base = 1007,               /* pref_base  */
  YYSYMBOL_pref_opt = 1008,                /* pref_opt  */
  YYSYMBOL_nbma_list = 1009,               /* nbma_list  */
  YYSYMBOL_nbma_eligible = 1010,           /* nbma_eligible  */
  YYSYMBOL_nbma_item = 1011,               /* nbma_item  */
  YYSYMBOL_ospf_iface_start = 1012,        /* ospf_iface_start  */
  YYSYMBOL_ospf_instance_id = 1013,        /* ospf_instance_id  */
  YYSYMBOL_ospf_iface_patt_list = 1014,    /* ospf_iface_patt_list  */
  YYSYMBOL_1015_19 = 1015,                 /* $@19  */
  YYSYMBOL_ospf_iface_opts = 1016,         /* ospf_iface_opts  */
  YYSYMBOL_ospf_iface_opt_list = 1017,     /* ospf_iface_opt_list  */
  YYSYMBOL_ospf_iface = 1018,              /* ospf_iface  */
  YYSYMBOL_cmd_SHOW_OSPF = 1019,           /* cmd_SHOW_OSPF  */
  YYSYMBOL_cmd_SHOW_OSPF_NEIGHBORS = 1020, /* cmd_SHOW_OSPF_NEIGHBORS  */
  YYSYMBOL_cmd_SHOW_OSPF_INTERFACE = 1021, /* cmd_SHOW_OSPF_INTERFACE  */
  YYSYMBOL_cmd_SHOW_OSPF_TOPOLOGY = 1022,  /* cmd_SHOW_OSPF_TOPOLOGY  */
  YYSYMBOL_cmd_SHOW_OSPF_TOPOLOGY_ALL = 1023, /* cmd_SHOW_OSPF_TOPOLOGY_ALL  */
  YYSYMBOL_cmd_SHOW_OSPF_STATE = 1024,     /* cmd_SHOW_OSPF_STATE  */
  YYSYMBOL_cmd_SHOW_OSPF_STATE_ALL = 1025, /* cmd_SHOW_OSPF_STATE_ALL  */
  YYSYMBOL_cmd_SHOW_OSPF_LSADB = 1026,     /* cmd_SHOW_OSPF_LSADB  */
  YYSYMBOL_lsadb_args = 1027,              /* lsadb_args  */
  YYSYMBOL_perf_proto_start = 1028,        /* perf_proto_start  */
  YYSYMBOL_perf_proto = 1029,              /* perf_proto  */
  YYSYMBOL_perf_proto_item = 1030,         /* perf_proto_item  */
  YYSYMBOL_pipe_proto_start = 1031,        /* pipe_proto_start  */
  YYSYMBOL_1032_20 = 1032,                 /* $@20  */
  YYSYMBOL_pipe_proto = 1033,              /* pipe_proto  */
  YYSYMBOL_radv_proto_start = 1034,        /* radv_proto_start  */
  YYSYMBOL_radv_proto_item = 1035,         /* radv_proto_item  */
  YYSYMBOL_1036_21 = 1036,                 /* $@21  */
  YYSYMBOL_1037_22 = 1037,                 /* $@22  */
  YYSYMBOL_radv_proto_opts = 1038,         /* radv_proto_opts  */
  YYSYMBOL_radv_proto = 1039,              /* radv_proto  */
  YYSYMBOL_radv_iface_start = 1040,        /* radv_iface_start  */
  YYSYMBOL_radv_iface_item = 1041,         /* radv_iface_item  */
  YYSYMBOL_1042_23 = 1042,                 /* $@23  */
  YYSYMBOL_1043_24 = 1043,                 /* $@24  */
  YYSYMBOL_radv_preference = 1044,         /* radv_preference  */
  YYSYMBOL_radv_iface_finish = 1045,       /* radv_iface_finish  */
  YYSYMBOL_radv_iface_opts = 1046,         /* radv_iface_opts  */
  YYSYMBOL_radv_iface_opt_list = 1047,     /* radv_iface_opt_list  */
  YYSYMBOL_radv_iface = 1048,              /* radv_iface  */
  YYSYMBOL_radv_prefix_start = 1049,       /* radv_prefix_start  */
  YYSYMBOL_radv_prefix_item = 1050,        /* radv_prefix_item  */
  YYSYMBOL_radv_prefix_finish = 1051,      /* radv_prefix_finish  */
  YYSYMBOL_radv_prefix_opts = 1052,        /* radv_prefix_opts  */
  YYSYMBOL_radv_prefix_opt_list = 1053,    /* radv_prefix_opt_list  */
  YYSYMBOL_radv_prefix = 1054,             /* radv_prefix  */
  YYSYMBOL_radv_rdnss_node = 1055,         /* radv_rdnss_node  */
  YYSYMBOL_radv_rdnss_start = 1056,        /* radv_rdnss_start  */
  YYSYMBOL_radv_rdnss_item = 1057,         /* radv_rdnss_item  */
  YYSYMBOL_radv_rdnss_finish = 1058,       /* radv_rdnss_finish  */
  YYSYMBOL_radv_rdnss_opts = 1059,         /* radv_rdnss_opts  */
  YYSYMBOL_radv_rdnss = 1060,              /* radv_rdnss  */
  YYSYMBOL_radv_dnssl_node = 1061,         /* radv_dnssl_node  */
  YYSYMBOL_radv_dnssl_start = 1062,        /* radv_dnssl_start  */
  YYSYMBOL_radv_dnssl_item = 1063,         /* radv_dnssl_item  */
  YYSYMBOL_radv_dnssl_finish = 1064,       /* radv_dnssl_finish  */
  YYSYMBOL_radv_dnssl_opts = 1065,         /* radv_dnssl_opts  */
  YYSYMBOL_radv_dnssl = 1066,              /* radv_dnssl  */
  YYSYMBOL_radv_mult = 1067,               /* radv_mult  */
  YYSYMBOL_radv_sensitive = 1068,          /* radv_sensitive  */
  YYSYMBOL_rip_variant = 1069,             /* rip_variant  */
  YYSYMBOL_rip_proto_start = 1070,         /* rip_proto_start  */
  YYSYMBOL_rip_proto_item = 1071,          /* rip_proto_item  */
  YYSYMBOL_rip_proto_opts = 1072,          /* rip_proto_opts  */
  YYSYMBOL_rip_proto = 1073,               /* rip_proto  */
  YYSYMBOL_rip_iface_start = 1074,         /* rip_iface_start  */
  YYSYMBOL_rip_iface_finish = 1075,        /* rip_iface_finish  */
  YYSYMBOL_rip_iface_item = 1076,          /* rip_iface_item  */
  YYSYMBOL_rip_auth = 1077,                /* rip_auth  */
  YYSYMBOL_rip_iface_opts = 1078,          /* rip_iface_opts  */
  YYSYMBOL_rip_iface_opt_list = 1079,      /* rip_iface_opt_list  */
  YYSYMBOL_rip_iface = 1080,               /* rip_iface  */
  YYSYMBOL_cmd_SHOW_RIP_INTERFACES = 1081, /* cmd_SHOW_RIP_INTERFACES  */
  YYSYMBOL_cmd_SHOW_RIP_NEIGHBORS = 1082,  /* cmd_SHOW_RIP_NEIGHBORS  */
  YYSYMBOL_rpki_proto_start = 1083,        /* rpki_proto_start  */
  YYSYMBOL_rpki_proto = 1084,              /* rpki_proto  */
  YYSYMBOL_rpki_proto_opts = 1085,         /* rpki_proto_opts  */
  YYSYMBOL_rpki_proto_item = 1086,         /* rpki_proto_item  */
  YYSYMBOL_rpki_keep_interval = 1087,      /* rpki_keep_interval  */
  YYSYMBOL_rpki_proto_item_port = 1088,    /* rpki_proto_item_port  */
  YYSYMBOL_rpki_cache_addr = 1089,         /* rpki_cache_addr  */
  YYSYMBOL_rpki_transport = 1090,          /* rpki_transport  */
  YYSYMBOL_rpki_transport_tcp_init = 1091, /* rpki_transport_tcp_init  */
  YYSYMBOL_rpki_transport_tcp_opts_list = 1092, /* rpki_transport_tcp_opts_list  */
  YYSYMBOL_rpki_transport_tcp_opts = 1093, /* rpki_transport_tcp_opts  */
  YYSYMBOL_rpki_transport_tcp_item = 1094, /* rpki_transport_tcp_item  */
  YYSYMBOL_rpki_transport_tcp_check = 1095, /* rpki_transport_tcp_check  */
  YYSYMBOL_rpki_transport_ssh_init = 1096, /* rpki_transport_ssh_init  */
  YYSYMBOL_rpki_transport_ssh_opts = 1097, /* rpki_transport_ssh_opts  */
  YYSYMBOL_rpki_transport_ssh_item = 1098, /* rpki_transport_ssh_item  */
  YYSYMBOL_rpki_transport_ssh_check = 1099, /* rpki_transport_ssh_check  */
  YYSYMBOL_static_proto_start = 1100,      /* static_proto_start  */
  YYSYMBOL_static_proto = 1101,            /* static_proto  */
  YYSYMBOL_stat_nexthop = 1102,            /* stat_nexthop  */
  YYSYMBOL_1103_25 = 1103,                 /* $@25  */
  YYSYMBOL_stat_nexthops = 1104,           /* stat_nexthops  */
  YYSYMBOL_stat_mpls = 1105,               /* stat_mpls  */
  YYSYMBOL_stat_route0 = 1106,             /* stat_route0  */
  YYSYMBOL_1107_26 = 1107,                 /* $@26  */
  YYSYMBOL_stat_route = 1108,              /* stat_route  */
  YYSYMBOL_1109_27 = 1109,                 /* $@27  */
  YYSYMBOL_stat_aspa_provider = 1110,      /* stat_aspa_provider  */
  YYSYMBOL_stat_aspa_providers = 1111,     /* stat_aspa_providers  */
  YYSYMBOL_stat_route_item = 1112,         /* stat_route_item  */
  YYSYMBOL_stat_route_opts = 1113,         /* stat_route_opts  */
  YYSYMBOL_stat_route_opt_list = 1114,     /* stat_route_opt_list  */
  YYSYMBOL_cmd_SHOW_STATIC = 1115,         /* cmd_SHOW_STATIC  */
  YYSYMBOL_kern_proto = 1116,              /* kern_proto  */
  YYSYMBOL_kern_sys_item = 1117,           /* kern_sys_item  */
  YYSYMBOL_log_begin = 1118,               /* log_begin  */
  YYSYMBOL_log_config = 1119,              /* log_config  */
  YYSYMBOL_syslog_name = 1120,             /* syslog_name  */
  YYSYMBOL_log_limit = 1121,               /* log_limit  */
  YYSYMBOL_log_file = 1122,                /* log_file  */
  YYSYMBOL_log_udp_host = 1123,            /* log_udp_host  */
  YYSYMBOL_log_udp_port = 1124,            /* log_udp_port  */
  YYSYMBOL_log_mask = 1125,                /* log_mask  */
  YYSYMBOL_log_mask_list = 1126,           /* log_mask_list  */
  YYSYMBOL_log_cat = 1127,                 /* log_cat  */
  YYSYMBOL_mrtdump_base = 1128,            /* mrtdump_base  */
  YYSYMBOL_cli = 1129,                     /* cli  */
  YYSYMBOL_cli_opts = 1130,                /* cli_opts  */
  YYSYMBOL_cli_opts_begin = 1131,          /* cli_opts_begin  */
  YYSYMBOL_cli_opts_block = 1132,          /* cli_opts_block  */
  YYSYMBOL_debug_unix = 1133,              /* debug_unix  */
  YYSYMBOL_cmd_CONFIGURE = 1134,           /* cmd_CONFIGURE  */
  YYSYMBOL_cmd_CONFIGURE_SOFT = 1135,      /* cmd_CONFIGURE_SOFT  */
  YYSYMBOL_cmd_CONFIGURE_CONFIRM = 1136,   /* cmd_CONFIGURE_CONFIRM  */
  YYSYMBOL_cmd_CONFIGURE_UNDO = 1137,      /* cmd_CONFIGURE_UNDO  */
  YYSYMBOL_cmd_CONFIGURE_STATUS = 1138,    /* cmd_CONFIGURE_STATUS  */
  YYSYMBOL_cmd_CONFIGURE_CHECK = 1139,     /* cmd_CONFIGURE_CHECK  */
  YYSYMBOL_cmd_DOWN = 1140,                /* cmd_DOWN  */
  YYSYMBOL_cmd_GRACEFUL_RESTART = 1141,    /* cmd_GRACEFUL_RESTART  */
  YYSYMBOL_cfg_name = 1142,                /* cfg_name  */
  YYSYMBOL_cfg_timeout = 1143,             /* cfg_timeout  */
  YYSYMBOL_kern_proto_start = 1144,        /* kern_proto_start  */
  YYSYMBOL_kern_learn = 1145,              /* kern_learn  */
  YYSYMBOL_kern_mp_limit = 1146,           /* kern_mp_limit  */
  YYSYMBOL_kern_channel = 1147,            /* kern_channel  */
  YYSYMBOL_kern_item = 1148,               /* kern_item  */
  YYSYMBOL_kif_proto_start = 1149,         /* kif_proto_start  */
  YYSYMBOL_kif_proto = 1150,               /* kif_proto  */
  YYSYMBOL_kif_item = 1151,                /* kif_item  */
  YYSYMBOL_kif_iface_start = 1152,         /* kif_iface_start  */
  YYSYMBOL_kif_iface_item = 1153,          /* kif_iface_item  */
  YYSYMBOL_kif_iface_opts = 1154,          /* kif_iface_opts  */
  YYSYMBOL_kif_iface_opt_list = 1155,      /* kif_iface_opt_list  */
  YYSYMBOL_kif_iface = 1156                /* kif_iface  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;




#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int16 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if 1

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
# define YYCOPY_NEEDED 1
#endif /* 1 */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  83
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   13057

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  629
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  528
/* YYNRULES -- Number of rules.  */
#define YYNRULES  2296
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  3763

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   862


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX)                                \
  (0 <= (YYX) && (YYX) <= YYMAXUTOK                     \
   ? YY_CAST (yysymbol_kind_t, yytranslate[YYX])        \
   : YYSYMBOL_YYUNDEF)

/* YYTRANSLATE[TOKEN-NUM] -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex.  */
static const yytype_int16 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    41,     2,     2,     2,    40,     2,     2,
      58,    59,    38,    36,    83,    37,    42,    39,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,   155,    57,
      32,    31,    33,   158,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,   156,     2,   157,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    84,     2,    85,    34,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       5,     6,     7,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    27,    28,    29,    30,    35,    43,    44,    45,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    70,    71,    72,    73,    74,    75,    76,    77,    78,
      79,    80,    81,    82,    86,    87,    88,    89,    90,    91,
      92,    93,    94,    95,    96,    97,    98,    99,   100,   101,
     102,   103,   104,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,   118,   119,   120,   121,
     122,   123,   124,   125,   126,   127,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   159,   160,   161,   162,   163,   164,   165,
     166,   167,   168,   169,   170,   171,   172,   173,   174,   175,
     176,   177,   178,   179,   180,   181,   182,   183,   184,   185,
     186,   187,   188,   189,   190,   191,   192,   193,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,   213,   214,   215,
     216,   217,   218,   219,   220,   221,   222,   223,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,   262,   263,   264,   265,
     266,   267,   268,   269,   270,   271,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,   287,   288,   289,   290,   291,   292,   293,   294,   295,
     296,   297,   298,   299,   300,   301,   302,   303,   304,   305,
     306,   307,   308,   309,   310,   311,   312,   313,   314,   315,
     316,   317,   318,   319,   320,   321,   322,   323,   324,   325,
     326,   327,   328,   329,   330,   331,   332,   333,   334,   335,
     336,   337,   338,   339,   340,   341,   342,   343,   344,   345,
     346,   347,   348,   349,   350,   351,   352,   353,   354,   355,
     356,   357,   358,   359,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,   387,   388,   389,   390,   391,   392,   393,   394,   395,
     396,   397,   398,   399,   400,   401,   402,   403,   404,   405,
     406,   407,   408,   409,   410,   411,   412,   413,   414,   415,
     416,   417,   418,   419,   420,   421,   422,   423,   424,   425,
     426,   427,   428,   429,   430,   431,   432,   433,   434,   435,
     436,   437,   438,   439,   440,   441,   442,   443,   444,   445,
     446,   447,   448,   449,   450,   451,   452,   453,   454,   455,
     456,   457,   458,   459,   460,   461,   462,   463,   464,   465,
     466,   467,   468,   469,   470,   471,   472,   473,   474,   475,
     476,   477,   478,   479,   480,   481,   482,   483,   484,   485,
     486,   487,   488,   489,   490,   491,   492,   493,   494,   495,
     496,   497,   498,   499,   500,   501,   502,   503,   504,   505,
     506,   507,   508,   509,   510,   511,   512,   513,   514,   515,
     516,   517,   518,   519,   520,   521,   522,   523,   524,   525,
     526,   527,   528,   529,   530,   531,   532,   533,   534,   535,
     536,   537,   538,   539,   540,   541,   542,   543,   544,   545,
     546,   547,   548,   549,   550,   551,   552,   553,   554,   555,
     556,   557,   558,   559,   560,   561,   562,   563,   564,   565,
     566,   567,   568,   569,   570,   571,   572,   573,   574,   575,
     576,   577,   578,   579,   580,   581,   582,   583,   584,   585,
     586,   587,   588,   589,   590,   591,   592,   593,   594,   595,
     596,   597,   598,   599,   600,   601,   602,   603,   604,   605,
     606,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628
};

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,    61,    61,    61,    61,    61,    61,    61,    61,
      61,    61,   197,   198,   201,   203,   206,   211,   214,   222,
     226,   229,   229,   229,   230,   236,   237,   241,   242,   243,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   273,
     274,   275,   279,   280,   287,   293,   303,   316,   335,   341,
     347,   355,   363,   369,   375,   375,   376,   376,   377,   377,
     380,   381,   382,   383,   384,   385,   386,   393,   394,   402,
     403,   411,   412,   420,   421,   428,   436,   437,   449,   450,
     454,   455,   459,   470,   471,   475,   476,   484,   485,   486,
     498,   499,   500,   501,   502,   514,   515,   516,   517,   526,
     527,   528,    37,    38,    39,    40,    41,    42,    43,    44,
      48,    49,    53,    54,    55,    56,    57,    58,    59,    60,
      61,    62,    65,    66,    67,    70,    71,    75,    79,    83,
      84,    88,    92,   101,   102,   106,   110,   114,   121,   122,
     126,   127,   128,   129,   133,   136,   139,   145,   149,   150,
     151,   155,   159,   165,   166,   167,   170,   172,   175,   177,
     181,   188,   189,   191,   197,   203,   203,     9,     9,    10,
      10,    11,    11,   400,   402,   402,   415,   417,   420,   421,
     425,   427,   438,   440,   454,   455,   456,   457,   458,   459,
     460,   461,   462,   463,   464,   465,   466,   467,   468,   469,
     470,   471,   492,   496,   497,   506,   507,   515,   516,   523,
     524,   527,   530,   534,   534,   547,   554,   560,   563,   567,
     563,   594,   595,   598,   598,   600,   600,   602,   610,   611,
     633,   634,   647,   648,   649,   650,   651,   659,   660,   669,
     673,   676,   677,   678,   679,   680,   681,   682,   683,   684,
     685,   690,   691,   692,   693,   697,   698,   699,   703,   704,
     705,   706,   707,   708,   709,   710,   715,   716,   717,   718,
     719,   723,   724,   725,   726,   727,   731,   732,   736,   737,
     741,   742,   746,   747,   748,   749,   757,   758,   761,   762,
     769,   779,   780,   784,   788,   789,   790,   791,   795,   796,
     797,   798,   799,   803,   804,   805,   806,   807,   808,   809,
     810,   811,   812,   817,   818,   822,   823,   824,   825,   831,
     832,   833,   836,   852,   861,   880,   881,   882,   883,   884,
     885,   886,   887,   888,   889,   890,   891,   892,   893,   896,
     896,   898,   901,   901,   906,   911,   919,   920,   921,   922,
     923,   924,   925,   926,   927,   928,   929,   930,   931,   932,
     933,   934,   935,   937,   938,   939,   941,   943,   945,   947,
     948,   949,   950,   952,   953,   954,   955,   957,   958,   959,
     961,   963,   964,   968,   972,   973,   974,   978,   982,   989,
     990,   994,   997,  1000,  1003,  1009,  1011,  1003,  1016,  1028,
    1044,  1047,  1052,  1055,  1064,  1067,  1070,  1073,  1074,  1077,
    1077,  1083,  1084,  1088,  1093,  1106,  1107,   166,   169,   170,
     173,   175,   177,   179,   185,   186,   187,   188,   189,   190,
     191,   192,   193,   194,   198,   199,   205,   207,   209,   214,
     216,   220,   221,   222,   227,   228,   229,   230,   233,   235,
     238,   240,   246,   249,   250,   254,   260,   264,   274,   284,
     286,   287,   288,   289,   290,   291,   292,   293,   297,   303,
     308,   309,   310,   311,   312,   313,   314,   315,   320,   321,
     324,   326,   329,   331,   335,   342,   345,   348,   349,   350,
     351,   355,   356,   357,   358,   359,   363,   364,   368,   371,
     372,   373,   374,   379,   382,   386,   387,   388,   389,   393,
     394,   395,   396,   397,   398,   399,   400,   407,   415,   416,
     417,   418,   419,   429,   433,   434,   438,   443,   444,   448,
     450,   458,   462,   463,   468,   470,   477,   478,   479,   480,
     481,   485,   493,   499,   500,   501,   505,   506,   510,   511,
     512,   513,   514,   515,   521,   522,   523,   527,   528,   532,
     533,   539,   543,   544,   547,   549,   553,   554,   557,   557,
     559,   570,   571,   572,   573,   574,   575,   576,   577,   578,
     582,   583,   584,   585,   586,   587,   588,   589,   590,   591,
     592,   593,   594,   595,   599,   605,   611,   611,   614,   614,
     617,   617,   620,   620,   624,   625,   628,   628,   631,   631,
     635,   635,   670,   676,   682,   688,   695,   701,   708,   713,
     718,   723,   728,   732,   736,   740,   750,   757,   766,   770,
     777,   781,   782,   783,   784,   788,   792,   796,   810,   811,
     812,   813,   816,   817,   818,   819,   824,   825,   826,   827,
     828,   829,   830,   831,   832,   833,   834,   835,   836,   837,
     838,   839,   840,   841,   842,   843,   844,   848,   858,   858,
     868,   871,   872,   873,   874,   875,   876,   880,   880,   882,
     882,   884,   884,   886,   886,   888,   888,   890,   890,   892,
     892,   894,   894,   896,   896,   898,   898,   901,   901,   905,
     905,   911,   912,   913,   917,   918,   924,   924,   926,   926,
     928,   928,   930,   930,   932,   932,   934,   934,   938,   938,
     951,   952,   956,   956,   959,   959,   963,   963,   973,   974,
     975,   979,   980,   981,   984,   986,   988,   989,   990,    31,
      33,    35,    38,    41,    43,    46,    48,    51,    54,    56,
      67,    68,    71,    73,    76,    78,    82,    95,    97,   117,
     118,   119,   120,   124,   125,   126,   127,   128,   129,   132,
     134,   137,   139,   142,   142,   147,   153,   176,   184,   194,
     194,    29,    31,    41,    42,    43,    44,    74,    74,    84,
      84,    85,    89,    90,   101,   106,   120,   125,    36,    38,
      48,    49,    50,    51,    52,    53,    54,    57,    59,    63,
      67,    68,    69,    70,    74,    78,    82,    96,   116,   117,
     118,   119,   120,   121,   122,   123,   127,   128,   129,   130,
     131,   132,   135,   137,   140,   142,   146,   149,   154,   155,
     156,   160,   161,   165,   166,   169,   190,   191,   192,   193,
     194,   195,   196,   197,   198,   201,   203,   207,   210,   230,
     236,   236,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,    34,    36,    44,    45,    46,    47,    50,    52,
      56,    60,    81,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
     163,   164,   165,   166,   167,   168,   169,   170,   171,   172,
     173,   176,   178,   181,   183,   188,   190,   194,   194,   197,
     197,   200,   200,   203,   203,    54,    56,    94,    96,    97,
     100,   102,   103,   104,   105,   110,   111,   115,   116,   120,
     121,   122,   123,   124,   125,   126,   127,   128,   132,   133,
     134,   138,   139,   140,   141,   142,   146,   147,   148,   149,
     150,   151,   155,   156,   162,   169,   170,   171,   172,   173,
     174,   175,   176,   177,   178,   179,   180,   181,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,   213,   214,   215,   216,   217,
     218,   219,   220,   221,   222,   223,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   243,   244,   245,   245,   245,
     246,   247,   248,   249,   253,   254,   255,   256,   257,   258,
     259,   260,   261,   262,   263,   264,   267,   278,   284,   289,
     294,   299,   315,   320,   328,   329,   332,   334,   337,   349,
     351,   353,   357,   357,   361,   379,   407,   408,   409,   413,
     414,   415,   418,   418,   418,   421,   422,   423,   424,   425,
     426,   427,   428,   429,   430,   431,   432,   433,   438,   439,
     440,   441,   442,   443,   444,   445,   446,   447,   448,   449,
     450,   451,   452,   453,   454,   465,   477,   479,   482,   484,
     488,   495,   498,   500,   502,   504,   506,   508,   510,   512,
     514,   516,   518,   520,   522,   524,   527,   544,   555,    49,
      52,    65,    67,    74,    75,    76,    77,    78,    79,    80,
      81,    84,    86,    90,    94,    95,    26,    28,    34,    35,
      36,    37,    38,    39,    40,    41,    44,    46,    50,    53,
      53,    62,    63,    64,    65,    66,    67,   212,   215,   216,
     217,   220,   236,   237,   241,   242,   246,   255,   258,   259,
     260,   261,   262,   263,   264,   265,   266,   267,   268,   269,
     270,   271,   272,   275,   290,   293,   295,   299,   300,   301,
     302,   303,   304,   305,   306,   307,   308,   308,   309,   309,
     310,   311,   312,   316,   317,   321,   329,   331,   335,   336,
     337,   341,   342,   345,   347,   350,   351,   352,   353,   354,
     355,   356,   357,   358,   359,   360,   363,   382,   383,   384,
     385,   386,   387,   388,   389,   390,   391,   392,   393,   394,
     395,   396,   397,   398,   399,   400,   401,   402,   403,   404,
     405,   406,   407,   408,   409,   410,   411,   412,   413,   414,
     415,   416,   417,   418,   419,   420,   423,   425,   428,   430,
     438,   440,   441,   444,   446,   450,   451,   454,   464,   486,
     488,   492,   492,   495,   497,   500,   502,   506,   509,   510,
     511,   512,   515,   515,   518,   518,   521,   521,   526,   526,
     529,   529,   534,   534,   537,   537,   541,   541,   558,   561,
     562,   563,   564,   565,   566,   567,   568,    24,    26,    40,
      41,    42,    46,    47,    48,    49,    50,    51,    52,    53,
      54,    55,    23,    26,    25,    40,    41,    42,    43,    53,
      55,    68,    69,    70,    71,    72,    72,    73,    73,    74,
      75,    76,    79,    81,    85,    89,   113,   114,   115,   116,
     117,   118,   119,   120,   121,   122,   123,   128,   132,   133,
     134,   135,   136,   137,   137,   138,   138,   139,   140,   141,
     142,   146,   147,   148,   151,   189,   191,   194,   196,   200,
     203,   215,   216,   217,   218,   222,   229,   237,   239,   242,
     244,   248,   252,   262,   267,   268,   269,   273,   285,   287,
     291,   292,   296,   309,   314,   315,   316,   320,   332,   334,
     338,   339,   344,   345,   349,   350,   353,   354,    47,    50,
      51,    54,    68,    69,    70,    71,    72,    73,    76,    78,
      82,    86,   111,   141,   142,   143,   144,   145,   146,   147,
     151,   152,   153,   154,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,   166,   167,   168,   169,   170,
     174,   175,   176,   177,   180,   182,   185,   187,   191,   194,
     195,   199,   199,   202,   202,    43,    45,    54,    56,    58,
      62,    63,    64,    65,    66,    67,    68,    69,    75,    81,
      87,    88,    92,    99,   100,   103,   105,   123,   124,   128,
     134,   136,   139,   141,   145,   146,   147,   151,   157,   167,
     169,   173,   174,   175,   179,    56,    58,    65,    66,    67,
      68,    69,    70,    78,    82,    82,    94,    97,   100,   105,
     109,   117,   118,   121,   123,   126,   126,   139,   140,   144,
     149,   150,   151,   152,   153,   154,   155,   155,   160,   169,
     182,   182,   185,   194,   196,   199,   201,   205,   205,    31,
      34,    35,    36,    39,    40,    41,    43,    44,    45,    46,
      47,    48,    50,    51,    52,    53,    54,    55,    56,    57,
      58,    59,    63,    64,    65,    66,    67,    68,    70,    71,
      72,    73,    74,    76,    77,    78,    79,    80,    82,    83,
      32,    34,    36,    38,    45,    46,    49,    51,    55,    65,
      66,    67,    75,    85,    86,    90,    91,    95,    96,   100,
     101,   102,   103,   104,   105,   106,   107,   108,   112,   115,
     116,   126,   128,   134,   134,   136,   144,   146,   149,   152,
     153,   154,   155,   163,   163,   166,   166,   173,   173,   176,
     176,   179,   179,   182,   182,   185,   185,   190,   190,   195,
     196,   200,   201,   202,    43,    45,    50,    51,    54,    55,
      59,    60,    65,    66,    70,    71,    72,    73,    77,    84,
      85,    96,    98,   101,   102,   105,   106,   107,   114,   121,
     124,   126,   129,   131,   135,   138,   139
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if 1
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "\"end of file\"", "error", "\"invalid token\"", "QUIT", "EXIT", "HELP",
  "END", "CLI_MARKER", "INVALID_TOKEN", "ELSECOL", "DDOT", "GEQ", "LEQ",
  "NEQ", "AND", "OR", "IMP", "PO", "PC", "NUM", "ENUM_TOKEN", "IP4", "IP6",
  "VPN_RD", "CF_SYM_KNOWN", "CF_SYM_UNDEFINED", "CF_SYM_METHOD_BARE",
  "CF_SYM_METHOD_ARGS", "TEXT", "BYTETEXT", "PREFIX_DUMMY", "'='", "'<'",
  "'>'", "'~'", "NMA", "'+'", "'-'", "'*'", "'/'", "'%'", "'!'", "'.'",
  "DEFINE", "ON", "OFF", "YES", "NO", "S", "MS", "US", "PORT", "VPN",
  "MPLS", "FROM", "MAX", "AS", "';'", "'('", "')'", "FLOW4", "FLOW6",
  "DST", "SRC", "PROTO", "NEXT", "HEADER", "DPORT", "SPORT", "ICMP",
  "TYPE", "CODE", "TCP", "FLAGS", "LENGTH", "DSCP", "DONT_FRAGMENT",
  "IS_FRAGMENT", "FIRST_FRAGMENT", "LAST_FRAGMENT", "FRAGMENT", "LABEL",
  "OFFSET", "','", "'{'", "'}'", "IN", "FUNCTION", "PRINT", "PRINTN",
  "UNSET", "RETURN", "ACCEPT", "REJECT", "ERROR", "INT", "BOOL", "IP",
  "PREFIX", "RD", "PAIR", "QUAD", "EC", "LC", "ENUM", "SET", "STRING",
  "BYTESTRING", "BGPMASK", "BGPPATH", "CLIST", "ECLIST", "LCLIST", "IF",
  "THEN", "ELSE", "CASE", "FOR", "DO", "TRUE", "FALSE", "RT", "RO",
  "UNKNOWN", "GENERIC", "GW", "NET", "SOURCE", "SCOPE", "DEST", "IFNAME",
  "IFINDEX", "WEIGHT", "GW_MPLS", "GW_MPLS_STACK", "ONLINK", "PREFERENCE",
  "ROA_CHECK", "ASPA_CHECK", "DEFINED", "ADD", "DELETE", "RESET",
  "PREPEND", "EMPTY", "FILTER", "WHERE", "EVAL", "ATTRIBUTE", "FROM_HEX",
  "BT_ASSERT", "BT_TEST_SUITE", "BT_CHECK_ASSIGN", "BT_TEST_SAME",
  "FORMAT", "':'", "'['", "']'", "'?'", "ROUTER", "ID", "HOSTNAME",
  "PROTOCOL", "TEMPLATE", "DISABLED", "DEBUG", "ALL", "DIRECT",
  "INTERFACE", "IMPORT", "EXPORT", "NONE", "VRF", "DEFAULT", "TABLE",
  "TABLES", "STATES", "ROUTES", "FILTERS", "IPV4", "IPV6", "VPN4", "VPN6",
  "ROA4", "ROA6", "SADR", "ASPA", "RECEIVE", "LIMIT", "ACTION", "WARN",
  "BLOCK", "RESTART", "DISABLE", "KEEP", "FILTERED", "RPKI", "PASSWORD",
  "KEY", "PASSIVE", "TO", "EVENTS", "PACKETS", "PROTOCOLS", "CHANNELS",
  "INTERFACES", "ALGORITHM", "KEYED", "HMAC", "MD5", "SHA1", "SHA256",
  "SHA384", "SHA512", "BLAKE2S128", "BLAKE2S256", "BLAKE2B256",
  "BLAKE2B512", "PRIMARY", "STATS", "COUNT", "COMMANDS", "PREEXPORT",
  "NOEXPORT", "EXPORTED", "GENERATE", "BGP", "PASSWORDS", "DESCRIPTION",
  "RELOAD", "OUT", "MRTDUMP", "MESSAGES", "RESTRICT", "MEMORY",
  "IGP_METRIC", "CLASS", "TIMEFORMAT", "ISO", "SHORT", "LONG", "ROUTE",
  "BASE", "LOG", "GRACEFUL", "WAIT", "CHECK", "LINK", "SORTED", "TRIE",
  "MIN", "SETTLE", "TIME", "GC", "THRESHOLD", "PERIOD", "MPLS_LABEL",
  "MPLS_POLICY", "MPLS_CLASS", "ASPA_PROVIDERS", "IPV4_MC", "IPV4_MPLS",
  "IPV6_MC", "IPV6_MPLS", "IPV6_SADR", "VPN4_MC", "VPN4_MPLS", "VPN6_MC",
  "VPN6_MPLS", "PRI", "SEC", "NET_TYPE", "RTS", "RTD", "ROA", "AF", "SHOW",
  "STATUS", "SUMMARY", "SYMBOLS", "DUMP", "RESOURCES", "SOCKETS", "AO",
  "KEYS", "NEIGHBORS", "ATTRIBUTES", "ECHO", "ENABLE", "DOMAIN", "RANGE",
  "STATIC", "DYNAMIC", "START", "POLICY", "AGGREGATE", "RANGES",
  "AGGREGATOR", "PEER", "MERGE", "BY", "BABEL", "METRIC", "RXCOST",
  "HELLO", "UPDATE", "WIRED", "WIRELESS", "BUFFER", "PRIORITY", "HOP",
  "BABEL_METRIC", "ENTRIES", "RANDOMIZE", "MAC", "PERMISSIVE", "EXTENDED",
  "TUNNEL", "RTT", "DECAY", "SEND", "TIMESTAMPS", "COST", "DELAY",
  "PREFER", "NATIVE", "BFD", "IDLE", "RX", "TX", "INTERVAL", "MULTIPLIER",
  "ADDRESS", "MULTIHOP", "NEIGHBOR", "DEV", "LOCAL", "AUTHENTICATION",
  "SIMPLE", "METICULOUS", "STRICT", "BIND", "ZERO", "UDP6", "CHECKSUM",
  "SESSIONS", "HOLD", "CONNECT", "RETRY", "KEEPALIVE", "STARTUP", "VIA",
  "SELF", "PATH", "FORGET", "AFTER", "BGP_PATH", "BGP_LOCAL_PREF",
  "BGP_MED", "BGP_ORIGIN", "BGP_NEXT_HOP", "BGP_ATOMIC_AGGR",
  "BGP_AGGREGATOR", "BGP_COMMUNITY", "BGP_EXT_COMMUNITY",
  "BGP_LARGE_COMMUNITY", "RR", "RS", "CLIENT", "CLUSTER", "AS4",
  "ADVERTISE", "CAPABILITIES", "OLDER", "MISSING", "LLADDR", "DROP",
  "IGNORE", "ENHANCED", "REFRESH", "INTERPRET", "COMMUNITIES",
  "BGP_ORIGINATOR_ID", "BGP_CLUSTER_LIST", "IGP", "GATEWAY", "RECURSIVE",
  "MED", "TTL", "SECURITY", "DETERMINISTIC", "SECONDARY", "ALLOW", "PATHS",
  "AWARE", "SETKEY", "CONFEDERATION", "MEMBER", "MULTICAST", "LIVED",
  "STALE", "IBGP", "EBGP", "MANDATORY", "INTERNAL", "EXTERNAL", "SETS",
  "NAME", "DIGITS", "BGP_AIGP", "AIGP", "ORIGINATE", "ENFORCE", "FIRST",
  "FREE", "VALIDATE", "ROLE", "ROLES", "PROVIDER", "CUSTOMER", "RS_SERVER",
  "RS_CLIENT", "REQUIRE", "BGP_OTC", "GLOBAL", "RECV", "SINGLE", "DOUBLE",
  "SECRET", "DEPRECATED", "PREFERRED", "CMAC", "AES128", "CEASE", "HIT",
  "ADMINISTRATIVE", "SHUTDOWN", "CONFIGURATION", "CHANGE", "DECONFIGURED",
  "CONNECTION", "REJECTED", "COLLISION", "OF", "ASPA_CHECK_UPSTREAM",
  "ASPA_CHECK_DOWNSTREAM", "L3VPN", "TARGET", "DISTINGUISHER", "MRT",
  "FILENAME", "ALWAYS", "V2", "V3", "OSPF", "OSPF_METRIC1", "OSPF_METRIC2",
  "OSPF_TAG", "OSPF_ROUTER_ID", "AREA", "RFC1583COMPAT", "STUB", "TICK",
  "COST2", "RETRANSMIT", "TRANSMIT", "DEAD", "BROADCAST", "BCAST",
  "NONBROADCAST", "NBMA", "POINTOPOINT", "PTP", "POINTOMULTIPOINT", "PTMP",
  "CRYPTOGRAPHIC", "ELIGIBLE", "POLL", "NETWORKS", "HIDDEN", "VIRTUAL",
  "ONLY", "LARGE", "NORMAL", "STUBNET", "TAG", "LSADB", "ECMP", "NSSA",
  "TRANSLATOR", "STABILITY", "LSID", "INSTANCE", "REAL", "NETMASK", "LSA",
  "SUPPRESSION", "RFC5838", "PE", "TOPOLOGY", "STATE", "PERF", "EXP",
  "REPEAT", "MODE", "PIPE", "RADV", "RA", "SOLICITED", "UNICAST",
  "MANAGED", "OTHER", "CONFIG", "LINGER", "MTU", "REACHABLE", "RETRANS",
  "TIMER", "CURRENT", "VALID", "MULT", "LIFETIME", "SKIP", "AUTONOMOUS",
  "RDNSS", "DNSSL", "NS", "TRIGGER", "SENSITIVE", "LOW", "MEDIUM", "HIGH",
  "PROPAGATE", "RA_PREFERENCE", "RA_LIFETIME", "CUSTOM", "OPTION", "VALUE",
  "NG", "RIP", "INFINITY", "TIMEOUT", "GARBAGE", "VERSION", "SPLIT",
  "HORIZON", "POISON", "REVERSE", "PLAINTEXT", "DEMAND", "CIRCUIT",
  "RIP_METRIC", "RIP_TAG", "REMOTE", "BIRD", "PRIVATE", "PUBLIC", "SSH",
  "TRANSPORT", "USER", "EXPIRE", "PROHIBIT", "BLACKHOLE", "UNREACHABLE",
  "TRANSIT", "PROVIDERS", "KERNEL", "NETLINK", "KRT_PREFSRC", "KRT_REALM",
  "KRT_SCOPE", "KRT_MTU", "KRT_WINDOW", "KRT_RTT", "KRT_RTTVAR",
  "KRT_SSTHRESH", "KRT_CWND", "KRT_ADVMSS", "KRT_REORDERING",
  "KRT_HOPLIMIT", "KRT_INITCWND", "KRT_RTO_MIN", "KRT_INITRWND",
  "KRT_QUICKACK", "KRT_CONGCTL", "KRT_FASTOPEN_NO_COOKIE", "KRT_LOCK_MTU",
  "KRT_LOCK_WINDOW", "KRT_LOCK_RTT", "KRT_LOCK_RTTVAR",
  "KRT_LOCK_SSTHRESH", "KRT_LOCK_CWND", "KRT_LOCK_ADVMSS",
  "KRT_LOCK_REORDERING", "KRT_LOCK_HOPLIMIT", "KRT_LOCK_INITCWND",
  "KRT_LOCK_RTO_MIN", "KRT_LOCK_INITRWND", "KRT_LOCK_QUICKACK",
  "KRT_LOCK_CONGCTL", "KRT_LOCK_FASTOPEN_NO_COOKIE", "KRT_FEATURE_ECN",
  "KRT_FEATURE_ALLFRAG", "KRT_SSTRESH", "KRT_LOCK_SSTRESH", "SYSLOG",
  "STDERR", "UDP", "CLI", "TRACE", "INFO", "WARNING", "AUTH", "FATAL",
  "BUG", "LATENCY", "WATCHDOG", "THREADS", "CONFIGURE", "SOFT", "CONFIRM",
  "UNDO", "DOWN", "PERSIST", "SCAN", "LEARN", "DEVICE", "KRT_SOURCE",
  "KRT_METRIC", "$accept", "cli_cmd", "cmd_QUIT", "cmd_EXIT", "cmd_HELP",
  "config", "conf_entries", "conf", "definition", "conf_expr", "symbol",
  "symbol_known", "expr", "expr_us", "bool", "ipa", "ipa_scope", "pxlen4",
  "net_ip4_", "net_ip6_", "net_ip6_sadr_", "net_vpn4_", "net_vpn6_",
  "net_roa4_", "net_roa6_", "net_mpls_", "net_aspa_", "net_ip_",
  "net_vpn_", "net_roa_", "net_", "net_ip4", "net_ip6", "net_ip",
  "net_any", "label_stack_start", "label_stack", "text", "opttext", "time",
  "bytestring", "bytestring_expr", "idval", "net_or_ipa", "text_or_ipa",
  "bytestring_or_text", "flow_num_op", "flow_logic_op", "flow_num_type_",
  "flow_num_type", "flow_flag_type", "flow_frag_type", "flow_srcdst",
  "flow_num_opts", "flow_num_opt_ext_expr", "flow_num_opt_ext",
  "flow_bmk_opts", "flow_neg", "flow_frag_val", "flow_frag_opts",
  "flow4_item", "flow6_item", "flow4_opts", "flow6_opts",
  "flow_builder_init", "flow_builder_set_ipv4", "flow_builder_set_ipv6",
  "net_flow4_", "net_flow6_", "net_flow_", "KEYWORD", "enum_type",
  "filter_def", "$@1", "filter_eval", "custom_attr", "bt_test_suite",
  "bt_test_same", "type", "function_argsn", "function_args",
  "function_vars", "function_type", "filter_body", "filter", "$@2",
  "where_filter", "function_body", "function_def", "$@3", "$@4", "cmds",
  "cmds_scoped", "$@5", "cmd_var", "cmd_prep", "cmds_int", "fipa",
  "set_atom0", "set_atom", "switch_atom", "cnum", "pair_item", "ec_kind",
  "ec_item", "lc_item", "set_item", "switch_item", "ec_items", "set_items",
  "switch_items", "fprefix", "fprefix_set", "switch_body", "bgp_path_expr",
  "bgp_path", "bgp_path_tail", "constant", "constructor", "var_list_r",
  "var_list", "function_call", "symbol_value", "static_attr",
  "term_dot_method", "$@6", "method_name_cont", "$@7", "term", "term_bs",
  "break_command", "var", "for_var", "cmd", "$@8", "$@9", "$@10", "$@11",
  "get_cf_position", "lvalue", "rtrid", "hostname_override", "gr_opts",
  "net_type_base", "net_type", "table", "table_start", "table_sorted",
  "table_opt", "table_opts", "table_opt_list", "proto_start", "proto_name",
  "proto_item", "channel_start", "channel_item_", "channel_item",
  "channel_opts", "channel_opt_list", "channel_end", "proto_channel",
  "rtable", "imexport", "limit_action", "limit_spec", "debug_default",
  "timeformat_base", "timeformat_which", "timeformat_spec",
  "iface_patt_node_init", "iface_patt_node_body", "iface_negate",
  "iface_patt_node", "iface_patt_list", "iface_patt_list_nopx",
  "iface_patt_init", "iface_patt", "tos", "proto", "dev_proto_start",
  "dev_proto", "dev_iface_init", "dev_iface_patt", "debug_mask",
  "debug_list", "debug_flag", "mrtdump_mask", "mrtdump_list",
  "mrtdump_flag", "password_list", "password_list_body", "password_items",
  "password_item", "pass_key", "password_item_begin",
  "password_item_params", "password_algorithm", "password_item_end",
  "bfd_opts", "cmd_SHOW_STATUS", "cmd_SHOW_MEMORY", "cmd_SHOW_PROTOCOLS",
  "cmd_SHOW_PROTOCOLS_ALL", "optproto", "cmd_SHOW_INTERFACES",
  "cmd_SHOW_INTERFACES_SUMMARY", "cmd_SHOW_ROUTE", "r_args", "r_args_for",
  "r_args_for_val", "export_mode", "channel_sym", "channel_arg",
  "cmd_SHOW_SYMBOLS", "sym_args", "cmd_DUMP_RESOURCES", "cmd_DUMP_SOCKETS",
  "cmd_DUMP_AO_KEYS", "cmd_DUMP_EVENTS", "cmd_DUMP_INTERFACES",
  "cmd_DUMP_NEIGHBORS", "cmd_DUMP_ATTRIBUTES", "cmd_DUMP_ROUTES",
  "cmd_DUMP_PROTOCOLS", "cmd_DUMP_FILTER_ALL", "cmd_EVAL", "cmd_ECHO",
  "echo_mask", "echo_size", "cmd_DISABLE", "cmd_ENABLE", "cmd_RESTART",
  "cmd_RELOAD", "cmd_RELOAD_IN", "cmd_RELOAD_OUT", "cmd_DEBUG",
  "debug_args", "cmd_MRTDUMP", "cmd_RESTRICT", "cmd_TIMEFORMAT",
  "proto_patt", "proto_patt2", "dynamic_attr", "mpls_domain",
  "mpls_domain_start", "mpls_domain_opt", "mpls_domain_opts",
  "mpls_domain_opt_list", "mpls_domain_end", "mpls_range",
  "mpls_range_start", "mpls_range_opt", "mpls_range_opts",
  "mpls_range_opt_list", "mpls_range_end", "mpls_channel",
  "mpls_channel_start", "mpls_label_policy", "mpls_channel_opt",
  "mpls_channel_opts", "mpls_channel_opt_list", "mpls_channel_end", "$@12",
  "show_mpls_ranges_args", "cmd_SHOW_MPLS_RANGES",
  "aggregator_proto_start", "aggregator_proto_item", "$@13",
  "aggregator_proto_opts", "aggregator_proto", "aggr_list", "aggr_item",
  "babel_proto_start", "babel_proto_item", "babel_proto_opts",
  "babel_proto", "babel_iface_start", "babel_iface_finish",
  "babel_iface_item", "babel_iface_opts", "babel_iface_opt_list",
  "babel_iface", "cmd_SHOW_BABEL_INTERFACES", "cmd_SHOW_BABEL_NEIGHBORS",
  "cmd_SHOW_BABEL_ENTRIES", "cmd_SHOW_BABEL_ROUTES", "bfd_proto_start",
  "bfd_proto_item", "bfd_proto_opts", "bfd_proto", "bfd_accept_item",
  "bfd_accept", "bfd_iface_start", "bfd_iface_finish", "bfd_iface_item",
  "bfd_auth_type", "bfd_iface_opts", "bfd_iface_opt_list", "bfd_iface",
  "bfd_multihop", "bfd_neigh_iface", "bfd_neigh_local",
  "bfd_neigh_multihop", "bfd_neighbor", "bfd_item", "bfd_items",
  "bfd_opts_start", "bfd_opts_end", "cmd_SHOW_BFD_SESSIONS",
  "bfd_show_sessions_args", "bgp_proto_start", "bgp_loc_opts",
  "bgp_nbr_opts", "bgp_cease_mask", "bgp_cease_list", "bgp_cease_flag",
  "bgp_auth_type", "bgp_role_name", "bgp_proto", "$@14", "$@15", "bgp_afi",
  "tcp_ao_key_start", "tcp_ao_key_opt", "tcp_ao_algorithm",
  "tcp_ao_key_opts", "tcp_ao_key_end", "tcp_ao_key", "tcp_ao_keys",
  "tcp_ao_key_list", "$@16", "tcp_ao_end", "bgp_channel_start", "bgp_nh",
  "bgp_llnh", "bgp_lladdr", "bgp_channel_item", "bgp_channel_opts",
  "bgp_channel_opt_list", "bgp_channel_end", "bgp_proto_channel",
  "l3vpn_channel_start", "l3vpn_channel", "l3vpn_proto_start",
  "l3vpn_proto_item", "l3vpn_proto_opts", "l3vpn_proto", "l3vpn_targets",
  "mrt_proto_start", "mrt_proto_item", "mrt_proto_opts", "mrt_proto",
  "cmd_MRT_DUMP", "mrt_dump_args", "ospf_variant", "ospf_proto_start",
  "ospf_proto", "ospf_af_mc", "ospf_channel_start", "ospf_channel",
  "ospf_proto_item", "ospf_area_start", "ospf_area", "ospf_area_opts",
  "ospf_area_item", "$@17", "$@18", "ospf_stubnet", "ospf_stubnet_start",
  "ospf_stubnet_opts", "ospf_stubnet_item", "ospf_vlink",
  "ospf_vlink_opts", "ospf_vlink_item", "ospf_vlink_start",
  "ospf_iface_item", "pref_list", "pref_item", "pref_base", "pref_opt",
  "nbma_list", "nbma_eligible", "nbma_item", "ospf_iface_start",
  "ospf_instance_id", "ospf_iface_patt_list", "$@19", "ospf_iface_opts",
  "ospf_iface_opt_list", "ospf_iface", "cmd_SHOW_OSPF",
  "cmd_SHOW_OSPF_NEIGHBORS", "cmd_SHOW_OSPF_INTERFACE",
  "cmd_SHOW_OSPF_TOPOLOGY", "cmd_SHOW_OSPF_TOPOLOGY_ALL",
  "cmd_SHOW_OSPF_STATE", "cmd_SHOW_OSPF_STATE_ALL", "cmd_SHOW_OSPF_LSADB",
  "lsadb_args", "perf_proto_start", "perf_proto", "perf_proto_item",
  "pipe_proto_start", "$@20", "pipe_proto", "radv_proto_start",
  "radv_proto_item", "$@21", "$@22", "radv_proto_opts", "radv_proto",
  "radv_iface_start", "radv_iface_item", "$@23", "$@24", "radv_preference",
  "radv_iface_finish", "radv_iface_opts", "radv_iface_opt_list",
  "radv_iface", "radv_prefix_start", "radv_prefix_item",
  "radv_prefix_finish", "radv_prefix_opts", "radv_prefix_opt_list",
  "radv_prefix", "radv_rdnss_node", "radv_rdnss_start", "radv_rdnss_item",
  "radv_rdnss_finish", "radv_rdnss_opts", "radv_rdnss", "radv_dnssl_node",
  "radv_dnssl_start", "radv_dnssl_item", "radv_dnssl_finish",
  "radv_dnssl_opts", "radv_dnssl", "radv_mult", "radv_sensitive",
  "rip_variant", "rip_proto_start", "rip_proto_item", "rip_proto_opts",
  "rip_proto", "rip_iface_start", "rip_iface_finish", "rip_iface_item",
  "rip_auth", "rip_iface_opts", "rip_iface_opt_list", "rip_iface",
  "cmd_SHOW_RIP_INTERFACES", "cmd_SHOW_RIP_NEIGHBORS", "rpki_proto_start",
  "rpki_proto", "rpki_proto_opts", "rpki_proto_item", "rpki_keep_interval",
  "rpki_proto_item_port", "rpki_cache_addr", "rpki_transport",
  "rpki_transport_tcp_init", "rpki_transport_tcp_opts_list",
  "rpki_transport_tcp_opts", "rpki_transport_tcp_item",
  "rpki_transport_tcp_check", "rpki_transport_ssh_init",
  "rpki_transport_ssh_opts", "rpki_transport_ssh_item",
  "rpki_transport_ssh_check", "static_proto_start", "static_proto",
  "stat_nexthop", "$@25", "stat_nexthops", "stat_mpls", "stat_route0",
  "$@26", "stat_route", "$@27", "stat_aspa_provider",
  "stat_aspa_providers", "stat_route_item", "stat_route_opts",
  "stat_route_opt_list", "cmd_SHOW_STATIC", "kern_proto", "kern_sys_item",
  "log_begin", "log_config", "syslog_name", "log_limit", "log_file",
  "log_udp_host", "log_udp_port", "log_mask", "log_mask_list", "log_cat",
  "mrtdump_base", "cli", "cli_opts", "cli_opts_begin", "cli_opts_block",
  "debug_unix", "cmd_CONFIGURE", "cmd_CONFIGURE_SOFT",
  "cmd_CONFIGURE_CONFIRM", "cmd_CONFIGURE_UNDO", "cmd_CONFIGURE_STATUS",
  "cmd_CONFIGURE_CHECK", "cmd_DOWN", "cmd_GRACEFUL_RESTART", "cfg_name",
  "cfg_timeout", "kern_proto_start", "kern_learn", "kern_mp_limit",
  "kern_channel", "kern_item", "kif_proto_start", "kif_proto", "kif_item",
  "kif_iface_start", "kif_iface_item", "kif_iface_opts",
  "kif_iface_opt_list", "kif_iface", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-3172)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-1608)

#define yytable_value_is_error(Yyn) \
  ((Yyn) == YYTABLE_NINF)

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     233,   142,   162,   381,   246,   296,   417, 10560,   271,   576,
     576,   223,   576,   517,   662,   315,    91,  1958,   705,   576,
     448,    14,   753, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172,  6452,   541, -3172, -3172, -3172,
    6452,  6452, 10560,  3657,   764,   785,   695,  1201, -3172, -3172,
     -20, -3172,   677, -3172, -3172, -3172, -3172, -3172,   472,   360,
   -3172,   682,  1201,  -259,  1103, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,   716, -3172,   658,
    1334, -3172, -3172, -3172,  7078,  3444, -3172,   869,  7078, -3172,
    7078, -3172,  7078, -3172,  7078,  4154,  7078, -3172,  7078, -3172,
    7078,  2167,  7078,  2257,   908,  2429,  7078, -3172,  7078, -3172,
    7078, -3172,  7078,  2845,    89, -3172, -3172, -3172, -3172,  7078,
    7078,    -5, -3172, -3172, -3172,  1161, -3172, -3172,   993,  1002,
     648, -3172, -3172, -3172,   823,   206, 10560,  1103, -3172,  8316,
     974,   980, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,  1030,  1037,  1056,
    1065,  1092,  1095,  1098,  1101,  1110,  1581,  1103, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,  1120,  1137,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,  1145,  1129,  1163,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172,  5199, -3172, -3172,  1194, -3172, -3172,   755,  1252,
     755, -3172,  1245,  1245,   576,   576,  1325,   827, -3172, -3172,
   10560,   787, -3172, -3172,  1103,  1337,  1346,  1078,   612,   125,
    1383, -3172,  1406, -3172,  1385,   491,  1074,    99,    13,  1256,
    1201,  1201,  1201,  1201,  1201,  1201,  1150,  1201,  1201, -3172,
     -38, -3172,  1103,  1245, -3172,  1201,  1445,  1201,  1452,  1456,
   -3172,   905, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172,  1438, -3172,  6452, -3172, -3172,
    5816, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
     138, -3172, -3172, -3172, -3172, -3172, -3172, -3172,  1103, -3172,
    7704,  1413,  1413,  1177,  1416,   755,   755,   755,  1103,  1930,
   -3172,   827,  1433, -3172, -3172, -3172, -3172,   662,    38,  1238,
   -3172,  1103,  1103, -3172, -3172,  1436,  6452, -3172,  1415, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,   627, -3172,
   -3172, -3172,   966, -3172, -3172, -3172, -3172,  1485,  1468,  1441,
   -3172,  1367,  1201,  2246,   755, -3172,   724,  1201,   827,  1282,
   -3172,  1475,  1461,  1479,  1494, -3172, -3172,  1469,  1472,  1478,
    1481, -3172,   829, -3172, -3172, -3172,   -43,  1247,  1516,  1201,
     781,    45,    58,    64,    76,   437,  1201,  2246,  1170,  1389,
    1330,   726,  1524,   577,  1183,  1295,  1281,  1265,  1340,   995,
     234,   172,   563,  1314,  1409,   183,  1412,  1312,  1366,   896,
    1302,  1511,  2246,  1293,  1379,  1387,  1298,  1305,    44,  2246,
     171,  1309,  1363,   467,  1677,  1680,  1648, -3172,  1660,  1715,
    1703,  1707,  1710,  1299, -3172, -3172,  1606,  1394,  1062,  2246,
    1644,  1103,  2246,  1645,  2246,  1410, -3172,  1461, -3172,  1750,
    1725, -3172,  1727, -3172,  2246,   117,  1103,   177,  1103,  1116,
    1756, -3172,  1760, -3172, -3172,  1103,  1749,  1426,  1796,  1633,
    1600,  1657,  1775,  1776,  1763,  1764,  1768,  1770, -3172,  1001,
    1608,  1685,  1804,  1805,  1808,    85,  1784, -3172,  1686,  1486,
    1103,  1698,  1553,  2246,  1634,  1866, -3172, -3172, -3172,  1831,
   -3172,  1832,  1807,  1809, -3172, -3172,  1640, -3172,  1839,  1066,
    1161,  1161, 10560,  1624,  1161, -3172,  1161,  1879, -3172,  1880,
   -3172,  1895,   993,  1862, -3172, -3172,  1881,   209,  1889,  1877,
   -3172, -3172, -3172,  1909, -3172,  1849,  3916, -3172, -3172,  1796,
    1796, 10560, 10560, 10560, 10560, 10560, 10560, 10560, -3172, -3172,
    1862, -3172,  5132, -3172, -3172, -3172, -3172,   937, -3172, -3172,
    1925, -3172, -3172, -3172, -3172,   155, -3172,   181, -3172,  1796,
    1796, 10560,  1103,  1103, -3172, 10560, 10560, 10560, 10560, 10560,
   10560, 10560, 10560, 10560, 10560, 10560, 10560, 10560, 10560, -3172,
    1941, -3172,  1894, -3172, -3172, -3172, -3172, -3172,  1933,  1934,
    1936,  1942, -3172, -3172,   326, -3172,  1944,  3562,  1316,  1321,
    1201, -3172, -3172, -3172, -3172, -3172,  1188,  1946, -3172,  1950,
   -3172,  3113, -3172,   653, -3172,  1952,  1385,  1385,  1385,  1385,
   -3172,  1385,  1385, -3172,   124,   501,  1953,  1385,  1385,  1201,
    1955,  1956,  1959,  1960,  1962,  1964,  1201,  1965,  1966, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,   569, -3172,
   -3172,  1972,  1976,   763,  1977, -3172,   905, -3172, -3172,  1103,
    1987, 10560, -3172,  1893, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172,  3705,  1008,  1938,  1913,
    1915, -3172, -3172, -3172, -3172,  1967, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,  1103, -3172,
   -3172,  1969, -3172,  1970,  1602, -3172,  1320,  1103,   224,  1103,
   -3172,   192,  1463, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172,  7078, -3172, -3172,  1988, -3172,  1062, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172,  2246, -3172, -3172, -3172, -3172,
   -3172,  1132, -3172, -3172, -3172, -3172, -3172,  1629,  1838,  1765,
    1771,  1561, -3172,  1978,  1103,  1103, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172,  2246,    47,  1982,  1983,   -79,   749,
    2246,  1635,  1841,  1790,  1792, -3172,  1991,  1666,  1821,  2246,
    1814,   108,  1810,  1811,  2246,  2000,  2002,  1992, -3172,  2004,
   -3172, -3172,  1632, -3172,  2035,   185,   698,  2035,  1240, -3172,
   -3172, -3172,  2029,  2246,  1103,  1835,  1836,  1103,  1842,  2246,
    2246,  1940,  2246,  2246,  2036,  2246,  2246,  2246,  2246,  2246,
    1692,  2045,  2246,  2246,  2048,  2246,  2049,  2051,  2246,  2246,
    1709,  1730,  1919,  1884,  2246,  1874,  2246, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,  2246,   883,  2246,
   -3172, -3172,  2246, -3172,  1924,  1103, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172,  1103,  1103, -3172,  1103,  1103, -3172,
   -3172, -3172, -3172, -3172, -3172,  1413, 10560, -3172, -3172,  1343,
    1922, -3172, -3172,  1343, -3172, -3172, -3172,  1343,  2246,  1796,
   -3172, -3172, -3172, -3172, -3172, -3172,  1002,   648, -3172, -3172,
   -3172,  2246,  1796, -3172, -3172, -3172, -3172,  1320, -3172,  1561,
   -3172, -3172, -3172, -3172, -3172,   184,  1779, -3172,  2062,  2246,
    2246, -3172,  1103,  1818, -3172,  1103, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172,  1103, -3172,  2112, -3172, -3172,
   -3172,  3970, -3172, -3172,  1161,   398, -3172, -3172, -3172, -3172,
    2078,  2114, -3172,  1993,  2099, -3172, -3172, 10560, -3172, 10560,
   -3172, -3172,   646,  2055,  4633,  3958,  4122,  4377,  4419,  4682,
    4743,  2057,   707,  2066,  4779, -3172, -3172,  2131,  1883,  2124,
   -3172,   648, -3172,  2092,  2096,  2073,  2098,  5816,  2104,  2108,
    2903,  2903,  2903,  4164,  4164,  2903,  2903,  2903,  2903,  2903,
    1073,  1073,  1877,  1877, 12429, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172,   865, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172,  1117, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
     198,  2160, -3172, -3172, -3172,  1001,  1359,  1413,  1413, -3172,
    1994,  1995,   533, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172,  2148, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172,  1245,  1245,  1245,  1245,   442,  1245,  1245,   146,  1385,
    1245,  1385,  1245, -3172,  1245,  1245,  2170, -3172, -3172, -3172,
   -3172, -3172, -3172,  2177, -3172, -3172,   -38, -3172, -3172, -3172,
   -3172,  1413,  1244,  1201, -3172, -3172,  2178, -3172, -3172,  5419,
    2132,  2157,  3556, -3172, -3172,  7704, -3172,  1201,  1413, -3172,
    2136, -3172, -3172, -3172, -3172,  1201, -3172, -3172, -3172, -3172,
   -3172, -3172,  2147,  1201, -3172,   -38, -3172,  2142,  2143, -3172,
   -3172, -3172, -3172, -3172,   696, -3172, -3172, -3172,  2175, -3172,
    2130,  2158,  1203, -3172,  1926, -3172,  2161, -3172,  2133,  1882,
    3037,  1186,  1822,  1971,  1103,  1103,  2164, -3172,  2168,  2169,
    2172,  2246,  1945, -3172, -3172,  2022,  1979,  1103,  2173,  2176,
    2179,  1824,  1980,  1103,  1103, -3172, -3172,  2246,  2246,  2181,
    1856,  1103,  2188,  1103,  1103,  2189, -3172, -3172,  2239, -3172,
   -3172, -3172, -3172, -3172,  6452, -3172,  1103,  1103, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172,  2191, -3172,  1103,  1103,
   -3172, -3172,  2192,  2194,  1103,  1103,  2201,  1103,  2202,  2203,
    1062,  2204,  2205, -3172,  2206,  2207,  2214,  2215,  2225,  2246,
    1113,  2226,  2228, -3172,  2229, -3172,  2246,  2230,  2237,  2053,
    2246,  2246,  2246,  2244,  1920,  2245,  1506, -3172, -3172,  2678,
   -3172,  3293,  1148, -3172,  1103, -3172, -3172, -3172, -3172,  1103,
   -3172, -3172,   278, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
    5816, -3172,  2134, -3172,  2246, -3172, -3172, -3172,  2263,  2006,
     983,   670,  2272,  2273,  2277, -3172,  2276,  1103,  1103,  1103,
    2246,  2246,  1201,   184,  5507, -3172, -3172,  2149, -3172,  1103,
   -3172,  2130,  2251, -3172,  1161, -3172, -3172,  1161,  2314, -3172,
    2304,  2306,  4546,  4082, -3172, -3172, -3172, 10560, 10560, -3172,
   10560, 10560, 10560, 10560, -3172, -3172,  8690, 10560,  9064, 10560,
   -3172,  2261, 10560, -3172, -3172, -3172, -3172, -3172, 10560, -3172,
    1103,  1103, -3172, -3172, -3172, -3172, -3172,  1894, -3172,   326,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,   993,   917,  1434,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
    2321,  2321, -3172, -3172,  1194, -3172, -3172,  2346,  2349,  2351,
    2352, -3172, -3172, -3172, -3172,  1201, -3172, -3172,  1684, -3172,
    1201,  2353,  2354, -3172, -3172,  1103,  1062, -3172, -3172, -3172,
    1062,  1062,  1245,  2355,  1245,  2356,  2357,  2358, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,  3705,  3705,
   -3172, 10935,  7704,  2310,  2309,  2286,  2130, -3172, -3172,  1103,
   -3172, -3172,  1216, -3172, -3172,   143,  2121, -3172,   755,  2246,
    2246,  2123,  1241,  2318, -3172,  1419, -3172, -3172, -3172,   755,
   -3172,  2319,  6452, -3172, -3172, -3172, -3172,  2336,  2209,  2081,
   -3172, -3172,  2327, -3172, -3172,  2227, -3172, -3172,  2330, -3172,
   -3172, -3172, -3172,  1561,  2047,  2046, -3172,  2333,  2139,  1103,
    2311,  2335, -3172, -3172, -3172, -3172,  2340,   384, -3172,  2342,
     634,  1103,  2344, -3172, -3172, -3172,  2141,  1103,  2347,  2348,
     115, -3172,  2366,  2367, -3172,  2246,  2370, -3172,  2371,  2374,
   -3172,  2350, -3172,  2375,   188, -3172,   227, -3172, -3172, -3172,
    1273, -3172, -3172, -3172, -3172,  2376,  2377, -3172,  2385, -3172,
   -3172,  2388, -3172, -3172, -3172, -3172, -3172, -3172, -3172,  2389,
   -3172,  2390, -3172, -3172, -3172,  2391, -3172, -3172,  2211,  2392,
    2395,  2396, -3172,  2246, -3172,   985, -3172,  1413, -3172,  2397,
   -3172,  2166,  2105, -3172,  2071,  1491,  2150,  2060,  2295,  2258,
    2135,  2232,  2405,  1103,  2100,  2302,   -60,  2246,  2246,   167,
    2246,    11, -3172,  2420, -3172,  2456,  2034,  2037,  1059, -3172,
   -3172, -3172,  1461, -3172,  2425, -3172,  1413,  1290,  1103,  1201,
    2359, -3172, -3172,  2430, -3172, -3172, -3172, -3172,   -63,  2246,
   -3172,  1291, -3172,  2249,  1632, -3172,   161,  2432, -3172,  2001,
   -3172,  1403, -3172, -3172, -3172, -3172,  1026, -3172, -3172, -3172,
    1026,  2320,  1968, -3172, -3172,  2441, -3172, -3172,  2246,  1103,
   -3172, -3172,  2443,  1103,  1943, -3172,  1973,  2171,  2307,  2447,
    2307,  1320,    -3,  2307, -3172, -3172,  2448, -3172,  1103, -3172,
   -3172, -3172,  2035,  1103, -3172, -3172,  2424, -3172, -3172,  2473,
   -3172, -3172, -3172, -3172,  2471, -3172, -3172, 10560, 10560,  2457,
   10560, -3172, -3172, -3172, 10560, 10560, -3172,  2459,  2460,   868,
    2464,  2495, 10560, -3172,  2485,  2497, -3172,  1103, -3172, -3172,
   -3172, -3172, -3172, -3172,  2490,  2498, -3172, 10560, -3172, 10560,
    2345,  2393,  4558,  4601,  4845,  4879,  4914,  4928,   704,   525,
    5816,  2449,   895,   799,  2453,  2518,  4779,  5816, -3172, -3172,
    2481, -3172, -3172,  2520,   993,  1862,  1194, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172,   993,  1862, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,  2538, -3172,  2539,
   -3172, -3172, -3172,  7704,  2442, -3172,  7704,  2461, -3172, -3172,
   10935, -3172, -3172,  2491, -3172, -3172,  1103, -3172, -3172,  2494,
    2496,  2298, -3172, -3172, -3172,  2300,  1103,  1103, -3172,   993,
    1862,   104,   114, -3172,  1684, -3172, -3172, -3172, -3172, -3172,
     147, -3172, 11683,  1796, -3172, -3172, -3172, -3172,  2398, -3172,
     680, -3172, -3172,  2472, -3172,    50, -3172,  2246,  2213, -3172,
    1103,  2502,  1103, -3172, -3172,  2372,  2118,  2140, -3172,    33,
    2137,  1126,  1223, -3172, -3172,  2505,  2512,  2513, -3172,  1103,
    2515, -3172, -3172, -3172, -3172,  2489,  2517, -3172, -3172,  2523,
   -3172, -3172, -3172, -3172,  1336, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172,  2246, -3172, -3172, -3172,
    2525,   186,   159, -3172, -3172,  2184,   553,  1063,  2246,  2246,
      93,  1796,  2246,  2519,  2186,  2279, -3172,   562,  1796, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172,  2193,  2522, -3172, -3172,
     166,   166,   166,  2568, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172,  2243, -3172, -3172, -3172,  1103,  1103,  2246, -3172,  2508,
    1103, -3172,  2511,  1062, -3172, -3172,  2521,  1103, -3172, -3172,
    1103,  2524, -3172, -3172, -3172, -3172, -3172, -3172, -3172,  2526,
   -3172, -3172, -3172,  1339,  1042, -3172,  2246,  2527, -3172, -3172,
   -3172,  2416, -3172, -3172, -3172,  1103,  1103,  1561, -3172,  1103,
    2533,  1103, -3172,  2560, -3172, -3172, -3172,  1103, -3172, -3172,
   -3172,  2473,  1103,  1103,  2528, 10935,   205,   430,  3484,  5467,
    2242,  3526,  1667, -3172, -3172, 10560, -3172, 10560,   606, -3172,
   10560, -3172,    49,  2595,  2578,  4977,  5086, -3172, -3172, -3172,
   -3172,  2551, -3172, -3172,  1488,  2545, -3172, -3172, -3172, -3172,
   -3172, -3172,  1825,  2579,  2579,  1168,  2562, -3172,  1825,  2579,
    2579,  1026,  2564, 10560, 10560, -3172, -3172, -3172, -3172, -3172,
    2584, 10560, -3172,  9438, -3172,  2586, 10560,  2621,  9812, 10186,
    2549, 10560, -3172, -3172, -3172,  1356, -3172, -3172,   643, -3172,
   -3172, -3172,  2577, -3172, -3172,  1103,  1103, -3172, -3172, -3172,
    1103, -3172,  1103,  2580, -3172, 10560, -3172, -3172,  2556, -3172,
   -3172, -3172,  2557,  2246, -3172, -3172, -3172, -3172, -3172,  2472,
   -3172, -3172,  6452,  1201,  2308, -3172,  2315,  2585, -3172,  2588,
    2216,  2368, -3172, -3172, -3172, -3172, -3172, -3172,   384, -3172,
   -3172, -3172, -3172,  2591, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172,  2246,  2569, -3172,  1278,  2323,  1103,  1103,   406, -3172,
   -3172, -3172,   812,  2571,  2599,  2601, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172,  2262,   691,  -159,  1561,   691,
   -3172, -3172, -3172, -3172, -3172,  2469,  2411, -3172, -3172,  2360,
    2265,  2246, -3172, -3172, -3172, -3172, -3172,  2246,  2363,  1588,
    2608, -3172, -3172, -3172, -3172, -3172, -3172,  2246,  2130,  2583,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172,  2590, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172,  1103,  2592,  1103, -3172, -3172, -3172, -3172,
    2246, -3172, -3172,  2593,  2597, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172,  2610,  2616, -3172, 11310, -3172, -3172,  7704,  2596,
   10560, 12056,  5515,  5637, -3172, 12429,  5736, -3172,  1561,  2622,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172,  2674,  1103,  1597, -3172,
    2602, -3172,   852,  1103,  1649,   889, -3172, -3172, -3172, -3172,
    1597,   852,   889,  2604, -3172,  5288,  5321,  2628,  2629,   924,
     863,  2630,   972,  2634,  2635,   873,  2636,   877, -3172,  2637,
   -3172, -3172, 10560, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
    5370, 11683, -3172, -3172, -3172, -3172, -3172,  1105, -3172, -3172,
   -3172,  1561,  2364,  2246, -3172, -3172, -3172, -3172, -3172, -3172,
     451, -3172, -3172,  1418,  2369,  2373,  2378, -3172, -3172, -3172,
    1431, -3172,  2486, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
     734, -3172, -3172, -3172,  2450, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172,  2246,  1103,  2546,  2454, -3172, -3172,  2246,
   -3172,   422, -3172,  2001, -3172, -3172,  1136,  1268,    -4,   200,
      -2, -3172, -3172, -3172, -3172, -3172,  2174, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172,  2644,  2648,  2594,  1601, -3172, -3172,
    5816, -3172, -3172, -3172, -3172, -3172, -3172,  2650, -3172, -3172,
   -3172,  1103, -3172, -3172,  1103,  1395,  1103, -3172,  2579,  2579,
    2673, -3172, -3172, -3172, -3172, -3172,  2579,  2579,  1103, -3172,
   -3172, -3172, -3172, -3172,  2675, 10560, -3172, -3172, -3172,  2676,
   10560, -3172, 10560,  2705, -3172, 10560, -3172, -3172,  5769, -3172,
   -3172,  1618, -3172, -3172, -3172,  2246,  1349,  2394,  1103,  1103,
     406, -3172,  2661, -3172,  2246, -3172, -3172, -3172,  1103,   487,
    2559,  2561,   812,  2665,  2668, -3172,  2643,  2679,  1103,  1103,
    1103, -3172, -3172,  1440,  1201,   247,  1103,  1201,  1611,   441,
    2645,  1103, -3172, -3172,   -98,  1103, -3172,  2608, -3172, -3172,
    2493, -3172, -3172, -3172,   446, -3172, -3172,  2246,  1103,  2246,
    2680, -3172,  1103,  1103,    10,  1103,  2412,   703, -3172,  2684,
   -3172,  2246,  2221,  2223,  2246,  2246,  2688,   208, -3172,   -27,
     -10,   928,   587, -3172,   260, -3172,    -6, -3172, -3172, 11310,
   -3172, -3172, -3172,  2736, -3172, -3172, -3172, -3172,   615, 10560,
    2689,  2664, -3172, -3172,  2602,  1103, -3172,  1103,  1103,  1103,
    1649,  1649, -3172,  2690,  2691,  2692,  2669,  2694,  2698,  2706,
   -3172,  1103,  2458,   693, -3172,  1103,  2510,  1103,  2434,  2436,
    2702,   365,  2452,  2462,   229,   225, -3172,  2712, -3172,  2444,
    2445,  2446, -3172, -3172, -3172, -3172, -3172, -3172,  2714,  1795,
    1871, -3172, -3172, -3172, -3172,  2361, -3172,  2720,  1103,  1103,
    2722, -3172, -3172, -3172,  1418, -3172, -3172, -3172, -3172, -3172,
   -3172,  2723,  1201,  1201,  2724,  2725,  2726,  1201,  1201, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,  1840, -3172,  1103,
    2537,  2290,  2703,  1103,  1103,  1103,  2246,  2478,   330,    28,
    2322,  2399,  2246,  1103,  2466,   722,  -143,  1103,  2660,  2328,
   -3172,  2737, -3172,  1103,  2739, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172,  1103,  1103, -3172, -3172, -3172,
    1103,  1103, -3172, -3172, -3172,  2291, -3172,    67,   -62,   -69,
    2285,  -108,  2294,  2246,  2292,  2553,  2289,  2499,  2467,  2474,
    2271,  2751, -3172,    63,  1561,  2755, -3172,  1201,    63,  2756,
   -3172, -3172, -3172,  1103, -3172,  2246,   -12,  1103,  2565,  2246,
    2516,   333,  1561,   -36,  2427,  2574,  2697,   120,  2587,  2589,
     145,  2275,  2284,  2282, -3172,  2766, -3172,  1201,   106,  2778,
   -3172,  2280,  2283,  1201,  2780, -3172, -3172,  1444,  1675, -3172,
    5816,  2785, 10560, -3172,  2810,  2811, -3172, -3172, -3172, -3172,
   -3172, -3172, 10560, -3172, 10560, -3172, -3172,    54, -3172, -3172,
   -3172, -3172,  2246, -3172,  1103,  1103,  2543,  1103,  1103,  1103,
    1103,  2246,  1103,  1103,  1103,  1103,  1103, -3172, -3172,  2540,
   -3172,  1103,  1103,  1103, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,  2797,  2800, -3172,
   -3172,   734,  2801,  2802,   734,   734,   734,  2803,  2804, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,  2246,
    2379, -3172, -3172, -3172, -3172, -3172,   134,  1103,  1103, -3172,
   -3172, -3172, -3172,  2246,  1208, -3172, -3172,  1103,  1103, -3172,
    2246,  2246, -3172,  1103,  2246, -3172, -3172, -3172, -3172, -3172,
    2334,  2334,  2534,  2614, -3172,  1009,  1103,  1009,  2615,  1103,
    1103,  1103,  2541,  2381, -3172,  2246,  1103,  1103,  2681,  2246,
    1339,  2246,  1042,   150, -3172, -3172,  1103, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,  2246,  2246, -3172,
    1103, -3172,  1103,  1103,  1103, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172,  1237,  1103,  1103, -3172, -3172,  1103,  1103,  2246,
   -3172,  2246,  2246,  2246, -3172, -3172, -3172, -3172, -3172, -3172,
    2670,  2672, -3172, -3172, -3172, -3172, -3172,  2754, -3172,  5385,
    1103,  1103,  2814,  2793,  1561,  1561,   189, -3172, -3172, -3172,
    2246, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,   734,   734,
   -3172, -3172, -3172,   734,   734, -3172,  2246,  1372, -3172, -3172,
   -3172, -3172, -3172, -3172,  2402, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172,  2246, -3172, -3172,  1103,  1103, -3172, -3172, -3172,
   -3172,  2334, -3172,  1103,  2334, -3172, -3172,  1103,  2246, -3172,
   -3172, -3172,  1103, -3172, -3172, -3172, -3172,  1103,  2246, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172,  2407, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172,  1201,  1201, 11310,  2820,
   -3172, -3172, -3172, 10560, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172,  2415, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,  2341, -3172, -3172,
   -3172, -3172, -3172, -3172,  2809, -3172,  2836,   928, 10560, -3172,
   -3172,  2838, -3172
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
     584,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2259,     0,   583,   737,   739,   741,  1166,  1168,  1170,
    1172,  1176,  1178,  1180,  1238,  1247,  1249,  1251,  1253,  1255,
    1257,  1259,  1261,  1263,  1265,  1267,  1269,  1276,  1278,  1280,
    1282,  1284,  1286,  1288,  1292,  1294,  1296,  1349,  1487,  1489,
    1491,  1493,  1430,  1739,  1882,  1884,  1886,  1888,  1890,  1892,
    1894,  1896,  2071,  2073,  2157,  2243,  2245,  2247,  2249,  2251,
    2253,  2255,  2257,     1,   582,     0,  1005,   586,  1001,  1002,
       0,     0,     0,     0,     0,     0,     0,     0,  1023,  1024,
       0,   994,   995,   997,   998,   999,  1000,  1003,     0,     0,
    2202,     0,     0,     0,     0,   585,   587,   743,   746,   748,
     750,   752,   787,   987,   990,   992,  1004,     0,  1006,  1009,
       0,  1068,  1073,  1022,  1025,  1029,  1309,  1315,  1025,  1351,
    1025,  1442,  1025,  1368,  1025,  1029,  1025,  1709,  1025,  1726,
    1025,  1029,  1025,  1029,     0,  1029,  1025,  1929,  1025,  2018,
    1025,  2075,  1025,  1029,  1029,  2201,  2228,  2231,  2238,  1025,
    1025,  1029,   738,   740,   742,   872,   873,   884,   800,   801,
     879,   594,   876,   877,     0,     0,     0,     0,   895,     0,
       0,     0,   898,   874,   875,   896,   897,   899,   900,   901,
     902,   903,   904,   906,   907,   908,   905,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1304,  1306,
    1307,  1308,  1305,  1486,  1693,  1696,  1695,  1692,  1694,  1697,
    1698,  1699,  1702,  1704,  1700,  1701,  1703,  1705,     0,     0,
    1878,  1879,  1880,  1881,  2016,  2017,  2069,  2070,  2163,  2164,
    2165,  2166,  2167,  2168,  2169,  2170,  2172,  2173,  2174,  2175,
    2176,  2177,  2178,  2179,  2180,  2181,  2182,  2183,  2184,  2185,
    2186,  2188,  2189,  2190,  2191,  2192,  2193,  2194,  2195,  2196,
    2197,  2198,  2199,  2171,  2187,  2295,  2296,   894,   624,   625,
     634,   626,   627,   628,   629,   635,   636,   630,   631,   632,
     880,   735,   736,   633,   878,   888,   934,   935,   952,   933,
     936,   938,     0,   951,   937,  1298,  1300,  1299,     0,     0,
       0,  1298,   651,   651,     0,     0,     0,     0,  1295,   648,
       0,     0,   649,   589,  1079,     0,     0,     0,  1302,     0,
       0,  1182,     0,  1240,  1175,     0,     0,  1175,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1272,
       0,  1271,  1274,   651,  1741,  2259,     0,  2259,     0,     0,
    2260,  2261,  2256,    39,    40,    41,   592,   591,     2,     3,
       4,     5,     6,     7,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    42,    43,    44,    45,    46,
      47,    48,    49,    50,    51,    52,    53,    54,    55,    56,
      57,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    70,    71,    72,    73,    74,    75,    76,
      77,    78,    79,    80,    81,    82,    83,    84,    85,    86,
      87,    88,    89,    90,    91,    92,    93,    94,    95,    96,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     107,   108,   109,   110,   111,   112,   113,   114,   115,   116,
     117,   118,   119,   120,   121,   122,   123,   124,   125,   126,
     127,   128,   129,   130,   131,   132,   133,   134,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,   160,   161,   162,   163,   164,   165,   166,
     167,   168,   169,   170,   171,   172,   173,   174,   175,   176,
     177,   178,   179,   180,   181,   182,   183,   184,   185,   186,
     187,   188,   189,   190,   191,   192,   193,   194,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
     207,   208,   209,   210,   211,   212,   213,   214,   215,   216,
     217,   218,   219,   220,   221,   222,   223,   224,   225,   226,
     227,   228,   229,   230,   231,   232,   233,   234,   235,   236,
     237,   238,   239,   240,   241,   242,   243,   244,   245,   246,
     267,   268,   269,   270,   271,   272,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
     287,   288,   289,   290,   291,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
     262,   263,   264,   265,   266,   292,   293,   294,   295,   296,
     297,   298,   299,   300,   301,   302,   303,   304,   305,   306,
     307,   308,   309,   310,   311,   312,   313,   314,   315,   316,
     317,   318,   319,   320,   321,   322,   323,   324,   325,   326,
     327,   328,   329,   330,   331,   332,   333,   334,   335,   336,
     337,   338,   339,   340,   341,   342,   343,   344,   345,   346,
     347,   348,   349,   350,   351,   352,   353,   354,   355,   356,
     357,   358,   359,   360,   361,   362,   363,   364,   365,   366,
     367,   368,   369,   370,   371,   372,   373,   374,   375,   376,
     377,   378,   379,   380,   381,   382,   383,   384,   385,   386,
     387,   388,   389,   390,   391,   392,   393,   394,   395,   396,
     397,   398,   399,   400,   401,   402,   403,   404,   405,   406,
     407,   408,   409,   410,   411,   412,   413,   414,   415,   416,
     417,   418,   419,   420,   421,   422,   423,   424,   425,   426,
     427,   428,   429,   430,   431,   432,   433,   434,   435,   436,
     437,   438,   439,   440,   441,   442,   443,   444,   445,   446,
     447,   448,   449,   450,   451,   452,   453,   454,   455,   456,
     457,   458,   459,   460,   461,   462,   463,   464,   465,   466,
     467,   468,   469,   470,   471,   472,   473,   474,   475,   476,
     477,   478,   479,   480,   481,   482,   483,   484,   485,   486,
     487,   488,   489,   490,   491,   492,   493,   494,   495,   496,
     497,   498,   499,   500,   501,   502,   503,   504,   505,   506,
     507,   508,   509,   510,   511,   512,   513,   514,   515,   516,
     517,   518,   519,   520,   521,   522,   523,   524,   525,   526,
     527,   528,   529,   530,   531,   532,   533,   534,   535,   536,
     537,   538,   539,   540,   541,   542,   543,   544,   545,   546,
     547,   548,   549,   550,   551,   552,   553,   554,   555,   556,
     557,   558,   559,   560,   561,   562,   563,   564,   565,   566,
     567,   568,   569,   570,   571,     0,   593,     0,   788,   744,
     747,   754,   755,   756,   758,   757,   759,   760,   761,   762,
       0,   763,   764,   765,   766,   767,   768,   769,     0,   770,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   606,
     996,     0,     0,  1076,  1075,  1077,  1078,     0,     0,     0,
    2235,     0,     0,   595,   596,     0,     0,  1010,  1020,  1105,
    2076,  1496,  2116,  1352,  1443,  1369,  1712,  1727,  1748,  1908,
    1923,  1930,  2019,  2265,  2282,  1751,  2021,    13,  1026,     0,
    1104,     0,     0,   606,     0,  1111,     0,     0,     0,     0,
    1038,     0,  1052,     0,     0,  1313,  1317,     0,     0,     0,
       0,  1328,     0,  1624,  1625,  1495,     0,     0,     0,     0,
       0,  1614,  1615,     0,     0,     0,     0,   606,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   606,     0,
    1500,  1497,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   606,     0,     0,     0,     0,     0,     0,   606,
       0,     0,     0,     0,     0,     0,  1341,  1645,  1688,     0,
       0,     0,     0,     0,  1005,  1747,     0,     0,     0,   606,
       0,     0,   606,     0,   606,  1754,  1758,  1052,  1759,     0,
       0,  1772,     0,  1907,   606,     0,     0,     0,     0,     0,
       0,  1912,     0,  1925,  1922,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  2115,     0,
       0,     0,     0,     0,     0,  2140,  2155,  2264,     0,     0,
       0,     0,     0,   606,     0,   606,  2274,  2272,  2273,     0,
    2275,     0,     0,     0,  2281,  2288,     0,  2285,     0,   872,
     872,   872,     0,     0,   872,   894,   872,     0,   861,     0,
     615,     0,     0,     0,   618,   619,     0,     0,     0,   931,
     622,   821,   822,     0,   824,     0,     0,   730,   730,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   802,   805,
     801,   804,     0,   881,   808,   624,   625,   852,   803,   807,
     839,   836,   837,   838,   848,     0,   856,     0,   623,     0,
       0,   889,     0,     0,  1268,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   909,
       0,  1114,     0,  1113,  1291,  1289,  1290,   650,     0,     0,
       0,     0,  1283,  1125,     0,  1124,     0,     0,  1081,  1084,
       0,  1297,  2258,  1345,  1301,  1303,  1302,     0,  1177,     0,
    1169,     0,  1167,     0,  1174,     0,  1175,  1175,  1175,  1175,
    1432,  1175,  1175,  1898,  1175,  1175,     0,  1175,  1175,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2224,
    2219,  2222,  2220,  2221,  2223,  2225,  2226,  2227,     0,  2217,
    1275,     0,     0,     0,     0,  2252,  2261,  2248,  2250,  2262,
       0,     0,  1311,     0,   777,   574,   577,   579,   572,   573,
     575,   576,   578,   580,   581,   772,     0,   771,     0,     0,
       0,   657,   658,  1100,   659,     0,   991,  1071,  1069,  1070,
    1072,   607,   600,   603,   601,   604,   602,   605,     0,   608,
    2239,     0,  2230,     0,  2205,  2210,     0,  2206,     0,     0,
    2232,     0,     0,  2242,  2241,  2200,  1008,  1018,  1007,  1749,
    1750,  1025,  2020,  1027,     0,  1106,     0,  1034,  1030,  1031,
    1087,  1037,  1036,  1035,  1032,   606,  1107,  1050,  1054,  1108,
    1109,     0,  1310,  1359,  1448,  1377,  1526,     0,     0,     0,
       0,     0,  1544,     0,     0,     0,  1618,  1616,  1619,  1617,
    1620,  1622,  1621,  1623,   606,     0,     0,     0,     0,   606,
     606,     0,     0,     0,     0,  1642,     0,     0,     0,   606,
       0,     0,     0,     0,   606,     0,     0,     0,  1545,     0,
     609,   610,     0,   611,   612,     0,     0,   612,     0,  1518,
    1519,  1520,     0,   606,     0,     0,     0,     0,     0,   606,
     606,     0,   606,   606,     0,   606,   606,   606,   606,   606,
       0,     0,   606,   606,     0,   606,     0,     0,   606,   606,
       0,     0,     0,     0,   606,     0,   606,  1527,  1529,  1339,
    1343,  1686,  1690,  1528,  1721,  1736,  1752,   606,   606,   606,
    1773,  1760,   606,  1770,  1767,     0,  1761,  1755,  1756,  1054,
    1753,  1775,  1909,  1919,     0,     0,  1918,     0,     0,  1915,
    1920,  1921,  1911,  1910,  1045,   783,     0,  1059,  1060,     0,
       0,  1058,  1040,     0,  1041,  1056,  1039,     0,   606,     0,
    1926,  1927,  1942,  2028,  2078,  2117,     0,     0,   644,   643,
    2135,   606,     0,  2118,  2119,  2120,  2142,     0,  2141,     0,
    2145,  2143,  2144,  2148,  2146,  2131,  2137,  2153,     0,   606,
     606,  2161,     0,     0,  2276,     0,  2269,  2268,  2278,  2159,
    2267,  2266,  2283,  1087,  2286,     0,  2284,     0,   864,   870,
     868,     0,   800,   801,   872,     0,   869,   871,   863,   614,
     616,     0,   939,     0,     0,   940,   823,     0,   916,     0,
     731,   732,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   810,   853,   854,     0,     0,     0,
     882,     0,   883,     0,     0,   892,     0,   890,     0,     0,
     928,   926,   924,   921,   922,   923,   925,   927,   929,   930,
     917,   918,   919,   920,     0,  1233,  1231,  1232,  1216,  1219,
    1223,  1226,  1229,  1230,  1234,  1217,  1218,  1220,  1221,  1222,
    1224,  1225,  1227,  1228,  1235,  1236,  1237,  1118,  1119,  1120,
    1122,  1123,  1121,     0,  1116,  1281,  1277,  1285,  1287,  1129,
    1130,     0,  1127,  1293,   590,  1082,  1083,  1085,  1086,  1080,
       0,     0,  1171,  1179,  1181,     0,     0,   783,     0,  1192,
       0,  1213,     0,  1194,  1193,  1198,  1199,  1212,  1214,  1215,
    1183,  1191,     0,  1239,  1246,  1243,  1242,  1244,  1245,  1241,
    2158,   651,   651,   651,   651,     0,   651,   651,     0,  1175,
     651,  1175,   651,  1883,   651,   651,     0,  1262,  1254,  1264,
    1256,  1248,  1250,     0,  1258,  1260,     0,  1273,  1270,  1279,
    1740,   783,     0,     0,  1745,  2254,     0,  2263,  2244,     0,
     773,   779,     0,   745,   781,     0,   749,     0,     0,  1087,
       0,   988,  2240,  2229,  1074,     0,  2209,   666,   667,   665,
     668,  2212,  2213,     0,  2208,     0,  2215,     0,     0,  2234,
    2236,   597,   598,   599,     0,  1924,  1028,  1033,  1094,  1097,
    1112,     0,     0,  1055,     0,  1316,     0,  1312,  1324,  1029,
    1029,  1029,     0,     0,     0,     0,     0,  1535,     0,     0,
       0,   606,   606,  1584,  1586,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1640,  1644,   606,   606,     0,
       0,     0,     0,     0,     0,     0,  1606,  1605,  1427,  1608,
    1546,   642,   641,  1500,     0,  1500,     0,     0,  1532,  1503,
    1504,  1521,  1522,  1523,  1524,  1525,     0,  1497,     0,     0,
    1530,  1582,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1581,     0,     0,     0,     0,     0,   606,
       0,     0,     0,  1585,     0,  1539,   606,     0,     0,     0,
     606,   606,   606,     0,     0,     0,     0,  1327,  1054,     0,
    1691,  1029,  1029,  1762,     0,  1765,  1764,  1769,  1763,     0,
    1771,  1757,     0,  1917,  1916,  1913,  1914,   782,  1057,   777,
     785,  1067,  1061,  1043,   606,  1044,  1042,  1047,     0,  1029,
    1029,  1029,  2133,     0,     0,  2124,  2138,     0,     0,     0,
     606,   606,     0,  2132,     0,  2123,  2279,  2270,  2160,     0,
    2277,  1099,  2292,  2287,   872,   862,   866,   872,     0,   616,
       0,     0,     0,     0,   726,   728,   947,     0,     0,   932,
       0,     0,     0,     0,   953,   950,     0,     0,     0,     0,
     806,     0,     0,   840,   849,   857,  1708,  1707,     0,   893,
       0,     0,   911,   912,   914,   910,   915,     0,  1115,     0,
    1126,  1350,  1347,  1348,  1346,  1173,  1185,  1210,  1211,     0,
    1207,  1208,  1209,  1203,  1201,  1202,  1184,  1200,  1190,  1197,
       0,     0,  1187,  1186,   594,  1195,  1196,     0,     0,     0,
       0,  1431,  1433,  1437,  1440,     0,  1438,  1439,     0,  1441,
       0,     0,     0,  1897,  1906,     0,     0,  1901,  1904,  1899,
       0,     0,   651,     0,   651,     0,     0,     0,  1266,  1252,
    2218,  1744,  1743,  1742,  1746,  2246,   588,   775,     0,     0,
     789,   791,     0,     0,     0,     0,  1101,   989,  2204,     0,
    2211,  2207,     0,  2203,   993,     0,     0,  1021,     0,   606,
     606,     0,     0,     0,  1095,     0,  1087,  1110,  1053,     0,
    1048,     0,     0,  1314,  1322,  1326,  1361,     0,     0,     0,
    1353,  1354,     0,  1450,  1451,     0,  1444,  1445,     0,  1379,
    1384,  1386,  1386,     0,     0,     0,  1370,     0,     0,     0,
       0,     0,  1558,  1557,  1556,  1613,     0,     0,  1505,     0,
     606,     0,     0,  1594,  1593,  1604,     0,     0,     0,     0,
       0,  1583,     0,     0,  1571,   606,     0,  1547,     0,     0,
    1554,     0,  1425,     0,     0,   613,     0,  1501,  1502,  1611,
       0,  1498,  1499,  1549,  1541,     0,     0,  1562,     0,  1551,
    1537,     0,  1538,  1573,  1587,  1553,  1552,  1603,  1555,     0,
    1588,     0,  1590,  1591,  1540,     0,  1550,  1578,     0,     0,
       0,     0,  1576,   606,  1612,     0,  1342,     0,  1333,     0,
    1344,     0,     0,  1689,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   606,   606,   606,
     606,     0,  1655,     0,  1723,     0,     0,     0,     0,  1710,
    1713,  1715,  1052,  1714,     0,  1738,   783,     0,     0,     0,
       0,  1732,  1728,     0,  1766,  1768,  1774,  1868,     0,   606,
    1788,   606,  1786,     0,     0,  1778,   606,     0,  1792,  1869,
     784,     0,  1066,  1046,  1928,  1944,     0,  1945,  1935,  1937,
       0,     0,     0,  1931,  1932,     0,  2030,  2031,   606,     0,
    2022,  2023,     0,     0,     0,  2077,     0,     0,  2093,     0,
    2093,     0,     0,  2093,  2080,  2081,     0,  2084,     0,  2136,
    2121,  2122,   612,     0,  2149,  2150,  2147,   645,   646,  2127,
    2129,  2128,  2130,  2126,   594,   793,  2156,   889,   889,     0,
       0,   954,   955,   956,     0,     0,   964,     0,     0,     0,
       0,   985,   889,  2152,     0,   986,  2154,     0,  2280,  2162,
    2290,  2294,   865,   867,     0,     0,   941,     0,   885,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     810,     0,     0,     0,     0,     0,     0,   891,   620,   621,
       0,  1117,  1128,     0,  1204,  1205,     0,  1188,  1189,  1494,
    1488,  1490,  1492,  1435,   662,   663,   664,   660,   661,  1434,
    1436,  1887,  1885,  1902,  1905,  1900,  1903,     0,  1889,     0,
    1893,  2072,  2074,     0,   780,   777,     0,     0,   797,   798,
     792,   795,   796,     0,  1706,   751,     0,  2214,  2216,     0,
       0,     0,  1012,  1011,  1013,     0,     0,     0,  1019,  1090,
    1091,   648,   649,  1089,     0,  1096,  1098,  1049,  1051,  1319,
       0,  1318,     0,     0,  1357,  1360,  1087,  1446,     0,  1449,
    1371,  1087,  1372,  1404,  1373,  1408,  1374,   606,     0,  1378,
       0,     0,     0,  1565,  1567,     0,     0,     0,  1509,     0,
       0,     0,     0,  1507,  1568,     0,     0,     0,  1595,     0,
       0,  1542,  1563,  1643,  1626,     0,     0,  1569,  1572,     0,
    1548,  1559,  1564,  1165,     0,  1609,  1534,  1533,  1531,  1560,
    1561,  1543,  1536,  1592,  1589,  1610,   606,  1574,  1579,  1577,
       0,     0,     0,  1334,  1340,     0,     0,   606,   606,   606,
       0,     0,   606,     0,     0,     0,  1683,     0,     0,  1664,
    1665,  1666,  1662,  1682,  1681,  1667,     0,     0,  1687,  1716,
       0,     0,     0,     0,  1054,  1722,  1731,  1730,  1729,  1734,
    1733,     0,  1737,  1087,  1791,     0,     0,   606,  1779,     0,
       0,  1777,     0,     0,  1795,  1790,  1794,     0,  1784,  1776,
       0,  1802,  1062,  1063,  1064,  1065,   640,   639,  1980,  1989,
    1934,  1087,  1933,     0,     0,  1940,   606,     0,  1943,  1087,
    2027,  2024,  2026,  2029,  2095,     0,     0,     0,  2094,     0,
       0,     0,  2096,  2082,  2099,  2108,  2086,     0,  2079,  2134,
    2125,  2139,     0,     0,     0,   791,     0,     0,     0,     0,
       0,     0,     0,   983,   983,     0,   977,     0,     0,   979,
       0,  2271,     0,     0,     0,     0,     0,   684,   695,   696,
     682,     0,   685,   686,     0,     0,   689,   690,   694,   691,
     733,   692,     0,   708,   708,     0,     0,   734,     0,   708,
     708,     0,     0,     0,     0,   944,   945,   943,   946,   819,
       0,     0,   817,     0,   813,     0,     0,   811,     0,     0,
       0,   889,  1206,  1891,  1895,     0,   771,   790,     0,   786,
     799,   778,     0,  2233,  2237,     0,     0,  1016,  1017,  1093,
       0,  1325,     0,     0,  1365,     0,  1367,  1366,  1356,  1362,
    1355,   777,  1483,   606,  1382,  1380,  1381,  1383,  1385,  1404,
    1402,  1387,     0,     0,  1411,  1375,     0,     0,  1597,     0,
       0,     0,  1512,  1513,  1511,  1515,  1514,  1516,     0,  1506,
    1599,  1598,  1600,     0,  1596,  1636,  1641,  1570,  1428,  1138,
    1139,   606,     0,  1422,     0,     0,     0,     0,     0,  1424,
    1131,  1133,     0,  1164,     0,     0,  1575,  1336,  1337,  1335,
    1330,  1332,  1329,  1331,  1338,     0,   606,     0,     0,   606,
    1675,  1676,  1677,  1679,  1680,     0,     0,  1685,  1668,     0,
       0,   606,  1652,  1653,  1654,  1663,  1684,   606,     0,     0,
       0,  1724,  1718,  1719,  1720,  1717,  1711,   606,  1871,  1875,
    1781,  1782,  1780,  1856,  1783,  1856,  1816,  1796,  1785,  1870,
    1803,  1987,  1986,  1977,  1993,  1992,  2000,  1936,  2003,  2002,
    2010,  1938,  1941,     0,  2066,     0,  2092,  2091,  2085,  2088,
     606,  2087,  2083,  2100,     0,  2089,  2151,   647,   961,   794,
     975,   976,     0,     0,   969,     0,   858,   960,     0,     0,
       0,     0,     0,     0,   974,     0,     0,  2293,     0,     0,
     617,   942,   886,   887,   683,   687,   688,   693,   678,   676,
     674,   673,   675,   677,   672,   679,   701,     0,   718,   703,
     699,   709,   719,     0,     0,   720,   638,   637,   717,   727,
     723,   724,   725,   721,   729,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   855,     0,
     774,   776,     0,   958,   753,  1015,  1014,  1321,  1320,  1323,
       0,     0,  1358,  1481,  1452,  1447,  1387,     0,  1407,  1409,
    1410,     0,  1413,   606,  1602,  1566,  1510,  1517,  1508,  1601,
       0,  1429,  1421,  1134,     0,     0,     0,  1416,  1420,  1396,
       0,  1397,     0,  1423,   670,   669,   655,   671,  1140,   656,
    1141,  1137,  1426,  1580,     0,  1647,  1648,  1646,  1658,  1660,
    1659,  1656,  1657,   606,     0,     0,     0,  1673,  1678,   606,
     846,     0,  1735,  1869,  1873,  1877,     0,     0,     0,  1805,
       0,  1991,  1975,  1974,  1998,  2008,     0,  2064,  2032,  2025,
    2090,  2102,  2107,  2109,     0,     0,   962,     0,   959,   965,
     983,   984,   985,   983,   986,   968,   971,     0,   970,  2289,
    2291,     0,   697,   681,   680,     0,     0,   680,   708,   708,
       0,   710,   711,   712,   713,   714,   708,   708,     0,   948,
     949,   834,   818,   816,     0,     0,   814,   832,   812,     0,
       0,   830,     0,   828,   827,     0,   825,   913,     0,  1364,
    1363,  1453,  1485,  1406,  1405,   606,     0,     0,     0,     0,
       0,  1395,     0,  1412,   606,  1415,  1376,  1638,     0,     0,
       0,     0,     0,     0,     0,  1637,     0,     0,     0,     0,
       0,  1398,  1399,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1669,  1670,     0,     0,  1674,     0,  1725,  1872,
       0,  1789,  1859,  1857,  1860,  1787,  1793,   606,     0,   606,
       0,  1801,     0,     0,     0,     0,     0,     0,  1815,     0,
    1990,   606,     0,     0,   606,   606,     0,     0,  1979,  1994,
    2004,     0,     0,  2068,     0,  2097,     0,   973,   972,     0,
     793,   978,   809,   844,   841,   842,   843,   850,     0,     0,
       0,     0,   980,   702,   700,     0,   704,     0,     0,     0,
       0,     0,   722,     0,     0,     0,     0,     0,     0,     0,
     957,     0,     0,     0,  1484,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1480,     0,  1393,     0,
       0,     0,  1388,  1392,  1394,  1403,  1414,  1639,     0,     0,
       0,  1160,  1161,  1162,  1163,     0,  1634,     0,     0,     0,
       0,  1632,  1633,  1132,  1134,  1417,  1418,  1419,  1400,  1401,
     652,     0,     0,     0,     0,     0,     0,     0,     0,  1164,
    1672,  1649,  1650,  1651,  1661,  1671,   847,     0,  1876,     0,
       0,     0,     0,     0,     0,     0,   606,     0,     0,     0,
       0,     0,   606,     0,     0,     0,     0,     0,     0,     0,
    1855,     0,  1861,     0,     0,  1799,  1800,  1798,  1797,  1809,
    1806,  1812,  1813,  1814,  1807,     0,     0,  1810,  1804,  1982,
       0,     0,  1981,  1983,  1988,     0,  1978,     0,     0,     0,
       0,     0,     0,   606,     0,     0,     0,     0,  1963,  1965,
       0,     0,  1997,     0,     0,     0,  2007,     0,     0,     0,
     653,  1939,   654,     0,  2067,   606,     0,     0,     0,   606,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2059,     0,  2101,     0,     0,     0,
    2114,     0,     0,     0,     0,   963,   860,     0,     0,   793,
     966,     0,     0,   698,     0,     0,   705,   716,   715,   833,
     815,   831,     0,   829,     0,   826,  1454,     0,  1457,  1458,
    1459,  1456,   606,  1455,     0,     0,     0,     0,     0,     0,
       0,   606,     0,     0,     0,     0,     0,  1464,  1472,  1473,
    1482,     0,     0,     0,  1627,  1150,  1151,  1152,  1153,  1154,
    1155,  1156,  1157,  1158,  1159,  1635,  1630,     0,     0,  1631,
    1135,  1141,     0,     0,  1141,  1141,  1141,     0,     0,  1136,
    1824,  1825,  1826,  1827,  1828,  1829,  1830,  1831,  1821,   606,
       0,  1863,  1818,  1836,  1817,  1854,     0,     0,     0,  1849,
    1843,  1844,  1845,   606,   606,  1838,  1820,     0,     0,  1822,
     606,   606,  1819,     0,   606,  1874,  1862,  1858,  1808,  1811,
    2014,  2014,     0,     0,  1962,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1950,   606,     0,     0,     0,   606,
       0,   606,     0,     0,  1976,  2001,     0,  2012,  1996,  1995,
    1999,  2011,  2005,  2006,  2009,  2038,  2036,   606,   606,  2033,
       0,  2057,     0,     0,     0,  2052,  2037,  2060,  2063,  2062,
    2061,  2058,   606,     0,     0,  2034,  2035,     0,     0,   606,
    2039,   606,   606,   606,  2065,  2106,  2104,  2105,  2103,  2098,
       0,     0,  2113,  2110,   845,   851,   859,     0,   981,     0,
       0,     0,     0,     0,     0,     0,     0,  1466,  1460,  1461,
     606,  1476,  1475,  1478,  1477,  1479,  1462,  1463,  1103,  1102,
    1465,  1474,  1389,  1390,  1391,  1628,  1629,  1146,  1141,  1141,
    1148,  1147,  1149,  1141,  1141,  1839,   606,     0,  1847,  1846,
    1848,  1851,  1850,  1837,     0,  1852,  1835,  1823,  1834,  1833,
    1840,  1832,   606,  1985,  1984,     0,     0,  1971,  1972,  1973,
    1958,  2014,  1959,     0,  2014,  1952,  1948,     0,   606,  1951,
    1953,  1954,     0,  1968,  1964,  1969,  1966,     0,   606,  2013,
    2056,  2043,  2045,  2050,  2051,  2053,     0,  2054,  2048,  2049,
    2046,  2047,  2040,  2041,  2042,  2044,     0,     0,     0,     0,
     707,   706,   820,     0,  1467,  1468,  1470,  1469,  1471,  1144,
    1145,  1142,  1143,  1841,  1842,  1865,  1864,  1853,  2015,  1947,
    1960,  1956,  1961,  1957,  1946,  1949,  1955,     0,  1970,  2055,
    2112,  2111,   967,   982,     0,  1866,     0,     0,     0,  1867,
    1967,     0,   835
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,   -11,
     -84,    -7,  1512,  -963,  2796, -1048, -1445, -3172,  -161,  -172,
    1164,  1166,  1167, -3172, -3172, -3172, -3172,  -212, -3172, -3172,
   -1115, -3172, -2257, -1439, -1234, -3172,   544,     7,  -220, -2162,
    -853, -3171, -1092,   416, -1560,  -240,  -176, -1856, -3172,   510,
     512,   513,   515,   211,  -169,  -163,   213, -2615, -1540,   228,
   -3172, -3172, -3172, -3172,  1735, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,   -82, -3172,
   -3172, -3172, -3172,   964, -1689, -3172, -1255, -2377, -3172, -3172,
   -3172,   269, -3003, -3172, -3172,   479, -3172,  -214, -2955,  1292,
    -476, -1934, -2993,  2763, -2550, -2968,  1294,  -473, -3172,  1773,
   -3172,  1300, -3172, -3172, -3172, -3172, -1116, -3172, -3172, -1482,
     219, -1982,  -144, -1645, -3172, -3172,    37, -3172,   502, -2797,
   -3172, -3172, -3172, -1957, -3172, -3172, -3172, -3172, -2613,    42,
   -3172, -3172, -3172,     6,  2813, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172,   -32,  -110, -3172,  -142, -1649, -3172, -1099, -1515,
    -104, -1163, -1117, -3172,  -242, -3172, -3172, -3172,  1981, -3172,
   -3172, -3172,   820, -1393, -1698, -3172, -3172, -2622, -3172, -3172,
   -3172, -3172, -3172,  -315, -3172,   920,  -180, -3172,   922, -2374,
   -3172,  -325, -2873, -3172, -3172, -2020,  -196,  -336, -3172, -3172,
   -3172, -3172, -3172,  -317, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -1639, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
     540,  1688, -1658, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172,  -149, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172,   -15, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172,   805,   -18, -3172,  -158, -3172,   202, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172,  1072,  -493, -3172, -3172,   187, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172,   144, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,  -816, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172,   109, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172,   -66, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172,  -559, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172,  -378,  -393, -3172, -3172, -3172,
   -3172,  -567,  -392, -3172, -3172, -3172, -3172,  -565,  -390, -3008,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -1530,   338,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172,  1407, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172,   335, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172,  1180,  1222, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172,  1064,  1676, -3172, -3172, -3172, -3172, -3172,
   -3172, -3172, -3172, -3172, -3172, -3172, -3172, -3172
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,    23,    24,    25,    26,     2,     3,   115,   116,   994,
    1018,   333,  1392,  1393,  3037,  2885,  1895,  1190,   288,   289,
     290,   291,   292,   293,   294,   295,   296,   297,   298,   299,
     300,  2958,  2638,  3182,  1580,  2368,  2369,  3300,  1268,  3301,
    3391,  3027,  1365,  2449,  1821,  3028,  2947,  3095,  2711,  2712,
    2713,  2714,  2715,  2948,  2949,  2950,  2952,  2953,  3105,  2955,
    2716,  2722,  2410,  2411,  1640,  2014,  2015,   301,   302,   303,
     946,  1355,   117,  1344,   118,   119,   120,   121,  2466,  2118,
    1801,  1802,  2120,  1803,  1968,  1969,  1561,  1804,   122,  1343,
    2465,  2467,  2674,  2675,  2468,  2469,  2470,   304,  1229,  1230,
    3223,  1652,  1231,  1653,  1232,  1233,  1234,  3227,  3051,  1235,
    3228,  1236,  1237,  3077,  1186,   305,  1187,   306,   307,  1665,
    1666,   308,   309,   310,   311,  1684,  2045,  2430,  2420,   313,
    2392,  2471,  2919,  2472,  2682,  3229,  3617,  2925,  2920,  2394,
     123,   124,   125,  1030,   127,   128,   129,   998,  2143,  1834,
    1398,   130,  1019,  1031,  1032,  2150,  2151,  1842,  1418,  1843,
    1033,  1566,  1562,  2322,  1973,   131,   132,   987,   335,  1838,
    2495,  2145,  1839,  2001,  2002,  1809,  1810,  3467,   133,   134,
     135,  1410,  1034,  1264,  1713,  1714,  1276,  1721,  1722,  2819,
    2820,  3156,  2821,  2822,  2823,  3170,  3286,  3031,  1889,    27,
      28,    29,    30,  1295,    31,    32,    33,  1291,  2066,  2067,
    1752,  1706,   318,    34,  1293,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    46,   362,  1331,    47,
      48,    49,    50,    51,    52,    53,   319,    54,    55,    56,
     320,  1287,   314,   136,   137,  1846,  1421,  1036,  1422,  1847,
    1848,  2763,  2500,  2155,  2501,  1095,  1096,  2834,  2259,  1946,
    1520,  1947,  1948,  1730,    57,   138,  2162,  2771,  1849,   139,
    2768,  2769,   140,  2168,  1850,   141,  2506,  3132,  3267,  3131,
    2994,  2507,    58,    59,    60,    61,   142,  2177,  1851,   143,
    2778,  2510,  2511,  2998,  3142,  3023,  2997,  2781,  2512,  2514,
    2784,  3002,  3145,  2516,  2824,  2554,  2212,  3011,    62,  1765,
     144,  1478,  1475,  2189,  2532,  2533,  1482,  1906,   145,  1467,
    2213,  1097,  2545,  3155,  3287,  3010,  3277,  2546,  2200,  1456,
    1875,  2201,  1098,  3038,  3314,  2855,  2283,  1949,  1522,  1950,
    1099,  2292,  2293,   146,  2294,  1951,   147,  2862,   148,  2303,
    1952,   149,    63,  1333,  1015,   150,   151,  1538,  1117,  1118,
    1119,  1120,  1121,  1962,  2317,  2622,  2619,  2625,  2626,  3058,
    3190,  2318,  3059,  3199,  2319,  3341,  3056,  3183,  3184,  3344,
    3657,  3756,  3736,  2613,  2631,  2869,  3053,  3180,  3055,  2614,
      64,    65,    66,    67,    68,    69,    70,    71,  1768,   152,
     153,  1132,   154,  1401,   155,   156,  2335,  2643,  2644,  1979,
     157,  2641,  3381,  3560,  3562,  3680,  3208,  3207,  3063,  2642,
    2639,  3206,  3061,  3060,  2882,  2640,  2886,  3064,  3385,  3565,
    3209,  2887,  2890,  3065,  3389,  3571,  3210,  2891,  3568,  3673,
    1016,   158,  2342,  1980,   159,  2649,  3213,  3415,  3591,  3212,
    3068,  2650,    72,    73,   160,   161,  1981,  2356,  2659,  2357,
    2663,  2666,  2903,  3072,  3214,  3419,  3215,  2904,  3216,  3424,
    3609,   162,   163,  1595,  2362,  1596,  2359,  1155,  1982,  1156,
    1987,  2365,  2366,  2396,  1994,  1598,    74,   164,  1169,   988,
     165,  1816,  1824,  1388,  1822,  2130,  1827,  1328,  1329,   166,
     167,  1390,  1391,  2135,   168,    75,    76,    77,    78,    79,
      80,    81,    82,   371,  1340,   169,  1608,  2398,  1170,  1171,
     170,   171,  1178,  1613,  2929,  2692,  2401,  1614
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
     287,   945,  1228,   332,  1227,  1266,   948,   949,  1195,   126,
     332,   970,  2390,  1143,  1154,  1168,  1530,  1840,  1539,  1194,
    1564,   334,  1474,  1477,  1961,  3029,  2046,  1985,   370,  1394,
    1306,  1188,  1907,  1893,  1579,  1094,  1751,  2393,   181,  2044,
    3392,  1116,   329,  1130,  1226,  1142,  1642,  1643,  2068,  1131,
    2861,  2861,  2861,  1152,  1166,  1225,  1319,  1750,  3382,  1153,
    1167,  1177,   181,  1618,  1619,  1620,   329,  3547,  1626,  2664,
    1627,  2921,   330,  2645,  3545,  3386,  1663,  1664,  1794,  3420,
    1174,  3186,   993,  3200,  3224,   287,   332,   181,  2747,  1193,
    2782,   181,  2419,  2421,  2423,  2424,   330,   332,  1436,  2954,
    1500,   332,  2111,  1269,   974,  2954,  1037,  2589,  1038,  3226,
    1039,  1438,  1040,  2076,  1100,   982,  1101,  1440,  1102,   990,
    1122,   330,  3222,  1294,  1144,   330,  1145,  1320,  1146,  1442,
    1147,  1288,   181,  3201,  2927,  3587,   329,  1172,  1173,  2390,
    3157,  1861,  1041,  1332,   337,     4,     5,     6,  1294,    88,
      89,  2596,  2093,   993,  1021,   975,  1022,   126,   181,  1023,
    1024, -1088,    83,  1175,   993,  1865,   330,  1026,  1185,   181,
    2094, -1092,  1544,  3588,  1157,  2793,  1579,  3039,  1586,   287,
    1371,  3351,   287,   976,   977,   181,  1371, -1088, -1088,  3530,
     993,   181,   330,  1470,  1471,   181,   181, -1092, -1092,  3520,
    2543,   978,  1429,   330,  2051,  1372,  1373,  1374,  1375,  1224,
     181,  1372,  1373,  1374,  1375,  3551,  2095,  3426,  1307,   330,
    3697,  2760,   181,  1027,  2859,   330,  1028,  3311,  2479,   330,
     330,  1547,  2761,  3624,  3625,  3577,  1896,  1988,  1659,  1896,
       1,  1897,  1898,  1197,  1897,  2556,  1633,   321,  1021,  1829,
    1022,   316,   172,  1023,  1024,  1470,  1471,  2830,   181,  2615,
     365,  1026,  2910,  3365,  1661,  3040,  1345,  1301,   101,   102,
     103,   104,   105,   106,  3187,   107,  1830,  3606,  1896,  3387,
    1376,  1377,   991,  1897,  2557,  3191,  1376,  1377,  2038,     7,
    1769,   366,   330,  3366,   338,   315,   339,  2258,  1308,   316,
    2282,  3302,   173,  3463,  3464,  2096,  3367,     8,  1825,   324,
    3050,  1430,  1660,  2544,  1837,  3607,  1989,  1027,  3188,  1990,
    1028,  1866,  2860,   287,  1346,   340,  2590,  2597,  3312,  3313,
    3578,  2831,   341,  1158,     9,    10,  2395,  2845,  1662,   332,
     332,   332,   332,   332,   332,  3416,   332,   332,  3352,  2391,
    1198,  3531,   992,  1634,   332,  3029,   332,  1310,  1311,  1312,
    1313,  1314,  1315,  2306,  1317,  1318,  3521,  1545,   342,  3726,
     343,    11,   370,    12,   370,    13,  2480,  1548,  3626,    14,
    1501,  3368,   344,  1856,  1302,  2783,    15,    84,  1159,   317,
    1826,  1160,   345,  2097,  2992,  1347,  3468,  2809,  2810,  3552,
    2616,  1502,  1503,  1289,  3517,  3464,  1978,  3583,  3464,  1348,
    1349,  1350,  1351,  1352,  3029,  1812,  2126,   346,    16,  1984,
    3457,  3157,    17,   174,    85,  2617,  3616,  2812,  3202,    18,
      19,  2437,  2438,  2260,    86,  3224,  1587,   317,    87,  3589,
    2762,    88,    89,  1437,  3548,  3192,  2307,  3303,  2081,  3369,
    2832,  2308,  3549,   325,  2833,  3370,  1439,  3417,  3371,  3546,
    3226,  1588,  1441,  2395,  2963,  3465,  2082,  3230,    90,  2794,
    3231,  1589,  3222,  3222,  1443,  3189,  2391,  2827,  2828,  2928,
    1862,  1659,  2525,  3237,  3238,  3353,  3698,  2911,  2390,  2052,
    2053,  3240,  3241,  2846,  3383,  3307,   181,  1353,  2098,  3384,
     329,  2056,  1719,  3522,  3193,  3177,  1485,   336,  2006,   312,
    1991,  3388,  3590,  2038,  3727,  1321,  1881,  3203,  3595,  1992,
    3204,  3205,   983,   328,  1472,  1294,    91,  3225,    92,    93,
     330,  1486,    94,  3674,    95,  2731,  3147,  3194,  3466,  3469,
      96,  1986,    97,    98,    99,   347,   100,  3421,  3422,   322,
     323,   326,   327,  3423,  2665,  2007,  2309,   181,  1720,   363,
     101,   102,   103,   104,   105,   106,  3465,   107,  1505,  3465,
    2099,  1322,  1323,  1324,  1325,  1326,  1327,  3019,  2593,  3178,
    3543,  1963,  1964,  3566,  2732,  1303,  3392,  3596,  1476,  1899,
    1900,    20,  1899,  1900,   950,   979, -1088,  3418,  1304,  1305,
     321,   984,   985,   986,   316,  2100, -1092,  2606,  2083,  2084,
    2085,  3148,   108,  3020,  2526,  3458,  3658,  3659,   109,  1176,
    1579,  2086,  2087,  3141,   110,   111,  3599,  3316,  1509,  2113,
     348,  1899,  1900,   367,   368,   369,  1284,  2101,  3393,  3518,
    1285,  3308,  3584,  1384,  1385,  1386,  1590,  1591,  1592,  1593,
    1594,  2627,  1786,  1371,  1787,  1161,  1162,  3149,   181,  1753,
    1367,  1368,  1369,  2924,  3195,  3196,  3197,  1771,  1296,  1192,
    1193,  1354,  3394,  3741,  2982,   981,  3743,  1754,  1372,  1373,
    1374,  1375,  2527,  2310,  3459,  3198,   181,  3460,  1199,  2038,
     329,  1206,   330,  2390,  3279,  3280,  1297,  2301,  3428,  2072,
    2983,  3281,  3282,  3283,  3284,  2016,  3519,  1510,  1511,  1409,
    1371,  1512,  1163,  1164,  1165,   181,  3372,  2027,  3373,  3374,
     330,  2343,   993,  3375,  3376,  2344,  3377,   181,   364,  2017,
      88,    89,  3378,  3379,  1479,  1372,  1373,  1374,  1375,  2311,
    1755,   993,   317,  3380,  3021,  3022,   181,  2836,   181,   330,
     359,  2136,   329,  1376,  1377,  2345,  2312,  3266,  2313,   372,
      21,   330,  2314,  2729,    22,  1444,  2315,  2316,  1371,  1790,
    3429,  3150,  1480,   181,  2088,  2089,  1298,  2090,  1286,  3585,
     330,  2137,   330,  1513,  2809,  2810,  3395,  2730,  3164,   360,
    2028,  2662,  1445,  1372,  1373,  1374,  1375,  2968,  1756,  2970,
    1261,  1381,  2972,  1299,  2975,  2977,  3340,   330,  2772,  2736,
    1376,  1377,  2395,  2779,  2812,  1757,  1758,  2528,  1457,  2529,
    2661,  2530,   971,  2667,  2531,  2391,  3165,  1759,  2231,  1021,
     947,  1022,  1277,  3396,  1023,  1024,   181,  1514,  3414,  1262,
    3024,  3025,  1026,   972,  2767,  1515,  1481,  2774,  1414,   101,
     102,   103,   104,   105,   106,   973,   107,  2766,  2737,  2775,
    2776,  2138,   980,  1342,  1270,  1271,  3093,  3097,  1376,  1377,
     330,   361,  1273,  3115,   989,  2624,  3151,  2837,  3225,  3152,
    3153,  3154,  2738,  3122,  1516,  2838,  1358,  3125,  2402,  3397,
     996,  2403,  3398,  1458,  3166,  2676,  2677,  1411,  1027,  2685,
     331,  1028,  1371,  3093,  3097,  2839,   997,   181,  1791,  1556,
    2688,  1274,  1396,  3399,  2852,  3400,  3401,  2670,  3285,  3402,
    2346,  1263,  3116,  3356,  3403,  3342,  1241,  1372,  1373,  1374,
    1375,  3343,  3123,  2390,  3167,  3098,  3126,  1792,  2853,  2854,
    3168,   330,  3528,  2883,  2139,  2140,  2141,  1459,  2047,  2142,
    2048,  2894,   181,  1035,  2734,  1460,  1191,  3390,  3076,  3169,
    3029,   214,  1364,  1793,  1359,  1360,  1451,  1196,  1379,  1228,
    1452,  2433,  3106,  1655,  1656,  3404,   332,   332,  2735,  1761,
    1762,  1763,  1764,  3113,  1766,  1767,   330,  1770,  1772,   112,
    1774,  1775,  1133,  1275,   334,  1387,  1901,   113,   114,  3448,
    3449,  1867,  1376,  1377,  2454,  3305,  2347,  3114,  2455,  2456,
    3450,   332,  1379,  2777,   993,   332,   332,  2395,  2348,   181,
    2913,  1657,  1192,  1576,  1577,  1578,  1278,  1279,  2535,  1407,
    2391,  3118,  1189,  1412,  1413,  1188,  1188,  1188,   332,   -60,
    1188,  1191,  1188,    88,    89,   332,  1379,  2349,  1193,  2350,
     181,  3405,  1468,   330,   187,  3119,  1433,  1379,  1207,  1473,
    1473,   190,   191,  1446,  1208,   -60,   181,   -60,  2336,  1427,
     329,  1379,  1453,  1428,  3406,  1454,  1617,   214,  1379,  1399,
    1400,  1361,  1371,  1362,   330,  1179,   181,   181,  1209,  2866,
     181,  3407,  3035,  3036,   -60,  1210,  3099,  1364,  1379,  3107,
     330,  1379,  1180,  1379,  1181,  3099,  3107,  1372,  1373,  1374,
    1375,  1257,  1258,  1379,  1211,  1259,  1902,  1903,  1904,  1905,
     330,   330,   993,  1212,  1182,  2515,  2888,   181,  3408,  3409,
    3410,  3411,   993,  3412,  2608,  1954,  3413,   181,  1434,  1435,
    3492,  3493,  1021,  1868,  1022,  3497,  3498,  1023,  1024,  1564,
    1213,  2337,  1379,  1214,  1379,  1026,  1215,  1192,  1193,  1216,
     181,   330,   101,   102,   103,   104,   105,   106,  1217,   107,
    2240,   330,  1185,  1185,  1185,   287,  1224,  1185,  1239,  1185,
    1179,  3244,  1376,  1377,  1242,   181,  3246,   217,  3247,  1192,
    3134,  3249,   181,  2604,   330,  1240,  1361,  1180,  1362,  1181,
    2049,   181,  2050,  1241,   287,   287,   287,   287,   287,   287,
     287,  1027,  1284,  1844,  1028,   287,  1285,  1845,  1243,  1182,
    2868,  3181,  1183,  2351,  1184,   181,   330,  1371,  2352,   329,
    2353,  1363,   181,  2295,   287,   330,  1260,  2390,   287,   287,
     287,   287,   287,   287,   287,   287,   287,   287,   287,   287,
     287,   287,  1372,  1373,  1374,  1375,  1371,  2395,  1265,   330,
    1892,   181,  3425,  3084,  1490,  1491,   330,  2046,  1565,   332,
    2391,  2169,  2112,  1267,  1805,  2571,  3082,  1955,  2170,  2572,
    2044,  1372,  1373,  1374,  1375,  1550,  1551,  1729,  2148,  1192,
    1193,  1908,   181,  2296,  1556,   330,  1909,  1910,   332,  1786,
    1226,  2478,  2809,  2810,  3135,   332,  2798,  1021,  2799,  1022,
    1371,  1225,  1023,  1024,  1565,   181,  1776,  1183,  2607,  1184,
    1026,  1975,  2297,  1783,  1908,  1976,   330,  1376,  1377,  1909,
    2558,  1272,  2812,  2767,   287,  1372,  1373,  1374,  1375,  1135,
    2770,  1817,  1818,  1281,   181,  1021,  2766,  1022,  1819,   330,
    1023,  1024,  1282,  3185,  2171,  3136,  1376,  1377,  1026,  1371,
    1470,  1471,   993,   181,   181,  1725,  1726,   181,  2149,  1835,
    1727,  1728,  1136,  1137,  1283,  1820,  1027,  1138,   330,  1028,
    2057,  2058,  2059,  2060,  1372,  1373,  1374,  1375,  1971,  1290,
    1139,  2840,  2841,  1470,  1471,  1364,   181,   330,   330,  1140,
    2214,   330,  2216,  2298,  1379,  1195,  2938,  2939,  2940,  1294,
    1376,  1377,  1292,  2980,  1027,  2981,  1194,  1028,  2847,  1300,
    1473,  2808,  1309,  2884, -1607,  2856,  2941,  2942,  2943,  1334,
     330,  1336,  3137,  1379,  1316,  3138,  3139,   181,  1379,  1379,
    2489,  2490,  3140,   181,  1228,  1228,  1339,  2491,  1379,  1227,
     332,  1335,  2102,  1379,  2104,  2434,  2435,  3734,  1337,  1376,
    1377,  1891,  1338,  1218,  1219,  1622,  1623,  1221,  1882,  1341,
    2338,  3647,  1379,  1366,  3650,  3651,  3652,   330,  1379,  1379,
    1188,  1379,  1379,  1389,  1379,  1379,  1379,  1379,  1379,  1226,
    1382,  1379,  1379,  1395,  1379,  2486,  2487,  1379,  1379,  1397,
    1225,   999,  2032,  1379,  1402,  1379,  2602,  2603,  3622,  1403,
    3623,  1831,  1832,  1833,  2944,  2945,  1379,  1379,  1379,  2172,
    2173,  1379,  1404,  2339,  2758,  1405,  2174,  1406,  2175,  1415,
    1000,  2876,  1416,  2809,  2810,  2811,  1419,  3664,  3677,  3678,
    3679,  2077,  2078,  2079,  2080,  1417,  2091,  2092,  1967,   287,
    2103,  1420,  2105,  1423,  2106,  2107,  1424,  1379,  2935,  2936,
    1001,  2395,  1425,  2812,  2062,  1426,  3706,  2796,  2797,  1448,
    1379,  1555,  1556,  1432,  2391,  2061,  1820,  1450,  1473,  1431,
    2813,  1449,  1470,  1471,  1465,   181,  2814,  2255,  1379,  1379,
    1461,  2256,  1557,  2632,  2633,  2634,  2635,  1558,  2299,  2300,
    1218,  1219,   178,  1220,  1221,   181,  3014,  3015,  1455,  2898,
    3220,  3093,  3094,  2620,  1563,  2809,  2810,  1185,  1462,   330,
    1218,  1219,  1622,  1623,  1221,  1002,   995,  1463,  3729,  3730,
     287,  1003,   287,  3731,  3732,  1004,  1555,  1556,  1464,  1222,
    3161,  3162,  1135,  1218,  1219,  1622,  1623,  1221,   181,  3298,
    3299,  1224,  1224,  1192,  1193,  1483,   181,  1557,  1488,  1222,
    1005,  1484,  1558,  2815,  1487,  2578,  2816,  2817,  1489,  3251,
    1492,  2149,  1493,  2818,  1495,  1136,  1137,  3269,  3270,  1559,
    1138,  1496,  1222,  3252,  1621,  1560,  3221,  1498,  3253,  1497,
     330,  2917,  1499,  1139,  1218,  1219,  1622,  1623,  1221,  1200,
    3437,  3438,  1140,  3254,  1508,  2444,  2445,  2161,   181,  1201,
    1202,  1203,  1204,  1644,  1645,  1646,  1647,  1648,  1649,  1650,
    2122,  2123,  1507,  2054,  1654,  3101,  3102,  3103,  3104,  1238,
    1967,  2069,  1519,  1222,  1517,  2073,  2390,  1518,  1223,  2160,
    2166,  2176,   330,  1667,  1521,  2075,  2167,  1670,  1671,  1672,
    1673,  1674,  1675,  1676,  1677,  1678,  1679,  1680,  1681,  1682,
    1683,  3752,   951,   952,   953,   954,   955,   956,   957,   958,
     959,   960,  1523,   961,   962,   963,   964,   965,   966,   967,
    1006,  1624,   332,  1007,  1967,  2863,  2864,  1524,  1008,  3754,
    3041,  1525,  2985,  2986,  1526,  2257,   332,  1527,  1528,  1529,
    2114,  2125,  2291,  1532,   332,  1535,  3255,  1540,  1537,  1541,
    2215,  1542,   332,  1552,  2124,  2809,  2810,  1553,  3279,  3280,
    1565,  1567,  2128,  2482,  3761,  3281,  3282,  3283,  3284,  1568,
    2131,  1569,  1570,  1571,  2497,  1009,  2938,  2939,  2940,  1010,
    1011,  2290,  2302,  1799,   993,  2812,  1280,  1572,  1573,   181,
    1379,  1379,  1574,  3017,  1575,  1581,  2941,  2942,  2943,  1582,
    1188,  1583,  1584,  1188,  3256,  1585,  1379,  1379,  1597,  2333,
    2340,  2354,  1602,  1012,  1330,  2334,  2341,  2355,  1599,  1600,
    3089,  1603,  2457,   330,  2459,  1371,  1605,  1195,  1609,  1610,
     181,  1611,  1615,  1612,  1555,  1556,  1616,  1628,  1194,  1629,
    1013,  1631,  1218,  1219,  1622,  1623,  1221,   181,   969,  1364,
    1372,  1373,  1374,  1375,  1630,  1557,  2448,  1632,  1379,  1259,
    1558,  3257,  3258,  3259,   330,  1379,  1635,  2447,  1636,  1379,
    1379,  1379,  1637,  2493,  3260,  1658,  3261,  1559,  3262,  1715,
    1716,  2032,  1717,  1560,  2944,  2945,  3263,  3264,  1718,  1371,
    1723,  1800,  1732,  3143,   181,  3265,  1733,  2289,  1760,  1773,
    1014,  1777,  1778,  1379,  1371,  1779,  1780,  2156,  1781,   181,
    1782,  1784,  1785,  1226,  1372,  1373,  1374,  1375,  1788,  1379,
    1379,   332,  1789,  1795,  1225,  1376,  1377,  2389,   330,  1372,
    1373,  1374,  1375,  1798,  1685,  1806,  1807,  1185,  1808,  2373,
    1185,  1686,  1687,   330,  3475,  3476,  3477,  3478,  3479,  1815,
     287,   287,  1836,   287,   287,   287,   287,  1854,  1135,   287,
     287,   287,   287,  1855,  1811,   287,  1813,  1814,  1852,  2187,
    1853,   287,  1606,  1872,  1871,  1857,  2463,  2464,  2473,  1863,
    1864,  1021,  1873,  1022,  1874,  1877,  1023,  1024,  1876,  1376,
    1377,  1136,  1137,  1878,  1026,  1880,  1138,  1886,  1970,  1887,
    2395,  1890,  1883,  1884,  1376,  1377,    88,    89,  2499,  1139,
    1707,  1708,  1709,  2391,   332,  1894,  1888,  2446,  1140,   332,
    3480,  3481,  3482,  3483,  3484,  1364,  1911,  1914,  1915,  1364,
    1364,  2325,  2443,  1923,  1917,  1710,  1711,  2450,  1929,  1712,
    1920,  1930,  1892,   349,  2326,  1933,  1935,  1936,  1939,  1940,
    1027,  1941,  1959,  1028,  2389,  1944,  1942,  1974,  1378,  1995,
    1688,  1689,  1690,  1691,  1692,  1693,  1999,  1694,  1379,  1379,
    1587,  2004,  2008,  2009,  2492,   350,  2011,  2010,  2018,  2012,
    2026,  2013,  1226,  1218,  1219,  1622,  1623,  1221,   181,  2029,
    2031,  2036,  2494,  1225,  2637,  2037,  2038,  2039,  2637,   351,
    2040,   352,  1473,   353,  2041,  1021,  2055,  1022,  2070,  2071,
    1023,  1024,  2074,  2119,  2327,  3272,  2108,  2157,  1026,  1379,
    2158,  2159,  1222,  2109,  2115,   101,   102,   103,   104,   105,
     106,  2117,   107,  2127,  1379,  3295,  3296,  3297,  2129,  2133,
    2134,  1695,  1696,  1697,  1698,  1699,  1700,  1701,  1702,  1703,
    1704,  1705,  2144,  2146,  2190,  2147,  2152,  2154,  2153,  1103,
    1104,  2182,  2178,  2179,  2196,  2183,  2184,    88,    89,  2185,
    2193,  2191,  2197,  2194,  1027,  2205,  2195,  1028,  2204,   354,
     355,   356,  1379,   357,   358,  2207,  2210,  2211,  2219,  2223,
    2573,  2224,  1105,  1245,  1246,  1247,  1248,  1249,  2227,  2229,
    2230,  2232,  2233,  2234,  2235,  1371,  1379,  1379,  1379,  1379,
     181,  2236,  2237,  1250,  1251,  1252,  1253,  1254,  1255,  1256,
    1257,  1258,  2238,  2242,  1259,  2243,  2244,  2246,   332,  1967,
    1372,  1373,  1374,  1375,  2247,  1555,  1556,  2248,  1379,  2253,
    1379,  2252,  2254,  1891,   330,  1379,  2610,  3500,  3501,  3502,
    3503,  3504,  3505,  3506,  3507,  2636,  1557,    88,    89,  2636,
    2324,  1558,  2448,  2321,  2579,  2358,  1021,  1379,  1022,  2363,
    2360,  1023,  1024,  2447,  2361,  2400,  2404,  2397,  1563,  1026,
    1820,  2405,  1123,  2406,  2425,  2436,   101,   102,   103,   104,
     105,   106,  2439,   107,  3586,  2440,  2915,  2441,  2442,  2451,
    2452,  2458,  2460,  2461,  2462,  1376,  1377,  2474,  2475,  2476,
     287,   287,  2481,   287,  2485,  2488,  2498,   287,   287,  2745,
    2502,  2504,  2748,  2503,  2505,   287,  2508,  2509,  2517,  2518,
    2519,  2520,  2523,  2539,  2522,  1027,  2697,  2524,  1028,  2534,
     287,  2538,   287,  2566,  2541,  2542,  2575,  2698,  2699,  2700,
    2701,  1106,  2702,  2703,  2704,  2576,  1021,  2705,  1022,  2706,
    2707,  1023,  1024,  2547,  2548,  2708,  2709,  2550,  2551,  1026,
    2710,  2552,  2555,  2559,  2560,  2553,   101,   102,   103,   104,
     105,   106,  2561,   107,  2697,  2562,  2563,  2564,  2565,  2567,
    2582,  1124,  2568,  2569,  2574,  2698,  2699,  2700,  2701,  2580,
    2702,  2703,  2704,  2389,  2577,  2705,  1107,  2706,  2707,  2581,
    2585,  2583,  2584,  2708,  2709,  2587,  2588,  2598,  2717,  2599,
    1356,  2600,  2605,  2446,  2601,  1027,  2655,  2612,  1028,  2629,
    1370,  3628,  3629,  2630,  3631,  3632,  2623,  2646,  2648,  2611,
    2653,  2658,  2660,  2657,  2647,  2668,  1379,  2672,  3642,  3643,
    3644,  1125,  2673,  -984,  1134,  2678,  2656,  2683,  2684,  2412,
    2413,  2686,  2414,  2415,  2416,  2417,  2687,  2689,  2690,  2693,
    2328,  2329,  2733,  2330,  2426,  2694,  2739,  2740,  2331,  2741,
    2427,  2332,  2742,  1126,  2743,  2744,  2749,  2746,  2751,  2637,
    2755,  2753,  2756,  2754,  2957,  1379,  2780,  2786,  2773,  2788,
    2790,  2791,  2800,  3317,  2829,  1135,  1379,  1379,  1379,  2801,
    2802,  1379,  2804,  2805,  2806,  2795,  3724,  3725,  3318,  2792,
    2807,  1469,  2826,  2835,  2849,  2850,  2857,  2858,  1021,  2851,
    1022,  2865,  2873,  1023,  1024,  2875,  2867,  2893,  1136,  1137,
    2918,  1026,  1506,  1138,  2895,  2877,  1379,  2900,  2880,  3735,
    2881,  2343,  1364,  2908,  2930,  2931,  1139,  2934,  2937,  2959,
    2951,  2964,  2967,  1533,  2971,  1140,  1108,  1109,  1110,  1111,
    3708,  2973,  1473,   332,  2978,  1379,  2984,  2989,  1546,  2991,
    1549,  2993,  3004,  3003,  3001,  3005,  1473,  1554,  3009,  3007,
    3006,  2889,  3016,  3013,  1112,  3030,  3032,  1027,  3033,  1113,
    1028,  3043,  3034,  3044,  1114,  3046,  2859,  3054,  2389,  3074,
    3045,  2912,  1601,  3049,  3062,  3075,  3067,  3071,   287,  3090,
     287,  3073,  3079,   287,  3091,  3096,  3108,  3111,  3112,  3117,
    2809,  2810,  3120,  3163,  3121,  3124,  3127,  3144,  2999,  3158,
    3174,  3217,  3171,  3159,  2956,  3218,  3175,  3232,  3160,  3219,
    2636,  3211,  3239,  3243,  3245,  3248,   287,   287,  3275,  3288,
    2812,  3289,  3291,  3271,   287,  3292,   287,  1141,  3293,   287,
    3309,   287,   287,  2261,   287,  3355,  3294,  3348,  3319,  3320,
    3321,  3358,  3360,  2262,  3361,  3364,  3427,  3432,  3431,  3439,
    3440,  3441,  3442,  3443,  1668,  1669,  3444,  3452,   287,  1127,
    1128,  1129,  1379,  2263,  3454,  3445,  3455,  3456,  3447,  3470,
    3462,  3474,   332,  3461,  3471,  3472,  3473,  3486,  3322,  3489,
    3491,  3494,  3495,  3496,  3509,  3510,  3516,  3511,  3524,  3527,
    3000,  3523,  3533,  3485,  3535,  3534,  3537,  3323,  3542,  3550,
    1379,  3553,  3324,  3559,  3555,  3556,  3557,  3563,  3564,  3558,
    3561,  3026,  3570,  3574,  1135,  3325,  3592,  3580,  2264,  3326,
    3601,  3327,  3328,  3604,  3582,  1379,  3593,  1473,  1379,  3594,
    3329,  3602,  3603,  3330,  3078,  3608,  3610,  3613,  3611,  3597,
    1379,  3598,  3618,  2149,  1892,  1892,  1379,  2265,  2266,  3620,
    3621,  1797,  1138,  3630,  3645,  3641,  1379,  3646,  3648,  3649,
    3653,  3654,  3672,  1228,  3675,  1139,  3676,  3683,  3716,  3692,
    3717,  3687,  3718,  3722,  1140,  3656,  3723,  3753,  3757,  1667,
    1667,  3331,  2679,  3737,  1226,  1226,  2680,  2681,  3749,  1379,
    3688,  3755,  3758,  3759,  1667,  1225,  1225,  3762,  1041,  1823,
    2063,  1828,  2064,  2065,  3760,    88,    89,  2671,  2389,  2695,
    2759,  2696,  3290,   287, -1608, -1608, -1608,  1473,  2267,  3235,
    2268,  2718,  2269,  2719,  2720,  2270,  2721,  3236,  2271,  2960,
    1148,  3234,  2961,  2320, -1608, -1608, -1608, -1608, -1608,  1255,
    1256,  1257,  1258,  1641,  2909,  1259,  1858,  1859,  2962,  2750,
    2033,  3614,  1205,  2034,  3332,  3615,  1625,  3333,  3334,  3335,
    2979,  2035,  3087,  3083,  1115,  3336,  2496,  2431,  1383,  3490,
    3337,  2432,  3306,  3499,  1731,   287,  3130,  2513,  3133,  2220,
    3338,  2996,  3274,  3042,  3057,  3008,  3339,  3179,  3682,  3544,
    1473,  3569,  1379,  3694,  2272,  3572,  1913,  3696,  3573,  1916,
    2273,  2902,     0,  1993,  1021,  2132,  1022,  2906,  2110,  1023,
    1024,     0,  1796,     0,     0,     0,     0,  1026,     0,     0,
       0,     0,     0,     0,   101,   102,   103,   104,   105,   106,
       0,   107,  1379,     0,     0,     0,     0,     0,  1379,     0,
       0,     0,     0,     0,     0,  1891,  1891,  1960,     0,     0,
       0,     0,  2274,     0,     0,     0,     0,     0,     0,  1965,
    1966,     0,  2275,  2276,     0,     0,     0,     0,     0,  2277,
       0,  1972,     0,  1027,     0,  1972,  1028,     0,     0,  1972,
       0,  2278,     0,     0,     0,     0,  1149,     0,  2279,     0,
       0,  1150,     0,  2280,     0,     0,     0,    88,    89,     0,
    2281,     0,     0,     0,     0,     0,     0,     0,   287,     0,
       0,     0,     0,   287,  1998,   287,     0,  2000,   287,  1734,
       0,     0,  2163,     0,  1379,     0,     0,  2003,     0,     0,
       0,     0,     0,  1379,  1192,  1576,  1577,  1578,     0,     0,
       0,  3026,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   332,     0,     0,   332,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   187,     0,     0,     0,
       0,     0,     0,   190,   191,     0,  1379,     0,  1379,     0,
       0,     0,     0,     0,     0,     0,     0,  2922,     0,  2923,
    1379,     0,  2926,  1379,  1379,  2637,  1021,     0,  1022,  1735,
    3026,  1023,  1024,     0,     0,  2164,     0,     0,     0,  1026,
       0,     0,  2389,  1228,  1228,     0,   101,   102,   103,   104,
     105,   106,   287,   107,     0,  2965,  2966,     0,     0,  1151,
    1736,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1667,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1737,  1556,
       0,     0,     0,     0,     0,  1027,     0,  2990,  1028,     0,
       0,     0,     0,     0,     0,  1738,     0,     0,     0,  1739,
       0,     0,  1740,  1741,     0,     0,     0,  1742,     0,     0,
       0,   332,   332,     0,     0,     0,   332,   332,     0,   217,
       0,     0,     0,     0,     0,     0,     0,     0,  1743,     0,
       0,     0,     0,     0,     0,  1379,     0,     0,     0,     0,
       0,  1379,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1744,  1745,  1746,     0,  1747,  1748,  1749,     0,     0,
       0,     0,     0,     0,     0,     0,  1041,     0,     0,     0,
    2165,     0,     0,    88,    89,     0,  2636,     0,     0,     0,
       0,     0,  1379,     0,     0,     0,  2180,  2181,     0,     0,
       0,     0,     0,  1473,     0,     0,   332,     0,  2284,  2192,
       0,     0,     0,     0,  1379,  2198,  2199,     0,  1379,     0,
       0,  1473,  2285,  2206,  2889,  2208,  2209,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   332,     0,  2217,  2218,
       0,     0,   332,     0,     0,     0,     0,     0,     0,     0,
    2221,  2222,  3080,     0,  3605,   287,  2225,  2226,     0,  2228,
    3612,     0,     0,     0,     0,   287,     0,   287,     0,     0,
       0,  1379,  2241,     0,     0,     0,     0,     0,     0,     0,
    1379,     0,  1021,     0,  1022,     0,     0,  1023,  1024,     0,
       0,     0,  2286,  2287,     0,  1026,  2304,     0,     0,     0,
       0,  2305,   101,   102,   103,   104,   105,   106,     0,   107,
       0,     0,     0,     0,  3128,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1379,  2364,
    2367,  2370,     0,     0,    88,    89,     0,     0,   181,     0,
       0,  2399,  1379,  1379,     0,     0,     0,     0,     0,  1379,
    1379,  1027,     0,  1379,  1028,     0,     0,     0,     0,  1020,
       0,     0,     0,     0,  2288,     0,     0,  1245,  1246,  1247,
    1248,  1249,     0,     0,  1379,     0,     0,     0,  1379,  1473,
    1379,   332,  2428,  2429,     0,     0,     0,  1250,  1251,  1252,
    1253,  1254,  1255,  1256,  1257,  1258,  1379,  1379,  1259,  2889,
       0,     0,     0,  1245,  1246,  1247,  1248,  1249,     0,     0,
       0,  1379,     0,     0,     0,     0,     0,     0,  1379,     0,
    1379,  1379,  1379,  1250,  1251,  1252,  1253,  1254,  1255,  1256,
    1257,  1258,     0,  1021,  1259,  1022,     0,  2453,  1023,  1024,
    2916,     0,  1025,  1473,  1473,     0,  1026,     0,     0,  1379,
       0,  1724,     0,   101,   102,   103,   104,   105,   106,     0,
     107,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2121,  2477,     0,     0,     0,  1379,  1473,     0,     0,     0,
       0,   951,   952,   953,   954,   955,   956,   957,   958,   959,
     960,  1379,   961,   962,   963,   964,   965,   966,   967,     0,
       0,     0,  1027,     0,     0,  1028,     0,  1379,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1379,     0,     0,
    1029,  2521,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2537,     0,   332,   332,     0,     0,  2540,
       0,  2389,     0,     0,     0,     0,   287,     0,     0,   218,
       0,     0,     0,  3750,  3751,     0,     0,     0,     0,     0,
       0,  3430,     0,     0,     0,     0,     0,     0,     0,     0,
     219,   220,   221,   222,     0,     0,  3026,     0,     0,     0,
       0,   287,   951,   952,   953,   954,   955,   956,   957,   958,
     959,   960,     0,   961,   962,   963,   964,   965,   966,   967,
       0,     0,     0,     0,     0,  1380,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2586,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   223,     0,   969,     0,     0,
     951,   952,   953,   954,   955,   956,   957,   958,   959,   960,
    2609,   961,   962,   963,   964,   965,   966,   967,     0,  1408,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     224,   225,   226,   227,   228,   229,   230,   231,   232,   233,
       0,  2652,     0,  1447,     0,  2654,     0,     0,     0,     0,
       0,     0,     0,     0,  1466,     0,   234,   235,     0,     0,
    2669,     0,     0,     0,     0,  2367,     0,     0,  1494,     0,
       0,     0,     0,   968,     0,  1504,     0,     0,     0,     0,
       0,     0,     0,   236,     0,     0,     0,     0,   969,     0,
       0,     0,     0,     0,     0,  1531,     0,   237,  1534,  2691,
    1536,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1543,     0,     0,     0,     0,     0,     0,  1245,  1246,  1247,
    1248,  1249,     0,     0,  3619,     0,     0,     0,     0,   240,
     241,   242,   243,     0,     0,     0,   969,  1250,  1251,  1252,
    1253,  1254,  1255,  1256,  1257,  1258,     0,     0,  1259,  1604,
       0,  1607,     0,     0,     0,     0,     0,     0,     0,  1245,
    1246,  1247,  1248,  1249,     0,  1638,     0,     0,     0,     0,
       0,  1245,  1246,  1247,  1248,  1249,     0,     0,  2752,  1250,
    1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,  2757,  1639,
    1259,  1250,  1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,
       0,     0,  1259,     0,     0,     0,     0,   244,   245,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2005,
       0,     0,  2787,     0,  2789,   246,   247,     0,     0,     0,
       0,  2020,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  2803,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,   262,   263,   264,   265,
     266,   267,   268,   269,   270,   271,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   284,     0,
       0,     0,     0,  1245,  1246,  1247,  1248,  1249,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   285,   286,  1250,  1251,  1252,  1253,  1254,  1255,  1256,
    1257,  1258,     0,     0,  1259,     0,     0,  2870,  2871,     0,
       0,     0,  2874,  1245,  1246,  1247,  1248,  1249,     0,  2878,
       0,  2408,  2879,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1250,  1251,  1252,  1253,  1254,  1255,  1256,
    1257,  1258,     0,     0,  1259,  2409,     0,  2896,  2897,     0,
       0,  2899,     0,  2901,     0,  1245,  1246,  1247,     0,  2905,
       0,     0,     0,     0,  2364,  2907,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1250,  1251,  1252,  1253,  1254,
    1255,  1256,  1257,  1258,     0,  2021,  1259,  1041,     0,  1042,
       0,  1841,     0,     0,  1043,  1044,     0,     0,     0,     0,
       0,     0,     0,     0,  2946,     0,     0,     0,     0,     0,
    2946,     0,     0,     0,     0,     0,     0,     0,     0,  1045,
    1860,     0,     0,     0,     0,  1869,  1870,     0,  1046,     0,
       0,     0,     0,     0,     0,  1879,     0,     0,     0,     0,
    1885,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  2987,     0,  2988,     0,     0,     0,     0,  1912,
       0,  1047,     0,     0,     0,  1918,  1919,     0,  1921,  1922,
       0,  1924,  1925,  1926,  1927,  1928,     0,     0,  1931,  1932,
       0,  1934,     0,     0,  1937,  1938,     0,     0,     0,     0,
    1943,     0,  1945,  1021,     0,  1022,     0,     0,  1023,  1024,
       0,  1048,  1049,  1953,  1956,  1957,  1026,  1050,  1958,  3018,
       0,     0,     0,  1051,  1052,  1053,  1054,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1055,     0,     0,
       0,  1056,     0,  1057,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1977,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1983,     0,     0,
       0,     0,  1027,     0,     0,  1028,     0,     0,  1245,  1246,
    1247,  1248,  1249,     0,  1058,  1996,  1997,     0,  1059,     0,
    1060,     0,     0,     0,  1061,  3066,     0,  3069,  1250,  1251,
    1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,     0,  1259,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1245,  1246,  1247,  1248,  1249,     0,     0,     0,  1062,     0,
       0,     0,  1063,     0,     0,     0,  1064,  1065,     0,     0,
    1250,  1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,  3092,
    2022,  1259,     0,     0,     0,  3100,     0,     0,     0,     0,
       0,     0,     0,     0,  1066,     0,     0,     0,  1067,     0,
    1068,     0,     0,     0,     0,     0,     0,  1069,  1070,     0,
    1071,  1072,     0,     0,  1073,     0,     0,     0,     0,     0,
    1074,  1075,  2023,  1076,  1077,     0,     0,  1078,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1079,  1080,     0,     0,     0,  1081,  1082,     0,     0,     0,
       0,     0,     0,     0,  1083,     0,     0,     0,  1084,     0,
       0,  1085,  1086,     0,  1087,     0,  1088,     0,     0,  1089,
    1090,     0,     0,     0,     0,     0,  3173,  1245,  1246,  1247,
    1248,  1249,     0,     0,     0,     0,  1091,     0,  1092,  1245,
    1246,  1247,  1248,  1249,     0,     0,  1093,  1250,  1251,  1252,
    1253,  1254,  1255,  1256,  1257,  1258,     0,     0,  1259,  1250,
    1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,     0,
    1259,     0,     0,  3233,     0,     0,  2946,     0,  2946,     0,
       0,     0,  1245,  1246,  1247,  1248,  1249,     0,     0,     0,
    3242,     0,     0,     0,     0,     0,     0,     0,     0,  2407,
       0,     0,  1250,  1251,  1252,  1253,  1254,  1255,  1256,  1257,
    1258,  2723,     0,  1259,  1245,  1246,  1247,  1248,  1249,     0,
       0,  3273,     0,     0,     0,     0,     0,  2186,  2188,     0,
    3278,     0,     0,     0,  1250,  1251,  1252,  1253,  1254,  1255,
    1256,  1257,  1258,  2202,  2203,  1259,     0,     0,  3304,     0,
       0,     0,     0,  3310,  2724,     0,     0,  3315,     0,     0,
       0,     0,  2019,  1245,  1246,  1247,  1248,  1249,     0,     0,
    3346,     0,     0,     0,  3349,  3350,     0,  3354,     0,  3357,
       0,     0,     0,  1250,  1251,  1252,  1253,  1254,  1255,  1256,
    1257,  1258,     0,     0,  1259,  2239,     0,     0,     0,     0,
       0,     0,  2245,     0,     0,     0,  2249,  2250,  2251,     0,
       0,  2024,     0,     0,     0,     0,     0,  3433,     0,  3434,
    3435,  3436,     0,     0,  1245,  1246,  1247,  1248,  1249,     0,
       0,     0,     0,  3446,     0,     0,     0,  3451,     0,  3453,
    2323,     0,     0,     0,  1250,  1251,  1252,  1253,  1254,  1255,
    1256,  1257,  1258,     0,     0,  1259,  2371,  2372,     0,     0,
    1245,  1246,  1247,  1248,  1249,     0,     0,     0,     0,     0,
    3487,  3488,  2025,     0,     0,     0,     0,     0,     0,     0,
    1250,  1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,
       0,  1259,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  3508,     0,     0,     0,  3512,  3513,  3514,  2030,     0,
       0,     0,     0,     0,     0,  3526,     0,  3529,     0,  3532,
       0,     0,     0,     0,     0,  3536,  1245,  1246,  1247,  1248,
    1249,     0,     0,     0,     0,     0,     0,  3538,  3539,     0,
       0,     0,  3540,  3541,     0,     0,  1250,  1251,  1252,  1253,
    1254,  1255,  1256,  1257,  1258,     0,     0,  1259,     0,     0,
    1245,  1246,  1247,  1248,  1249,  3567,     0,     0,     0,     0,
    3567,     0,     0,     0,  2725,  3575,     0,     0,     0,  3579,
    1250,  1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,
       0,  1259,  3600,     0,     0,  1245,  1246,  1247,  1248,  1249,
       0,     0,     0,     0,     0,  2483,  2484,     0,  2726,  1245,
    1246,  1247,  1248,  1249,     0,  1250,  1251,  1252,  1253,  1254,
    1255,  1256,  1257,  1258,     0,     0,  1259,     0,     0,  1250,
    1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,     0,
    1259,  3633,  3634,  2727,  3636,  3637,  3638,  3639,  3640,     0,
       0,     0,     0,     0,     0,     0,  2536,  2728,  1245,  1246,
    1247,  1248,  1249,     0,     0,     0,     0,     0,     0,     0,
       0,  2549,     0,     0,     0,     0,     0,     0,  1250,  1251,
    1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,     0,  1259,
       0,     0,     0,     0,     0,     0,     0,     0,  3660,  3661,
    3662,     0,     0,     0,     0,     0,  2932,     0,     0,  3666,
    3667,     0,     0,     0,     0,  3670,     0,     0,     0,  2570,
       0,     0,     0,     0,     0,     0,     0,     0,  3681,     0,
       0,  3684,  3685,  3686,     0,     0,     0,     0,  3690,  3691,
       0,     0,     0,  2591,  2592,  2594,  2595,     0,  3699,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  3702,     0,  3703,  3704,  3705,  1245,  1246,  1247,
    1248,  1249,     0,     0,     0,  2618,  3709,  2621,     0,  3710,
    3711,     0,  2628,     0,     0,     0,     0,  1250,  1251,  1252,
    1253,  1254,  1255,  1256,  1257,  1258,     0,     0,  1259,     0,
       0,     0,  3720,  3721,  2651,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2933,     0,     0,     0,   175,
       0,   176,   177,   178,   179,   180,   181,     0,     0,     0,
     182,   183,     0,     0,     0,     0,     0,     0,   184,   185,
    1651,     0,     0,   186,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   187,   188,  3739,  3740,     0,
     189,     0,   190,   191,     0,  3742,   192,     0,     0,  3744,
       0,     0,     0,     0,  3746,  1244,     0,     0,     0,  3747,
    1245,  1246,  1247,  1248,  1249,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1250,  1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,
       0,  1259,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   193,   194,  1201,  1202,  1203,  1204,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209,   210,   211,     0,   212,     0,   213,     0,     0,
       0,   214,     0,     0,     0,     0,   215,     0,   216,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  1245,
    1246,  1247,  1248,  1249,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2785,     0,     0,     0,     0,   217,  1250,
    1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,     0,
    1259,     0,  1245,  1246,  1247,  1248,  1249,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3109,     0,     0,
       0,     0,  1250,  1251,  1252,  1253,  1254,  1255,  1256,  1257,
    1258,     0,  2825,  1259,     0,     0,     0,   218,     0,     0,
       0,     0,     0,  2842,  2843,  2844,     0,     0,  2848,     0,
    3110,  1245,  1246,  1247,  1248,  1249,     0,     0,   219,   220,
     221,   222,     0,     0,     0,     0,  1245,  1246,  1247,  1248,
    1249,  1250,  1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,
       0,     0,  1259,  2872,     0,     0,  1250,  1251,  1252,  1253,
    1254,  1255,  1256,  1257,  1258,     0,     0,  1259,     0,  3129,
    1245,  1246,  1247,  1248,  1249,     0,     0,     0,     0,     0,
       0,     0,  2892,   223,  3719,     0,     0,     0,     0,     0,
    1250,  1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,
       0,  1259,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  2116,     0,  1245,  1246,
    1247,  1248,  1249,     0,     0,     0,     0,     0,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,  1250,  1251,
    1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,     0,  1259,
       0,     0,     0,     0,   234,   235,     0,     0,     0,     0,
       0,     0,     0,     0,  2914,     0,  1245,  1246,  1247,  1248,
    1249,  2374,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   236,     0,     0,     0,     0,  1250,  1251,  1252,  1253,
    1254,  1255,  1256,  1257,  1258,   237,     0,  1259,     0,     0,
       0,   188,     0,     0,     0,     0,     0,     0,     0,  2995,
       0,   192,  3085,     0,     0,     0,   238,   239,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   240,   241,   242,
     243,  2375,  2376,     0,     0,  2377,  2378,  2379,  2380,  2381,
    2382,  2383,     0,     0,     0,     0,     0,  3012,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2384,     0,     0,  2385,  2386,     0,     0,     0,     0,     0,
       0,     0,   195,   196,   197,   198,   199,   200,   201,   202,
     203,   204,   205,   206,     0,     0,     0,  3047,  1245,  1246,
    1247,  1248,  1249,  3048,     0,     0,     0,  2387,     0,  2388,
       0,     0,     0,  3052,     0,   244,   245,     0,  1250,  1251,
    1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,     0,  1259,
       0,     0,     0,   246,   247,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  3086,     0,  3070,     0,     0,     0,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,   262,   263,   264,   265,   266,   267,
     268,   269,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   284,     0,     0,     0,
       0,     0,   218,     0,     0,     0,     0,  1245,  1246,  1247,
    1248,  1249,     0,     0,     0,     0,     0,     0,     0,   285,
     286,     0,     0,   219,   220,   221,   222,  1250,  1251,  1252,
    1253,  1254,  1255,  1256,  1257,  1258,     0,     0,  1259,     0,
    1245,  1246,  1247,  1248,  1249,     0,     0,     0,     0,     0,
       0,     0,     0,  3088,     0,     0,     0,     0,     0,  3146,
    1250,  1251,  1252,  1253,  1254,  1255,  1256,  1257,  1258,     0,
       0,  1259,     0,     0,     0,     0,     0,     0,   223,     0,
       0,     0,     0,     0,     0,     0,  3250,  1245,  1246,  1247,
    1248,  1249,     0,     0,     0,     0,     0,     0,     0,  3172,
       0,     0,     0,     0,     0,  3176,     0,  1250,  1251,  1252,
    1253,  1254,  1255,  1256,  1257,  1258,     0,     0,  1259,     0,
       0,     0,     0,   224,   225,   226,   227,   228,   229,   230,
     231,   232,   233,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   234,
     235,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   236,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     237,  3268,     0,     0,     0,     0,     0,     0,     0,     0,
    3276,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   240,   241,   242,   243,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  3345,     0,  3347,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  3359,     0,     0,
    3362,  3363,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     244,   245,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   246,   247,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   248,   249,   250,   251,   252,
     253,   254,   255,   256,   257,   258,   259,   260,   261,   262,
     263,   264,   265,   266,   267,   268,   269,   270,   271,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,   284,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  3515,     0,     0,     0,     0,     0,  3525,     0,
       0,     0,     0,     0,   285,   286,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  3554,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  3576,     0,     0,     0,  3581,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  3627,     0,
       0,     0,     0,     0,     0,     0,     0,  3635,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  3655,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  3663,
    3665,     0,     0,     0,     0,     0,  3668,  3669,     0,     0,
    3671,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  3689,     0,     0,     0,  3693,     0,  3695,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  3700,  3701,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  3707,     0,
       0,     0,     0,     0,     0,  3712,     0,  3713,  3714,  3715,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  3728,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  3733,     0,     0,   373,   374,   375,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  3738,     0,
       0,     0,     0,     0,     0,     0,   376,   377,     0,     0,
       0,     0,     0,     0,  3745,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  3748,   378,   379,   380,   381,   382,
     383,   384,   385,   386,   387,   388,   389,   390,   391,     0,
       0,     0,   392,   393,   394,   395,   396,   397,   398,   399,
     400,   401,   402,   403,   404,   405,   406,   407,   408,   409,
     410,   411,   412,   413,   414,     0,     0,     0,     0,   415,
     416,   417,   418,   419,   420,   421,   422,   423,   424,   425,
     426,   427,   428,   429,   430,   431,   432,   433,   434,   435,
     436,   437,   438,   439,   440,   441,   442,   443,   444,   445,
     446,   447,   448,   449,   450,   451,   452,   453,   454,   455,
     456,   457,   458,   459,   460,   461,   462,   463,   464,   465,
     466,   467,   468,   469,   470,   471,   472,   473,   474,   475,
     476,   477,   478,   479,   480,   481,   482,     0,     0,     0,
       0,   483,   484,   485,   486,   487,   488,   489,   490,   491,
     492,   493,   494,   495,   496,   497,   498,   499,   500,   501,
     502,   503,   504,   505,   506,   507,   508,   509,   510,   511,
     512,   513,   514,   515,   516,   517,   518,   519,   520,   521,
     522,   523,   524,   525,   526,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,   539,   540,   541,
     542,   543,   544,   545,   546,   547,   548,   549,   550,   551,
     552,   553,   554,   555,   556,   557,   558,   559,   560,   561,
     562,   563,   564,   565,   566,   567,   568,   569,   570,   571,
     572,   573,   574,   575,   576,   577,   578,   579,   580,   581,
     582,   583,   584,   585,   586,   587,   588,   589,   590,   591,
     592,   593,   594,     0,     0,     0,     0,     0,   595,   596,
     597,   598,   599,   600,   601,   602,   603,   604,   605,   606,
     607,   608,   609,   610,   611,   612,   613,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,   624,   625,   626,
     627,   628,   629,   630,   631,   632,   633,   634,   635,   636,
     637,   638,   639,   640,   641,   642,   643,   644,   645,   646,
     647,   648,   649,   650,   651,   652,   653,   654,   655,   656,
     657,   658,   659,   660,   661,   662,   663,   664,   665,   666,
     667,   668,   669,   670,   671,   672,   673,   674,   675,   676,
     677,   678,   679,   680,   681,   682,   683,   684,   685,   686,
     687,   688,   689,   690,   691,   692,   693,   694,   695,   696,
     697,   698,   699,   700,   701,   702,   703,   704,   705,   706,
     707,   708,   709,   710,   711,   712,   713,   714,   715,   716,
     717,   718,   719,   720,   721,   722,   723,   724,   725,   726,
     727,   728,   729,   730,   731,   732,   733,   734,   735,   736,
     737,   738,   739,   740,   741,   742,   743,   744,   745,   746,
     747,   748,   749,   750,   751,   752,   753,   754,   755,   756,
     757,   758,   759,   760,   761,   762,   763,   764,   765,   766,
     767,   768,   769,   770,     0,     0,   771,   772,   773,   774,
     775,   776,   777,   778,   779,   780,   781,   782,   783,   784,
     785,   786,   787,   788,   789,   790,   791,   792,   793,   794,
     795,   796,   797,   798,   799,   800,   801,   802,   803,   804,
     805,   806,   807,   808,   809,   810,   811,   812,   813,   814,
     815,   816,   817,   818,   819,   820,   821,   822,   823,   824,
     825,   826,   827,   828,   829,   830,   831,   832,   833,   834,
     835,   836,   837,   838,   839,   840,   841,   842,   843,   844,
     845,   846,   847,   848,   849,   850,   851,   852,   853,   854,
       0,   855,   856,   857,   858,   859,   860,   861,   862,   863,
     864,   865,   866,   867,   868,   869,   870,   871,   872,   873,
     874,   875,   876,   877,   878,   879,   880,   881,   882,   883,
     884,   885,   886,   887,   888,   889,   890,   891,   892,   893,
     894,   895,   896,   897,   898,   899,   900,   901,   902,   903,
     904,   905,   906,   907,   908,   909,   910,   911,   912,   913,
     914,   915,   916,   917,   918,   919,   920,   921,   922,   923,
     924,   925,   926,   927,   928,   929,   930,   931,   932,   933,
     934,   935,   936,   937,   938,   939,   940,   941,   942,   943,
     944,   373,   374,   375,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   376,   377,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   378,   379,   380,   381,   382,   383,   384,   385,   386,
     387,   388,  1017,   390,   391,     0,     0,     0,   392,   393,
     394,   395,   396,   397,   398,   399,   400,   401,   402,   403,
     404,   405,   406,   407,   408,   409,   410,   411,   412,   413,
     414,     0,     0,     0,     0,   415,   416,   417,   418,   419,
     420,   421,   422,   423,   424,   425,   426,   427,   428,   429,
     430,   431,   432,   433,   434,   435,   436,   437,   438,   439,
     440,   441,   442,   443,   444,   445,   446,   447,   448,   449,
     450,   451,   452,   453,   454,   455,   456,   457,   458,   459,
     460,   461,   462,   463,   464,   465,   466,   467,   468,   469,
     470,   471,   472,   473,   474,   475,   476,   477,   478,   479,
     480,   481,   482,     0,     0,     0,     0,   483,   484,   485,
     486,   487,   488,   489,   490,   491,   492,   493,   494,   495,
     496,   497,   498,   499,   500,   501,   502,   503,   504,   505,
     506,   507,   508,   509,   510,   511,   512,   513,   514,   515,
     516,   517,   518,   519,   520,   521,   522,   523,   524,   525,
     526,   527,   528,   529,   530,   531,   532,   533,   534,   535,
     536,   537,   538,   539,   540,   541,   542,   543,   544,   545,
     546,   547,   548,   549,   550,   551,   552,   553,   554,   555,
     556,   557,   558,   559,   560,   561,   562,   563,   564,   565,
     566,   567,   568,   569,   570,   571,   572,   573,   574,   575,
     576,   577,   578,   579,   580,   581,   582,   583,   584,   585,
     586,   587,   588,   589,   590,   591,   592,   593,   594,     0,
       0,     0,     0,     0,   595,   596,   597,   598,   599,   600,
     601,   602,   603,   604,   605,   606,   607,   608,   609,   610,
     611,   612,   613,   614,   615,   616,   617,   618,   619,   620,
     621,   622,   623,   624,   625,   626,   627,   628,   629,   630,
     631,   632,   633,   634,   635,   636,   637,   638,   639,   640,
     641,   642,   643,   644,   645,   646,   647,   648,   649,   650,
     651,   652,   653,   654,   655,   656,   657,   658,   659,   660,
     661,   662,   663,   664,   665,   666,   667,   668,   669,   670,
     671,   672,   673,   674,   675,   676,   677,   678,   679,   680,
     681,   682,   683,   684,   685,   686,   687,   688,   689,   690,
     691,   692,   693,   694,   695,   696,   697,   698,   699,   700,
     701,   702,   703,   704,   705,   706,   707,   708,   709,   710,
     711,   712,   713,   714,   715,   716,   717,   718,   719,   720,
     721,   722,   723,   724,   725,   726,   727,   728,   729,   730,
     731,   732,   733,   734,   735,   736,   737,   738,   739,   740,
     741,   742,   743,   744,   745,   746,   747,   748,   749,   750,
     751,   752,   753,   754,   755,   756,   757,   758,   759,   760,
     761,   762,   763,   764,   765,   766,   767,   768,   769,   770,
       0,     0,   771,   772,   773,   774,   775,   776,   777,   778,
     779,   780,   781,   782,   783,   784,   785,   786,   787,   788,
     789,   790,   791,   792,   793,   794,   795,   796,   797,   798,
     799,   800,   801,   802,   803,   804,   805,   806,   807,   808,
     809,   810,   811,   812,   813,   814,   815,   816,   817,   818,
     819,   820,   821,   822,   823,   824,   825,   826,   827,   828,
     829,   830,   831,   832,   833,   834,   835,   836,   837,   838,
     839,   840,   841,   842,   843,   844,   845,   846,   847,   848,
     849,   850,   851,   852,   853,   854,     0,   855,   856,   857,
     858,   859,   860,   861,   862,   863,   864,   865,   866,   867,
     868,   869,   870,   871,   872,   873,   874,   875,   876,   877,
     878,   879,   880,   881,   882,   883,   884,   885,   886,   887,
     888,   889,   890,   891,   892,   893,   894,   895,   896,   897,
     898,   899,   900,   901,   902,   903,   904,   905,   906,   907,
     908,   909,   910,   911,   912,   913,   914,   915,   916,   917,
     918,   919,   920,   921,   922,   923,   924,   925,   926,   927,
     928,   929,   930,   931,   932,   933,   934,   935,   936,   937,
     938,   939,   940,   941,   942,   943,   944,   373,   374,   375,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   376,   377,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   378,   379,   380,
     381,   382,   383,   384,   385,   386,   387,   388,   389,   390,
     391,     0,     0,     0,   392,   393,   394,   395,   396,   397,
     398,   399,   400,   401,   402,   403,   404,   405,   406,   407,
     408,   409,   410,   411,   412,   413,   414,     0,     0,     0,
       0,   415,   416,   417,   418,   419,   420,   421,   422,   423,
     424,   425,   426,   427,   428,   429,   430,   431,   432,  1357,
     434,   435,   436,   437,   438,   439,   440,   441,   442,   443,
     444,   445,   446,   447,   448,   449,   450,   451,   452,   453,
     454,   455,   456,   457,   458,   459,   460,   461,   462,   463,
     464,   465,   466,   467,   468,   469,   470,   471,   472,   473,
     474,   475,   476,   477,   478,   479,   480,   481,   482,     0,
       0,     0,     0,   483,   484,   485,   486,   487,   488,   489,
     490,   491,   492,   493,   494,   495,   496,   497,   498,   499,
     500,   501,   502,   503,   504,   505,   506,   507,   508,   509,
     510,   511,   512,   513,   514,   515,   516,   517,   518,   519,
     520,   521,   522,   523,   524,   525,   526,   527,   528,   529,
     530,   531,   532,   533,   534,   535,   536,   537,   538,   539,
     540,   541,   542,   543,   544,   545,   546,   547,   548,   549,
     550,   551,   552,   553,   554,   555,   556,   557,   558,   559,
     560,   561,   562,   563,   564,   565,   566,   567,   568,   569,
     570,   571,   572,   573,   574,   575,   576,   577,   578,   579,
     580,   581,   582,   583,   584,   585,   586,   587,   588,   589,
     590,   591,   592,   593,   594,     0,     0,     0,     0,     0,
     595,   596,   597,   598,   599,   600,   601,   602,   603,   604,
     605,   606,   607,   608,   609,   610,   611,   612,   613,   614,
     615,   616,   617,   618,   619,   620,   621,   622,   623,   624,
     625,   626,   627,   628,   629,   630,   631,   632,   633,   634,
     635,   636,   637,   638,   639,   640,   641,   642,   643,   644,
     645,   646,   647,   648,   649,   650,   651,   652,   653,   654,
     655,   656,   657,   658,   659,   660,   661,   662,   663,   664,
     665,   666,   667,   668,   669,   670,   671,   672,   673,   674,
     675,   676,   677,   678,   679,   680,   681,   682,   683,   684,
     685,   686,   687,   688,   689,   690,   691,   692,   693,   694,
     695,   696,   697,   698,   699,   700,   701,   702,   703,   704,
     705,   706,   707,   708,   709,   710,   711,   712,   713,   714,
     715,   716,   717,   718,   719,   720,   721,   722,   723,   724,
     725,   726,   727,   728,   729,   730,   731,   732,   733,   734,
     735,   736,   737,   738,   739,   740,   741,   742,   743,   744,
     745,   746,   747,   748,   749,   750,   751,   752,   753,   754,
     755,   756,   757,   758,   759,   760,   761,   762,   763,   764,
     765,   766,   767,   768,   769,   770,     0,     0,   771,   772,
     773,   774,   775,   776,   777,   778,   779,   780,   781,   782,
     783,   784,   785,   786,   787,   788,   789,   790,   791,   792,
     793,   794,   795,   796,   797,   798,   799,   800,   801,   802,
     803,   804,   805,   806,   807,   808,   809,   810,   811,   812,
     813,   814,   815,   816,   817,   818,   819,   820,   821,   822,
     823,   824,   825,   826,   827,   828,   829,   830,   831,   832,
     833,   834,   835,   836,   837,   838,   839,   840,   841,   842,
     843,   844,   845,   846,   847,   848,   849,   850,   851,   852,
     853,   854,     0,   855,   856,   857,   858,   859,   860,   861,
     862,   863,   864,   865,   866,   867,   868,   869,   870,   871,
     872,   873,   874,   875,   876,   877,   878,   879,   880,   881,
     882,   883,   884,   885,   886,   887,   888,   889,   890,   891,
     892,   893,   894,   895,   896,   897,   898,   899,   900,   901,
     902,   903,   904,   905,   906,   907,   908,   909,   910,   911,
     912,   913,   914,   915,   916,   917,   918,   919,   920,   921,
     922,   923,   924,   925,   926,   927,   928,   929,   930,   931,
     932,   933,   934,   935,   936,   937,   938,   939,   940,   941,
     942,   943,   944,   175,     0,   176,   177,   178,   179,   180,
     181,     0,     0,     0,   182,   183,     0,     0,     0,     0,
       0,     0,   184,   185,     0,     0,     0,   186,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   187,
     188,     0,     0,     0,   189,     0,   190,   191,     0,     0,
     192,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   193,   194,  1201,  1202,  1203,
    1204,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,   210,   211,     0,   212,
       0,   213,     0,     0,     0,   214,     0,     0,     0,     0,
     215,     0,   216,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   217,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   218,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   219,   220,   221,   222,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   223,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   234,   235,
       0,     0,     0,     0,     0,     0,     0,   175,     0,   176,
     177,   178,   179,   180,   181,     0,     0,     0,   182,   183,
       0,     0,     0,     0,     0,   236,   184,   185,  2418,     0,
       0,   186,     0,     0,     0,     0,     0,     0,     0,   237,
       0,     0,     0,   187,   188,     0,     0,     0,   189,     0,
     190,   191,     0,     0,   192,     0,     0,     0,     0,     0,
     238,   239,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   240,   241,   242,   243,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   193,
     194,     0,     0,     0,     0,   195,   196,   197,   198,   199,
     200,   201,   202,   203,   204,   205,   206,   207,   208,   209,
     210,   211,     0,   212,     0,   213,     0,     0,     0,   214,
       0,     0,     0,     0,   215,     0,   216,     0,     0,   244,
     245,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   246,   247,     0,
       0,     0,     0,     0,     0,     0,   217,     0,     0,     0,
       0,     0,     0,     0,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,   262,   263,
     264,   265,   266,   267,   268,   269,   270,   271,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     284,     0,     0,     0,     0,   218,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   285,   286,     0,   219,   220,   221,   222,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   223,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   234,   235,     0,     0,     0,     0,     0,     0,
       0,   175,     0,   176,   177,   178,   179,   180,   181,     0,
       0,     0,   182,   183,     0,     0,     0,     0,     0,   236,
     184,   185,  2422,     0,     0,   186,     0,     0,     0,     0,
       0,     0,     0,   237,     0,     0,     0,   187,   188,     0,
       0,     0,   189,     0,   190,   191,     0,     0,   192,     0,
       0,     0,     0,     0,   238,   239,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   240,   241,   242,   243,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   193,   194,     0,     0,     0,     0,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,   210,   211,     0,   212,     0,   213,
       0,     0,     0,   214,     0,     0,     0,     0,   215,     0,
     216,     0,     0,   244,   245,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   246,   247,     0,     0,     0,     0,     0,     0,     0,
     217,     0,     0,     0,     0,     0,     0,     0,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,   262,   263,   264,   265,   266,   267,   268,   269,
     270,   271,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   284,     0,     0,     0,     0,   218,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   285,   286,     0,
     219,   220,   221,   222,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   223,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     224,   225,   226,   227,   228,   229,   230,   231,   232,   233,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   234,   235,     0,     0,
       0,     0,     0,     0,     0,   175,     0,   176,   177,   178,
     179,   180,   181,     0,     0,     0,   182,   183,     0,     0,
       0,     0,     0,   236,   184,   185,  2969,     0,     0,   186,
       0,     0,     0,     0,     0,     0,     0,   237,     0,     0,
       0,   187,   188,     0,     0,     0,   189,     0,   190,   191,
       0,     0,   192,     0,     0,     0,     0,     0,   238,   239,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   240,
     241,   242,   243,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   193,   194,     0,
       0,     0,     0,   195,   196,   197,   198,   199,   200,   201,
     202,   203,   204,   205,   206,   207,   208,   209,   210,   211,
       0,   212,     0,   213,     0,     0,     0,   214,     0,     0,
       0,     0,   215,     0,   216,     0,     0,   244,   245,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   246,   247,     0,     0,     0,
       0,     0,     0,     0,   217,     0,     0,     0,     0,     0,
       0,     0,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,   262,   263,   264,   265,
     266,   267,   268,   269,   270,   271,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   284,     0,
       0,     0,     0,   218,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   285,   286,     0,   219,   220,   221,   222,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   223,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   224,   225,   226,   227,   228,   229,
     230,   231,   232,   233,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     234,   235,     0,     0,     0,     0,     0,     0,     0,   175,
       0,   176,   177,   178,   179,   180,   181,     0,     0,     0,
     182,   183,     0,     0,     0,     0,     0,   236,   184,   185,
    2974,     0,     0,   186,     0,     0,     0,     0,     0,     0,
       0,   237,     0,     0,     0,   187,   188,     0,     0,     0,
     189,     0,   190,   191,     0,     0,   192,     0,     0,     0,
       0,     0,   238,   239,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   240,   241,   242,   243,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   193,   194,     0,     0,     0,     0,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209,   210,   211,     0,   212,     0,   213,     0,     0,
       0,   214,     0,     0,     0,     0,   215,     0,   216,     0,
       0,   244,   245,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   246,
     247,     0,     0,     0,     0,     0,     0,     0,   217,     0,
       0,     0,     0,     0,     0,     0,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
     262,   263,   264,   265,   266,   267,   268,   269,   270,   271,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,     0,     0,     0,     0,   218,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   285,   286,     0,   219,   220,
     221,   222,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   223,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   234,   235,     0,     0,     0,     0,
       0,     0,     0,   175,     0,   176,   177,   178,   179,   180,
     181,     0,     0,     0,   182,   183,     0,     0,     0,     0,
       0,   236,   184,   185,  2976,     0,     0,   186,     0,     0,
       0,     0,     0,     0,     0,   237,     0,     0,     0,   187,
     188,     0,     0,     0,   189,     0,   190,   191,     0,     0,
     192,     0,     0,     0,     0,     0,   238,   239,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   240,   241,   242,
     243,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   193,   194,     0,     0,     0,
       0,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,   207,   208,   209,   210,   211,     0,   212,
       0,   213,     0,     0,     0,   214,     0,     0,     0,     0,
     215,     0,   216,     0,     0,   244,   245,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   246,   247,     0,     0,     0,     0,     0,
       0,     0,   217,     0,     0,     0,     0,     0,     0,     0,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,   262,   263,   264,   265,   266,   267,
     268,   269,   270,   271,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   284,     0,     0,     0,
       0,   218,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   285,
     286,     0,   219,   220,   221,   222,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   223,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   234,   235,
       0,     0,     0,     0,     0,     0,     0,   175,     0,   176,
     177,   178,   179,   180,   181,     0,     0,     0,   182,   183,
       0,     0,     0,     0,     0,   236,   184,   185,     0,     0,
       0,   186,     0,     0,     0,     0,     0,     0,     0,   237,
       0,     0,     0,   187,   188,     0,     0,     0,   189,     0,
     190,   191,     0,     0,   192,     0,     0,     0,     0,     0,
     238,   239,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   240,   241,   242,   243,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   193,
     194,     0,     0,     0,     0,   195,   196,   197,   198,   199,
     200,   201,   202,   203,   204,   205,   206,   207,   208,   209,
     210,   211,     0,   212,     0,   213,     0,     0,     0,   214,
       0,     0,     0,     0,   215,     0,   216,     0,     0,   244,
     245,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   246,   247,     0,
       0,     0,     0,     0,     0,     0,   217,     0,     0,     0,
       0,     0,     0,     0,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,   262,   263,
     264,   265,   266,   267,   268,   269,   270,   271,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     284,     0,     0,     0,     0,   218,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   285,   286,     0,   219,   220,   221,   222,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   223,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   234,   235,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,  2374,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   236,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   237,     0,     0,     0,     0,     0,   188,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   192,
       0,     0,     0,     0,   238,   239,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   240,   241,   242,   243,  2375,
       0,     0,     0,  2377,  2378,  2379,  2380,  2381,  2382,  2383,
     951,   952,   953,   954,   955,   956,   957,   958,   959,   960,
       0,   961,   962,   963,   964,   965,   966,   967,  2384,     0,
       0,  2385,  2386,     0,     0,     0,     0,     0,     0,     0,
     195,   196,   197,   198,   199,   200,   201,   202,   203,   204,
     205,   206,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2387,     0,  2388,     0,     0,
       0,     0,     0,   244,   245,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   246,   247,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,   262,   263,   264,   265,   266,   267,   268,   269,
     270,   271,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   284,     0,     0,     0,     0,     0,
     218,     0,     0,     0,     0,     0,   969,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   285,   286,     0,
       0,   219,   220,   221,   222,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   223,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   224,   225,   226,   227,   228,   229,   230,   231,   232,
     233,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   234,   235,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  2374,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   236,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   237,     0,
       0,     0,     0,     0,   188,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   192,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     240,   241,   242,   243,  2375,     0,     0,     0,  2377,  2378,
    2379,  2380,  2381,  2382,  2383,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  2384,     0,     0,  2385,  2386,     0,     0,
       0,     0,     0,     0,     0,   195,   196,   197,   198,   199,
     200,   201,   202,   203,   204,   205,   206,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    2387,     0,  2388,     0,     0,     0,     0,     0,   244,   245,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   246,   247,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   248,   249,   250,   251,   252,   253,   254,
     255,   256,   257,   258,   259,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
       0,     0,     0,     0,     0,   218,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   285,   286,     0,     0,   219,   220,   221,   222,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   223,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   234,   235,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  2764,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   236,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   237,     0,     0,     0,   188,     0,     0,
       0,  2765,     0,     0,     0,     0,     0,   192,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   240,   241,   242,   243,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   195,   196,
     197,   198,   199,   200,   201,   202,   203,   204,   205,   206,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   244,   245,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   246,   247,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   248,   249,
     250,   251,   252,   253,   254,   255,   256,   257,   258,   259,
     260,   261,   262,   263,   264,   265,   266,   267,   268,   269,
     270,   271,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   284,     0,     0,     0,   218,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   285,   286,   219,
     220,   221,   222,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   223,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   224,
     225,   226,   227,   228,   229,   230,   231,   232,   233,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   234,   235,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    3081,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   236,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   237,     0,     0,     0,
     188,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     192,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   240,   241,
     242,   243,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   195,   196,   197,   198,   199,   200,   201,   202,   203,
     204,   205,   206,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   244,   245,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   246,   247,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   248,   249,   250,   251,   252,   253,   254,   255,   256,
     257,   258,   259,   260,   261,   262,   263,   264,   265,   266,
     267,   268,   269,   270,   271,   272,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,   284,     0,     0,
       0,   218,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     285,   286,   219,   220,   221,   222,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   223,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   234,   235,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  2042,  2043,     0,     0,     0,
       0,     0,     0,     0,     0,   236,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   237,
       0,     0,     0,   188,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   192,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   240,   241,   242,   243,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   195,   196,   197,   198,   199,   200,
     201,   202,   203,   204,   205,   206,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   244,
     245,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   246,   247,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   248,   249,   250,   251,   252,   253,
     254,   255,   256,   257,   258,   259,   260,   261,   262,   263,
     264,   265,   266,   267,   268,   269,   270,   271,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     284,     0,     0,     0,   218,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   285,   286,   219,   220,   221,   222,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     223,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   224,   225,   226,   227,   228,
     229,   230,   231,   232,   233,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   234,   235,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   236,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   237,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   240,   241,   242,   243,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   244,   245,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     246,   247,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   248,   249,   250,
     251,   252,   253,   254,   255,   256,   257,   258,   259,   260,
     261,   262,   263,   264,   265,   266,   267,   268,   269,   270,
     271,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,   284,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   285,   286
};

static const yytype_int16 yycheck[] =
{
       7,    85,   216,    14,   216,   320,    90,    91,   180,     3,
      21,    93,  1994,   155,   163,   164,  1108,  1410,  1117,   180,
    1137,    14,  1070,  1071,  1539,  2822,  1684,  1587,    21,   992,
     347,   175,  1477,  1472,  1149,   145,  1291,  1994,    24,  1684,
    3211,   151,    28,   153,   216,   155,  1209,  1210,  1737,   153,
    2600,  2601,  2602,   163,   164,   216,    94,  1291,    85,   163,
     164,   171,    24,  1179,  1180,  1181,    28,   136,  1184,    72,
    1186,  2684,    58,  2330,   136,    85,  1239,  1240,  1333,    85,
      85,    85,    19,    85,  3077,    92,    97,    24,  2465,    22,
      40,    24,  2026,  2027,  2028,  2029,    58,   108,    53,  2714,
      56,   112,  1791,   323,    97,  2720,   138,   167,   140,  3077,
     142,    53,   144,  1752,   146,   108,   148,    53,   150,   112,
     152,    58,  3077,    24,   156,    58,   158,   165,   160,    53,
     162,     6,    24,   135,    85,   171,    28,   169,   170,  2121,
    3013,    94,    53,   363,    53,     3,     4,     5,    24,    60,
      61,   140,     6,    19,   159,   175,   161,   151,    24,   164,
     165,    57,     0,   168,    19,   244,    58,   172,   175,    24,
      24,    57,    55,   209,    85,   142,  1291,   336,    93,   186,
      19,   171,   189,   203,   204,    24,    19,    83,    84,   332,
      19,    24,    58,    21,    22,    24,    24,    83,    84,   171,
      85,   221,   245,    58,     6,    44,    45,    46,    47,   216,
      24,    44,    45,    46,    47,   323,    70,  3220,   205,    58,
      70,    74,    24,   228,    58,    58,   231,   325,    85,    58,
      58,    54,    85,   179,   180,   247,    51,    53,    83,    51,
       7,    56,    57,    37,    56,    57,    37,    24,   159,    57,
     161,    28,     6,   164,   165,    21,    22,    98,    24,   322,
     246,   172,    57,    55,    83,   424,   128,   168,   179,   180,
     181,   182,   183,   184,   278,   186,    84,   171,    51,   289,
     119,   120,   541,    56,    57,    85,   119,   120,    83,   147,
     166,   277,    58,    85,   203,    24,   205,  1946,   285,    28,
    1949,    54,     6,    74,    75,   159,    98,   165,    84,    86,
    2860,   354,   157,   198,  1406,   209,   132,   228,   322,   135,
     231,   400,   156,   330,   186,   234,   386,   316,   426,   427,
     342,   172,   241,   244,   192,   193,  1994,   244,   157,   350,
     351,   352,   353,   354,   355,    85,   357,   358,   338,  1994,
     144,   494,   611,   144,   365,  3152,   367,   350,   351,   352,
     353,   354,   355,    85,   357,   358,   338,   250,   277,   180,
     279,   229,   365,   231,   367,   233,   233,   200,   324,   237,
     336,   173,   291,  1431,   285,   335,   244,     6,   299,   166,
     166,   302,   301,   247,  2771,   257,   171,   197,   198,   507,
     463,   357,   358,   278,    74,    75,  1569,    74,    75,   271,
     272,   273,   274,   275,  3211,  1378,  1809,   326,   276,  1582,
      55,  3294,   280,     6,    43,   488,  3429,   227,   430,   287,
     288,  2070,  2071,  1948,    53,  3428,   351,   166,    57,   475,
     293,    60,    61,   398,   513,   245,   168,   200,     6,   241,
     291,   173,   521,   230,   295,   247,   398,   197,   250,   521,
    3428,   376,   398,  2121,  2721,   236,    24,  3080,    87,   436,
    3083,   386,  3427,  3428,   398,   479,  2121,   291,   292,   430,
     433,    83,    98,  3098,  3099,   475,   336,    57,  2470,   291,
     292,  3106,  3107,   400,   521,    54,    24,   359,   352,   526,
      28,  1735,   176,   475,   304,    83,   323,   192,  1624,     7,
     326,   521,   548,    83,   325,   553,   408,   519,   398,   335,
     522,   523,   162,     6,   290,    24,   145,  3077,   147,   148,
      58,   348,   151,  3541,   153,    10,    85,   337,   309,   314,
     159,  1589,   161,   162,   163,   454,   165,   553,   554,     9,
      10,    11,    12,   559,   557,   157,   278,    24,   232,    19,
     179,   180,   181,   182,   183,   184,   236,   186,   397,   236,
     424,   609,   610,   611,   612,   613,   614,   171,   411,   157,
     513,  1544,  1545,   520,    59,   486,  3757,   467,   416,   404,
     405,   449,   404,   405,    92,   615,   492,   337,   499,   500,
      24,   241,   242,   243,    28,   459,   492,  2296,   166,   167,
     168,   160,   231,   207,   230,   250,   482,   483,   237,   624,
    1735,   179,   180,  2997,   243,   244,   481,  3177,   161,  1792,
     539,   404,   405,   619,   620,   621,    24,   491,    51,   309,
      28,   200,   309,   605,   606,   607,   561,   562,   563,   564,
     565,   490,    83,    19,    85,   566,   567,   206,    24,     6,
     975,   976,   977,    57,   464,   465,   466,   166,   177,    21,
      22,   533,    85,  3681,    31,   203,  3684,    24,    44,    45,
      46,    47,   298,   405,   319,  3059,    24,   322,   186,    83,
      28,   189,    58,  2675,   207,   208,   205,  1952,    83,   166,
      57,   214,   215,   216,   217,    59,  3328,   240,   241,  1024,
      19,   244,   623,   624,   625,    24,   508,    10,   510,   511,
      58,    51,    19,   515,   516,    55,   518,    24,   280,    83,
      60,    61,   524,   525,   171,    44,    45,    46,    47,   461,
      87,    19,   166,   535,   338,   339,    24,   194,    24,    58,
      45,    55,    28,   119,   120,    85,   478,  3131,   480,     6,
     618,    58,   484,    59,   622,   328,   488,   489,    19,     6,
     155,   320,   209,    24,   332,   333,   285,   335,   166,  3401,
      58,    85,    58,   316,   197,   198,   199,    83,    54,    84,
      83,  2351,   355,    44,    45,    46,    47,  2731,   145,  2733,
      45,   981,  2736,   312,  2738,  2739,  3180,    58,  2506,    10,
     119,   120,  2470,  2511,   227,   162,   163,   433,   241,   435,
    2350,   437,    58,  2353,   440,  2470,    92,   174,  1920,   159,
     289,   161,   330,   246,   164,   165,    24,   370,  3212,    84,
      28,    29,   172,    58,  2502,   378,   283,   167,  1028,   179,
     180,   181,   182,   183,   184,   160,   186,  2502,    59,   179,
     180,   165,   185,   947,   324,   325,    14,    15,   119,   120,
      58,   166,    45,    10,   192,  2314,   425,   324,  3428,   428,
     429,   430,    83,    10,   417,   332,   970,    10,  2004,   302,
     174,  2007,   305,   316,   160,  2377,  2378,   173,   228,    31,
     238,   231,    19,    14,    15,   352,   248,    24,   145,   146,
    2392,    84,   996,   326,   352,   328,   329,  2362,   431,   332,
     250,   166,    59,   220,   337,   479,    58,    44,    45,    46,
      47,   485,    59,  2915,   200,    83,    59,   174,   376,   377,
     206,    58,   220,  2641,   248,   249,   250,   370,    83,   253,
      85,  2649,    24,    84,    59,   378,    39,    29,  2915,   225,
    3757,   149,   973,   200,   971,   972,   240,   144,   979,  1183,
     244,    54,    83,    36,    37,   388,   987,   988,    83,  1296,
    1297,  1298,  1299,    59,  1301,  1302,    58,  1304,  1305,   608,
    1307,  1308,    84,   166,   987,   988,   298,   616,   617,   306,
     307,   252,   119,   120,  2096,  3167,   336,    83,  2100,  2101,
     317,  1022,  1023,   333,    19,  1026,  1027,  2675,   348,    24,
    2678,    84,    21,    22,    23,    24,   239,   240,   394,  1022,
    2675,    59,    39,  1026,  1027,  1179,  1180,  1181,  1049,    31,
    1184,    39,  1186,    60,    61,  1056,  1057,   377,    22,   379,
      24,   464,    57,    58,    53,    83,  1049,  1068,    84,  1070,
    1071,    60,    61,  1056,    84,    57,    24,    59,    85,   240,
      28,  1082,   346,   244,   487,   349,    10,   149,  1089,   452,
     453,    19,    19,    21,    58,    19,    24,    24,    58,  2604,
      24,   504,   401,   402,    86,    58,  2952,  1108,  1109,  2955,
      58,  1112,    36,  1114,    38,  2961,  2962,    44,    45,    46,
      47,    38,    39,  1124,    58,    42,   418,   419,   420,   421,
      58,    58,    19,    58,    58,  2173,    84,    24,   541,   542,
     543,   544,    19,   546,  2297,   252,   549,    24,   357,   358,
    3302,  3303,   159,   394,   161,  3307,  3308,   164,   165,  2266,
      58,   168,  1163,    58,  1165,   172,    58,    21,    22,    58,
      24,    58,   179,   180,   181,   182,   183,   184,    58,   186,
      57,    58,  1179,  1180,  1181,  1182,  1183,  1184,    58,  1186,
      19,  3115,   119,   120,    55,    24,  3120,   186,  3122,    21,
      85,  3125,    24,  2292,    58,    58,    19,    36,    21,    38,
      83,    24,    85,    58,  1211,  1212,  1213,  1214,  1215,  1216,
    1217,   228,    24,    81,   231,  1222,    28,    85,    55,    58,
    2613,    85,   156,   553,   158,    24,    58,    19,   558,    28,
     560,    54,    24,    85,  1241,    58,    42,  3219,  1245,  1246,
    1247,  1248,  1249,  1250,  1251,  1252,  1253,  1254,  1255,  1256,
    1257,  1258,    44,    45,    46,    47,    19,  2915,     6,    58,
    1472,    24,  3219,  2921,   368,   369,    58,  2925,    24,  1280,
    2915,    85,    28,    28,  1356,   290,  2921,   394,    92,   294,
    2925,    44,    45,    46,    47,   169,   170,  1280,    85,    21,
      22,    51,    24,   145,   146,    58,    56,    57,  1309,    83,
    1472,    85,   197,   198,   199,  1316,    83,   159,    85,   161,
      19,  1472,   164,   165,    24,    24,  1309,   156,    28,   158,
     172,  1563,   174,  1316,    51,  1567,    58,   119,   120,    56,
      57,     6,   227,  2991,  1341,    44,    45,    46,    47,   136,
    2503,    21,    22,     6,    24,   159,  2991,   161,    28,    58,
     164,   165,     6,    85,   168,   250,   119,   120,   172,    19,
      21,    22,    19,    24,    24,    49,    50,    24,   165,  1401,
      49,    50,   169,   170,   296,  1386,   228,   174,    58,   231,
      21,    22,    23,    24,    44,    45,    46,    47,    45,     6,
     187,   328,   329,    21,    22,  1406,    24,    58,    58,   196,
    1893,    58,  1895,   255,  1415,  1577,    11,    12,    13,    24,
     119,   120,     6,    57,   228,    59,  1577,   231,  2581,   345,
    1431,    85,   166,    84,    84,  2588,    31,    32,    33,   365,
      58,   367,   327,  1444,   284,   330,   331,    24,  1449,  1450,
      21,    22,   337,    24,  1658,  1659,   541,    28,  1459,  1661,
    1461,     6,  1769,  1464,  1771,    21,    22,    85,     6,   119,
     120,  1472,     6,    19,    20,    21,    22,    23,  1461,    31,
     487,  3491,  1483,    57,  3494,  3495,  3496,    58,  1489,  1490,
    1624,  1492,  1493,   245,  1495,  1496,  1497,  1498,  1499,  1661,
      57,  1502,  1503,    57,  1505,   254,   255,  1508,  1509,    84,
    1661,   167,    58,  1514,   538,  1516,   447,   448,  3442,    24,
    3444,    48,    49,    50,   119,   120,  1527,  1528,  1529,   333,
     334,  1532,    54,   540,  2487,    84,   340,   160,   342,   247,
     196,  2623,    57,   197,   198,   199,    57,   329,   529,   530,
     531,  1761,  1762,  1763,  1764,    84,  1766,  1767,  1555,  1556,
    1770,    57,  1772,    84,  1774,  1775,    84,  1568,    70,    71,
     226,  3219,    84,   227,  1736,    84,   329,   441,   442,   399,
    1581,   145,   146,    57,  3219,  1736,  1587,   247,  1589,   332,
     244,   192,    21,    22,   244,    24,   250,    81,  1599,  1600,
     407,    85,   166,   190,   191,   192,   193,   171,   450,   451,
      19,    20,    21,    22,    23,    24,   328,   329,    84,  2657,
       9,    14,    15,   322,   188,   197,   198,  1624,   323,    58,
      19,    20,    21,    22,    23,   291,   114,   346,  3648,  3649,
    1637,   297,  1639,  3653,  3654,   301,   145,   146,   373,    58,
     209,   210,   136,    19,    20,    21,    22,    23,    24,   209,
     210,  1658,  1659,    21,    22,   341,    24,   166,   346,    58,
     326,   252,   171,   327,   252,   174,   330,   331,   302,    51,
     368,   165,   161,   337,   381,   169,   170,   328,   329,   188,
     174,   302,    58,    65,  1182,   194,    85,   389,    70,   302,
      58,    24,   387,   187,    19,    20,    21,    22,    23,   187,
    3240,  3241,   196,    85,   341,    21,    22,  1849,    24,   121,
     122,   123,   124,  1211,  1212,  1213,  1214,  1215,  1216,  1217,
    1802,  1805,   413,  1730,  1222,    76,    77,    78,    79,   217,
    1737,  1738,    84,    58,    57,  1742,  3718,    57,   157,  1849,
    1850,  1851,    58,  1241,    84,  1752,  1850,  1245,  1246,  1247,
    1248,  1249,  1250,  1251,  1252,  1253,  1254,  1255,  1256,  1257,
    1258,  3718,    95,    96,    97,    98,    99,   100,   101,   102,
     103,   104,    57,   106,   107,   108,   109,   110,   111,   112,
     446,   157,  1793,   449,  1791,  2601,  2602,    84,   454,  3723,
    2838,    84,  2755,  2756,    84,   289,  1807,   498,   192,   405,
    1793,  1808,  1951,   159,  1815,   160,   188,    57,   398,    84,
    1894,    84,  1823,    57,  1807,   197,   198,    57,   207,   208,
      24,   188,  1815,  2138,  3758,   214,   215,   216,   217,   229,
    1823,   174,    57,    57,  2149,   501,    11,    12,    13,   505,
     506,  1951,  1952,  1341,    19,   227,   334,    84,    84,    24,
    1861,  1862,    84,  2816,    84,   247,    31,    32,    33,   174,
    2004,    57,    57,  2007,   246,    57,  1877,  1878,    84,  1979,
    1980,  1981,   174,   539,   362,  1979,  1980,  1981,   192,   393,
    2928,   328,  2102,    58,  2104,    19,   252,  2059,    57,    57,
      24,    84,   252,    84,   145,   146,    57,    18,  2059,    19,
     566,    39,    19,    20,    21,    22,    23,    24,   241,  1920,
      44,    45,    46,    47,    19,   166,  2088,    36,  1929,    42,
     171,   303,   304,   305,    58,  1936,    37,  2088,    19,  1940,
    1941,  1942,    83,  2145,   316,    10,   318,   188,   320,     6,
       6,    58,     6,   194,   119,   120,   328,   329,     6,    19,
       6,    58,     6,  3001,    24,   337,     6,  1951,     6,     6,
     626,     6,     6,  1974,    19,     6,     6,    85,     6,    24,
       6,     6,     6,  2145,    44,    45,    46,    47,     6,  1990,
    1991,  1992,     6,     6,  2145,   119,   120,  1994,    58,    44,
      45,    46,    47,     6,    53,    57,    83,  2004,    83,  1992,
    2007,    60,    61,    58,   209,   210,   211,   212,   213,   407,
    2017,  2018,    24,  2020,  2021,  2022,  2023,   252,   136,  2026,
    2027,  2028,  2029,   252,    57,  2032,    57,    57,   399,    84,
     192,  2038,   166,   192,   399,    57,  2118,  2119,  2122,    57,
      57,   159,   252,   161,   252,   379,   164,   165,    57,   119,
     120,   169,   170,   232,   172,   241,   174,    57,  1556,    57,
    3718,    57,   252,   252,   119,   120,    60,    61,  2152,   187,
     176,   177,   178,  3718,  2085,    40,    84,  2088,   196,  2090,
     209,   210,   211,   212,   213,  2096,    57,   252,   252,  2100,
    2101,    85,  2085,    57,   252,   201,   202,  2090,   406,   205,
     160,    56,  2314,   145,    98,    57,    57,    56,   399,   379,
     228,   192,   188,   231,  2121,   241,   232,   195,   188,    57,
     179,   180,   181,   182,   183,   184,   308,   186,  2139,  2140,
     351,    19,    54,    19,  2145,   177,    37,   144,    83,  1637,
      83,  1639,  2314,    19,    20,    21,    22,    23,    24,    83,
      19,    59,  2145,  2314,  2326,    59,    83,    59,  2330,   201,
      56,   203,  2173,   205,    56,   159,     6,   161,   174,   174,
     164,   165,    24,    16,   168,  3138,     6,   295,   172,  2190,
     298,   299,    58,     6,     6,   179,   180,   181,   182,   183,
     184,    59,   186,    57,  2205,  3158,  3159,  3160,    51,    57,
      57,   260,   261,   262,   263,   264,   265,   266,   267,   268,
     269,   270,    37,    83,   192,    57,   290,    84,    57,    52,
      53,    57,   400,   252,   400,    57,    57,    60,    61,    57,
      57,   252,   252,    57,   228,   379,    57,   231,    57,   281,
     282,   283,  2253,   285,   286,    57,    57,     8,    57,    57,
    2257,    57,    85,    11,    12,    13,    14,    15,    57,    57,
      57,    57,    57,    57,    57,    19,  2277,  2278,  2279,  2280,
      24,    57,    57,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    57,    57,    42,    57,    57,    57,  2299,  2296,
      44,    45,    46,    47,    57,   145,   146,   244,  2309,   379,
    2311,    57,    57,  2314,    58,  2316,  2299,   467,   468,   469,
     470,   471,   472,   473,   474,  2326,   166,    60,    61,  2330,
      57,   171,  2494,   189,   174,    53,   159,  2338,   161,    53,
      57,   164,   165,  2494,    57,    84,    22,   188,   188,   172,
    2351,    37,    85,    37,    83,    24,   179,   180,   181,   182,
     183,   184,     6,   186,  3402,     6,   114,     6,     6,     6,
       6,     6,     6,     6,     6,   119,   120,    57,    59,    83,
    2377,  2378,   251,  2380,   251,    57,    57,  2384,  2385,  2463,
      44,   300,  2466,   174,    57,  2392,   159,    57,   341,   343,
      57,   252,    57,   252,    83,   228,    51,    57,   231,    57,
    2407,    57,  2409,   192,    57,    57,   240,    62,    63,    64,
      65,   244,    67,    68,    69,   310,   159,    72,   161,    74,
      75,   164,   165,    57,    57,    80,    81,    57,    57,   172,
      85,    57,    57,    57,    57,    85,   179,   180,   181,   182,
     183,   184,    57,   186,    51,    57,    57,    57,    57,    57,
     192,   194,    57,    57,    57,    62,    63,    64,    65,   399,
      67,    68,    69,  2470,   393,    72,   299,    74,    75,   174,
      65,   336,   240,    80,    81,   375,   174,    57,    85,    23,
     968,   447,    57,  2494,   447,   228,   543,    57,   231,    57,
     978,  3454,  3455,   492,  3457,  3458,   247,   177,    57,   140,
      57,   194,    55,   332,   536,    57,  2517,    83,  3471,  3472,
    3473,   254,    39,    42,    85,    58,   543,    58,    58,  2017,
    2018,    57,  2020,  2021,  2022,  2023,    31,    42,    31,    39,
     524,   525,    83,   527,  2032,    37,    83,    19,   532,    58,
    2038,   535,    22,   286,     6,     6,    85,   105,    57,  2721,
     252,    57,   252,    57,  2715,  2566,    84,   344,   160,    57,
     188,   443,    57,    70,  2571,   136,  2577,  2578,  2579,    57,
      57,  2582,    57,    84,    57,   438,  3624,  3625,    85,   439,
      57,  1069,    57,   399,    65,   399,   393,    65,   159,   310,
     161,    23,    84,   164,   165,    84,   353,    70,   169,   170,
    2682,   172,  1090,   174,   188,    84,  2617,    74,    84,  3657,
      84,    51,  2623,    85,    19,    37,   187,    66,    73,    57,
      41,    57,    38,  1111,    38,   196,   459,   460,   461,   462,
    3593,    10,  2643,  2644,    85,  2646,    59,    57,  1126,    83,
    1128,    84,    57,   328,   336,    57,  2657,  1135,    57,   281,
     434,  2644,   329,    84,   487,    84,    57,   228,    57,   492,
     231,   192,   400,   252,   497,   400,    58,    84,  2675,    59,
     310,  2678,  1160,   310,    84,    59,    84,    84,  2685,    57,
    2687,    84,    86,  2690,    10,    83,    82,    59,    59,    59,
     197,   198,    58,   207,    59,    59,    59,   333,  2782,   330,
     154,    57,   252,   330,  2715,    57,   252,    57,   330,   115,
    2721,   537,    39,    38,    38,    10,  2723,  2724,    57,   160,
     227,   160,    57,   329,  2731,    57,  2733,   298,    85,  2736,
      85,  2738,  2739,    55,  2741,   323,    57,    57,   245,   246,
     247,    57,   521,    65,   521,    57,    10,    83,    59,    59,
      59,    59,    83,    59,  1242,  1243,    58,   247,  2765,   502,
     503,   504,  2773,    85,   330,    59,   330,    65,   310,    57,
     308,    57,  2783,   321,   330,   330,   330,    57,   285,    57,
      57,    57,    57,    57,   247,   495,   308,    84,   389,   323,
    2783,   469,   132,   432,    57,   467,    57,   304,   507,   514,
    2811,   507,   309,   336,   512,   252,   517,   536,    57,   310,
     336,  2822,    57,    57,   136,   322,   389,   252,   140,   326,
     545,   328,   329,    57,   308,  2836,   252,  2838,  2839,   132,
     337,   547,   550,   340,  2918,    57,   556,    57,   555,   252,
    2851,   252,    57,   165,  3056,  3057,  2857,   169,   170,    39,
      39,  1339,   174,   310,    57,   315,  2867,    57,    57,    57,
      57,    57,   528,  3077,   330,   187,   252,   252,   198,   188,
     198,   330,   118,    59,   196,   496,    83,    57,   537,  2377,
    2378,   388,  2380,   481,  3056,  3057,  2384,  2385,   481,  2900,
     509,   476,    83,    57,  2392,  3056,  3057,    59,    53,  1387,
    1736,  1389,  1736,  1736,  3757,    60,    61,  2363,  2915,  2407,
    2494,  2409,  3152,  2920,    11,    12,    13,  2928,   240,  3095,
     242,  2411,   244,  2411,  2411,   247,  2411,  3096,   250,  2718,
      85,  3094,  2719,  1969,    31,    32,    33,    34,    35,    36,
      37,    38,    39,  1208,  2675,    42,  1434,  1435,  2720,  2470,
    1658,  3427,   189,  1659,   461,  3428,  1183,   464,   465,   466,
    2741,  1661,  2925,  2921,   151,   472,  2146,  2047,   987,  3294,
     477,  2049,  3168,  3309,  1286,  2982,  2991,  2172,  2996,  1907,
     487,  2779,  3140,  2839,  2875,  2798,   493,  3053,  3547,  3367,
    3001,  3384,  3003,  3560,   316,  3387,  1484,  3562,  3388,  1487,
     322,  2663,    -1,  1596,   159,  1825,   161,  2672,  1786,   164,
     165,    -1,  1336,    -1,    -1,    -1,    -1,   172,    -1,    -1,
      -1,    -1,    -1,    -1,   179,   180,   181,   182,   183,   184,
      -1,   186,  3043,    -1,    -1,    -1,    -1,    -1,  3049,    -1,
      -1,    -1,    -1,    -1,    -1,  3056,  3057,  1535,    -1,    -1,
      -1,    -1,   374,    -1,    -1,    -1,    -1,    -1,    -1,  1547,
    1548,    -1,   384,   385,    -1,    -1,    -1,    -1,    -1,   391,
      -1,  1559,    -1,   228,    -1,  1563,   231,    -1,    -1,  1567,
      -1,   403,    -1,    -1,    -1,    -1,   241,    -1,   410,    -1,
      -1,   246,    -1,   415,    -1,    -1,    -1,    60,    61,    -1,
     422,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3115,    -1,
      -1,    -1,    -1,  3120,  1602,  3122,    -1,  1605,  3125,     6,
      -1,    -1,    85,    -1,  3135,    -1,    -1,  1615,    -1,    -1,
      -1,    -1,    -1,  3144,    21,    22,    23,    24,    -1,    -1,
      -1,  3152,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  3164,    -1,    -1,  3167,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    53,    -1,    -1,    -1,
      -1,    -1,    -1,    60,    61,    -1,  3187,    -1,  3189,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  2685,    -1,  2687,
    3201,    -1,  2690,  3204,  3205,  3367,   159,    -1,   161,    86,
    3211,   164,   165,    -1,    -1,   168,    -1,    -1,    -1,   172,
      -1,    -1,  3219,  3427,  3428,    -1,   179,   180,   181,   182,
     183,   184,  3229,   186,    -1,  2723,  2724,    -1,    -1,   384,
     117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2741,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   145,   146,
      -1,    -1,    -1,    -1,    -1,   228,    -1,  2765,   231,    -1,
      -1,    -1,    -1,    -1,    -1,   162,    -1,    -1,    -1,   166,
      -1,    -1,   169,   170,    -1,    -1,    -1,   174,    -1,    -1,
      -1,  3302,  3303,    -1,    -1,    -1,  3307,  3308,    -1,   186,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   195,    -1,
      -1,    -1,    -1,    -1,    -1,  3326,    -1,    -1,    -1,    -1,
      -1,  3332,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   218,   219,   220,    -1,   222,   223,   224,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    53,    -1,    -1,    -1,
     313,    -1,    -1,    60,    61,    -1,  3367,    -1,    -1,    -1,
      -1,    -1,  3373,    -1,    -1,    -1,  1854,  1855,    -1,    -1,
      -1,    -1,    -1,  3384,    -1,    -1,  3387,    -1,    85,  1867,
      -1,    -1,    -1,    -1,  3395,  1873,  1874,    -1,  3399,    -1,
      -1,  3402,    99,  1881,  3387,  1883,  1884,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  3417,    -1,  1896,  1897,
      -1,    -1,  3423,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1908,  1909,  2920,    -1,  3417,  3432,  1914,  1915,    -1,  1917,
    3423,    -1,    -1,    -1,    -1,  3442,    -1,  3444,    -1,    -1,
      -1,  3452,  1930,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    3461,    -1,   159,    -1,   161,    -1,    -1,   164,   165,    -1,
      -1,    -1,   169,   170,    -1,   172,  1954,    -1,    -1,    -1,
      -1,  1959,   179,   180,   181,   182,   183,   184,    -1,   186,
      -1,    -1,    -1,    -1,  2982,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3509,  1987,
    1988,  1989,    -1,    -1,    60,    61,    -1,    -1,    24,    -1,
      -1,  1999,  3523,  3524,    -1,    -1,    -1,    -1,    -1,  3530,
    3531,   228,    -1,  3534,   231,    -1,    -1,    -1,    -1,    85,
      -1,    -1,    -1,    -1,   241,    -1,    -1,    11,    12,    13,
      14,    15,    -1,    -1,  3555,    -1,    -1,    -1,  3559,  3560,
    3561,  3562,  2040,  2041,    -1,    -1,    -1,    31,    32,    33,
      34,    35,    36,    37,    38,    39,  3577,  3578,    42,  3562,
      -1,    -1,    -1,    11,    12,    13,    14,    15,    -1,    -1,
      -1,  3592,    -1,    -1,    -1,    -1,    -1,    -1,  3599,    -1,
    3601,  3602,  3603,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    -1,   159,    42,   161,    -1,  2095,   164,   165,
      84,    -1,   168,  3624,  3625,    -1,   172,    -1,    -1,  3630,
      -1,    59,    -1,   179,   180,   181,   182,   183,   184,    -1,
     186,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      84,  2129,    -1,    -1,    -1,  3656,  3657,    -1,    -1,    -1,
      -1,    95,    96,    97,    98,    99,   100,   101,   102,   103,
     104,  3672,   106,   107,   108,   109,   110,   111,   112,    -1,
      -1,    -1,   228,    -1,    -1,   231,    -1,  3688,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3698,    -1,    -1,
     246,  2179,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2191,    -1,  3716,  3717,    -1,    -1,  2197,
      -1,  3718,    -1,    -1,    -1,    -1,  3723,    -1,    -1,   235,
      -1,    -1,    -1,  3716,  3717,    -1,    -1,    -1,    -1,    -1,
      -1,  3229,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     256,   257,   258,   259,    -1,    -1,  3757,    -1,    -1,    -1,
      -1,  3758,    95,    96,    97,    98,    99,   100,   101,   102,
     103,   104,    -1,   106,   107,   108,   109,   110,   111,   112,
      -1,    -1,    -1,    -1,    -1,   979,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  2273,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   311,    -1,   241,    -1,    -1,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
    2298,   106,   107,   108,   109,   110,   111,   112,    -1,  1023,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     356,   357,   358,   359,   360,   361,   362,   363,   364,   365,
      -1,  2339,    -1,  1057,    -1,  2343,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1068,    -1,   382,   383,    -1,    -1,
    2358,    -1,    -1,    -1,    -1,  2363,    -1,    -1,  1082,    -1,
      -1,    -1,    -1,   226,    -1,  1089,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   409,    -1,    -1,    -1,    -1,   241,    -1,
      -1,    -1,    -1,    -1,    -1,  1109,    -1,   423,  1112,  2397,
    1114,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1124,    -1,    -1,    -1,    -1,    -1,    -1,    11,    12,    13,
      14,    15,    -1,    -1,  3432,    -1,    -1,    -1,    -1,   455,
     456,   457,   458,    -1,    -1,    -1,   241,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    42,  1163,
      -1,  1165,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    -1,    59,    -1,    -1,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    -1,    -1,  2476,    31,
      32,    33,    34,    35,    36,    37,    38,    39,  2486,    83,
      42,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      -1,    -1,    42,    -1,    -1,    -1,    -1,   533,   534,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,
      -1,    -1,  2520,    -1,  2522,   551,   552,    -1,    -1,    -1,
      -1,    83,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2539,   568,   569,   570,   571,   572,   573,   574,   575,
     576,   577,   578,   579,   580,   581,   582,   583,   584,   585,
     586,   587,   588,   589,   590,   591,   592,   593,   594,   595,
     596,   597,   598,   599,   600,   601,   602,   603,   604,    -1,
      -1,    -1,    -1,    11,    12,    13,    14,    15,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   627,   628,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    -1,    -1,    42,    -1,    -1,  2615,  2616,    -1,
      -1,    -1,  2620,    11,    12,    13,    14,    15,    -1,  2627,
      -1,    59,  2630,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    -1,    -1,    42,    83,    -1,  2655,  2656,    -1,
      -1,  2659,    -1,  2661,    -1,    11,    12,    13,    -1,  2667,
      -1,    -1,    -1,    -1,  2672,  2673,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,    83,    42,    53,    -1,    55,
      -1,  1415,    -1,    -1,    60,    61,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  2712,    -1,    -1,    -1,    -1,    -1,
    2718,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,
    1444,    -1,    -1,    -1,    -1,  1449,  1450,    -1,    94,    -1,
      -1,    -1,    -1,    -1,    -1,  1459,    -1,    -1,    -1,    -1,
    1464,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2760,    -1,  2762,    -1,    -1,    -1,    -1,  1483,
      -1,   127,    -1,    -1,    -1,  1489,  1490,    -1,  1492,  1493,
      -1,  1495,  1496,  1497,  1498,  1499,    -1,    -1,  1502,  1503,
      -1,  1505,    -1,    -1,  1508,  1509,    -1,    -1,    -1,    -1,
    1514,    -1,  1516,   159,    -1,   161,    -1,    -1,   164,   165,
      -1,   167,   168,  1527,  1528,  1529,   172,   173,  1532,  2817,
      -1,    -1,    -1,   179,   180,   181,   182,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   193,    -1,    -1,
      -1,   197,    -1,   199,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1568,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1581,    -1,    -1,
      -1,    -1,   228,    -1,    -1,   231,    -1,    -1,    11,    12,
      13,    14,    15,    -1,   240,  1599,  1600,    -1,   244,    -1,
     246,    -1,    -1,    -1,   250,  2893,    -1,  2895,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    42,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      11,    12,    13,    14,    15,    -1,    -1,    -1,   284,    -1,
      -1,    -1,   288,    -1,    -1,    -1,   292,   293,    -1,    -1,
      31,    32,    33,    34,    35,    36,    37,    38,    39,  2947,
      83,    42,    -1,    -1,    -1,  2953,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   320,    -1,    -1,    -1,   324,    -1,
     326,    -1,    -1,    -1,    -1,    -1,    -1,   333,   334,    -1,
     336,   337,    -1,    -1,   340,    -1,    -1,    -1,    -1,    -1,
     346,   347,    83,   349,   350,    -1,    -1,   353,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     366,   367,    -1,    -1,    -1,   371,   372,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   380,    -1,    -1,    -1,   384,    -1,
      -1,   387,   388,    -1,   390,    -1,   392,    -1,    -1,   395,
     396,    -1,    -1,    -1,    -1,    -1,  3044,    11,    12,    13,
      14,    15,    -1,    -1,    -1,    -1,   412,    -1,   414,    11,
      12,    13,    14,    15,    -1,    -1,   422,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    42,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      42,    -1,    -1,  3091,    -1,    -1,  3094,    -1,  3096,    -1,
      -1,    -1,    11,    12,    13,    14,    15,    -1,    -1,    -1,
    3108,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,
      -1,    -1,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    83,    -1,    42,    11,    12,    13,    14,    15,    -1,
      -1,  3139,    -1,    -1,    -1,    -1,    -1,  1861,  1862,    -1,
    3148,    -1,    -1,    -1,    31,    32,    33,    34,    35,    36,
      37,    38,    39,  1877,  1878,    42,    -1,    -1,  3166,    -1,
      -1,    -1,    -1,  3171,    83,    -1,    -1,  3175,    -1,    -1,
      -1,    -1,    59,    11,    12,    13,    14,    15,    -1,    -1,
    3188,    -1,    -1,    -1,  3192,  3193,    -1,  3195,    -1,  3197,
      -1,    -1,    -1,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    -1,    -1,    42,  1929,    -1,    -1,    -1,    -1,
      -1,    -1,  1936,    -1,    -1,    -1,  1940,  1941,  1942,    -1,
      -1,    59,    -1,    -1,    -1,    -1,    -1,  3235,    -1,  3237,
    3238,  3239,    -1,    -1,    11,    12,    13,    14,    15,    -1,
      -1,    -1,    -1,  3251,    -1,    -1,    -1,  3255,    -1,  3257,
    1974,    -1,    -1,    -1,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    42,  1990,  1991,    -1,    -1,
      11,    12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,
    3288,  3289,    59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  3319,    -1,    -1,    -1,  3323,  3324,  3325,    59,    -1,
      -1,    -1,    -1,    -1,    -1,  3333,    -1,  3335,    -1,  3337,
      -1,    -1,    -1,    -1,    -1,  3343,    11,    12,    13,    14,
      15,    -1,    -1,    -1,    -1,    -1,    -1,  3355,  3356,    -1,
      -1,    -1,  3360,  3361,    -1,    -1,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    42,    -1,    -1,
      11,    12,    13,    14,    15,  3383,    -1,    -1,    -1,    -1,
    3388,    -1,    -1,    -1,    59,  3393,    -1,    -1,    -1,  3397,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    42,  3410,    -1,    -1,    11,    12,    13,    14,    15,
      -1,    -1,    -1,    -1,    -1,  2139,  2140,    -1,    59,    11,
      12,    13,    14,    15,    -1,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,    -1,    42,    -1,    -1,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      42,  3459,  3460,    59,  3462,  3463,  3464,  3465,  3466,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  2190,    59,    11,    12,
      13,    14,    15,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  2205,    -1,    -1,    -1,    -1,    -1,    -1,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    42,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3516,  3517,
    3518,    -1,    -1,    -1,    -1,    -1,    59,    -1,    -1,  3527,
    3528,    -1,    -1,    -1,    -1,  3533,    -1,    -1,    -1,  2253,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3546,    -1,
      -1,  3549,  3550,  3551,    -1,    -1,    -1,    -1,  3556,  3557,
      -1,    -1,    -1,  2277,  2278,  2279,  2280,    -1,  3566,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  3580,    -1,  3582,  3583,  3584,    11,    12,    13,
      14,    15,    -1,    -1,    -1,  2309,  3594,  2311,    -1,  3597,
    3598,    -1,  2316,    -1,    -1,    -1,    -1,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    42,    -1,
      -1,    -1,  3620,  3621,  2338,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    -1,    -1,    -1,    17,
      -1,    19,    20,    21,    22,    23,    24,    -1,    -1,    -1,
      28,    29,    -1,    -1,    -1,    -1,    -1,    -1,    36,    37,
      38,    -1,    -1,    41,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    53,    54,  3675,  3676,    -1,
      58,    -1,    60,    61,    -1,  3683,    64,    -1,    -1,  3687,
      -1,    -1,    -1,    -1,  3692,     6,    -1,    -1,    -1,  3697,
      11,    12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   119,   120,   121,   122,   123,   124,   125,   126,   127,
     128,   129,   130,   131,   132,   133,   134,   135,   136,   137,
     138,   139,   140,   141,    -1,   143,    -1,   145,    -1,    -1,
      -1,   149,    -1,    -1,    -1,    -1,   154,    -1,   156,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  2517,    -1,    -1,    -1,    -1,   186,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      42,    -1,    11,    12,    13,    14,    15,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    59,    -1,    -1,
      -1,    -1,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    -1,  2566,    42,    -1,    -1,    -1,   235,    -1,    -1,
      -1,    -1,    -1,  2577,  2578,  2579,    -1,    -1,  2582,    -1,
      59,    11,    12,    13,    14,    15,    -1,    -1,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      -1,    -1,    42,  2617,    -1,    -1,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    42,    -1,    59,
      11,    12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  2646,   311,    59,    -1,    -1,    -1,    -1,    -1,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    57,    -1,    11,    12,
      13,    14,    15,    -1,    -1,    -1,    -1,    -1,   356,   357,
     358,   359,   360,   361,   362,   363,   364,   365,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    42,
      -1,    -1,    -1,    -1,   382,   383,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    57,    -1,    11,    12,    13,    14,
      15,    24,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   409,    -1,    -1,    -1,    -1,    31,    32,    33,    34,
      35,    36,    37,    38,    39,   423,    -1,    42,    -1,    -1,
      -1,    54,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  2773,
      -1,    64,    57,    -1,    -1,    -1,   444,   445,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   455,   456,   457,
     458,    84,    85,    -1,    -1,    88,    89,    90,    91,    92,
      93,    94,    -1,    -1,    -1,    -1,    -1,  2811,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     113,    -1,    -1,   116,   117,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   125,   126,   127,   128,   129,   130,   131,   132,
     133,   134,   135,   136,    -1,    -1,    -1,  2851,    11,    12,
      13,    14,    15,  2857,    -1,    -1,    -1,   150,    -1,   152,
      -1,    -1,    -1,  2867,    -1,   533,   534,    -1,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    42,
      -1,    -1,    -1,   551,   552,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    57,    -1,  2900,    -1,    -1,    -1,
     568,   569,   570,   571,   572,   573,   574,   575,   576,   577,
     578,   579,   580,   581,   582,   583,   584,   585,   586,   587,
     588,   589,   590,   591,   592,   593,   594,   595,   596,   597,
     598,   599,   600,   601,   602,   603,   604,    -1,    -1,    -1,
      -1,    -1,   235,    -1,    -1,    -1,    -1,    11,    12,    13,
      14,    15,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   627,
     628,    -1,    -1,   256,   257,   258,   259,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    42,    -1,
      11,    12,    13,    14,    15,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    57,    -1,    -1,    -1,    -1,    -1,  3003,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    42,    -1,    -1,    -1,    -1,    -1,    -1,   311,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    57,    11,    12,    13,
      14,    15,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3043,
      -1,    -1,    -1,    -1,    -1,  3049,    -1,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    42,    -1,
      -1,    -1,    -1,   356,   357,   358,   359,   360,   361,   362,
     363,   364,   365,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   382,
     383,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   409,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     423,  3135,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    3144,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   455,   456,   457,   458,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  3187,    -1,  3189,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3201,    -1,    -1,
    3204,  3205,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     533,   534,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   551,   552,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   568,   569,   570,   571,   572,
     573,   574,   575,   576,   577,   578,   579,   580,   581,   582,
     583,   584,   585,   586,   587,   588,   589,   590,   591,   592,
     593,   594,   595,   596,   597,   598,   599,   600,   601,   602,
     603,   604,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  3326,    -1,    -1,    -1,    -1,    -1,  3332,    -1,
      -1,    -1,    -1,    -1,   627,   628,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3373,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  3395,    -1,    -1,    -1,  3399,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3452,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  3461,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,  3509,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3523,
    3524,    -1,    -1,    -1,    -1,    -1,  3530,  3531,    -1,    -1,
    3534,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  3555,    -1,    -1,    -1,  3559,    -1,  3561,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  3577,  3578,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3592,    -1,
      -1,    -1,    -1,    -1,    -1,  3599,    -1,  3601,  3602,  3603,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,  3630,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  3656,    -1,    -1,     3,     4,     5,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  3672,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    24,    25,    -1,    -1,
      -1,    -1,    -1,    -1,  3688,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  3698,    43,    44,    45,    46,    47,
      48,    49,    50,    51,    52,    53,    54,    55,    56,    -1,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    70,    71,    72,    73,    74,    75,    76,    77,
      78,    79,    80,    81,    82,    -1,    -1,    -1,    -1,    87,
      88,    89,    90,    91,    92,    93,    94,    95,    96,    97,
      98,    99,   100,   101,   102,   103,   104,   105,   106,   107,
     108,   109,   110,   111,   112,   113,   114,   115,   116,   117,
     118,   119,   120,   121,   122,   123,   124,   125,   126,   127,
     128,   129,   130,   131,   132,   133,   134,   135,   136,   137,
     138,   139,   140,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,   154,    -1,    -1,    -1,
      -1,   159,   160,   161,   162,   163,   164,   165,   166,   167,
     168,   169,   170,   171,   172,   173,   174,   175,   176,   177,
     178,   179,   180,   181,   182,   183,   184,   185,   186,   187,
     188,   189,   190,   191,   192,   193,   194,   195,   196,   197,
     198,   199,   200,   201,   202,   203,   204,   205,   206,   207,
     208,   209,   210,   211,   212,   213,   214,   215,   216,   217,
     218,   219,   220,   221,   222,   223,   224,   225,   226,   227,
     228,   229,   230,   231,   232,   233,   234,   235,   236,   237,
     238,   239,   240,   241,   242,   243,   244,   245,   246,   247,
     248,   249,   250,   251,   252,   253,   254,   255,   256,   257,
     258,   259,   260,   261,   262,   263,   264,   265,   266,   267,
     268,   269,   270,    -1,    -1,    -1,    -1,    -1,   276,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   286,   287,
     288,   289,   290,   291,   292,   293,   294,   295,   296,   297,
     298,   299,   300,   301,   302,   303,   304,   305,   306,   307,
     308,   309,   310,   311,   312,   313,   314,   315,   316,   317,
     318,   319,   320,   321,   322,   323,   324,   325,   326,   327,
     328,   329,   330,   331,   332,   333,   334,   335,   336,   337,
     338,   339,   340,   341,   342,   343,   344,   345,   346,   347,
     348,   349,   350,   351,   352,   353,   354,   355,   356,   357,
     358,   359,   360,   361,   362,   363,   364,   365,   366,   367,
     368,   369,   370,   371,   372,   373,   374,   375,   376,   377,
     378,   379,   380,   381,   382,   383,   384,   385,   386,   387,
     388,   389,   390,   391,   392,   393,   394,   395,   396,   397,
     398,   399,   400,   401,   402,   403,   404,   405,   406,   407,
     408,   409,   410,   411,   412,   413,   414,   415,   416,   417,
     418,   419,   420,   421,   422,   423,   424,   425,   426,   427,
     428,   429,   430,   431,   432,   433,   434,   435,   436,   437,
     438,   439,   440,   441,   442,   443,   444,   445,   446,   447,
     448,   449,   450,   451,    -1,    -1,   454,   455,   456,   457,
     458,   459,   460,   461,   462,   463,   464,   465,   466,   467,
     468,   469,   470,   471,   472,   473,   474,   475,   476,   477,
     478,   479,   480,   481,   482,   483,   484,   485,   486,   487,
     488,   489,   490,   491,   492,   493,   494,   495,   496,   497,
     498,   499,   500,   501,   502,   503,   504,   505,   506,   507,
     508,   509,   510,   511,   512,   513,   514,   515,   516,   517,
     518,   519,   520,   521,   522,   523,   524,   525,   526,   527,
     528,   529,   530,   531,   532,   533,   534,   535,   536,   537,
      -1,   539,   540,   541,   542,   543,   544,   545,   546,   547,
     548,   549,   550,   551,   552,   553,   554,   555,   556,   557,
     558,   559,   560,   561,   562,   563,   564,   565,   566,   567,
     568,   569,   570,   571,   572,   573,   574,   575,   576,   577,
     578,   579,   580,   581,   582,   583,   584,   585,   586,   587,
     588,   589,   590,   591,   592,   593,   594,   595,   596,   597,
     598,   599,   600,   601,   602,   603,   604,   605,   606,   607,
     608,   609,   610,   611,   612,   613,   614,   615,   616,   617,
     618,   619,   620,   621,   622,   623,   624,   625,   626,   627,
     628,     3,     4,     5,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    24,    25,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    43,    44,    45,    46,    47,    48,    49,    50,    51,
      52,    53,    54,    55,    56,    -1,    -1,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    70,    71,
      72,    73,    74,    75,    76,    77,    78,    79,    80,    81,
      82,    -1,    -1,    -1,    -1,    87,    88,    89,    90,    91,
      92,    93,    94,    95,    96,    97,    98,    99,   100,   101,
     102,   103,   104,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,   118,   119,   120,   121,
     122,   123,   124,   125,   126,   127,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,    -1,    -1,    -1,    -1,   159,   160,   161,
     162,   163,   164,   165,   166,   167,   168,   169,   170,   171,
     172,   173,   174,   175,   176,   177,   178,   179,   180,   181,
     182,   183,   184,   185,   186,   187,   188,   189,   190,   191,
     192,   193,   194,   195,   196,   197,   198,   199,   200,   201,
     202,   203,   204,   205,   206,   207,   208,   209,   210,   211,
     212,   213,   214,   215,   216,   217,   218,   219,   220,   221,
     222,   223,   224,   225,   226,   227,   228,   229,   230,   231,
     232,   233,   234,   235,   236,   237,   238,   239,   240,   241,
     242,   243,   244,   245,   246,   247,   248,   249,   250,   251,
     252,   253,   254,   255,   256,   257,   258,   259,   260,   261,
     262,   263,   264,   265,   266,   267,   268,   269,   270,    -1,
      -1,    -1,    -1,    -1,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   287,   288,   289,   290,   291,
     292,   293,   294,   295,   296,   297,   298,   299,   300,   301,
     302,   303,   304,   305,   306,   307,   308,   309,   310,   311,
     312,   313,   314,   315,   316,   317,   318,   319,   320,   321,
     322,   323,   324,   325,   326,   327,   328,   329,   330,   331,
     332,   333,   334,   335,   336,   337,   338,   339,   340,   341,
     342,   343,   344,   345,   346,   347,   348,   349,   350,   351,
     352,   353,   354,   355,   356,   357,   358,   359,   360,   361,
     362,   363,   364,   365,   366,   367,   368,   369,   370,   371,
     372,   373,   374,   375,   376,   377,   378,   379,   380,   381,
     382,   383,   384,   385,   386,   387,   388,   389,   390,   391,
     392,   393,   394,   395,   396,   397,   398,   399,   400,   401,
     402,   403,   404,   405,   406,   407,   408,   409,   410,   411,
     412,   413,   414,   415,   416,   417,   418,   419,   420,   421,
     422,   423,   424,   425,   426,   427,   428,   429,   430,   431,
     432,   433,   434,   435,   436,   437,   438,   439,   440,   441,
     442,   443,   444,   445,   446,   447,   448,   449,   450,   451,
      -1,    -1,   454,   455,   456,   457,   458,   459,   460,   461,
     462,   463,   464,   465,   466,   467,   468,   469,   470,   471,
     472,   473,   474,   475,   476,   477,   478,   479,   480,   481,
     482,   483,   484,   485,   486,   487,   488,   489,   490,   491,
     492,   493,   494,   495,   496,   497,   498,   499,   500,   501,
     502,   503,   504,   505,   506,   507,   508,   509,   510,   511,
     512,   513,   514,   515,   516,   517,   518,   519,   520,   521,
     522,   523,   524,   525,   526,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,    -1,   539,   540,   541,
     542,   543,   544,   545,   546,   547,   548,   549,   550,   551,
     552,   553,   554,   555,   556,   557,   558,   559,   560,   561,
     562,   563,   564,   565,   566,   567,   568,   569,   570,   571,
     572,   573,   574,   575,   576,   577,   578,   579,   580,   581,
     582,   583,   584,   585,   586,   587,   588,   589,   590,   591,
     592,   593,   594,   595,   596,   597,   598,   599,   600,   601,
     602,   603,   604,   605,   606,   607,   608,   609,   610,   611,
     612,   613,   614,   615,   616,   617,   618,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,     3,     4,     5,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    24,    25,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    43,    44,    45,
      46,    47,    48,    49,    50,    51,    52,    53,    54,    55,
      56,    -1,    -1,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    70,    71,    72,    73,    74,    75,
      76,    77,    78,    79,    80,    81,    82,    -1,    -1,    -1,
      -1,    87,    88,    89,    90,    91,    92,    93,    94,    95,
      96,    97,    98,    99,   100,   101,   102,   103,   104,   105,
     106,   107,   108,   109,   110,   111,   112,   113,   114,   115,
     116,   117,   118,   119,   120,   121,   122,   123,   124,   125,
     126,   127,   128,   129,   130,   131,   132,   133,   134,   135,
     136,   137,   138,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,   154,    -1,
      -1,    -1,    -1,   159,   160,   161,   162,   163,   164,   165,
     166,   167,   168,   169,   170,   171,   172,   173,   174,   175,
     176,   177,   178,   179,   180,   181,   182,   183,   184,   185,
     186,   187,   188,   189,   190,   191,   192,   193,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,   213,   214,   215,
     216,   217,   218,   219,   220,   221,   222,   223,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,   262,   263,   264,   265,
     266,   267,   268,   269,   270,    -1,    -1,    -1,    -1,    -1,
     276,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,   287,   288,   289,   290,   291,   292,   293,   294,   295,
     296,   297,   298,   299,   300,   301,   302,   303,   304,   305,
     306,   307,   308,   309,   310,   311,   312,   313,   314,   315,
     316,   317,   318,   319,   320,   321,   322,   323,   324,   325,
     326,   327,   328,   329,   330,   331,   332,   333,   334,   335,
     336,   337,   338,   339,   340,   341,   342,   343,   344,   345,
     346,   347,   348,   349,   350,   351,   352,   353,   354,   355,
     356,   357,   358,   359,   360,   361,   362,   363,   364,   365,
     366,   367,   368,   369,   370,   371,   372,   373,   374,   375,
     376,   377,   378,   379,   380,   381,   382,   383,   384,   385,
     386,   387,   388,   389,   390,   391,   392,   393,   394,   395,
     396,   397,   398,   399,   400,   401,   402,   403,   404,   405,
     406,   407,   408,   409,   410,   411,   412,   413,   414,   415,
     416,   417,   418,   419,   420,   421,   422,   423,   424,   425,
     426,   427,   428,   429,   430,   431,   432,   433,   434,   435,
     436,   437,   438,   439,   440,   441,   442,   443,   444,   445,
     446,   447,   448,   449,   450,   451,    -1,    -1,   454,   455,
     456,   457,   458,   459,   460,   461,   462,   463,   464,   465,
     466,   467,   468,   469,   470,   471,   472,   473,   474,   475,
     476,   477,   478,   479,   480,   481,   482,   483,   484,   485,
     486,   487,   488,   489,   490,   491,   492,   493,   494,   495,
     496,   497,   498,   499,   500,   501,   502,   503,   504,   505,
     506,   507,   508,   509,   510,   511,   512,   513,   514,   515,
     516,   517,   518,   519,   520,   521,   522,   523,   524,   525,
     526,   527,   528,   529,   530,   531,   532,   533,   534,   535,
     536,   537,    -1,   539,   540,   541,   542,   543,   544,   545,
     546,   547,   548,   549,   550,   551,   552,   553,   554,   555,
     556,   557,   558,   559,   560,   561,   562,   563,   564,   565,
     566,   567,   568,   569,   570,   571,   572,   573,   574,   575,
     576,   577,   578,   579,   580,   581,   582,   583,   584,   585,
     586,   587,   588,   589,   590,   591,   592,   593,   594,   595,
     596,   597,   598,   599,   600,   601,   602,   603,   604,   605,
     606,   607,   608,   609,   610,   611,   612,   613,   614,   615,
     616,   617,   618,   619,   620,   621,   622,   623,   624,   625,
     626,   627,   628,    17,    -1,    19,    20,    21,    22,    23,
      24,    -1,    -1,    -1,    28,    29,    -1,    -1,    -1,    -1,
      -1,    -1,    36,    37,    -1,    -1,    -1,    41,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    53,
      54,    -1,    -1,    -1,    58,    -1,    60,    61,    -1,    -1,
      64,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   119,   120,   121,   122,   123,
     124,   125,   126,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,   139,   140,   141,    -1,   143,
      -1,   145,    -1,    -1,    -1,   149,    -1,    -1,    -1,    -1,
     154,    -1,   156,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   186,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   235,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   311,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   356,   357,   358,   359,   360,   361,   362,   363,
     364,   365,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   382,   383,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    17,    -1,    19,
      20,    21,    22,    23,    24,    -1,    -1,    -1,    28,    29,
      -1,    -1,    -1,    -1,    -1,   409,    36,    37,    38,    -1,
      -1,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   423,
      -1,    -1,    -1,    53,    54,    -1,    -1,    -1,    58,    -1,
      60,    61,    -1,    -1,    64,    -1,    -1,    -1,    -1,    -1,
     444,   445,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   455,   456,   457,   458,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   119,
     120,    -1,    -1,    -1,    -1,   125,   126,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,   139,
     140,   141,    -1,   143,    -1,   145,    -1,    -1,    -1,   149,
      -1,    -1,    -1,    -1,   154,    -1,   156,    -1,    -1,   533,
     534,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   551,   552,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   186,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   568,   569,   570,   571,   572,   573,
     574,   575,   576,   577,   578,   579,   580,   581,   582,   583,
     584,   585,   586,   587,   588,   589,   590,   591,   592,   593,
     594,   595,   596,   597,   598,   599,   600,   601,   602,   603,
     604,    -1,    -1,    -1,    -1,   235,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   627,   628,    -1,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   311,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   356,   357,   358,   359,
     360,   361,   362,   363,   364,   365,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   382,   383,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    17,    -1,    19,    20,    21,    22,    23,    24,    -1,
      -1,    -1,    28,    29,    -1,    -1,    -1,    -1,    -1,   409,
      36,    37,    38,    -1,    -1,    41,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   423,    -1,    -1,    -1,    53,    54,    -1,
      -1,    -1,    58,    -1,    60,    61,    -1,    -1,    64,    -1,
      -1,    -1,    -1,    -1,   444,   445,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   455,   456,   457,   458,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   119,   120,    -1,    -1,    -1,    -1,   125,
     126,   127,   128,   129,   130,   131,   132,   133,   134,   135,
     136,   137,   138,   139,   140,   141,    -1,   143,    -1,   145,
      -1,    -1,    -1,   149,    -1,    -1,    -1,    -1,   154,    -1,
     156,    -1,    -1,   533,   534,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   551,   552,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     186,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   568,   569,
     570,   571,   572,   573,   574,   575,   576,   577,   578,   579,
     580,   581,   582,   583,   584,   585,   586,   587,   588,   589,
     590,   591,   592,   593,   594,   595,   596,   597,   598,   599,
     600,   601,   602,   603,   604,    -1,    -1,    -1,    -1,   235,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   627,   628,    -1,
     256,   257,   258,   259,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   311,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     356,   357,   358,   359,   360,   361,   362,   363,   364,   365,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   382,   383,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    17,    -1,    19,    20,    21,
      22,    23,    24,    -1,    -1,    -1,    28,    29,    -1,    -1,
      -1,    -1,    -1,   409,    36,    37,    38,    -1,    -1,    41,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   423,    -1,    -1,
      -1,    53,    54,    -1,    -1,    -1,    58,    -1,    60,    61,
      -1,    -1,    64,    -1,    -1,    -1,    -1,    -1,   444,   445,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   455,
     456,   457,   458,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   119,   120,    -1,
      -1,    -1,    -1,   125,   126,   127,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   139,   140,   141,
      -1,   143,    -1,   145,    -1,    -1,    -1,   149,    -1,    -1,
      -1,    -1,   154,    -1,   156,    -1,    -1,   533,   534,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   551,   552,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   186,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   568,   569,   570,   571,   572,   573,   574,   575,
     576,   577,   578,   579,   580,   581,   582,   583,   584,   585,
     586,   587,   588,   589,   590,   591,   592,   593,   594,   595,
     596,   597,   598,   599,   600,   601,   602,   603,   604,    -1,
      -1,    -1,    -1,   235,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   627,   628,    -1,   256,   257,   258,   259,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   311,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   356,   357,   358,   359,   360,   361,
     362,   363,   364,   365,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     382,   383,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    17,
      -1,    19,    20,    21,    22,    23,    24,    -1,    -1,    -1,
      28,    29,    -1,    -1,    -1,    -1,    -1,   409,    36,    37,
      38,    -1,    -1,    41,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   423,    -1,    -1,    -1,    53,    54,    -1,    -1,    -1,
      58,    -1,    60,    61,    -1,    -1,    64,    -1,    -1,    -1,
      -1,    -1,   444,   445,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   455,   456,   457,   458,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   119,   120,    -1,    -1,    -1,    -1,   125,   126,   127,
     128,   129,   130,   131,   132,   133,   134,   135,   136,   137,
     138,   139,   140,   141,    -1,   143,    -1,   145,    -1,    -1,
      -1,   149,    -1,    -1,    -1,    -1,   154,    -1,   156,    -1,
      -1,   533,   534,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   551,
     552,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   186,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   568,   569,   570,   571,
     572,   573,   574,   575,   576,   577,   578,   579,   580,   581,
     582,   583,   584,   585,   586,   587,   588,   589,   590,   591,
     592,   593,   594,   595,   596,   597,   598,   599,   600,   601,
     602,   603,   604,    -1,    -1,    -1,    -1,   235,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   627,   628,    -1,   256,   257,
     258,   259,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   311,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   356,   357,
     358,   359,   360,   361,   362,   363,   364,   365,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   382,   383,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    17,    -1,    19,    20,    21,    22,    23,
      24,    -1,    -1,    -1,    28,    29,    -1,    -1,    -1,    -1,
      -1,   409,    36,    37,    38,    -1,    -1,    41,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   423,    -1,    -1,    -1,    53,
      54,    -1,    -1,    -1,    58,    -1,    60,    61,    -1,    -1,
      64,    -1,    -1,    -1,    -1,    -1,   444,   445,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   455,   456,   457,
     458,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   119,   120,    -1,    -1,    -1,
      -1,   125,   126,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,   139,   140,   141,    -1,   143,
      -1,   145,    -1,    -1,    -1,   149,    -1,    -1,    -1,    -1,
     154,    -1,   156,    -1,    -1,   533,   534,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   551,   552,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   186,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     568,   569,   570,   571,   572,   573,   574,   575,   576,   577,
     578,   579,   580,   581,   582,   583,   584,   585,   586,   587,
     588,   589,   590,   591,   592,   593,   594,   595,   596,   597,
     598,   599,   600,   601,   602,   603,   604,    -1,    -1,    -1,
      -1,   235,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   627,
     628,    -1,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   311,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   356,   357,   358,   359,   360,   361,   362,   363,
     364,   365,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   382,   383,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    17,    -1,    19,
      20,    21,    22,    23,    24,    -1,    -1,    -1,    28,    29,
      -1,    -1,    -1,    -1,    -1,   409,    36,    37,    -1,    -1,
      -1,    41,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   423,
      -1,    -1,    -1,    53,    54,    -1,    -1,    -1,    58,    -1,
      60,    61,    -1,    -1,    64,    -1,    -1,    -1,    -1,    -1,
     444,   445,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   455,   456,   457,   458,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   119,
     120,    -1,    -1,    -1,    -1,   125,   126,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,   139,
     140,   141,    -1,   143,    -1,   145,    -1,    -1,    -1,   149,
      -1,    -1,    -1,    -1,   154,    -1,   156,    -1,    -1,   533,
     534,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   551,   552,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   186,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   568,   569,   570,   571,   572,   573,
     574,   575,   576,   577,   578,   579,   580,   581,   582,   583,
     584,   585,   586,   587,   588,   589,   590,   591,   592,   593,
     594,   595,   596,   597,   598,   599,   600,   601,   602,   603,
     604,    -1,    -1,    -1,    -1,   235,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   627,   628,    -1,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   311,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   356,   357,   358,   359,
     360,   361,   362,   363,   364,   365,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   382,   383,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    24,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   409,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   423,    -1,    -1,    -1,    -1,    -1,    54,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    64,
      -1,    -1,    -1,    -1,   444,   445,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   455,   456,   457,   458,    84,
      -1,    -1,    -1,    88,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,   103,   104,
      -1,   106,   107,   108,   109,   110,   111,   112,   113,    -1,
      -1,   116,   117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     125,   126,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   150,    -1,   152,    -1,    -1,
      -1,    -1,    -1,   533,   534,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   551,   552,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   568,   569,
     570,   571,   572,   573,   574,   575,   576,   577,   578,   579,
     580,   581,   582,   583,   584,   585,   586,   587,   588,   589,
     590,   591,   592,   593,   594,   595,   596,   597,   598,   599,
     600,   601,   602,   603,   604,    -1,    -1,    -1,    -1,    -1,
     235,    -1,    -1,    -1,    -1,    -1,   241,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   627,   628,    -1,
      -1,   256,   257,   258,   259,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   311,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   356,   357,   358,   359,   360,   361,   362,   363,   364,
     365,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   382,   383,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    24,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   409,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   423,    -1,
      -1,    -1,    -1,    -1,    54,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    64,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     455,   456,   457,   458,    84,    -1,    -1,    -1,    88,    89,
      90,    91,    92,    93,    94,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   113,    -1,    -1,   116,   117,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   125,   126,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     150,    -1,   152,    -1,    -1,    -1,    -1,    -1,   533,   534,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   551,   552,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   568,   569,   570,   571,   572,   573,   574,
     575,   576,   577,   578,   579,   580,   581,   582,   583,   584,
     585,   586,   587,   588,   589,   590,   591,   592,   593,   594,
     595,   596,   597,   598,   599,   600,   601,   602,   603,   604,
      -1,    -1,    -1,    -1,    -1,   235,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   627,   628,    -1,    -1,   256,   257,   258,   259,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   311,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   356,   357,   358,   359,
     360,   361,   362,   363,   364,   365,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   382,   383,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    24,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   409,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   423,    -1,    -1,    -1,    54,    -1,    -1,
      -1,    58,    -1,    -1,    -1,    -1,    -1,    64,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   455,   456,   457,   458,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   125,   126,
     127,   128,   129,   130,   131,   132,   133,   134,   135,   136,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   533,   534,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   551,   552,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   568,   569,
     570,   571,   572,   573,   574,   575,   576,   577,   578,   579,
     580,   581,   582,   583,   584,   585,   586,   587,   588,   589,
     590,   591,   592,   593,   594,   595,   596,   597,   598,   599,
     600,   601,   602,   603,   604,    -1,    -1,    -1,   235,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   627,   628,   256,
     257,   258,   259,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   311,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   356,
     357,   358,   359,   360,   361,   362,   363,   364,   365,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   382,   383,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      24,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   409,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   423,    -1,    -1,    -1,
      54,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      64,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   455,   456,
     457,   458,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   125,   126,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   533,   534,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   551,   552,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   568,   569,   570,   571,   572,   573,   574,   575,   576,
     577,   578,   579,   580,   581,   582,   583,   584,   585,   586,
     587,   588,   589,   590,   591,   592,   593,   594,   595,   596,
     597,   598,   599,   600,   601,   602,   603,   604,    -1,    -1,
      -1,   235,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     627,   628,   256,   257,   258,   259,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   311,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   356,   357,   358,   359,   360,   361,   362,   363,
     364,   365,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   382,   383,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    26,    27,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   409,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   423,
      -1,    -1,    -1,    54,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    64,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   455,   456,   457,   458,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   125,   126,   127,   128,   129,   130,
     131,   132,   133,   134,   135,   136,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   533,
     534,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   551,   552,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   568,   569,   570,   571,   572,   573,
     574,   575,   576,   577,   578,   579,   580,   581,   582,   583,
     584,   585,   586,   587,   588,   589,   590,   591,   592,   593,
     594,   595,   596,   597,   598,   599,   600,   601,   602,   603,
     604,    -1,    -1,    -1,   235,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   627,   628,   256,   257,   258,   259,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     311,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   356,   357,   358,   359,   360,
     361,   362,   363,   364,   365,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   382,   383,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   409,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   423,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   455,   456,   457,   458,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   533,   534,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     551,   552,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   568,   569,   570,
     571,   572,   573,   574,   575,   576,   577,   578,   579,   580,
     581,   582,   583,   584,   585,   586,   587,   588,   589,   590,
     591,   592,   593,   594,   595,   596,   597,   598,   599,   600,
     601,   602,   603,   604,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   627,   628
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,     7,   634,   635,     3,     4,     5,   147,   165,   192,
     193,   229,   231,   233,   237,   244,   276,   280,   287,   288,
     449,   618,   622,   630,   631,   632,   633,   828,   829,   830,
     831,   833,   834,   835,   842,   844,   845,   846,   847,   848,
     849,   850,   851,   852,   853,   854,   855,   858,   859,   860,
     861,   862,   863,   864,   866,   867,   868,   893,   911,   912,
     913,   914,   937,   981,  1019,  1020,  1021,  1022,  1023,  1024,
    1025,  1026,  1081,  1082,  1115,  1134,  1135,  1136,  1137,  1138,
    1139,  1140,  1141,     0,     6,    43,    53,    57,    60,    61,
      87,   145,   147,   148,   151,   153,   159,   161,   162,   163,
     165,   179,   180,   181,   182,   183,   184,   186,   231,   237,
     243,   244,   608,   616,   617,   636,   637,   701,   703,   704,
     705,   706,   717,   769,   770,   771,   772,   773,   774,   775,
     780,   794,   795,   807,   808,   809,   872,   873,   894,   898,
     901,   904,   915,   918,   939,   947,   972,   975,   977,   980,
     984,   985,  1028,  1029,  1031,  1033,  1034,  1039,  1070,  1073,
    1083,  1084,  1100,  1101,  1116,  1119,  1128,  1129,  1133,  1144,
    1149,  1150,     6,     6,     6,    17,    19,    20,    21,    22,
      23,    24,    28,    29,    36,    37,    41,    53,    54,    58,
      60,    61,    64,   119,   120,   125,   126,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,   139,
     140,   141,   143,   145,   149,   154,   156,   186,   235,   256,
     257,   258,   259,   311,   356,   357,   358,   359,   360,   361,
     362,   363,   364,   365,   382,   383,   409,   423,   444,   445,
     455,   456,   457,   458,   533,   534,   551,   552,   568,   569,
     570,   571,   572,   573,   574,   575,   576,   577,   578,   579,
     580,   581,   582,   583,   584,   585,   586,   587,   588,   589,
     590,   591,   592,   593,   594,   595,   596,   597,   598,   599,
     600,   601,   602,   603,   604,   627,   628,   640,   647,   648,
     649,   650,   651,   652,   653,   654,   655,   656,   657,   658,
     659,   696,   697,   698,   726,   744,   746,   747,   750,   751,
     752,   753,   757,   758,   871,    24,    28,   166,   841,   865,
     869,    24,   869,   869,    86,   230,   869,   869,     6,    28,
      58,   238,   638,   640,   666,   797,   192,    53,   203,   205,
     234,   241,   277,   279,   291,   301,   326,   454,   539,   145,
     177,   201,   203,   205,   281,   282,   283,   285,   286,    45,
      84,   166,   856,   869,   280,   246,   277,   619,   620,   621,
     666,  1142,     6,     3,     4,     5,    24,    25,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    70,    71,    72,    73,    74,    75,    76,    77,
      78,    79,    80,    81,    82,    87,    88,    89,    90,    91,
      92,    93,    94,    95,    96,    97,    98,    99,   100,   101,
     102,   103,   104,   105,   106,   107,   108,   109,   110,   111,
     112,   113,   114,   115,   116,   117,   118,   119,   120,   121,
     122,   123,   124,   125,   126,   127,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   159,   160,   161,   162,   163,   164,   165,
     166,   167,   168,   169,   170,   171,   172,   173,   174,   175,
     176,   177,   178,   179,   180,   181,   182,   183,   184,   185,
     186,   187,   188,   189,   190,   191,   192,   193,   194,   195,
     196,   197,   198,   199,   200,   201,   202,   203,   204,   205,
     206,   207,   208,   209,   210,   211,   212,   213,   214,   215,
     216,   217,   218,   219,   220,   221,   222,   223,   224,   225,
     226,   227,   228,   229,   230,   231,   232,   233,   234,   235,
     236,   237,   238,   239,   240,   241,   242,   243,   244,   245,
     246,   247,   248,   249,   250,   251,   252,   253,   254,   255,
     256,   257,   258,   259,   260,   261,   262,   263,   264,   265,
     266,   267,   268,   269,   270,   276,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,   287,   288,   289,   290,
     291,   292,   293,   294,   295,   296,   297,   298,   299,   300,
     301,   302,   303,   304,   305,   306,   307,   308,   309,   310,
     311,   312,   313,   314,   315,   316,   317,   318,   319,   320,
     321,   322,   323,   324,   325,   326,   327,   328,   329,   330,
     331,   332,   333,   334,   335,   336,   337,   338,   339,   340,
     341,   342,   343,   344,   345,   346,   347,   348,   349,   350,
     351,   352,   353,   354,   355,   356,   357,   358,   359,   360,
     361,   362,   363,   364,   365,   366,   367,   368,   369,   370,
     371,   372,   373,   374,   375,   376,   377,   378,   379,   380,
     381,   382,   383,   384,   385,   386,   387,   388,   389,   390,
     391,   392,   393,   394,   395,   396,   397,   398,   399,   400,
     401,   402,   403,   404,   405,   406,   407,   408,   409,   410,
     411,   412,   413,   414,   415,   416,   417,   418,   419,   420,
     421,   422,   423,   424,   425,   426,   427,   428,   429,   430,
     431,   432,   433,   434,   435,   436,   437,   438,   439,   440,
     441,   442,   443,   444,   445,   446,   447,   448,   449,   450,
     451,   454,   455,   456,   457,   458,   459,   460,   461,   462,
     463,   464,   465,   466,   467,   468,   469,   470,   471,   472,
     473,   474,   475,   476,   477,   478,   479,   480,   481,   482,
     483,   484,   485,   486,   487,   488,   489,   490,   491,   492,
     493,   494,   495,   496,   497,   498,   499,   500,   501,   502,
     503,   504,   505,   506,   507,   508,   509,   510,   511,   512,
     513,   514,   515,   516,   517,   518,   519,   520,   521,   522,
     523,   524,   525,   526,   527,   528,   529,   530,   531,   532,
     533,   534,   535,   536,   537,   539,   540,   541,   542,   543,
     544,   545,   546,   547,   548,   549,   550,   551,   552,   553,
     554,   555,   556,   557,   558,   559,   560,   561,   562,   563,
     564,   565,   566,   567,   568,   569,   570,   571,   572,   573,
     574,   575,   576,   577,   578,   579,   580,   581,   582,   583,
     584,   585,   586,   587,   588,   589,   590,   591,   592,   593,
     594,   595,   596,   597,   598,   599,   600,   601,   602,   603,
     604,   605,   606,   607,   608,   609,   610,   611,   612,   613,
     614,   615,   616,   617,   618,   619,   620,   621,   622,   623,
     624,   625,   626,   627,   628,   639,   699,   289,   639,   639,
     757,    95,    96,    97,    98,    99,   100,   101,   102,   103,
     104,   106,   107,   108,   109,   110,   111,   112,   226,   241,
     707,    58,    58,   160,   666,   175,   203,   204,   221,   615,
     185,   203,   666,   162,   241,   242,   243,   796,  1118,   192,
     666,   541,   611,    19,   638,   641,   174,   248,   776,   167,
     196,   226,   291,   297,   301,   326,   446,   449,   454,   501,
     505,   506,   539,   566,   626,   983,  1069,    54,   639,   781,
      85,   159,   161,   164,   165,   168,   172,   228,   231,   246,
     772,   782,   783,   789,   811,    84,   876,   781,   781,   781,
     781,    53,    55,    60,    61,    85,    94,   127,   167,   168,
     173,   179,   180,   181,   182,   193,   197,   199,   240,   244,
     246,   250,   284,   288,   292,   293,   320,   324,   326,   333,
     334,   336,   337,   340,   346,   347,   349,   350,   353,   366,
     367,   371,   372,   380,   384,   387,   388,   390,   392,   395,
     396,   412,   414,   422,   782,   884,   885,   950,   961,   969,
     781,   781,   781,    52,    53,    85,   244,   299,   459,   460,
     461,   462,   487,   492,   497,   773,   782,   987,   988,   989,
     990,   991,   781,    85,   194,   254,   286,   502,   503,   504,
     782,   789,  1030,    84,    85,   136,   169,   170,   174,   187,
     196,   298,   782,   784,   781,   781,   781,   781,    85,   241,
     246,   384,   782,   789,   884,  1106,  1108,    85,   244,   299,
     302,   566,   567,   623,   624,   625,   782,   789,   884,  1117,
    1147,  1148,   781,   781,    85,   168,   624,   782,  1151,    19,
      36,    38,    58,   156,   158,   640,   743,   745,   751,    39,
     646,    39,    21,    22,   647,   648,   144,    37,   144,   757,
     641,   121,   122,   123,   124,   732,   757,    84,    84,    58,
      58,    58,    58,    58,    58,    58,    58,    58,    19,    20,
      22,    23,    58,   157,   640,   647,   648,   656,   726,   727,
     728,   731,   733,   734,   735,   738,   740,   741,   641,    58,
      58,    58,    55,    55,     6,    11,    12,    13,    14,    15,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    42,
      42,    45,    84,   166,   812,     6,   812,    28,   667,   667,
     869,   869,     6,    45,    84,   166,   815,   757,   239,   240,
     641,     6,     6,   296,    24,    28,   166,   870,     6,   278,
       6,   836,     6,   843,    24,   832,   177,   205,   285,   312,
     345,   168,   285,   486,   499,   500,   832,   205,   285,   166,
     666,   666,   666,   666,   666,   666,   284,   666,   666,    94,
     165,   553,   609,   610,   611,   612,   613,   614,  1126,  1127,
     641,   857,   667,   982,  1142,     6,  1142,     6,     6,   541,
    1143,    31,   639,   718,   702,   128,   186,   257,   271,   272,
     273,   274,   275,   359,   533,   700,   641,   105,   639,   640,
     640,    19,    21,    54,   638,   671,    57,   812,   812,   812,
     641,    19,    44,    45,    46,    47,   119,   120,   188,   638,
     643,   815,    57,   797,   605,   606,   607,   666,  1122,   245,
    1130,  1131,   641,   642,   642,    57,   639,    84,   779,   452,
     453,  1032,   538,    24,    54,    84,   160,   666,   643,   812,
     810,   173,   666,   666,   815,   247,    57,    84,   787,    57,
      57,   875,   877,    84,    84,    84,    84,   240,   244,   245,
     354,   332,    57,   666,   357,   358,    53,   398,    53,   398,
      53,   398,    53,   398,   328,   355,   666,   643,   399,   192,
     247,   240,   244,   346,   349,    84,   958,   241,   316,   370,
     378,   407,   323,   346,   373,   244,   643,   948,    57,   641,
      21,    22,   290,   638,   644,   941,   416,   644,   940,   171,
     209,   283,   945,   341,   252,   323,   348,   252,   346,   302,
     368,   369,   368,   161,   643,   381,   302,   302,   389,   387,
      56,   336,   357,   358,   643,   397,   641,   413,   341,   161,
     240,   241,   244,   316,   370,   378,   417,    57,    57,    84,
     889,    84,   967,    57,    84,    84,    84,   498,   192,   405,
     671,   643,   159,   641,   643,   160,   643,   398,   986,   787,
      57,    84,    84,   643,    55,   250,   641,    54,   200,   641,
     169,   170,    57,    57,   641,   145,   146,   166,   171,   188,
     194,   715,   791,   188,   791,    24,   790,   188,   229,   174,
      57,    57,    84,    84,    84,    84,    22,    23,    24,   659,
     663,   247,   174,    57,    57,    57,    93,   351,   376,   386,
     561,   562,   563,   564,   565,  1102,  1104,    84,  1114,   192,
     393,   641,   174,   328,   643,   252,   166,   643,  1145,    57,
      57,    84,    84,  1152,  1156,   252,    57,    10,   745,   745,
     745,   757,    21,    22,   157,   738,   745,   745,    18,    19,
      19,    39,    36,    37,   144,    37,    19,    83,    59,    83,
     693,   693,   790,   790,   757,   757,   757,   757,   757,   757,
     757,    38,   730,   732,   757,    36,    37,    84,    10,    83,
     157,    83,   157,   790,   790,   748,   749,   757,   641,   641,
     757,   757,   757,   757,   757,   757,   757,   757,   757,   757,
     757,   757,   757,   757,   754,    53,    60,    61,   179,   180,
     181,   182,   183,   184,   186,   260,   261,   262,   263,   264,
     265,   266,   267,   268,   269,   270,   840,   176,   177,   178,
     201,   202,   205,   813,   814,     6,     6,     6,     6,   176,
     232,   816,   817,     6,    59,    49,    50,    49,    50,   666,
     892,   870,     6,     6,     6,    86,   117,   145,   162,   166,
     169,   170,   174,   195,   218,   219,   220,   222,   223,   224,
     663,   715,   839,     6,    24,    87,   145,   162,   163,   174,
       6,   832,   832,   832,   832,   938,   832,   832,  1027,   166,
     832,   166,   832,     6,   832,   832,   666,     6,     6,     6,
       6,     6,     6,   666,     6,     6,    83,    85,     6,     6,
       6,   145,   174,   200,   715,     6,  1143,   641,     6,   757,
      58,   709,   710,   712,   716,   707,    57,    83,    83,   804,
     805,    57,   642,    57,    57,   407,  1120,    21,    22,    28,
     638,   673,  1123,   641,  1121,    84,   166,  1125,   641,    57,
      84,    48,    49,    50,   778,   781,    24,   671,   798,   801,
     802,   643,   786,   788,    81,    85,   874,   878,   879,   897,
     903,   917,   399,   192,   252,   252,   644,    57,   641,   641,
     643,    94,   433,    57,    57,   244,   400,   252,   394,   643,
     643,   399,   192,   252,   252,   959,    57,   379,   232,   643,
     241,   408,   666,   252,   252,   643,    57,    57,    84,   827,
      57,   638,   656,   662,    40,   645,    51,    56,    57,   404,
     405,   298,   418,   419,   420,   421,   946,   645,    51,    56,
      57,    57,   643,   641,   252,   252,   641,   252,   643,   643,
     160,   643,   643,    57,   643,   643,   643,   643,   643,   406,
      56,   643,   643,    57,   643,    57,    56,   643,   643,   399,
     379,   192,   232,   643,   241,   643,   888,   890,   891,   966,
     968,   974,   979,   643,   252,   394,   643,   643,   643,   188,
     641,   788,   992,   642,   642,   641,   641,   640,   713,   714,
     757,    45,   641,   793,   195,   793,   793,   643,   790,  1038,
    1072,  1085,  1107,   643,   790,   673,   644,  1109,    53,   132,
     135,   326,   335,  1102,  1113,    57,   643,   643,   641,   308,
     641,   802,   803,   641,    19,    59,   745,   157,    54,    19,
     144,    37,   757,   757,   694,   695,    59,    83,    83,    59,
      83,    83,    83,    83,    59,    59,    83,    10,    83,    83,
      59,    19,    58,   728,   735,   740,    59,    59,    83,    59,
      56,    56,    26,    27,   752,   755,   871,    83,    85,    83,
      85,     6,   291,   292,   640,     6,   663,    21,    22,    23,
      24,   647,   648,   649,   650,   651,   837,   838,   713,   640,
     174,   174,   166,   640,    24,   640,   841,   667,   667,   667,
     667,     6,    24,   166,   167,   168,   179,   180,   332,   333,
     335,   667,   667,     6,    24,    70,   159,   247,   352,   424,
     459,   491,   832,   667,   832,   667,   667,   667,     6,     6,
    1127,   713,    28,   790,   666,     6,    57,    59,   708,    16,
     711,    84,   707,   639,   666,   640,   802,    57,   666,    51,
    1124,   666,  1126,    57,    57,  1132,    55,    85,   165,   248,
     249,   250,   253,   777,    37,   800,    83,    57,    85,   165,
     784,   785,   290,    57,    84,   882,    85,   295,   298,   299,
     782,   784,   895,    85,   168,   313,   782,   789,   902,    85,
      92,   168,   333,   334,   340,   342,   782,   916,   400,   252,
     641,   641,    57,    57,    57,    57,   643,    84,   643,   942,
     192,   252,   641,    57,    57,    57,   400,   252,   641,   641,
     957,   960,   643,   643,    57,   379,   641,    57,   641,   641,
      57,     8,   935,   949,   941,   639,   941,   641,   641,    57,
     940,   641,   641,    57,    57,   641,   641,    57,   641,    57,
      57,   671,    57,    57,    57,    57,    57,    57,    57,   643,
      57,   641,    57,    57,    57,   643,    57,    57,   244,   643,
     643,   643,    57,   379,    57,    81,    85,   289,   785,   887,
     788,    55,    65,    85,   140,   169,   170,   240,   242,   244,
     247,   250,   316,   322,   374,   384,   385,   391,   403,   410,
     415,   422,   785,   965,    85,    99,   169,   170,   241,   772,
     782,   884,   970,   971,   973,    85,   145,   174,   255,   450,
     451,   715,   782,   978,   641,   641,    85,   168,   173,   278,
     405,   461,   478,   480,   484,   488,   489,   993,  1000,  1003,
     712,   189,   792,   643,    57,    85,    98,   168,   524,   525,
     527,   532,   535,   782,   789,  1035,    85,   168,   487,   540,
     782,   789,  1071,    51,    55,    85,   250,   336,   348,   377,
     379,   553,   558,   560,   782,   789,  1086,  1088,    53,  1105,
      57,    57,  1103,    53,   641,  1110,  1111,   641,   664,   665,
     641,   643,   643,   666,    24,    84,    85,    88,    89,    90,
      91,    92,    93,    94,   113,   116,   117,   150,   152,   640,
     750,   752,   759,   762,   768,   871,  1112,   188,  1146,   641,
      84,  1155,   745,   745,    22,    37,    37,    83,    59,    83,
     691,   692,   757,   757,   757,   757,   757,   757,    38,   730,
     757,   730,    38,   730,   730,    83,   757,   757,   641,   641,
     756,   814,   817,    54,    21,    22,    24,   841,   841,     6,
       6,     6,     6,   666,    21,    22,   638,   647,   648,   672,
     666,     6,     6,   641,   671,   671,   671,   667,     6,   667,
       6,     6,     6,   707,   707,   719,   707,   720,   723,   724,
     725,   760,   762,   639,    57,    59,    83,   641,    85,    85,
     233,   251,   812,   643,   643,   251,   254,   255,    57,    21,
      22,    28,   638,   656,   666,   799,   801,   812,    57,   639,
     881,   883,    44,   174,   300,    57,   905,   910,   159,    57,
     920,   921,   927,   921,   928,   644,   932,   341,   343,    57,
     252,   641,    83,    57,    57,    98,   230,   298,   433,   435,
     437,   440,   943,   944,    57,   394,   643,   641,    57,   252,
     641,    57,    57,    85,   198,   951,   956,    57,    57,   643,
      57,    57,    57,    85,   934,    57,    57,    57,    57,    57,
      57,    57,    57,    57,    57,    57,   192,    57,    57,    57,
     643,   290,   294,   640,    57,   240,   310,   393,   174,   174,
     399,   174,   192,   336,   240,    65,   641,   375,   174,   167,
     386,   643,   643,   411,   643,   643,   140,   316,    57,    23,
     447,   447,   447,   448,   787,    57,   713,    28,   790,   641,
     666,   140,    57,  1012,  1018,   322,   463,   488,   643,   995,
     322,   643,   994,   247,   662,   996,   997,   490,   643,    57,
     492,  1013,   190,   191,   192,   193,   638,   648,   661,  1049,
    1054,  1040,  1048,  1036,  1037,   661,   177,   536,    57,  1074,
    1080,   643,   641,    57,   641,   543,   543,   332,   194,  1087,
      55,  1087,   673,  1089,    72,   557,  1090,  1087,    57,   641,
     645,   665,    83,    39,   721,   722,   748,   748,    58,   757,
     757,   757,   763,    58,    58,    31,    57,    31,   748,    42,
      31,   641,  1154,    39,    37,   757,   757,    51,    62,    63,
      64,    65,    67,    68,    69,    72,    74,    75,    80,    81,
      85,   677,   678,   679,   680,   681,   689,    85,   678,   679,
     680,   681,   690,    83,    83,    59,    59,    59,    59,    59,
      83,    10,    59,    83,    59,    83,    10,    59,    83,    83,
      19,    58,    22,     6,     6,   639,   105,   716,   639,    85,
     724,    57,   641,    57,    57,   252,   252,   641,   642,   672,
      74,    85,   293,   880,    24,    58,   752,   871,   899,   900,
     790,   896,   803,   160,   167,   179,   180,   333,   919,   803,
      84,   926,    40,   335,   929,   643,   344,   641,    57,   641,
     188,   443,   439,   142,   436,   438,   441,   442,    83,    85,
      57,    57,    57,   641,    57,    84,    57,    57,    85,   197,
     198,   199,   227,   244,   250,   327,   330,   331,   337,   818,
     819,   821,   822,   823,   933,   643,    57,   291,   292,   640,
      98,   172,   291,   295,   886,   399,   194,   324,   332,   352,
     328,   329,   643,   643,   643,   244,   400,   790,   643,    65,
     399,   310,   352,   376,   377,   964,   790,   393,    65,    58,
     156,   733,   976,   976,   976,    23,   788,   353,   802,  1014,
     641,   641,   643,    84,   641,    84,   671,    84,   641,   641,
      84,    84,  1053,   803,    84,   644,  1055,  1060,    84,   666,
    1061,  1066,   643,    70,   803,   188,   641,   641,   644,   641,
      74,   641,  1088,  1091,  1096,   641,  1110,   641,    85,   720,
      57,    57,   640,   871,    57,   114,    84,    24,   707,   761,
     767,   767,   757,   757,    57,   766,   757,    85,   430,  1153,
      19,    37,    59,    59,    66,    70,    71,    73,    11,    12,
      13,    31,    32,    33,   119,   120,   641,   675,   682,   683,
     684,    41,   685,   686,   686,   688,   638,   647,   660,    57,
     682,   685,   688,   661,    57,   757,   757,    38,   730,    38,
     730,    38,   730,    10,    38,   730,    38,   730,    85,   749,
      57,    59,    31,    57,    59,   642,   642,   641,   641,    57,
     757,    83,   716,    84,   909,   643,   926,   925,   922,   639,
     666,   336,   930,   328,    57,    57,   434,   281,   944,    57,
     954,   936,   643,    84,   328,   329,   329,   642,   641,   171,
     207,   338,   339,   924,    28,    29,   638,   670,   674,   758,
      84,   826,    57,    57,   400,   401,   402,   643,   962,   336,
     424,   644,   962,   192,   252,   310,   400,   643,   643,   310,
     733,   737,   643,  1015,    84,  1017,  1005,  1005,   998,  1001,
    1052,  1051,    84,  1047,  1056,  1062,   641,    84,  1079,   641,
     643,    84,  1092,    84,    59,    59,   762,   742,   639,    86,
     757,    24,   752,   768,   871,    57,    57,   755,    57,   644,
      57,    10,   641,    14,    15,   676,    83,    15,    83,   676,
     641,    76,    77,    78,    79,   687,    83,   676,    82,    59,
      59,    59,    59,    59,    83,    10,    59,    59,    59,    83,
      58,    59,    10,    59,    59,    10,    59,    59,   757,    59,
     900,   908,   906,   922,    85,   199,   250,   327,   330,   331,
     337,   818,   923,   644,   333,   931,   643,    85,   160,   206,
     320,   425,   428,   429,   430,   952,   820,   821,   330,   330,
     330,   209,   210,   207,    54,    92,   160,   200,   206,   225,
     824,   252,   643,   641,   154,   252,   643,    83,   157,  1013,
    1016,    85,   662,  1006,  1007,    85,    85,   278,   322,   479,
     999,    85,   245,   304,   337,   464,   465,   466,   818,  1002,
      85,   135,   430,   519,   522,   523,  1050,  1046,  1045,  1059,
    1065,   537,  1078,  1075,  1093,  1095,  1097,    57,    57,   115,
       9,    85,   727,   729,   731,   733,   734,   736,   739,   764,
     767,   767,    57,   641,   684,   675,   683,   686,   686,    39,
     686,   686,   641,    38,   730,    38,   730,   730,    10,   730,
      57,    51,    65,    70,    85,   188,   246,   303,   304,   305,
     316,   318,   320,   328,   329,   337,   818,   907,   643,   328,
     329,   329,   642,   641,   924,    57,   643,   955,   641,   207,
     208,   214,   215,   216,   217,   431,   825,   953,   160,   160,
     674,    57,    57,    85,    57,   642,   642,   642,   209,   210,
     666,   668,    54,   200,   641,   668,   825,    54,   200,    85,
     641,   325,   426,   427,   963,   641,   733,    70,    85,   245,
     246,   247,   285,   304,   309,   322,   326,   328,   329,   337,
     340,   388,   461,   464,   465,   466,   472,   477,   487,   493,
     818,  1004,   479,   485,  1008,   643,   641,   643,    57,   641,
     641,   171,   338,   475,   641,   323,   220,   641,    57,   643,
     521,   521,   643,   643,    57,    55,    85,    98,   173,   241,
     247,   250,   508,   510,   511,   515,   516,   518,   524,   525,
     535,  1041,    85,   521,   526,  1057,    85,   289,   521,  1063,
      29,   669,   670,    51,    85,   199,   246,   302,   305,   326,
     328,   329,   332,   337,   388,   464,   487,   504,   541,   542,
     543,   544,   546,   549,   818,  1076,    85,   197,   337,  1094,
      85,   553,   554,   559,  1098,   762,   721,    10,    83,   155,
     757,    59,    83,   641,   641,   641,   641,   687,   687,    59,
      59,    59,    83,    59,    58,    59,   641,   310,   306,   307,
     317,   641,   247,   641,   330,   330,    65,    55,   250,   319,
     322,   321,   308,    74,    75,   236,   309,   806,   171,   314,
      57,   330,   330,   330,    57,   209,   210,   211,   212,   213,
     209,   210,   211,   212,   213,   432,    57,   641,   641,    57,
     820,    57,   668,   668,    57,    57,    57,   668,   668,   826,
     467,   468,   469,   470,   471,   472,   473,   474,   641,   247,
     495,    84,   641,   641,   641,   643,   308,    74,   309,   806,
     171,   338,   475,   469,   389,   643,   641,   323,   220,   641,
     332,   494,   641,   132,   467,    57,   641,    57,   641,   641,
     641,   641,   507,   513,  1054,   136,   521,   136,   513,   521,
     514,   323,   507,   507,   643,   512,   252,   517,   310,   336,
    1042,   336,  1043,   536,    57,  1058,   520,   641,  1067,  1055,
      57,  1064,  1061,  1067,    57,   641,   643,   247,   342,   641,
     252,   643,   308,    74,   309,   806,   644,   171,   209,   475,
     548,  1077,   389,   252,   132,   398,   467,   252,   252,   481,
     641,   545,   547,   550,    57,   666,   171,   209,    57,  1099,
     556,   555,   666,    57,   729,   736,   721,   765,    57,   757,
      39,    39,   730,   730,   179,   180,   324,   643,   642,   642,
     310,   642,   642,   641,   641,   643,   641,   641,   641,   641,
     641,   315,   642,   642,   642,    57,    57,   824,    57,    57,
     824,   824,   824,    57,    57,   643,   496,  1009,   482,   483,
     641,   641,   641,   643,   329,   643,   641,   641,   643,   643,
     641,   643,   528,  1068,  1068,   330,   252,   529,   530,   531,
    1044,   641,  1044,   252,   641,   641,   641,   330,   509,   643,
     641,   641,   188,   643,  1060,   643,  1066,    70,   336,   641,
     643,   643,   641,   641,   641,   641,   329,   643,   642,   641,
     641,   641,   643,   643,   643,   643,   198,   198,   118,    59,
     641,   641,    59,    83,   644,   644,   180,   325,   643,   824,
     824,   824,   824,   643,    85,   644,  1011,   481,   643,   641,
     641,  1068,   641,  1068,   641,   643,   641,   641,   643,   481,
     666,   666,   762,    57,   730,   476,  1010,   537,    83,    57,
     669,   730,    59
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   629,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   699,   699,   699,   699,   699,   699,   699,   699,
     699,   699,   700,   700,   700,   700,   700,   700,   700,   700,
     700,   700,   634,   634,   635,   635,   636,   636,   637,   638,
     638,   639,   639,   639,   640,   641,   641,   642,   642,   642,
     643,   643,   643,   643,   643,   643,   643,   643,   643,   644,
     644,   644,   645,   645,   646,   647,   648,   649,   650,   651,
     652,   653,   654,   655,   656,   656,   657,   657,   658,   658,
     659,   659,   659,   659,   659,   659,   659,   660,   660,   661,
     661,   662,   662,   663,   663,   664,   665,   665,   666,   666,
     667,   667,   668,   669,   669,   670,   670,   671,   671,   671,
     672,   672,   672,   672,   672,   673,   673,   673,   673,   674,
     674,   674,   675,   675,   675,   675,   675,   675,   675,   675,
     676,   676,   677,   677,   677,   677,   677,   677,   677,   677,
     677,   677,   678,   679,   680,   681,   681,   682,   682,   682,
     682,   683,   683,   684,   684,   685,   685,   685,   686,   686,
     687,   687,   687,   687,   688,   688,   688,   689,   689,   689,
     689,   690,   690,   690,   690,   690,   691,   691,   692,   692,
     693,   694,   695,   696,   697,   698,   698,   630,   631,   630,
     632,   630,   633,   636,   702,   701,   636,   703,   636,   704,
     636,   705,   636,   706,   707,   707,   707,   707,   707,   707,
     707,   707,   707,   707,   707,   707,   707,   707,   707,   707,
     707,   707,   707,   708,   708,   709,   709,   710,   710,   711,
     711,   712,   713,   714,   713,   715,   716,   636,   718,   719,
     717,   720,   720,   722,   721,   723,   723,   724,   725,   725,
     726,   726,   727,   727,   727,   727,   727,   728,   728,   729,
     730,   731,   731,   731,   731,   731,   731,   731,   731,   731,
     731,   732,   732,   732,   732,   733,   733,   733,   734,   734,
     734,   734,   734,   734,   734,   734,   735,   735,   735,   735,
     735,   736,   736,   736,   736,   736,   737,   737,   738,   738,
     739,   739,   740,   740,   740,   740,   741,   741,   742,   742,
     742,   743,   743,   744,   745,   745,   745,   745,   745,   745,
     745,   745,   745,   746,   746,   746,   746,   746,   746,   746,
     746,   746,   746,   746,   746,   747,   747,   747,   747,   748,
     748,   748,   749,   750,   751,   752,   752,   752,   752,   752,
     752,   752,   752,   752,   752,   752,   752,   752,   752,   754,
     753,   755,   756,   755,   755,   755,   757,   757,   757,   757,
     757,   757,   757,   757,   757,   757,   757,   757,   757,   757,
     757,   757,   757,   757,   757,   757,   757,   757,   757,   757,
     757,   757,   757,   757,   757,   757,   757,   757,   757,   757,
     757,   757,   757,   758,   759,   759,   759,   760,   760,   761,
     761,   762,   762,   762,   763,   764,   765,   762,   762,   762,
     762,   762,   762,   762,   762,   762,   762,   762,   762,   766,
     762,   762,   762,   767,   768,   768,   768,   636,   769,   769,
     636,   770,   636,   771,   772,   772,   772,   772,   772,   772,
     772,   772,   772,   772,   773,   773,   636,   774,   775,   776,
     776,   777,   777,   777,   777,   777,   777,   777,   778,   778,
     779,   779,   636,   780,   780,   781,   781,   781,   781,   782,
     782,   782,   782,   782,   782,   782,   782,   782,   783,   784,
     784,   784,   784,   784,   784,   784,   784,   784,   785,   785,
     786,   786,   787,   787,   788,   789,   790,   791,   791,   791,
     791,   792,   792,   792,   792,   792,   793,   793,   636,   794,
     794,   794,   794,   636,   795,   796,   796,   796,   796,   797,
     797,   797,   797,   797,   797,   797,   797,   798,   799,   799,
     799,   799,   799,   799,   800,   800,   801,   802,   802,   803,
     804,   805,   806,   806,   807,   808,   809,   809,   809,   809,
     809,   810,   811,   812,   812,   812,   813,   813,   814,   814,
     814,   814,   814,   814,   815,   815,   815,   816,   816,   817,
     817,   818,   819,   819,   820,   820,   821,   821,   822,   822,
     823,   824,   824,   824,   824,   824,   824,   824,   824,   824,
     825,   825,   825,   825,   825,   825,   825,   825,   825,   825,
     825,   825,   825,   825,   826,   827,   630,   828,   630,   829,
     630,   830,   630,   831,   832,   832,   630,   833,   630,   834,
     630,   835,   836,   836,   836,   836,   836,   836,   836,   836,
     836,   836,   836,   836,   836,   836,   836,   836,   836,   836,
     837,   837,   837,   837,   837,   837,   837,   837,   838,   838,
     838,   838,   839,   839,   839,   839,   840,   840,   840,   840,
     840,   840,   840,   840,   840,   840,   840,   840,   840,   840,
     840,   840,   840,   840,   840,   840,   840,   841,   630,   842,
     843,   843,   843,   843,   843,   843,   843,   630,   844,   630,
     845,   630,   846,   630,   847,   630,   848,   630,   849,   630,
     850,   630,   851,   630,   852,   630,   853,   630,   854,   630,
     855,   856,   856,   856,   857,   857,   630,   858,   630,   859,
     630,   860,   630,   861,   630,   862,   630,   863,   630,   864,
     865,   865,   630,   866,   630,   867,   630,   868,   869,   869,
     869,   870,   870,   870,   871,   871,   871,   871,   871,   636,
     872,   873,   874,   875,   875,   876,   876,   877,   878,   879,
     880,   880,   881,   881,   882,   882,   883,   884,   885,   886,
     886,   886,   886,   887,   887,   887,   887,   887,   887,   888,
     888,   889,   889,   891,   890,   892,   892,   892,   892,   630,
     893,   807,   894,   895,   895,   895,   895,   896,   895,   897,
     897,   898,   899,   899,   900,   900,   900,   900,   807,   915,
     916,   916,   916,   916,   916,   916,   916,   917,   917,   918,
     919,   919,   919,   919,   920,   920,   921,   922,   923,   923,
     923,   923,   923,   923,   923,   923,   924,   924,   924,   924,
     924,   924,   925,   925,   926,   926,   927,   928,   929,   929,
     929,   930,   930,   931,   931,   932,   933,   933,   933,   933,
     933,   933,   933,   933,   933,   934,   934,   935,   936,   827,
     630,   937,   938,   938,   938,   938,   938,   938,   938,   938,
     938,   938,   807,   901,   902,   902,   902,   902,   903,   903,
     904,   905,   906,   907,   907,   907,   907,   907,   907,   907,
     907,   907,   907,   907,   907,   907,   907,   907,   907,   907,
     907,   907,   907,   907,   907,   907,   907,   907,   907,   907,
     907,   908,   908,   909,   909,   910,   871,   630,   911,   630,
     912,   630,   913,   630,   914,   807,   939,   940,   940,   940,
     941,   941,   941,   941,   941,   942,   942,   943,   943,   944,
     944,   944,   944,   944,   944,   944,   944,   944,   945,   945,
     945,   946,   946,   946,   946,   946,   947,   947,   947,   947,
     947,   947,   947,   947,   947,   947,   947,   947,   947,   947,
     947,   947,   947,   947,   947,   947,   947,   947,   947,   947,
     947,   947,   947,   947,   947,   947,   947,   947,   947,   947,
     947,   947,   947,   947,   947,   947,   947,   947,   947,   947,
     947,   947,   947,   947,   947,   947,   947,   947,   947,   947,
     947,   947,   947,   947,   947,   947,   947,   947,   947,   947,
     947,   947,   947,   947,   947,   947,   947,   947,   947,   947,
     947,   947,   947,   947,   947,   947,   947,   948,   949,   947,
     947,   947,   947,   947,   950,   950,   950,   950,   950,   950,
     950,   950,   950,   950,   950,   950,   951,   952,   952,   952,
     952,   952,   952,   952,   953,   953,   954,   954,   955,   956,
     957,   957,   959,   958,   960,   961,   962,   962,   962,   963,
     963,   963,   964,   964,   964,   965,   965,   965,   965,   965,
     965,   965,   965,   965,   965,   965,   965,   965,   965,   965,
     965,   965,   965,   965,   965,   965,   965,   965,   965,   965,
     965,   965,   965,   965,   965,   965,   966,   966,   967,   967,
     968,   969,   871,   871,   871,   871,   871,   871,   871,   871,
     871,   871,   871,   871,   871,   871,   704,   757,   757,   807,
     970,   971,   972,   973,   973,   973,   973,   973,   973,   973,
     973,   974,   974,   975,   976,   976,   807,   977,   978,   978,
     978,   978,   978,   978,   978,   978,   979,   979,   980,   630,
     981,   982,   982,   982,   982,   982,   982,   807,   983,   983,
     983,   984,   985,   985,   986,   986,   987,   988,   989,   989,
     989,   989,   989,   989,   989,   989,   989,   989,   989,   989,
     989,   989,   989,   990,   991,   992,   992,   993,   993,   993,
     993,   993,   993,   993,   993,   993,   994,   993,   995,   993,
     993,   993,   993,   996,   996,   997,   998,   998,   999,   999,
     999,  1000,  1000,  1001,  1001,  1002,  1002,  1002,  1002,  1002,
    1002,  1002,  1002,  1002,  1002,  1002,  1003,  1004,  1004,  1004,
    1004,  1004,  1004,  1004,  1004,  1004,  1004,  1004,  1004,  1004,
    1004,  1004,  1004,  1004,  1004,  1004,  1004,  1004,  1004,  1004,
    1004,  1004,  1004,  1004,  1004,  1004,  1004,  1004,  1004,  1004,
    1004,  1004,  1004,  1004,  1004,  1004,  1005,  1005,  1006,  1007,
    1008,  1008,  1008,  1009,  1009,  1010,  1010,  1011,  1012,  1013,
    1013,  1015,  1014,  1016,  1016,  1017,  1017,  1018,   871,   871,
     871,   871,   630,  1019,   630,  1020,   630,  1021,   630,  1022,
     630,  1023,   630,  1024,   630,  1025,   630,  1026,  1027,  1027,
    1027,  1027,  1027,  1027,  1027,  1027,  1027,   807,  1028,  1029,
    1029,  1029,  1030,  1030,  1030,  1030,  1030,  1030,  1030,  1030,
    1030,  1030,   807,  1032,  1031,  1033,  1033,  1033,  1033,   807,
    1034,  1035,  1035,  1035,  1035,  1036,  1035,  1037,  1035,  1035,
    1035,  1035,  1038,  1038,  1039,  1040,  1041,  1041,  1041,  1041,
    1041,  1041,  1041,  1041,  1041,  1041,  1041,  1041,  1041,  1041,
    1041,  1041,  1041,  1042,  1041,  1043,  1041,  1041,  1041,  1041,
    1041,  1044,  1044,  1044,  1045,  1046,  1046,  1047,  1047,  1048,
    1049,  1050,  1050,  1050,  1050,  1050,  1051,  1052,  1052,  1053,
    1053,  1054,  1055,  1056,  1057,  1057,  1057,  1058,  1059,  1059,
    1060,  1060,  1061,  1062,  1063,  1063,  1063,  1064,  1065,  1065,
    1066,  1066,  1067,  1067,  1068,  1068,   871,   871,   807,  1069,
    1069,  1070,  1071,  1071,  1071,  1071,  1071,  1071,  1072,  1072,
    1073,  1074,  1075,  1076,  1076,  1076,  1076,  1076,  1076,  1076,
    1076,  1076,  1076,  1076,  1076,  1076,  1076,  1076,  1076,  1076,
    1076,  1076,  1076,  1076,  1076,  1076,  1076,  1076,  1076,  1076,
    1077,  1077,  1077,  1077,  1078,  1078,  1079,  1079,  1080,   871,
     871,   630,  1081,   630,  1082,   807,  1083,  1084,  1085,  1085,
    1086,  1086,  1086,  1086,  1086,  1086,  1086,  1086,  1086,  1086,
    1086,  1086,  1086,  1087,  1087,  1088,  1089,  1090,  1090,  1091,
    1092,  1092,  1093,  1093,  1094,  1094,  1094,  1095,  1096,  1097,
    1097,  1098,  1098,  1098,  1099,   807,  1100,  1101,  1101,  1101,
    1101,  1101,  1101,  1101,  1103,  1102,  1102,  1102,  1102,  1102,
    1102,  1104,  1104,  1105,  1105,  1107,  1106,  1108,  1108,  1108,
    1108,  1108,  1108,  1108,  1108,  1108,  1109,  1108,  1108,  1110,
    1111,  1111,  1112,  1113,  1113,  1114,  1114,   630,  1115,  1116,
    1117,  1117,  1117,   871,   871,   871,   871,   871,   871,   871,
     871,   871,   871,   871,   871,   871,   871,   871,   871,   871,
     871,   871,   871,   871,   871,   871,   871,   871,   871,   871,
     871,   871,   871,   871,   871,   871,   871,   871,   871,   871,
     636,   636,  1118,  1119,  1120,  1120,  1121,  1121,  1122,  1122,
    1122,  1122,  1123,  1124,  1124,  1125,  1125,  1126,  1126,  1127,
    1127,  1127,  1127,  1127,  1127,  1127,  1127,  1127,   636,  1128,
    1128,   636,  1129,  1130,  1130,  1131,  1132,  1132,   636,  1133,
    1133,  1133,  1133,   630,  1134,   630,  1135,   630,  1136,   630,
    1137,   630,  1138,   630,  1139,   630,  1140,   630,  1141,  1142,
    1142,  1143,  1143,  1143,   807,  1144,  1116,  1116,  1145,  1145,
    1146,  1146,  1147,  1147,  1148,  1148,  1148,  1148,  1148,  1148,
    1148,   807,  1149,  1150,  1150,  1151,  1151,  1151,  1152,  1153,
    1154,  1154,  1155,  1155,  1156,   871,   871
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     2,     2,     0,     2,     1,     1,     5,     1,
       3,     1,     1,     1,     1,     1,     1,     2,     2,     2,
       1,     1,     1,     1,     1,     1,     0,     1,     1,     1,
       1,     1,     0,     2,     2,     2,     3,     7,     2,     2,
       5,     5,     2,     2,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     3,     1,     1,
       1,     0,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     2,     1,     1,     1,     2,     2,     1,
       1,     1,     1,     2,     1,     1,     1,     2,     4,     1,
       3,     1,     3,     1,     3,     4,     6,     6,     0,     1,
       1,     1,     1,     1,     2,     4,     4,     2,     2,     2,
       2,     2,     4,     2,     2,     2,     0,     3,     0,     3,
       0,     0,     0,     6,     6,     1,     1,     1,     2,     1,
       2,     1,     2,     1,     0,     4,     1,     2,     1,     4,
       1,     6,     1,     8,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     2,     2,     0,     4,     2,     5,     0,     4,     0,
       2,     1,     1,     0,     2,     2,     4,     1,     0,     0,
       7,     0,     1,     0,     2,     1,     1,     1,     1,     2,
       1,     1,     1,     1,     1,     1,     3,     1,     1,     1,
       1,     5,     7,     5,     7,     9,     7,     5,     7,     5,
      11,     1,     1,     2,     1,     7,     9,     7,     7,     9,
       7,     9,     7,     9,     7,    15,     1,     1,     1,     1,
       3,     1,     1,     1,     1,     3,     1,     3,     1,     3,
       1,     3,     1,     2,     2,     6,     1,     3,     0,     4,
       3,     1,     3,     3,     2,     4,     3,     4,     2,     2,
       2,     2,     0,     1,     1,     1,     1,     1,     1,     1,
       1,     2,     3,     3,     1,     5,     7,     7,     1,     0,
       1,     3,     1,     4,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       4,     1,     0,     5,     1,     1,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     2,     4,     1,     1,     1,     1,     1,     1,     3,
       3,     5,     7,     6,     6,     6,     6,     4,     8,     8,
       4,     1,     1,     4,     1,     1,     1,     5,     3,     2,
       1,     3,     4,     6,     0,     0,     0,     9,     4,     3,
       4,     4,     5,     5,     3,     3,     3,     2,     5,     0,
       5,     7,     9,     0,     1,     1,     1,     1,     4,     5,
       1,     3,     1,     5,     1,     1,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     3,     3,     0,
       1,     2,     2,     2,     4,     4,     3,     3,     0,     3,
       0,     3,     1,     1,     1,     0,     1,     2,     3,     0,
       2,     2,     2,     3,     2,     2,     2,     2,     1,     2,
       2,     2,     3,     3,     3,     2,     4,     3,     1,     2,
       0,     3,     0,     3,     0,     3,     1,     2,     1,     1,
       1,     0,     2,     2,     2,     2,     2,     1,     1,     3,
       3,     3,     3,     1,     4,     1,     1,     1,     1,     1,
       3,     2,     3,     3,     2,     3,     3,     0,     1,     1,
       1,     1,     1,     2,     0,     1,     3,     1,     3,     1,
       0,     2,     2,     2,     2,     2,     3,     3,     3,     3,
       5,     0,     3,     1,     1,     3,     1,     3,     1,     1,
       1,     1,     1,     1,     1,     1,     3,     1,     3,     1,
       1,     1,     4,     1,     0,     3,     5,     2,     1,     1,
       2,     0,     5,     5,     5,     5,     4,     4,     4,     4,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       1,     1,     1,     1,     0,     3,     1,     3,     1,     3,
       1,     4,     1,     5,     1,     0,     1,     3,     1,     4,
       1,     4,     0,     2,     3,     3,     3,     3,     4,     4,
       3,     2,     2,     2,     2,     3,     3,     3,     2,     2,
       1,     1,     1,     1,     2,     2,     3,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     3,     1,     4,
       0,     2,     2,     2,     2,     2,     2,     1,     4,     1,
       4,     1,     5,     1,     4,     1,     4,     1,     4,     1,
       4,     1,     4,     1,     4,     1,     5,     1,     3,     1,
       4,     1,     1,     3,     0,     1,     1,     4,     1,     4,
       1,     4,     1,     3,     1,     4,     1,     4,     1,     3,
       2,     2,     1,     4,     1,     2,     1,     3,     1,     1,
       1,     1,     0,     1,     1,     1,     1,     1,     1,     1,
       3,     3,     1,     0,     3,     0,     3,     0,     3,     3,
       2,     2,     0,     3,     0,     3,     0,     3,     1,     1,
       1,     1,     1,     1,     2,     3,     3,     3,     3,     0,
       3,     0,     3,     0,     2,     0,     2,     2,     2,     1,
       5,     1,     2,     1,     1,     3,     3,     0,     4,     0,
       3,     5,     1,     3,     3,     1,     1,     1,     1,     2,
       1,     2,     2,     2,     2,     3,     5,     0,     3,     5,
       1,     1,     1,     1,     0,     2,     0,     0,     2,     4,
       4,     4,     2,     2,     2,     1,     1,     1,     2,     2,
       3,     3,     0,     3,     0,     3,     4,     3,     0,     2,
       2,     0,     2,     0,     2,     4,     2,     4,     4,     4,
       2,     2,     1,     2,     1,     0,     3,     0,     0,     5,
       1,     5,     0,     2,     3,     3,     3,     2,     2,     2,
       2,     2,     1,     2,     1,     1,     2,     4,     0,     3,
       5,     0,     0,     0,     2,     2,     2,     2,     2,     2,
       3,     3,     3,     3,     2,     3,     3,     4,     4,     4,
       4,     4,     2,     2,     3,     3,     3,     3,     3,     3,
       1,     0,     3,     0,     3,     4,     1,     1,     6,     1,
       6,     1,     6,     1,     6,     2,     2,     0,     3,     3,
       0,     3,     3,     2,     2,     1,     3,     1,     3,     1,
       3,     2,     2,     2,     2,     2,     2,     3,     1,     1,
       1,     1,     1,     1,     1,     1,     3,     3,     3,     3,
       4,     6,     4,     6,     6,     4,     6,     5,     5,     4,
       5,     5,     6,     6,     3,     3,     4,     5,     6,     5,
       5,     5,     5,     5,     5,     5,     5,     5,     5,     6,
       6,     6,     5,     6,     6,     6,     8,     6,     6,     6,
       7,     5,     6,     5,     6,     7,     5,     6,     5,     6,
       8,     4,     4,     5,     4,     4,     4,     5,     5,     6,
       5,     5,     6,     5,     5,     6,     7,     7,     7,     7,
       7,     8,     8,     5,     5,     4,     4,     0,     0,     6,
       6,     5,     5,     5,     1,     1,     2,     2,     2,     2,
       2,     2,     2,     2,     1,     1,     1,     3,     4,     4,
       3,     3,     2,     2,     1,     2,     0,     2,     0,     5,
       0,     3,     0,     4,     0,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     4,     4,     4,     4,
       4,     6,     2,     3,     2,     2,     2,     2,     3,     5,
       5,     6,     6,     4,     5,     3,     3,     3,     4,     3,
       3,     2,     2,     2,     3,     3,     0,     3,     0,     3,
       0,     3,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     6,     4,     4,     1,
       1,     3,     2,     1,     1,     1,     2,     3,     3,     3,
       3,     0,     3,     5,     1,     3,     1,     2,     1,     2,
       2,     2,     1,     2,     2,     4,     0,     3,     5,     1,
       4,     0,     3,     3,     3,     2,     3,     2,     1,     2,
       2,     2,     3,     3,     0,     1,     2,     3,     1,     1,
       2,     2,     3,     3,     3,     3,     4,     2,     4,     3,
       2,     3,     1,     2,     4,     0,     3,     2,     1,     2,
       3,     3,     3,     3,     2,     3,     0,     5,     0,     5,
       2,     2,     1,     4,     1,     1,     0,     3,     2,     2,
       2,     5,     2,     0,     3,     0,     2,     2,     3,     2,
       2,     3,     2,     2,     2,     1,     3,     2,     2,     2,
       2,     2,     2,     3,     2,     2,     2,     2,     2,     2,
       2,     2,     3,     3,     3,     3,     2,     3,     2,     3,
       3,     4,     4,     2,     2,     2,     3,     3,     3,     2,
       3,     3,     3,     4,     2,     1,     0,     2,     3,     1,
       0,     1,     2,     0,     2,     0,     1,     3,     0,     0,
       2,     0,     3,     0,     3,     0,     3,     3,     1,     1,
       1,     1,     1,     4,     1,     6,     1,     6,     1,     6,
       1,     7,     1,     6,     1,     7,     1,     5,     0,     2,
       3,     2,     3,     3,     2,     3,     2,     2,     2,     3,
       3,     3,     1,     3,     3,     2,     3,     3,     2,     2,
       2,     2,     2,     0,     4,     2,     3,     3,     5,     1,
       2,     1,     1,     2,     2,     0,     3,     0,     3,     6,
       2,     3,     0,     3,     5,     0,     4,     4,     3,     4,
       2,     3,     3,     3,     3,     4,     4,     4,     3,     3,
       4,     4,     2,     0,     3,     0,     3,     6,     3,     3,
       4,     1,     1,     1,     0,     0,     3,     0,     3,     4,
       1,     2,     2,     2,     4,     4,     0,     0,     3,     0,
       3,     3,     1,     0,     0,     2,     2,     0,     0,     3,
       1,     5,     1,     0,     0,     2,     2,     0,     0,     3,
       1,     5,     1,     2,     0,     2,     1,     1,     1,     1,
       2,     2,     1,     1,     2,     4,     2,     2,     0,     3,
       5,     0,     0,     2,     2,     2,     2,     2,     2,     2,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     2,     3,     3,     4,     3,     2,     2,     1,
       1,     1,     1,     1,     0,     3,     0,     3,     4,     1,
       1,     1,     6,     1,     6,     1,     2,     5,     0,     3,
       1,     1,     2,     3,     1,     3,     2,     3,     3,     3,
       4,     3,     3,     0,     1,     2,     1,     4,     6,     0,
       0,     3,     0,     3,     2,     2,     2,     0,     0,     0,
       3,     4,     4,     2,     0,     2,     2,     3,     3,     3,
       3,     5,     5,     4,     0,     4,     3,     3,     3,     3,
       3,     1,     2,     0,     2,     0,     4,     2,     3,     5,
       1,     2,     2,     2,     2,     2,     0,     4,     2,     1,
       1,     3,     1,     0,     2,     0,     3,     1,     4,     3,
       3,     2,     4,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       3,     1,     0,     5,     2,     0,     0,     2,     2,     2,
       1,     3,     1,     0,     2,     1,     3,     1,     3,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     4,
       3,     1,     3,     5,     2,     0,     0,     3,     1,     3,
       4,     3,     3,     1,     4,     1,     5,     1,     3,     1,
       3,     1,     3,     1,     4,     1,     2,     1,     3,     0,
       1,     0,     1,     2,     2,     2,     3,     3,     1,     1,
       0,     2,     1,     1,     1,     1,     2,     3,     2,     3,
       4,     2,     2,     3,     3,     1,     2,     3,     0,     2,
       0,     3,     0,     3,     3,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        YY_LAC_DISCARD ("YYBACKUP");                              \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif


/* Given a state stack such that *YYBOTTOM is its bottom, such that
   *YYTOP is either its top or is YYTOP_EMPTY to indicate an empty
   stack, and such that *YYCAPACITY is the maximum number of elements it
   can hold without a reallocation, make sure there is enough room to
   store YYADD more elements.  If not, allocate a new stack using
   YYSTACK_ALLOC, copy the existing elements, and adjust *YYBOTTOM,
   *YYTOP, and *YYCAPACITY to reflect the new capacity and memory
   location.  If *YYBOTTOM != YYBOTTOM_NO_FREE, then free the old stack
   using YYSTACK_FREE.  Return 0 if successful or if no reallocation is
   required.  Return YYENOMEM if memory is exhausted.  */
static int
yy_lac_stack_realloc (YYPTRDIFF_T *yycapacity, YYPTRDIFF_T yyadd,
#if YYDEBUG
                      char const *yydebug_prefix,
                      char const *yydebug_suffix,
#endif
                      yy_state_t **yybottom,
                      yy_state_t *yybottom_no_free,
                      yy_state_t **yytop, yy_state_t *yytop_empty)
{
  YYPTRDIFF_T yysize_old =
    *yytop == yytop_empty ? 0 : *yytop - *yybottom + 1;
  YYPTRDIFF_T yysize_new = yysize_old + yyadd;
  if (*yycapacity < yysize_new)
    {
      YYPTRDIFF_T yyalloc = 2 * yysize_new;
      yy_state_t *yybottom_new;
      /* Use YYMAXDEPTH for maximum stack size given that the stack
         should never need to grow larger than the main state stack
         needs to grow without LAC.  */
      if (YYMAXDEPTH < yysize_new)
        {
          YYDPRINTF ((stderr, "%smax size exceeded%s", yydebug_prefix,
                      yydebug_suffix));
          return YYENOMEM;
        }
      if (YYMAXDEPTH < yyalloc)
        yyalloc = YYMAXDEPTH;
      yybottom_new =
        YY_CAST (yy_state_t *,
                 YYSTACK_ALLOC (YY_CAST (YYSIZE_T,
                                         yyalloc * YYSIZEOF (*yybottom_new))));
      if (!yybottom_new)
        {
          YYDPRINTF ((stderr, "%srealloc failed%s", yydebug_prefix,
                      yydebug_suffix));
          return YYENOMEM;
        }
      if (*yytop != yytop_empty)
        {
          YYCOPY (yybottom_new, *yybottom, yysize_old);
          *yytop = yybottom_new + (yysize_old - 1);
        }
      if (*yybottom != yybottom_no_free)
        YYSTACK_FREE (*yybottom);
      *yybottom = yybottom_new;
      *yycapacity = yyalloc;
    }
  return 0;
}

/* Establish the initial context for the current lookahead if no initial
   context is currently established.

   We define a context as a snapshot of the parser stacks.  We define
   the initial context for a lookahead as the context in which the
   parser initially examines that lookahead in order to select a
   syntactic action.  Thus, if the lookahead eventually proves
   syntactically unacceptable (possibly in a later context reached via a
   series of reductions), the initial context can be used to determine
   the exact set of tokens that would be syntactically acceptable in the
   lookahead's place.  Moreover, it is the context after which any
   further semantic actions would be erroneous because they would be
   determined by a syntactically unacceptable token.

   YY_LAC_ESTABLISH should be invoked when a reduction is about to be
   performed in an inconsistent state (which, for the purposes of LAC,
   includes consistent states that don't know they're consistent because
   their default reductions have been disabled).  Iff there is a
   lookahead token, it should also be invoked before reporting a syntax
   error.  This latter case is for the sake of the debugging output.

   For parse.lac=full, the implementation of YY_LAC_ESTABLISH is as
   follows.  If no initial context is currently established for the
   current lookahead, then check if that lookahead can eventually be
   shifted if syntactic actions continue from the current context.
   Report a syntax error if it cannot.  */
#define YY_LAC_ESTABLISH                                                \
do {                                                                    \
  if (!yy_lac_established)                                              \
    {                                                                   \
      YYDPRINTF ((stderr,                                               \
                  "LAC: initial context established for %s\n",          \
                  yysymbol_name (yytoken)));                            \
      yy_lac_established = 1;                                           \
      switch (yy_lac (yyesa, &yyes, &yyes_capacity, yyssp, yytoken))    \
        {                                                               \
        case YYENOMEM:                                                  \
          YYNOMEM;                                                      \
        case 1:                                                         \
          goto yyerrlab;                                                \
        }                                                               \
    }                                                                   \
} while (0)

/* Discard any previous initial lookahead context because of Event,
   which may be a lookahead change or an invalidation of the currently
   established initial context for the current lookahead.

   The most common example of a lookahead change is a shift.  An example
   of both cases is syntax error recovery.  That is, a syntax error
   occurs when the lookahead is syntactically erroneous for the
   currently established initial context, so error recovery manipulates
   the parser stacks to try to find a new initial context in which the
   current lookahead is syntactically acceptable.  If it fails to find
   such a context, it discards the lookahead.  */
#if YYDEBUG
# define YY_LAC_DISCARD(Event)                                           \
do {                                                                     \
  if (yy_lac_established)                                                \
    {                                                                    \
      YYDPRINTF ((stderr, "LAC: initial context discarded due to "       \
                  Event "\n"));                                          \
      yy_lac_established = 0;                                            \
    }                                                                    \
} while (0)
#else
# define YY_LAC_DISCARD(Event) yy_lac_established = 0
#endif

/* Given the stack whose top is *YYSSP, return 0 iff YYTOKEN can
   eventually (after perhaps some reductions) be shifted, return 1 if
   not, or return YYENOMEM if memory is exhausted.  As preconditions and
   postconditions: *YYES_CAPACITY is the allocated size of the array to
   which *YYES points, and either *YYES = YYESA or *YYES points to an
   array allocated with YYSTACK_ALLOC.  yy_lac may overwrite the
   contents of either array, alter *YYES and *YYES_CAPACITY, and free
   any old *YYES other than YYESA.  */
static int
yy_lac (yy_state_t *yyesa, yy_state_t **yyes,
        YYPTRDIFF_T *yyes_capacity, yy_state_t *yyssp, yysymbol_kind_t yytoken)
{
  yy_state_t *yyes_prev = yyssp;
  yy_state_t *yyesp = yyes_prev;
  /* Reduce until we encounter a shift and thereby accept the token.  */
  YYDPRINTF ((stderr, "LAC: checking lookahead %s:", yysymbol_name (yytoken)));
  if (yytoken == YYSYMBOL_YYUNDEF)
    {
      YYDPRINTF ((stderr, " Always Err\n"));
      return 1;
    }
  while (1)
    {
      int yyrule = yypact[+*yyesp];
      if (yypact_value_is_default (yyrule)
          || (yyrule += yytoken) < 0 || YYLAST < yyrule
          || yycheck[yyrule] != yytoken)
        {
          /* Use the default action.  */
          yyrule = yydefact[+*yyesp];
          if (yyrule == 0)
            {
              YYDPRINTF ((stderr, " Err\n"));
              return 1;
            }
        }
      else
        {
          /* Use the action from yytable.  */
          yyrule = yytable[yyrule];
          if (yytable_value_is_error (yyrule))
            {
              YYDPRINTF ((stderr, " Err\n"));
              return 1;
            }
          if (0 < yyrule)
            {
              YYDPRINTF ((stderr, " S%d\n", yyrule));
              return 0;
            }
          yyrule = -yyrule;
        }
      /* By now we know we have to simulate a reduce.  */
      YYDPRINTF ((stderr, " R%d", yyrule - 1));
      {
        /* Pop the corresponding number of values from the stack.  */
        YYPTRDIFF_T yylen = yyr2[yyrule];
        /* First pop from the LAC stack as many tokens as possible.  */
        if (yyesp != yyes_prev)
          {
            YYPTRDIFF_T yysize = yyesp - *yyes + 1;
            if (yylen < yysize)
              {
                yyesp -= yylen;
                yylen = 0;
              }
            else
              {
                yyesp = yyes_prev;
                yylen -= yysize;
              }
          }
        /* Only afterwards look at the main stack.  */
        if (yylen)
          yyesp = yyes_prev -= yylen;
      }
      /* Push the resulting state of the reduction.  */
      {
        yy_state_fast_t yystate;
        {
          const int yylhs = yyr1[yyrule] - YYNTOKENS;
          const int yyi = yypgoto[yylhs] + *yyesp;
          yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyesp
                     ? yytable[yyi]
                     : yydefgoto[yylhs]);
        }
        if (yyesp == yyes_prev)
          {
            yyesp = *yyes;
            YY_IGNORE_USELESS_CAST_BEGIN
            *yyesp = YY_CAST (yy_state_t, yystate);
            YY_IGNORE_USELESS_CAST_END
          }
        else
          {
            if (yy_lac_stack_realloc (yyes_capacity, 1,
#if YYDEBUG
                                      " (", ")",
#endif
                                      yyes, yyesa, &yyesp, yyes_prev))
              {
                YYDPRINTF ((stderr, "\n"));
                return YYENOMEM;
              }
            YY_IGNORE_USELESS_CAST_BEGIN
            *++yyesp = YY_CAST (yy_state_t, yystate);
            YY_IGNORE_USELESS_CAST_END
          }
        YYDPRINTF ((stderr, " G%d", yystate));
      }
    }
}

/* Context of a parse error.  */
typedef struct
{
  yy_state_t *yyssp;
  yy_state_t *yyesa;
  yy_state_t **yyes;
  YYPTRDIFF_T *yyes_capacity;
  yysymbol_kind_t yytoken;
} yypcontext_t;

/* Put in YYARG at most YYARGN of the expected tokens given the
   current YYCTX, and return the number of tokens stored in YYARG.  If
   YYARG is null, return the number of expected tokens (guaranteed to
   be less than YYNTOKENS).  Return YYENOMEM on memory exhaustion.
   Return 0 if there are more than YYARGN expected tokens, yet fill
   YYARG up to YYARGN. */
static int
yypcontext_expected_tokens (const yypcontext_t *yyctx,
                            yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;

  int yyx;
  for (yyx = 0; yyx < YYNTOKENS; ++yyx)
    {
      yysymbol_kind_t yysym = YY_CAST (yysymbol_kind_t, yyx);
      if (yysym != YYSYMBOL_YYerror && yysym != YYSYMBOL_YYUNDEF)
        switch (yy_lac (yyctx->yyesa, yyctx->yyes, yyctx->yyes_capacity, yyctx->yyssp, yysym))
          {
          case YYENOMEM:
            return YYENOMEM;
          case 1:
            continue;
          default:
            if (!yyarg)
              ++yycount;
            else if (yycount == yyargn)
              return 0;
            else
              yyarg[yycount++] = yysym;
          }
    }
  if (yyarg && yycount == 0 && 0 < yyargn)
    yyarg[0] = YYSYMBOL_YYEMPTY;
  return yycount;
}




#ifndef yystrlen
# if defined __GLIBC__ && defined _STRING_H
#  define yystrlen(S) (YY_CAST (YYPTRDIFF_T, strlen (S)))
# else
/* Return the length of YYSTR.  */
static YYPTRDIFF_T
yystrlen (const char *yystr)
{
  YYPTRDIFF_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
# endif
#endif

#ifndef yystpcpy
# if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#  define yystpcpy stpcpy
# else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
static char *
yystpcpy (char *yydest, const char *yysrc)
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
# endif
#endif

#ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYPTRDIFF_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYPTRDIFF_T yyn = 0;
      char const *yyp = yystr;
      for (;;)
        switch (*++yyp)
          {
          case '\'':
          case ',':
            goto do_not_strip_quotes;

          case '\\':
            if (*++yyp != '\\')
              goto do_not_strip_quotes;
            else
              goto append;

          append:
          default:
            if (yyres)
              yyres[yyn] = *yyp;
            yyn++;
            break;

          case '"':
            if (yyres)
              yyres[yyn] = '\0';
            return yyn;
          }
    do_not_strip_quotes: ;
    }

  if (yyres)
    return yystpcpy (yyres, yystr) - yyres;
  else
    return yystrlen (yystr);
}
#endif


static int
yy_syntax_error_arguments (const yypcontext_t *yyctx,
                           yysymbol_kind_t yyarg[], int yyargn)
{
  /* Actual size of YYARG. */
  int yycount = 0;
  /* There are many possibilities here to consider:
     - If this state is a consistent state with a default action, then
       the only way this function was invoked is if the default action
       is an error action.  In that case, don't check for expected
       tokens because there are none.
     - The only way there can be no lookahead present (in yychar) is if
       this state is a consistent state with a default action.  Thus,
       detecting the absence of a lookahead is sufficient to determine
       that there is no unexpected or expected token to report.  In that
       case, just report a simple "syntax error".
     - Don't assume there isn't a lookahead just because this state is a
       consistent state with a default action.  There might have been a
       previous inconsistent state, consistent state with a non-default
       action, or user semantic action that manipulated yychar.
       In the first two cases, it might appear that the current syntax
       error should have been detected in the previous state when yy_lac
       was invoked.  However, at that time, there might have been a
       different syntax error that discarded a different initial context
       during error recovery, leaving behind the current lookahead.
  */
  if (yyctx->yytoken != YYSYMBOL_YYEMPTY)
    {
      int yyn;
      YYDPRINTF ((stderr, "Constructing syntax error message\n"));
      if (yyarg)
        yyarg[yycount] = yyctx->yytoken;
      ++yycount;
      yyn = yypcontext_expected_tokens (yyctx,
                                        yyarg ? yyarg + 1 : yyarg, yyargn - 1);
      if (yyn == YYENOMEM)
        return YYENOMEM;
      else if (yyn == 0)
        YYDPRINTF ((stderr, "No expected tokens.\n"));
      else
        yycount += yyn;
    }
  return yycount;
}

/* Copy into *YYMSG, which is of size *YYMSG_ALLOC, an error message
   about the unexpected token YYTOKEN for the state stack whose top is
   YYSSP.  In order to see if a particular token T is a
   valid looakhead, invoke yy_lac (YYESA, YYES, YYES_CAPACITY, YYSSP, T).

   Return 0 if *YYMSG was successfully written.  Return -1 if *YYMSG is
   not large enough to hold the message.  In that case, also set
   *YYMSG_ALLOC to the required number of bytes.  Return YYENOMEM if the
   required number of bytes is too large to store or if
   yy_lac returned YYENOMEM.  */
static int
yysyntax_error (YYPTRDIFF_T *yymsg_alloc, char **yymsg,
                const yypcontext_t *yyctx)
{
  enum { YYARGS_MAX = 5 };
  /* Internationalized format string. */
  const char *yyformat = YY_NULLPTR;
  /* Arguments of yyformat: reported tokens (one for the "unexpected",
     one per "expected"). */
  yysymbol_kind_t yyarg[YYARGS_MAX];
  /* Cumulated lengths of YYARG.  */
  YYPTRDIFF_T yysize = 0;

  /* Actual size of YYARG. */
  int yycount = yy_syntax_error_arguments (yyctx, yyarg, YYARGS_MAX);
  if (yycount == YYENOMEM)
    return YYENOMEM;

  switch (yycount)
    {
#define YYCASE_(N, S)                       \
      case N:                               \
        yyformat = S;                       \
        break
    default: /* Avoid compiler warnings. */
      YYCASE_(0, YY_("syntax error"));
      YYCASE_(1, YY_("syntax error, unexpected %s"));
      YYCASE_(2, YY_("syntax error, unexpected %s, expecting %s"));
      YYCASE_(3, YY_("syntax error, unexpected %s, expecting %s or %s"));
      YYCASE_(4, YY_("syntax error, unexpected %s, expecting %s or %s or %s"));
      YYCASE_(5, YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s"));
#undef YYCASE_
    }

  /* Compute error message size.  Don't count the "%s"s, but reserve
     room for the terminator.  */
  yysize = yystrlen (yyformat) - 2 * yycount + 1;
  {
    int yyi;
    for (yyi = 0; yyi < yycount; ++yyi)
      {
        YYPTRDIFF_T yysize1
          = yysize + yytnamerr (YY_NULLPTR, yytname[yyarg[yyi]]);
        if (yysize <= yysize1 && yysize1 <= YYSTACK_ALLOC_MAXIMUM)
          yysize = yysize1;
        else
          return YYENOMEM;
      }
  }

  if (*yymsg_alloc < yysize)
    {
      *yymsg_alloc = 2 * yysize;
      if (! (yysize <= *yymsg_alloc
             && *yymsg_alloc <= YYSTACK_ALLOC_MAXIMUM))
        *yymsg_alloc = YYSTACK_ALLOC_MAXIMUM;
      return -1;
    }

  /* Avoid sprintf, as that infringes on the user's name space.
     Don't have undefined behavior even if the translation
     produced a string with the wrong number of "%s"s.  */
  {
    char *yyp = *yymsg;
    int yyi = 0;
    while ((*yyp = *yyformat) != '\0')
      if (*yyp == '%' && yyformat[1] == 's' && yyi < yycount)
        {
          yyp += yytnamerr (yyp, yytname[yyarg[yyi++]]);
          yyformat += 2;
        }
      else
        {
          ++yyp;
          ++yyformat;
        }
  }
  return 0;
}


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

    yy_state_t yyesa[20];
    yy_state_t *yyes = yyesa;
    YYPTRDIFF_T yyes_capacity = 20 < YYMAXDEPTH ? 20 : YYMAXDEPTH;

  /* Whether LAC context is established.  A Boolean.  */
  int yy_lac_established = 0;
  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;

  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYPTRDIFF_T yymsg_alloc = sizeof yymsgbuf;

#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= YYEOF)
    {
      yychar = YYEOF;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    {
      YY_LAC_ESTABLISH;
      goto yydefault;
    }
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      YY_LAC_ESTABLISH;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  YY_LAC_DISCARD ("shift");
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  {
    int yychar_backup = yychar;
    switch (yyn)
      {
  case 572: /* enum_type: NET_TYPE  */
#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"
                    { (yyval.i) = T_ENUM_NET_TYPE; }
#line 8528 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 573: /* enum_type: RTS  */
#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"
                                                    { (yyval.i) = T_ENUM_RTS; }
#line 8534 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 574: /* enum_type: SCOPE  */
#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"
                                                                                 { (yyval.i) = T_ENUM_SCOPE; }
#line 8540 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 575: /* enum_type: RTD  */
#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"
                                                                                                              { (yyval.i) = T_ENUM_RTD; }
#line 8546 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 576: /* enum_type: ROA  */
#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"
                                                                                                                                         { (yyval.i) = T_ENUM_ROA; }
#line 8552 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 577: /* enum_type: ASPA  */
#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"
                                                                                                                                                                     { (yyval.i) = T_ENUM_ASPA; }
#line 8558 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 578: /* enum_type: AF  */
#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"
                                                                                                                                                                                                { (yyval.i) = T_ENUM_AF; }
#line 8564 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 579: /* enum_type: MPLS_POLICY  */
#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"
                                                                                                                                                                                                                                  { (yyval.i) = T_ENUM_MPLS_POLICY; }
#line 8570 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 580: /* enum_type: BGP_ORIGIN  */
#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"
                                                                                                                                                                                                                                                                            { (yyval.i) = T_ENUM_BGP_ORIGIN; }
#line 8576 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 581: /* enum_type: RA_PREFERENCE  */
#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"
                                                                                                                                                                                                                                                                                                                        { (yyval.i) = T_ENUM_RA_PREFERENCE; }
#line 8582 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 582: /* config: conf_entries END  */
#line 197 "/home/kern/bird/bird/conf/confbase.Y"
                         { return 0; }
#line 8588 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 583: /* config: CLI_MARKER cli_cmd  */
#line 198 "/home/kern/bird/bird/conf/confbase.Y"
                      { return 0; }
#line 8594 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 588: /* definition: DEFINE symbol '=' term ';'  */
#line 214 "/home/kern/bird/bird/conf/confbase.Y"
                              {
     struct f_val *val = cfg_allocz(sizeof(struct f_val));
     *val = cf_eval((yyvsp[-1].x), T_VOID);
     cf_define_symbol(new_config, (yyvsp[-3].s), SYM_CONSTANT | val->type, val, val);
   }
#line 8604 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 589: /* conf_expr: symbol_known  */
#line 222 "/home/kern/bird/bird/conf/confbase.Y"
                {
     /* If the symbol is not a constant, we pass empty f_val and fail later on type check */
     (yyval.v) = (((yyvsp[0].s)->class & ~0xff) == SYM_CONSTANT) ? *(yyvsp[0].s)->val : (struct f_val) {};
   }
#line 8613 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 590: /* conf_expr: '(' term ')'  */
#line 226 "/home/kern/bird/bird/conf/confbase.Y"
                { (yyval.v) = cf_eval((yyvsp[-1].x), T_VOID); }
#line 8619 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 596: /* expr: conf_expr  */
#line 237 "/home/kern/bird/bird/conf/confbase.Y"
             { cf_assert_type((yyvsp[0].v), T_INT); (yyval.i) = (yyvsp[0].v).val.i; }
#line 8625 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 597: /* expr_us: expr S  */
#line 241 "/home/kern/bird/bird/conf/confbase.Y"
           { (yyval.time) = (yyvsp[-1].i) S_; }
#line 8631 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 598: /* expr_us: expr MS  */
#line 242 "/home/kern/bird/bird/conf/confbase.Y"
           { (yyval.time) = (yyvsp[-1].i) MS_; }
#line 8637 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 599: /* expr_us: expr US  */
#line 243 "/home/kern/bird/bird/conf/confbase.Y"
           { (yyval.time) = (yyvsp[-1].i) US_; }
#line 8643 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 600: /* bool: ON  */
#line 250 "/home/kern/bird/bird/conf/confbase.Y"
      { (yyval.i) = 1; }
#line 8649 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 601: /* bool: YES  */
#line 251 "/home/kern/bird/bird/conf/confbase.Y"
       { (yyval.i) = 1; }
#line 8655 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 602: /* bool: TRUE  */
#line 252 "/home/kern/bird/bird/conf/confbase.Y"
        { (yyval.i) = 1; }
#line 8661 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 603: /* bool: OFF  */
#line 253 "/home/kern/bird/bird/conf/confbase.Y"
       { (yyval.i) = 0; }
#line 8667 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 604: /* bool: NO  */
#line 254 "/home/kern/bird/bird/conf/confbase.Y"
      { (yyval.i) = 0; }
#line 8673 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 605: /* bool: FALSE  */
#line 255 "/home/kern/bird/bird/conf/confbase.Y"
         { (yyval.i) = 0; }
#line 8679 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 606: /* bool: %empty  */
#line 256 "/home/kern/bird/bird/conf/confbase.Y"
                                 { (yyval.i) = 1; }
#line 8685 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 607: /* bool: NUM  */
#line 257 "/home/kern/bird/bird/conf/confbase.Y"
       { (yyval.i) = !!(yyvsp[0].i); cf_warn("Number argument for switch option deprecated"); }
#line 8691 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 608: /* bool: conf_expr  */
#line 258 "/home/kern/bird/bird/conf/confbase.Y"
             {
     if (((yyvsp[0].v).type != T_BOOL) && ((yyvsp[0].v).type != T_INT))
       cf_error("Switch value expected");

     if ((yyvsp[0].v).type == T_INT)
       cf_warn("Number argument for switch option deprecated");

     (yyval.i) = !!(yyvsp[0].v).val.i;
   }
#line 8705 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 609: /* ipa: IP4  */
#line 273 "/home/kern/bird/bird/conf/confbase.Y"
       { (yyval.a) = ipa_from_ip4((yyvsp[0].ip4)); }
#line 8711 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 610: /* ipa: IP6  */
#line 274 "/home/kern/bird/bird/conf/confbase.Y"
       { (yyval.a) = ipa_from_ip6((yyvsp[0].ip6)); }
#line 8717 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 611: /* ipa: conf_expr  */
#line 275 "/home/kern/bird/bird/conf/confbase.Y"
             { cf_assert_type((yyvsp[0].v), T_IP); (yyval.a) = (yyvsp[0].v).val.ip; }
#line 8723 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 612: /* ipa_scope: %empty  */
#line 279 "/home/kern/bird/bird/conf/confbase.Y"
               { (yyval.iface) = NULL; }
#line 8729 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 613: /* ipa_scope: '%' symbol  */
#line 280 "/home/kern/bird/bird/conf/confbase.Y"
              { (yyval.iface) = if_get_by_name((yyvsp[0].s)->name); }
#line 8735 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 614: /* pxlen4: '/' NUM  */
#line 287 "/home/kern/bird/bird/conf/confbase.Y"
           {
     if ((yyvsp[0].i) > IP4_MAX_PREFIX_LENGTH) cf_error("Invalid prefix length %u", (yyvsp[0].i));
     (yyval.i) = (yyvsp[0].i);
   }
#line 8744 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 615: /* net_ip4_: IP4 pxlen4  */
#line 294 "/home/kern/bird/bird/conf/confbase.Y"
{
  net_fill_ip4(&((yyval.net)), (yyvsp[-1].ip4), (yyvsp[0].i));

  net_addr_ip4 *n = (void *) &((yyval.net));
  if (!net_validate_ip4(n))
    cf_error("Invalid IPv4 prefix %I4/%d, maybe you wanted %I4/%d",
	     n->prefix, n->pxlen, ip4_and(n->prefix, ip4_mkmask(n->pxlen)), n->pxlen);
}
#line 8757 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 616: /* net_ip6_: IP6 '/' NUM  */
#line 304 "/home/kern/bird/bird/conf/confbase.Y"
{
  if ((yyvsp[0].i) > IP6_MAX_PREFIX_LENGTH)
    cf_error("Invalid prefix length %u", (yyvsp[0].i));

  net_fill_ip6(&((yyval.net)), (yyvsp[-2].ip6), (yyvsp[0].i));

  net_addr_ip6 *n = (void *) &((yyval.net));
  if (!net_validate_ip6(n))
    cf_error("Invalid IPv6 prefix %I6/%d, maybe you wanted %I6/%d",
	     n->prefix, n->pxlen, ip6_and(n->prefix, ip6_mkmask(n->pxlen)), n->pxlen);
}
#line 8773 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 617: /* net_ip6_sadr_: IP6 '/' NUM FROM IP6 '/' NUM  */
#line 317 "/home/kern/bird/bird/conf/confbase.Y"
{
  if ((yyvsp[-4].i) > IP6_MAX_PREFIX_LENGTH)
    cf_error("Invalid prefix length %u", (yyvsp[-4].i));

  if ((yyvsp[0].i) > IP6_MAX_PREFIX_LENGTH)
    cf_error("Invalid prefix length %u", (yyvsp[0].i));

  (yyval.net_ptr) = cfg_alloc(sizeof(net_addr_ip6_sadr));
  net_fill_ip6_sadr((yyval.net_ptr), (yyvsp[-6].ip6), (yyvsp[-4].i), (yyvsp[-2].ip6), (yyvsp[0].i));

  net_addr_ip6_sadr *n = (void *) (yyval.net_ptr);
  if (!net_validate_ip6_sadr(n))
    cf_error("Invalid SADR IPv6 prefix %I6/%d from %I6/%d, maybe you wanted %I6/%d from %I6/%d",
	     n->dst_prefix, n->dst_pxlen, n->src_prefix, n->src_pxlen,
	     ip6_and(n->dst_prefix, ip6_mkmask(n->dst_pxlen)), n->dst_pxlen,
	     ip6_and(n->src_prefix, ip6_mkmask(n->src_pxlen)), n->src_pxlen);
}
#line 8795 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 618: /* net_vpn4_: VPN_RD net_ip4_  */
#line 336 "/home/kern/bird/bird/conf/confbase.Y"
{
  (yyval.net_ptr) = cfg_alloc(sizeof(net_addr_vpn4));
  net_fill_vpn4((yyval.net_ptr), net4_prefix(&(yyvsp[0].net)), net4_pxlen(&(yyvsp[0].net)), (yyvsp[-1].rd));
}
#line 8804 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 619: /* net_vpn6_: VPN_RD net_ip6_  */
#line 342 "/home/kern/bird/bird/conf/confbase.Y"
{
  (yyval.net_ptr) = cfg_alloc(sizeof(net_addr_vpn6));
  net_fill_vpn6((yyval.net_ptr), net6_prefix(&(yyvsp[0].net)), net6_pxlen(&(yyvsp[0].net)), (yyvsp[-1].rd));
}
#line 8813 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 620: /* net_roa4_: net_ip4_ MAX expr AS expr  */
#line 348 "/home/kern/bird/bird/conf/confbase.Y"
{
  (yyval.net_ptr) = cfg_alloc(sizeof(net_addr_roa4));
  net_fill_roa4((yyval.net_ptr), net4_prefix(&(yyvsp[-4].net)), net4_pxlen(&(yyvsp[-4].net)), (yyvsp[-2].i), (yyvsp[0].i));
  if ((yyvsp[-2].i) < net4_pxlen(&(yyvsp[-4].net)) || (yyvsp[-2].i) > IP4_MAX_PREFIX_LENGTH)
    cf_error("Invalid max prefix length %u", (yyvsp[-2].i));
}
#line 8824 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 621: /* net_roa6_: net_ip6_ MAX expr AS expr  */
#line 356 "/home/kern/bird/bird/conf/confbase.Y"
{
  (yyval.net_ptr) = cfg_alloc(sizeof(net_addr_roa6));
  net_fill_roa6((yyval.net_ptr), net6_prefix(&(yyvsp[-4].net)), net6_pxlen(&(yyvsp[-4].net)), (yyvsp[-2].i), (yyvsp[0].i));
  if ((yyvsp[-2].i) < net6_pxlen(&(yyvsp[-4].net)) || (yyvsp[-2].i) > IP6_MAX_PREFIX_LENGTH)
    cf_error("Invalid max prefix length %u", (yyvsp[-2].i));
}
#line 8835 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 622: /* net_mpls_: MPLS expr  */
#line 364 "/home/kern/bird/bird/conf/confbase.Y"
{
  (yyval.net_ptr) = cfg_alloc(sizeof(net_addr_mpls));
  net_fill_mpls((yyval.net_ptr), (yyvsp[0].i));
}
#line 8844 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 623: /* net_aspa_: ASPA expr  */
#line 370 "/home/kern/bird/bird/conf/confbase.Y"
{
  (yyval.net_ptr) = cfg_alloc(sizeof(net_addr_aspa));
  net_fill_aspa((yyval.net_ptr), (yyvsp[0].i));
}
#line 8853 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 630: /* net_: net_ip_  */
#line 380 "/home/kern/bird/bird/conf/confbase.Y"
           { (yyval.net_ptr) = cfg_alloc((yyvsp[0].net).length); net_copy((yyval.net_ptr), &((yyvsp[0].net))); }
#line 8859 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 638: /* net_ip4: conf_expr  */
#line 394 "/home/kern/bird/bird/conf/confbase.Y"
             {
     if (((yyvsp[0].v).type != T_NET) || ((yyvsp[0].v).val.net->type != NET_IP4))
       cf_error("IPv4 network expected");
     (yyval.net) = * (yyvsp[0].v).val.net;
   }
#line 8869 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 640: /* net_ip6: conf_expr  */
#line 403 "/home/kern/bird/bird/conf/confbase.Y"
             {
     if (((yyvsp[0].v).type != T_NET) || ((yyvsp[0].v).val.net->type != NET_IP6))
       cf_error("IPv6 network expected");
     (yyval.net) = * (yyvsp[0].v).val.net;
   }
#line 8879 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 642: /* net_ip: conf_expr  */
#line 412 "/home/kern/bird/bird/conf/confbase.Y"
             {
     if (((yyvsp[0].v).type != T_NET) || !net_is_ip((yyvsp[0].v).val.net))
       cf_error("IP network expected");
     (yyval.net) = * (yyvsp[0].v).val.net;
   }
#line 8889 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 644: /* net_any: CF_SYM_KNOWN  */
#line 421 "/home/kern/bird/bird/conf/confbase.Y"
                {
     if ((yyvsp[0].s)->class != (SYM_CONSTANT | T_NET))
       cf_error("Network expected");
     (yyval.net_ptr) = (net_addr *) SYM_VAL((yyvsp[0].s)).net; /* Avoid const warning */
   }
#line 8899 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 645: /* label_stack_start: expr  */
#line 429 "/home/kern/bird/bird/conf/confbase.Y"
{
  (yyval.mls) = cfg_allocz(sizeof(mpls_label_stack));
  (yyval.mls)->len = 1;
  (yyval.mls)->stack[0] = (yyvsp[0].i);
}
#line 8909 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 647: /* label_stack: label_stack '/' expr  */
#line 437 "/home/kern/bird/bird/conf/confbase.Y"
                         {
    if ((yyvsp[-2].mls)->len >= MPLS_MAX_LABEL_STACK)
      cf_error("Too many labels in stack");
    (yyvsp[-2].mls)->stack[(yyvsp[-2].mls)->len++] = (yyvsp[0].i);
    (yyval.mls) = (yyvsp[-2].mls);
  }
#line 8920 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 649: /* text: conf_expr  */
#line 450 "/home/kern/bird/bird/conf/confbase.Y"
             { cf_assert_type((yyvsp[0].v), T_STRING); (yyval.t) = (yyvsp[0].v).val.s; }
#line 8926 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 651: /* opttext: %empty  */
#line 455 "/home/kern/bird/bird/conf/confbase.Y"
               { (yyval.t) = NULL; }
#line 8932 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 652: /* time: text  */
#line 459 "/home/kern/bird/bird/conf/confbase.Y"
        {
     (yyval.time) = tm_parse_time((yyvsp[0].t));
     if (!(yyval.time))
       cf_error("Invalid date/time");
   }
#line 8942 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 654: /* bytestring: bytestring_expr  */
#line 471 "/home/kern/bird/bird/conf/confbase.Y"
                   { cf_assert_type((yyvsp[0].v), T_BYTESTRING); (yyval.bs) = (yyvsp[0].v).val.bs; }
#line 8948 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 656: /* bytestring_expr: term_bs  */
#line 476 "/home/kern/bird/bird/conf/confbase.Y"
           { (yyval.v) = cf_eval((yyvsp[0].x), T_VOID); }
#line 8954 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 657: /* idval: NUM  */
#line 484 "/home/kern/bird/bird/conf/confbase.Y"
       { (yyval.i32) = (yyvsp[0].i); }
#line 8960 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 658: /* idval: IP4  */
#line 485 "/home/kern/bird/bird/conf/confbase.Y"
       { (yyval.i32) = ip4_to_u32((yyvsp[0].ip4)); }
#line 8966 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 659: /* idval: conf_expr  */
#line 486 "/home/kern/bird/bird/conf/confbase.Y"
             {
     if (((yyvsp[0].v).type == T_INT) || ((yyvsp[0].v).type == T_QUAD))
       (yyval.i32) = (yyvsp[0].v).val.i;
     else if (((yyvsp[0].v).type == T_IP) && ipa_is_ip4((yyvsp[0].v).val.ip))
       (yyval.i32) = ipa_to_u32((yyvsp[0].v).val.ip);
     else
       cf_error("Number or IPv4 address expected");
   }
#line 8979 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 662: /* net_or_ipa: IP4  */
#line 500 "/home/kern/bird/bird/conf/confbase.Y"
       { net_fill_ip4(&((yyval.net)), (yyvsp[0].ip4), IP4_MAX_PREFIX_LENGTH); }
#line 8985 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 663: /* net_or_ipa: IP6  */
#line 501 "/home/kern/bird/bird/conf/confbase.Y"
       { net_fill_ip6(&((yyval.net)), (yyvsp[0].ip6), IP6_MAX_PREFIX_LENGTH); }
#line 8991 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 664: /* net_or_ipa: conf_expr  */
#line 502 "/home/kern/bird/bird/conf/confbase.Y"
             {
     if ((yyvsp[0].v).type == T_IP)
       net_fill_ip_host(&((yyval.net)), (yyvsp[0].v).val.ip);
     else if (((yyvsp[0].v).type == T_NET) && net_is_ip((yyvsp[0].v).val.net))
       (yyval.net) = * (yyvsp[0].v).val.net;
     else
       cf_error("IP address/prefix expected");
   }
#line 9004 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 665: /* text_or_ipa: TEXT  */
#line 514 "/home/kern/bird/bird/conf/confbase.Y"
        { (yyval.v).type = T_STRING; (yyval.v).val.s = (yyvsp[0].t); }
#line 9010 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 666: /* text_or_ipa: IP4  */
#line 515 "/home/kern/bird/bird/conf/confbase.Y"
       { (yyval.v).type = T_IP; (yyval.v).val.ip = ipa_from_ip4((yyvsp[0].ip4)); }
#line 9016 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 667: /* text_or_ipa: IP6  */
#line 516 "/home/kern/bird/bird/conf/confbase.Y"
       { (yyval.v).type = T_IP; (yyval.v).val.ip = ipa_from_ip6((yyvsp[0].ip6)); }
#line 9022 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 668: /* text_or_ipa: conf_expr  */
#line 517 "/home/kern/bird/bird/conf/confbase.Y"
             {
     if (((yyvsp[0].v).type != T_STRING) && ((yyvsp[0].v).type != T_IP))
       cf_error("String or IP address expected");
     (yyval.v) = (yyvsp[0].v);
   }
#line 9032 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 669: /* bytestring_or_text: BYTETEXT  */
#line 526 "/home/kern/bird/bird/conf/confbase.Y"
            { (yyval.v).type = T_BYTESTRING; (yyval.v).val.bs = (yyvsp[0].bs); }
#line 9038 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 670: /* bytestring_or_text: TEXT  */
#line 527 "/home/kern/bird/bird/conf/confbase.Y"
        { (yyval.v).type = T_STRING; (yyval.v).val.s = (yyvsp[0].t); }
#line 9044 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 671: /* bytestring_or_text: bytestring_expr  */
#line 528 "/home/kern/bird/bird/conf/confbase.Y"
                   {
     if (((yyvsp[0].v).type != T_BYTESTRING) && ((yyvsp[0].v).type != T_STRING))
       cf_error("Bytestring or string expected");
     (yyval.v) = (yyvsp[0].v);
   }
#line 9054 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 672: /* flow_num_op: TRUE  */
#line 37 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_OP_TRUE; }
#line 9060 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 673: /* flow_num_op: '='  */
#line 38 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_OP_EQ;  }
#line 9066 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 674: /* flow_num_op: NEQ  */
#line 39 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_OP_NEQ; }
#line 9072 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 675: /* flow_num_op: '<'  */
#line 40 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_OP_LT;  }
#line 9078 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 676: /* flow_num_op: LEQ  */
#line 41 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_OP_LEQ; }
#line 9084 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 677: /* flow_num_op: '>'  */
#line 42 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_OP_GT;  }
#line 9090 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 678: /* flow_num_op: GEQ  */
#line 43 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_OP_GEQ; }
#line 9096 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 679: /* flow_num_op: FALSE  */
#line 44 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_OP_FALSE; }
#line 9102 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 680: /* flow_logic_op: OR  */
#line 48 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_OP_OR; }
#line 9108 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 681: /* flow_logic_op: AND  */
#line 49 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_OP_AND; }
#line 9114 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 682: /* flow_num_type_: PROTO  */
#line 53 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_IP_PROTOCOL; }
#line 9120 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 683: /* flow_num_type_: NEXT HEADER  */
#line 54 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_NEXT_HEADER; }
#line 9126 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 684: /* flow_num_type_: PORT  */
#line 55 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_PORT; }
#line 9132 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 685: /* flow_num_type_: DPORT  */
#line 56 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_DST_PORT; }
#line 9138 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 686: /* flow_num_type_: SPORT  */
#line 57 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_SRC_PORT; }
#line 9144 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 687: /* flow_num_type_: ICMP TYPE  */
#line 58 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_ICMP_TYPE; }
#line 9150 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 688: /* flow_num_type_: ICMP CODE  */
#line 59 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_ICMP_CODE; }
#line 9156 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 689: /* flow_num_type_: LENGTH  */
#line 60 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_PACKET_LENGTH; }
#line 9162 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 690: /* flow_num_type_: DSCP  */
#line 61 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_DSCP; }
#line 9168 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 691: /* flow_num_type_: LABEL  */
#line 62 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_LABEL; }
#line 9174 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 692: /* flow_num_type: flow_num_type_  */
#line 65 "/home/kern/bird/bird/conf/flowspec.Y"
                             { flow_builder_set_type(this_flow, (yyvsp[0].i32)); }
#line 9180 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 693: /* flow_flag_type: TCP FLAGS  */
#line 66 "/home/kern/bird/bird/conf/flowspec.Y"
                             { flow_builder_set_type(this_flow, FLOW_TYPE_TCP_FLAGS); }
#line 9186 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 694: /* flow_frag_type: FRAGMENT  */
#line 67 "/home/kern/bird/bird/conf/flowspec.Y"
                             { flow_builder_set_type(this_flow, FLOW_TYPE_FRAGMENT); }
#line 9192 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 695: /* flow_srcdst: DST  */
#line 70 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_DST_PREFIX; }
#line 9198 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 696: /* flow_srcdst: SRC  */
#line 71 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = FLOW_TYPE_SRC_PREFIX; }
#line 9204 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 697: /* flow_num_opts: flow_num_op expr  */
#line 75 "/home/kern/bird/bird/conf/flowspec.Y"
                    {
     flow_check_cf_value_length(this_flow, (yyvsp[0].i));
     flow_builder_add_op_val(this_flow, (yyvsp[-1].i32), (yyvsp[0].i));
   }
#line 9213 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 698: /* flow_num_opts: flow_num_opts flow_logic_op flow_num_op expr  */
#line 79 "/home/kern/bird/bird/conf/flowspec.Y"
                                                {
     flow_check_cf_value_length(this_flow, (yyvsp[0].i));
     flow_builder_add_op_val(this_flow, (yyvsp[-2].i32) | (yyvsp[-1].i32), (yyvsp[0].i));
   }
#line 9222 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 701: /* flow_num_opt_ext_expr: expr  */
#line 88 "/home/kern/bird/bird/conf/flowspec.Y"
        {
     flow_check_cf_value_length(this_flow, (yyvsp[0].i));
     flow_builder_add_op_val(this_flow, FLOW_OP_EQ, (yyvsp[0].i));
   }
#line 9231 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 702: /* flow_num_opt_ext_expr: expr DDOT expr  */
#line 92 "/home/kern/bird/bird/conf/flowspec.Y"
                  {
     flow_check_cf_value_length(this_flow, (yyvsp[-2].i));
     flow_check_cf_value_length(this_flow, (yyvsp[0].i));
     flow_builder_add_op_val(this_flow, FLOW_OP_GEQ, (yyvsp[-2].i));
     flow_builder_add_op_val(this_flow, FLOW_OP_AND | FLOW_OP_LEQ, (yyvsp[0].i));
   }
#line 9242 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 705: /* flow_bmk_opts: flow_neg expr '/' expr  */
#line 106 "/home/kern/bird/bird/conf/flowspec.Y"
                          {
     flow_check_cf_bmk_values(this_flow, (yyvsp[-3].i32), (yyvsp[-2].i), (yyvsp[0].i));
     flow_builder_add_val_mask(this_flow, (yyvsp[-3].i32), (yyvsp[-2].i), (yyvsp[0].i));
   }
#line 9251 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 706: /* flow_bmk_opts: flow_bmk_opts flow_logic_op flow_neg expr '/' expr  */
#line 110 "/home/kern/bird/bird/conf/flowspec.Y"
                                                      {
     flow_check_cf_bmk_values(this_flow, (yyvsp[-3].i32), (yyvsp[-2].i), (yyvsp[0].i));
     flow_builder_add_val_mask(this_flow, (yyvsp[-4].i32) | (yyvsp[-3].i32), (yyvsp[-2].i), (yyvsp[0].i));
   }
#line 9260 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 707: /* flow_bmk_opts: flow_bmk_opts ',' flow_neg expr '/' expr  */
#line 114 "/home/kern/bird/bird/conf/flowspec.Y"
                                            {
     flow_check_cf_bmk_values(this_flow, (yyvsp[-3].i32), (yyvsp[-2].i), (yyvsp[0].i));
     flow_builder_add_val_mask(this_flow, 0x40 | (yyvsp[-3].i32), (yyvsp[-2].i), (yyvsp[0].i)); /* AND */
   }
#line 9269 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 708: /* flow_neg: %empty  */
#line 121 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = 0x00; }
#line 9275 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 709: /* flow_neg: '!'  */
#line 122 "/home/kern/bird/bird/conf/flowspec.Y"
                { (yyval.i32) = 0x02; }
#line 9281 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 710: /* flow_frag_val: DONT_FRAGMENT  */
#line 126 "/home/kern/bird/bird/conf/flowspec.Y"
                  { (yyval.i32) = 1; }
#line 9287 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 711: /* flow_frag_val: IS_FRAGMENT  */
#line 127 "/home/kern/bird/bird/conf/flowspec.Y"
                  { (yyval.i32) = 2; }
#line 9293 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 712: /* flow_frag_val: FIRST_FRAGMENT  */
#line 128 "/home/kern/bird/bird/conf/flowspec.Y"
                  { (yyval.i32) = 4; }
#line 9299 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 713: /* flow_frag_val: LAST_FRAGMENT  */
#line 129 "/home/kern/bird/bird/conf/flowspec.Y"
                  { (yyval.i32) = 8; }
#line 9305 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 714: /* flow_frag_opts: flow_neg flow_frag_val  */
#line 133 "/home/kern/bird/bird/conf/flowspec.Y"
                          {
     flow_builder_add_val_mask(this_flow, 0, ((yyvsp[-1].i32) ? 0 : (yyvsp[0].i32)), (yyvsp[0].i32));
   }
#line 9313 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 715: /* flow_frag_opts: flow_frag_opts flow_logic_op flow_neg flow_frag_val  */
#line 136 "/home/kern/bird/bird/conf/flowspec.Y"
                                                       {
     flow_builder_add_val_mask(this_flow, (yyvsp[-2].i32), ((yyvsp[-1].i32) ? 0 : (yyvsp[0].i32)), (yyvsp[0].i32));
   }
#line 9321 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 716: /* flow_frag_opts: flow_frag_opts ',' flow_neg flow_frag_val  */
#line 139 "/home/kern/bird/bird/conf/flowspec.Y"
                                             {
     flow_builder_add_val_mask(this_flow, 0x40, ((yyvsp[-1].i32) ? 0 : (yyvsp[0].i32)), (yyvsp[0].i32)); /* AND */
   }
#line 9329 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 717: /* flow4_item: flow_srcdst net_ip4  */
#line 145 "/home/kern/bird/bird/conf/flowspec.Y"
                       {
     flow_builder_set_type(this_flow, (yyvsp[-1].i32));
     flow_builder4_add_pfx(this_flow, (net_addr_ip4 *) &((yyvsp[0].net)));
   }
#line 9338 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 721: /* flow6_item: flow_srcdst net_ip6  */
#line 155 "/home/kern/bird/bird/conf/flowspec.Y"
                       {
     flow_builder_set_type(this_flow, (yyvsp[-1].i32));
     flow_builder6_add_pfx(this_flow, (net_addr_ip6 *) &((yyvsp[0].net)), 0);
   }
#line 9347 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 722: /* flow6_item: flow_srcdst net_ip6 OFFSET expr  */
#line 159 "/home/kern/bird/bird/conf/flowspec.Y"
                                   {
     if ((yyvsp[0].i) > (yyvsp[-2].net).pxlen)
       cf_error("Prefix offset is higher than prefix length");
     flow_builder_set_type(this_flow, (yyvsp[-3].i32));
     flow_builder6_add_pfx(this_flow, (net_addr_ip6 *) &((yyvsp[-2].net)), (yyvsp[0].i));
   }
#line 9358 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 730: /* flow_builder_init: %empty  */
#line 181 "/home/kern/bird/bird/conf/flowspec.Y"
{
  if (this_flow == NULL)
    this_flow = flow_builder_init(config_pool);	  /* FIXME: This should be allocated from tmp in future */
  else
    flow_builder_clear(this_flow);
}
#line 9369 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 731: /* flow_builder_set_ipv4: %empty  */
#line 188 "/home/kern/bird/bird/conf/flowspec.Y"
                       { this_flow->ipv6 = 0; }
#line 9375 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 732: /* flow_builder_set_ipv6: %empty  */
#line 189 "/home/kern/bird/bird/conf/flowspec.Y"
                       { this_flow->ipv6 = 1; }
#line 9381 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 733: /* net_flow4_: FLOW4 '{' flow_builder_init flow_builder_set_ipv4 flow4_opts '}'  */
#line 192 "/home/kern/bird/bird/conf/flowspec.Y"
{
  (yyval.net_ptr) = (net_addr *) flow_builder4_finalize(this_flow, cfg_mem);
  flow4_validate_cf((net_addr_flow4 *) (yyval.net_ptr));
}
#line 9390 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 734: /* net_flow6_: FLOW6 '{' flow_builder_init flow_builder_set_ipv6 flow6_opts '}'  */
#line 198 "/home/kern/bird/bird/conf/flowspec.Y"
{
  (yyval.net_ptr) = (net_addr *) flow_builder6_finalize(this_flow, cfg_mem);
  flow6_validate_cf((net_addr_flow6 *) (yyval.net_ptr));
}
#line 9399 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 744: /* $@1: %empty  */
#line 402 "/home/kern/bird/bird/filter/config.Y"
                 {
     (yyvsp[0].s) = cf_define_symbol(new_config, (yyvsp[0].s), SYM_FILTER, filter, NULL);
     cf_push_scope( new_config, (yyvsp[0].s) );
     this_function = NULL;
   }
#line 9409 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 745: /* filter_def: FILTER symbol $@1 filter_body  */
#line 406 "/home/kern/bird/bird/filter/config.Y"
                 {
     struct filter *f = cfg_alloc(sizeof(struct filter));
     *f = (struct filter) { .sym = (yyvsp[-2].s), .root = (yyvsp[0].fl) };
     (yyvsp[-2].s)->filter = f;

     cf_pop_scope(new_config);
   }
#line 9421 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 747: /* filter_eval: EVAL term  */
#line 417 "/home/kern/bird/bird/filter/config.Y"
             { cf_eval_int((yyvsp[0].x)); }
#line 9427 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 749: /* custom_attr: ATTRIBUTE type symbol ';'  */
#line 421 "/home/kern/bird/bird/filter/config.Y"
                                       {
  cf_define_symbol(new_config, (yyvsp[-1].s), SYM_ATTRIBUTE, attribute, ca_lookup(new_config->pool, (yyvsp[-1].s)->name, (yyvsp[-2].i))->fda);
}
#line 9435 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 751: /* bt_test_suite: BT_TEST_SUITE '(' symbol_known ',' text ')'  */
#line 427 "/home/kern/bird/bird/filter/config.Y"
                                             {
  cf_assert_symbol((yyvsp[-3].s), SYM_FUNCTION);
  struct f_bt_test_suite *t = cfg_allocz(sizeof(struct f_bt_test_suite));
  t->fn = (yyvsp[-3].s)->function;
  t->fn_name = (yyvsp[-3].s)->name;
  t->dsc = (yyvsp[-1].t);

  add_tail(&new_config->tests, &t->n);
 }
#line 9449 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 753: /* bt_test_same: BT_TEST_SAME '(' symbol_known ',' symbol_known ',' expr ')'  */
#line 440 "/home/kern/bird/bird/filter/config.Y"
                                                             {
  cf_assert_symbol((yyvsp[-5].s), SYM_FUNCTION);
  cf_assert_symbol((yyvsp[-3].s), SYM_FUNCTION);
  struct f_bt_test_suite *t = cfg_allocz(sizeof(struct f_bt_test_suite));
  t->fn = (yyvsp[-5].s)->function;
  t->cmp = (yyvsp[-3].s)->function;
  t->result = (yyvsp[-1].i);
  t->fn_name = (yyvsp[-5].s)->name;
  t->dsc = (yyvsp[-3].s)->name;
  add_tail(&new_config->tests, &t->n);
 }
#line 9465 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 754: /* type: INT  */
#line 454 "/home/kern/bird/bird/filter/config.Y"
       { (yyval.i) = T_INT; }
#line 9471 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 755: /* type: BOOL  */
#line 455 "/home/kern/bird/bird/filter/config.Y"
        { (yyval.i) = T_BOOL; }
#line 9477 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 756: /* type: IP  */
#line 456 "/home/kern/bird/bird/filter/config.Y"
      { (yyval.i) = T_IP; }
#line 9483 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 757: /* type: RD  */
#line 457 "/home/kern/bird/bird/filter/config.Y"
      { (yyval.i) = T_RD; }
#line 9489 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 758: /* type: PREFIX  */
#line 458 "/home/kern/bird/bird/filter/config.Y"
          { (yyval.i) = T_NET; }
#line 9495 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 759: /* type: PAIR  */
#line 459 "/home/kern/bird/bird/filter/config.Y"
        { (yyval.i) = T_PAIR; }
#line 9501 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 760: /* type: QUAD  */
#line 460 "/home/kern/bird/bird/filter/config.Y"
        { (yyval.i) = T_QUAD; }
#line 9507 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 761: /* type: EC  */
#line 461 "/home/kern/bird/bird/filter/config.Y"
      { (yyval.i) = T_EC; }
#line 9513 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 762: /* type: LC  */
#line 462 "/home/kern/bird/bird/filter/config.Y"
      { (yyval.i) = T_LC; }
#line 9519 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 763: /* type: STRING  */
#line 463 "/home/kern/bird/bird/filter/config.Y"
          { (yyval.i) = T_STRING; }
#line 9525 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 764: /* type: BYTESTRING  */
#line 464 "/home/kern/bird/bird/filter/config.Y"
              { (yyval.i) = T_BYTESTRING; }
#line 9531 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 765: /* type: BGPMASK  */
#line 465 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.i) = T_PATH_MASK; }
#line 9537 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 766: /* type: BGPPATH  */
#line 466 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.i) = T_PATH; }
#line 9543 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 767: /* type: CLIST  */
#line 467 "/home/kern/bird/bird/filter/config.Y"
         { (yyval.i) = T_CLIST; }
#line 9549 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 768: /* type: ECLIST  */
#line 468 "/home/kern/bird/bird/filter/config.Y"
          { (yyval.i) = T_ECLIST; }
#line 9555 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 769: /* type: LCLIST  */
#line 469 "/home/kern/bird/bird/filter/config.Y"
          { (yyval.i) = T_LCLIST; }
#line 9561 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 770: /* type: ROUTE  */
#line 470 "/home/kern/bird/bird/filter/config.Y"
         { (yyval.i) = T_ROUTE; }
#line 9567 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 771: /* type: type SET  */
#line 471 "/home/kern/bird/bird/filter/config.Y"
            {
	switch ((yyvsp[-1].i)) {
	  case T_INT:
	  case T_PAIR:
	  case T_QUAD:
	  case T_ENUM:
	  case T_EC:
	  case T_LC:
	  case T_RD:
	  case T_IP:
	       (yyval.i) = T_SET;
	       break;

	  case T_NET:
	       (yyval.i) = T_PREFIX_SET;
	    break;

	  default:
		cf_error( "You can't create sets of this type." );
	}
   }
#line 9593 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 772: /* type: ENUM enum_type  */
#line 492 "/home/kern/bird/bird/filter/config.Y"
                  { (yyval.i) = (yyvsp[0].i); }
#line 9599 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 773: /* function_argsn: %empty  */
#line 496 "/home/kern/bird/bird/filter/config.Y"
               { (yyval.fa) = NULL; }
#line 9605 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 774: /* function_argsn: function_argsn type symbol ';'  */
#line 497 "/home/kern/bird/bird/filter/config.Y"
                                  {
     if ((yyvsp[-1].s)->scope->slots >= 0xfe) cf_error("Too many declarations, at most 255 allowed");
     (yyval.fa) = cfg_alloc(sizeof(struct f_arg));
     (yyval.fa)->arg = cf_define_symbol(new_config, (yyvsp[-1].s), SYM_VARIABLE | (yyvsp[-2].i), offset, sym_->scope->slots++);
     (yyval.fa)->next = (yyvsp[-3].fa);
   }
#line 9616 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 775: /* function_args: '(' ')'  */
#line 506 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fa) = NULL; }
#line 9622 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 776: /* function_args: '(' function_argsn type symbol ')'  */
#line 507 "/home/kern/bird/bird/filter/config.Y"
                                      {
     (yyval.fa) = cfg_alloc(sizeof(struct f_arg));
     (yyval.fa)->arg = cf_define_symbol(new_config, (yyvsp[-1].s), SYM_VARIABLE | (yyvsp[-2].i), offset, sym_->scope->slots++);
     (yyval.fa)->next = (yyvsp[-3].fa);
   }
#line 9632 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 777: /* function_vars: %empty  */
#line 515 "/home/kern/bird/bird/filter/config.Y"
               { (yyval.i) = 0; }
#line 9638 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 778: /* function_vars: function_vars type symbol ';'  */
#line 516 "/home/kern/bird/bird/filter/config.Y"
                                 {
     cf_define_symbol(new_config, (yyvsp[-1].s), SYM_VARIABLE | (yyvsp[-2].i), offset, f_new_var(sym_->scope));
     (yyval.i) = (yyvsp[-3].i) + 1;
   }
#line 9647 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 779: /* function_type: %empty  */
#line 523 "/home/kern/bird/bird/filter/config.Y"
               { (yyval.i) = T_VOID; }
#line 9653 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 780: /* function_type: IMP type  */
#line 524 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.i) = (yyvsp[0].i); }
#line 9659 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 782: /* filter: symbol_known  */
#line 530 "/home/kern/bird/bird/filter/config.Y"
                {
     cf_assert_symbol((yyvsp[0].s), SYM_FILTER);
     (yyval.f) = (yyvsp[0].s)->filter;
   }
#line 9668 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 783: /* $@2: %empty  */
#line 534 "/home/kern/bird/bird/filter/config.Y"
   {
     cf_push_scope(new_config, NULL);
     this_function = NULL;
   }
#line 9677 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 784: /* filter: $@2 filter_body  */
#line 537 "/home/kern/bird/bird/filter/config.Y"
                 {
     struct filter *f = cfg_alloc(sizeof(struct filter));
     *f = (struct filter) { .root = (yyvsp[0].fl) };
     (yyval.f) = f;

     cf_pop_scope(new_config);
   }
#line 9689 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 785: /* where_filter: WHERE term  */
#line 547 "/home/kern/bird/bird/filter/config.Y"
              {
     /* Construct 'IF term THEN { ACCEPT; } ELSE { REJECT; }' */
     (yyval.f) = f_new_where((yyvsp[0].x));
   }
#line 9698 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 786: /* function_body: function_vars '{' cmds '}'  */
#line 554 "/home/kern/bird/bird/filter/config.Y"
                              {
     (yyval.fl) = f_linearize((yyvsp[-1].x), 0);
     (yyval.fl)->vars = (yyvsp[-3].i);
   }
#line 9707 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 788: /* $@3: %empty  */
#line 563 "/home/kern/bird/bird/filter/config.Y"
                   {
     DBG( "Beginning of function %s\n", (yyvsp[0].s)->name );
     this_function = cf_define_symbol(new_config, (yyvsp[0].s), SYM_FUNCTION, function, NULL);
     cf_push_scope(new_config, this_function);
   }
#line 9717 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 789: /* $@4: %empty  */
#line 567 "/home/kern/bird/bird/filter/config.Y"
                                 {
     /* Make dummy f_line for storing function prototype */
     struct f_line *dummy = cfg_allocz(sizeof(struct f_line));
     this_function->function = dummy;

     dummy->return_type = (yyvsp[0].i);

     /* Revert the args */
     while ((yyvsp[-1].fa)) {
       struct f_arg *tmp = (yyvsp[-1].fa);
       (yyvsp[-1].fa) = (yyvsp[-1].fa)->next;

       tmp->next = dummy->arg_list;
       dummy->arg_list = tmp;
       dummy->args++;
     }
   }
#line 9739 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 790: /* function_def: FUNCTION symbol $@3 function_args function_type $@4 function_body  */
#line 583 "/home/kern/bird/bird/filter/config.Y"
                   {
     (yyvsp[0].fl)->args = this_function->function->args;
     (yyvsp[0].fl)->arg_list = this_function->function->arg_list;
     (yyvsp[0].fl)->return_type = this_function->function->return_type;
     (yyvsp[-5].s)->function = (yyvsp[0].fl);
     cf_pop_scope(new_config);
   }
#line 9751 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 791: /* cmds: %empty  */
#line 594 "/home/kern/bird/bird/filter/config.Y"
                  { (yyval.x) = NULL; }
#line 9757 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 792: /* cmds: cmds_int  */
#line 595 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.x) = (yyvsp[0].xp).begin; }
#line 9763 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 793: /* $@5: %empty  */
#line 598 "/home/kern/bird/bird/filter/config.Y"
             { cf_push_soft_scope(new_config); }
#line 9769 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 794: /* cmds_scoped: $@5 cmds  */
#line 598 "/home/kern/bird/bird/filter/config.Y"
                                                      { cf_pop_soft_scope(new_config); (yyval.x) = (yyvsp[0].x); }
#line 9775 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 797: /* cmd_prep: cmd_var  */
#line 602 "/home/kern/bird/bird/filter/config.Y"
                  {
  (yyval.xp).begin = (yyval.xp).end = (yyvsp[0].x);
  if ((yyvsp[0].x))
    while ((yyval.xp).end->next)
      (yyval.xp).end = (yyval.xp).end->next;
}
#line 9786 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 799: /* cmds_int: cmds_int cmd_prep  */
#line 611 "/home/kern/bird/bird/filter/config.Y"
                     {
  if (!(yyvsp[-1].xp).begin)
    (yyval.xp) = (yyvsp[0].xp);
  else if (!(yyvsp[0].xp).begin)
    (yyval.xp) = (yyvsp[-1].xp);
  else {
    (yyval.xp).begin = (yyvsp[-1].xp).begin;
    (yyval.xp).end = (yyvsp[0].xp).end;
    (yyvsp[-1].xp).end->next = (yyvsp[0].xp).begin;
  }
 }
#line 9802 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 800: /* fipa: IP4  */
#line 633 "/home/kern/bird/bird/filter/config.Y"
                          { (yyval.v).type = T_IP; (yyval.v).val.ip = ipa_from_ip4((yyvsp[0].ip4)); }
#line 9808 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 801: /* fipa: IP6  */
#line 634 "/home/kern/bird/bird/filter/config.Y"
                          { (yyval.v).type = T_IP; (yyval.v).val.ip = ipa_from_ip6((yyvsp[0].ip6)); }
#line 9814 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 802: /* set_atom0: NUM  */
#line 647 "/home/kern/bird/bird/filter/config.Y"
          { (yyval.v).type = T_INT; (yyval.v).val.i = (yyvsp[0].i); }
#line 9820 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 803: /* set_atom0: fipa  */
#line 648 "/home/kern/bird/bird/filter/config.Y"
          { (yyval.v) = (yyvsp[0].v); }
#line 9826 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 804: /* set_atom0: VPN_RD  */
#line 649 "/home/kern/bird/bird/filter/config.Y"
          { (yyval.v).type = T_RD; (yyval.v).val.rd = (yyvsp[0].rd); }
#line 9832 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 805: /* set_atom0: ENUM_TOKEN  */
#line 650 "/home/kern/bird/bird/filter/config.Y"
              { (yyval.v).type = pair_a((yyvsp[0].i)); (yyval.v).val.i = pair_b((yyvsp[0].i)); }
#line 9838 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 806: /* set_atom0: '(' term ')'  */
#line 651 "/home/kern/bird/bird/filter/config.Y"
                {
     (yyval.v) = cf_eval((yyvsp[-1].x), T_VOID);
     if (!f_valid_set_type((yyval.v).type))
       cf_error("Set-incompatible type (%s)", f_type_name((yyval.v).type));
   }
#line 9848 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 808: /* set_atom: symbol_known  */
#line 660 "/home/kern/bird/bird/filter/config.Y"
                {
     cf_assert_symbol((yyvsp[0].s), SYM_CONSTANT);
     if (!f_valid_set_type(SYM_TYPE((yyvsp[0].s))))
       cf_error("%s: Set-incompatible type (%s)", (yyvsp[0].s)->name, f_type_name(SYM_TYPE((yyvsp[0].s))));
     (yyval.v) = *(yyvsp[0].s)->val;
   }
#line 9859 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 810: /* cnum: term  */
#line 673 "/home/kern/bird/bird/filter/config.Y"
        { (yyval.i32) = cf_eval_int((yyvsp[0].x)); }
#line 9865 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 811: /* pair_item: '(' cnum ',' cnum ')'  */
#line 676 "/home/kern/bird/bird/filter/config.Y"
                                        { (yyval.e) = f_new_pair_item((yyvsp[-3].i32), (yyvsp[-3].i32), (yyvsp[-1].i32), (yyvsp[-1].i32)); }
#line 9871 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 812: /* pair_item: '(' cnum ',' cnum DDOT cnum ')'  */
#line 677 "/home/kern/bird/bird/filter/config.Y"
                                        { (yyval.e) = f_new_pair_item((yyvsp[-5].i32), (yyvsp[-5].i32), (yyvsp[-3].i32), (yyvsp[-1].i32)); }
#line 9877 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 813: /* pair_item: '(' cnum ',' '*' ')'  */
#line 678 "/home/kern/bird/bird/filter/config.Y"
                                        { (yyval.e) = f_new_pair_item((yyvsp[-3].i32), (yyvsp[-3].i32), 0, CC_ALL); }
#line 9883 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 814: /* pair_item: '(' cnum DDOT cnum ',' cnum ')'  */
#line 679 "/home/kern/bird/bird/filter/config.Y"
                                        { (yyval.e) = f_new_pair_set((yyvsp[-5].i32), (yyvsp[-3].i32), (yyvsp[-1].i32), (yyvsp[-1].i32)); }
#line 9889 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 815: /* pair_item: '(' cnum DDOT cnum ',' cnum DDOT cnum ')'  */
#line 680 "/home/kern/bird/bird/filter/config.Y"
                                             { (yyval.e) = f_new_pair_set((yyvsp[-7].i32), (yyvsp[-5].i32), (yyvsp[-3].i32), (yyvsp[-1].i32)); }
#line 9895 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 816: /* pair_item: '(' cnum DDOT cnum ',' '*' ')'  */
#line 681 "/home/kern/bird/bird/filter/config.Y"
                                        { (yyval.e) = f_new_pair_item((yyvsp[-5].i32), (yyvsp[-3].i32), 0, CC_ALL); }
#line 9901 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 817: /* pair_item: '(' '*' ',' cnum ')'  */
#line 682 "/home/kern/bird/bird/filter/config.Y"
                                        { (yyval.e) = f_new_pair_set(0, CC_ALL, (yyvsp[-1].i32), (yyvsp[-1].i32)); }
#line 9907 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 818: /* pair_item: '(' '*' ',' cnum DDOT cnum ')'  */
#line 683 "/home/kern/bird/bird/filter/config.Y"
                                        { (yyval.e) = f_new_pair_set(0, CC_ALL, (yyvsp[-3].i32), (yyvsp[-1].i32)); }
#line 9913 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 819: /* pair_item: '(' '*' ',' '*' ')'  */
#line 684 "/home/kern/bird/bird/filter/config.Y"
                                        { (yyval.e) = f_new_pair_item(0, CC_ALL, 0, CC_ALL); }
#line 9919 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 820: /* pair_item: '(' cnum ',' cnum ')' DDOT '(' cnum ',' cnum ')'  */
#line 686 "/home/kern/bird/bird/filter/config.Y"
   { (yyval.e) = f_new_pair_item((yyvsp[-9].i32), (yyvsp[-3].i32), (yyvsp[-7].i32), (yyvsp[-1].i32)); }
#line 9925 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 821: /* ec_kind: RT  */
#line 690 "/home/kern/bird/bird/filter/config.Y"
      { (yyval.ecs) = EC_RT; }
#line 9931 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 822: /* ec_kind: RO  */
#line 691 "/home/kern/bird/bird/filter/config.Y"
      { (yyval.ecs) = EC_RO; }
#line 9937 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 823: /* ec_kind: UNKNOWN NUM  */
#line 692 "/home/kern/bird/bird/filter/config.Y"
               { (yyval.ecs) = (yyvsp[0].i); }
#line 9943 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 824: /* ec_kind: GENERIC  */
#line 693 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.ecs) = EC_GENERIC; }
#line 9949 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 825: /* ec_item: '(' ec_kind ',' cnum ',' cnum ')'  */
#line 697 "/home/kern/bird/bird/filter/config.Y"
                                                { (yyval.e) = f_new_ec_item((yyvsp[-5].ecs), 0, (yyvsp[-3].i32), (yyvsp[-1].i32), (yyvsp[-1].i32)); }
#line 9955 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 826: /* ec_item: '(' ec_kind ',' cnum ',' cnum DDOT cnum ')'  */
#line 698 "/home/kern/bird/bird/filter/config.Y"
                                                { (yyval.e) = f_new_ec_item((yyvsp[-7].ecs), 0, (yyvsp[-5].i32), (yyvsp[-3].i32), (yyvsp[-1].i32)); }
#line 9961 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 827: /* ec_item: '(' ec_kind ',' cnum ',' '*' ')'  */
#line 699 "/home/kern/bird/bird/filter/config.Y"
                                                { (yyval.e) = f_new_ec_item((yyvsp[-5].ecs), 0, (yyvsp[-3].i32), 0, EC_ALL); }
#line 9967 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 828: /* lc_item: '(' cnum ',' cnum ',' cnum ')'  */
#line 703 "/home/kern/bird/bird/filter/config.Y"
                                            { (yyval.e) = f_new_lc_item((yyvsp[-5].i32), (yyvsp[-5].i32), (yyvsp[-3].i32), (yyvsp[-3].i32), (yyvsp[-1].i32), (yyvsp[-1].i32)); }
#line 9973 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 829: /* lc_item: '(' cnum ',' cnum ',' cnum DDOT cnum ')'  */
#line 704 "/home/kern/bird/bird/filter/config.Y"
                                            { (yyval.e) = f_new_lc_item((yyvsp[-7].i32), (yyvsp[-7].i32), (yyvsp[-5].i32), (yyvsp[-5].i32), (yyvsp[-3].i32), (yyvsp[-1].i32)); }
#line 9979 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 830: /* lc_item: '(' cnum ',' cnum ',' '*' ')'  */
#line 705 "/home/kern/bird/bird/filter/config.Y"
                                            { (yyval.e) = f_new_lc_item((yyvsp[-5].i32), (yyvsp[-5].i32), (yyvsp[-3].i32), (yyvsp[-3].i32), 0, LC_ALL); }
#line 9985 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 831: /* lc_item: '(' cnum ',' cnum DDOT cnum ',' '*' ')'  */
#line 706 "/home/kern/bird/bird/filter/config.Y"
                                            { (yyval.e) = f_new_lc_item((yyvsp[-7].i32), (yyvsp[-7].i32), (yyvsp[-5].i32), (yyvsp[-3].i32), 0, LC_ALL); }
#line 9991 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 832: /* lc_item: '(' cnum ',' '*' ',' '*' ')'  */
#line 707 "/home/kern/bird/bird/filter/config.Y"
                                            { (yyval.e) = f_new_lc_item((yyvsp[-5].i32), (yyvsp[-5].i32), 0, LC_ALL, 0, LC_ALL); }
#line 9997 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 833: /* lc_item: '(' cnum DDOT cnum ',' '*' ',' '*' ')'  */
#line 708 "/home/kern/bird/bird/filter/config.Y"
                                            { (yyval.e) = f_new_lc_item((yyvsp[-7].i32), (yyvsp[-5].i32), 0, LC_ALL, 0, LC_ALL); }
#line 10003 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 834: /* lc_item: '(' '*' ',' '*' ',' '*' ')'  */
#line 709 "/home/kern/bird/bird/filter/config.Y"
                                            { (yyval.e) = f_new_lc_item(0, LC_ALL, 0, LC_ALL, 0, LC_ALL); }
#line 10009 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 835: /* lc_item: '(' cnum ',' cnum ',' cnum ')' DDOT '(' cnum ',' cnum ',' cnum ')'  */
#line 711 "/home/kern/bird/bird/filter/config.Y"
   { (yyval.e) = f_new_lc_item((yyvsp[-13].i32), (yyvsp[-5].i32), (yyvsp[-11].i32), (yyvsp[-3].i32), (yyvsp[-9].i32), (yyvsp[-1].i32)); }
#line 10015 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 839: /* set_item: set_atom  */
#line 718 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.e) = f_new_item((yyvsp[0].v), (yyvsp[0].v)); }
#line 10021 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 840: /* set_item: set_atom DDOT set_atom  */
#line 719 "/home/kern/bird/bird/filter/config.Y"
                          { (yyval.e) = f_new_item((yyvsp[-2].v), (yyvsp[0].v)); }
#line 10027 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 844: /* switch_item: switch_atom  */
#line 726 "/home/kern/bird/bird/filter/config.Y"
               { (yyval.e) = f_new_item((yyvsp[0].v), (yyvsp[0].v)); }
#line 10033 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 845: /* switch_item: switch_atom DDOT switch_atom  */
#line 727 "/home/kern/bird/bird/filter/config.Y"
                                { (yyval.e) = f_new_item((yyvsp[-2].v), (yyvsp[0].v)); }
#line 10039 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 847: /* ec_items: ec_items ',' ec_item  */
#line 732 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.e) = f_merge_items((yyvsp[-2].e), (yyvsp[0].e)); }
#line 10045 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 849: /* set_items: set_items ',' set_item  */
#line 737 "/home/kern/bird/bird/filter/config.Y"
                          { (yyval.e) = f_merge_items((yyvsp[-2].e), (yyvsp[0].e)); }
#line 10051 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 851: /* switch_items: switch_items ',' switch_item  */
#line 742 "/home/kern/bird/bird/filter/config.Y"
                                { (yyval.e) = f_merge_items((yyvsp[-2].e), (yyvsp[0].e)); }
#line 10057 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 852: /* fprefix: net_ip_  */
#line 746 "/home/kern/bird/bird/filter/config.Y"
                { (yyval.px).net = (yyvsp[0].net); (yyval.px).lo = (yyvsp[0].net).pxlen; (yyval.px).hi = (yyvsp[0].net).pxlen; }
#line 10063 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 853: /* fprefix: net_ip_ '+'  */
#line 747 "/home/kern/bird/bird/filter/config.Y"
                { (yyval.px).net = (yyvsp[-1].net); (yyval.px).lo = (yyvsp[-1].net).pxlen; (yyval.px).hi = net_max_prefix_length[(yyvsp[-1].net).type]; }
#line 10069 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 854: /* fprefix: net_ip_ '-'  */
#line 748 "/home/kern/bird/bird/filter/config.Y"
                { (yyval.px).net = (yyvsp[-1].net); (yyval.px).lo = 0; (yyval.px).hi = (yyvsp[-1].net).pxlen; }
#line 10075 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 855: /* fprefix: net_ip_ '{' NUM ',' NUM '}'  */
#line 749 "/home/kern/bird/bird/filter/config.Y"
                               {
     (yyval.px).net = (yyvsp[-5].net); (yyval.px).lo = (yyvsp[-3].i); (yyval.px).hi = (yyvsp[-1].i);
     if (((yyvsp[-3].i) > (yyvsp[-1].i)) || ((yyvsp[-1].i) > net_max_prefix_length[(yyvsp[-5].net).type]))
       cf_error("Invalid prefix pattern range: {%u, %u}", (yyvsp[-3].i), (yyvsp[-1].i));
   }
#line 10085 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 856: /* fprefix_set: fprefix  */
#line 757 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.trie) = f_new_trie(cfg_mem, 0); trie_add_prefix((yyval.trie), &((yyvsp[0].px).net), (yyvsp[0].px).lo, (yyvsp[0].px).hi); }
#line 10091 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 857: /* fprefix_set: fprefix_set ',' fprefix  */
#line 758 "/home/kern/bird/bird/filter/config.Y"
                           { (yyval.trie) = (yyvsp[-2].trie); if (!trie_add_prefix((yyval.trie), &((yyvsp[0].px).net), (yyvsp[0].px).lo, (yyvsp[0].px).hi)) cf_error("Mixed IPv4/IPv6 prefixes in prefix set"); }
#line 10097 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 858: /* switch_body: %empty  */
#line 761 "/home/kern/bird/bird/filter/config.Y"
                         { (yyval.e) = NULL; }
#line 10103 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 859: /* switch_body: switch_body switch_items ':' cmds_scoped  */
#line 762 "/home/kern/bird/bird/filter/config.Y"
                                            {
     /* Fill data fields */
     struct f_tree *t;
     for (t = (yyvsp[-2].e); t; t = t->left)
       t->data = (yyvsp[0].x);
     (yyval.e) = f_merge_items((yyvsp[-3].e), (yyvsp[-2].e));
   }
#line 10115 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 860: /* switch_body: switch_body ELSECOL cmds_scoped  */
#line 769 "/home/kern/bird/bird/filter/config.Y"
                                   {
     struct f_tree *t = f_new_tree();
     t->from.type = t->to.type = T_VOID;
     t->right = t;
     t->data = (yyvsp[0].x);
     (yyval.e) = f_merge_items((yyvsp[-2].e), t);
 }
#line 10127 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 861: /* bgp_path_expr: symbol_value  */
#line 779 "/home/kern/bird/bird/filter/config.Y"
                { (yyval.x) = (yyvsp[0].x); }
#line 10133 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 862: /* bgp_path_expr: '(' term ')'  */
#line 780 "/home/kern/bird/bird/filter/config.Y"
                { (yyval.x) = (yyvsp[-1].x); }
#line 10139 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 863: /* bgp_path: PO bgp_path_tail PC  */
#line 784 "/home/kern/bird/bird/filter/config.Y"
                         { (yyval.x) = (yyvsp[-1].x); }
#line 10145 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 864: /* bgp_path_tail: NUM bgp_path_tail  */
#line 788 "/home/kern/bird/bird/filter/config.Y"
                                { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_PATH_MASK_ITEM, .val.pmi = { .asn = (yyvsp[-1].i), .kind = PM_ASN, }, }); (yyval.x)->next = (yyvsp[0].x);  }
#line 10151 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 865: /* bgp_path_tail: NUM DDOT NUM bgp_path_tail  */
#line 789 "/home/kern/bird/bird/filter/config.Y"
                                { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_PATH_MASK_ITEM, .val.pmi = { .from = (yyvsp[-3].i), .to = (yyvsp[-1].i), .kind = PM_ASN_RANGE }, }); (yyval.x)->next = (yyvsp[0].x); }
#line 10157 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 866: /* bgp_path_tail: '[' ']' bgp_path_tail  */
#line 790 "/home/kern/bird/bird/filter/config.Y"
                         { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_PATH_MASK_ITEM, .val.pmi = { .set = NULL, .kind = PM_ASN_SET }, }); (yyval.x)->next = (yyvsp[0].x); }
#line 10163 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 867: /* bgp_path_tail: '[' set_items ']' bgp_path_tail  */
#line 791 "/home/kern/bird/bird/filter/config.Y"
                                   {
   if ((yyvsp[-2].e)->from.type != T_INT) cf_error("Only integer sets allowed in path mask");
   (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_PATH_MASK_ITEM, .val.pmi = { .set = build_tree((yyvsp[-2].e)), .kind = PM_ASN_SET }, }); (yyval.x)->next = (yyvsp[0].x);
 }
#line 10172 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 868: /* bgp_path_tail: '*' bgp_path_tail  */
#line 795 "/home/kern/bird/bird/filter/config.Y"
                                { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_PATH_MASK_ITEM, .val.pmi = { .kind = PM_ASTERISK }, }); (yyval.x)->next = (yyvsp[0].x); }
#line 10178 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 869: /* bgp_path_tail: '?' bgp_path_tail  */
#line 796 "/home/kern/bird/bird/filter/config.Y"
                                { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_PATH_MASK_ITEM, .val.pmi = { .kind = PM_QUESTION }, }); (yyval.x)->next = (yyvsp[0].x); }
#line 10184 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 870: /* bgp_path_tail: '+' bgp_path_tail  */
#line 797 "/home/kern/bird/bird/filter/config.Y"
                                { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_PATH_MASK_ITEM, .val.pmi = { .kind = PM_LOOP }, }); (yyval.x)->next = (yyvsp[0].x); }
#line 10190 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 871: /* bgp_path_tail: bgp_path_expr bgp_path_tail  */
#line 798 "/home/kern/bird/bird/filter/config.Y"
                                { (yyval.x) = (yyvsp[-1].x); (yyval.x)->next = (yyvsp[0].x); }
#line 10196 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 872: /* bgp_path_tail: %empty  */
#line 799 "/home/kern/bird/bird/filter/config.Y"
                                { (yyval.x) = NULL; }
#line 10202 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 873: /* constant: NUM  */
#line 803 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_INT, .val.i = (yyvsp[0].i), }); }
#line 10208 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 874: /* constant: TRUE  */
#line 804 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_BOOL, .val.i = 1, }); }
#line 10214 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 875: /* constant: FALSE  */
#line 805 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_BOOL, .val.i = 0, }); }
#line 10220 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 876: /* constant: TEXT  */
#line 806 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_STRING, .val.s = (yyvsp[0].t), }); }
#line 10226 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 877: /* constant: BYTETEXT  */
#line 807 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_BYTESTRING, .val.bs = (yyvsp[0].bs), }); }
#line 10232 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 878: /* constant: fipa  */
#line 808 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.x) = f_new_inst(FI_CONSTANT, (yyvsp[0].v)); }
#line 10238 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 879: /* constant: VPN_RD  */
#line 809 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_RD, .val.rd = (yyvsp[0].rd), }); }
#line 10244 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 880: /* constant: net_  */
#line 810 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_NET, .val.net = (yyvsp[0].net_ptr), }); }
#line 10250 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 881: /* constant: '[' ']'  */
#line 811 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_SET, .val.t = NULL, }); }
#line 10256 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 882: /* constant: '[' set_items ']'  */
#line 812 "/home/kern/bird/bird/filter/config.Y"
                     {
     DBG( "We've got a set here..." );
     (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_SET, .val.t = build_tree((yyvsp[-1].e)), });
     DBG( "ook\n" );
 }
#line 10266 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 883: /* constant: '[' fprefix_set ']'  */
#line 817 "/home/kern/bird/bird/filter/config.Y"
                       { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_PREFIX_SET, .val.ti = (yyvsp[-1].trie), }); }
#line 10272 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 884: /* constant: ENUM_TOKEN  */
#line 818 "/home/kern/bird/bird/filter/config.Y"
              { (yyval.x) = f_new_inst(FI_CONSTANT, (struct f_val) { .type = (yyvsp[0].i) >> 16, .val.i = (yyvsp[0].i) & 0xffff, }); }
#line 10278 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 885: /* constructor: '(' term ',' term ')'  */
#line 822 "/home/kern/bird/bird/filter/config.Y"
                         { (yyval.x) = f_new_inst(FI_PAIR_CONSTRUCT, (yyvsp[-3].x), (yyvsp[-1].x)); }
#line 10284 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 886: /* constructor: '(' ec_kind ',' term ',' term ')'  */
#line 823 "/home/kern/bird/bird/filter/config.Y"
                                     { (yyval.x) = f_new_inst(FI_EC_CONSTRUCT, (yyvsp[-3].x), (yyvsp[-1].x), (yyvsp[-5].ecs)); }
#line 10290 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 887: /* constructor: '(' term ',' term ',' term ')'  */
#line 824 "/home/kern/bird/bird/filter/config.Y"
                                  { (yyval.x) = f_new_inst(FI_LC_CONSTRUCT, (yyvsp[-5].x), (yyvsp[-3].x), (yyvsp[-1].x)); }
#line 10296 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 888: /* constructor: bgp_path  */
#line 825 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.x) = f_new_inst(FI_PATHMASK_CONSTRUCT, (yyvsp[0].x)); }
#line 10302 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 889: /* var_list_r: %empty  */
#line 831 "/home/kern/bird/bird/filter/config.Y"
               { (yyval.x) = NULL; }
#line 10308 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 890: /* var_list_r: term  */
#line 832 "/home/kern/bird/bird/filter/config.Y"
        { (yyval.x) = (yyvsp[0].x); }
#line 10314 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 891: /* var_list_r: var_list_r ',' term  */
#line 833 "/home/kern/bird/bird/filter/config.Y"
                       { (yyval.x) = (yyvsp[0].x); (yyval.x)->next = (yyvsp[-2].x); }
#line 10320 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 892: /* var_list: var_list_r  */
#line 837 "/home/kern/bird/bird/filter/config.Y"
   {
     (yyval.x) = NULL;

     /* Revert the var_list_r */
     while ((yyvsp[0].x)) {
       struct f_inst *tmp = (yyvsp[0].x);
       (yyvsp[0].x) = (yyvsp[0].x)->next;

       tmp->next = (yyval.x);
       (yyval.x) = tmp;
     }
   }
#line 10337 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 893: /* function_call: symbol_known '(' var_list ')'  */
#line 853 "/home/kern/bird/bird/filter/config.Y"
   {
     if ((yyvsp[-3].s)->class != SYM_FUNCTION)
       cf_error("You can't call something which is not a function. Really.");

     (yyval.x) = f_new_inst(FI_CALL, (yyvsp[-1].x), (yyvsp[-3].s));
   }
#line 10348 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 894: /* symbol_value: symbol_known  */
#line 862 "/home/kern/bird/bird/filter/config.Y"
  {
    switch ((yyvsp[0].s)->class) {
      case SYM_CONSTANT_RANGE:
	(yyval.x) = f_new_inst(FI_CONSTANT, *((yyvsp[0].s)->val));
	break;
      case SYM_VARIABLE_RANGE:
	(yyval.x) = f_new_inst(FI_VAR_GET, (yyvsp[0].s));
	break;
      case SYM_ATTRIBUTE:
	(yyval.x) = f_new_inst(FI_EA_GET, f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_ROUTE, .val.rte = NULL }), *(yyvsp[0].s)->attribute);
	break;
      default:
	cf_error("Can't get value of symbol %s", (yyvsp[0].s)->name);
    }
  }
#line 10368 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 895: /* static_attr: FROM  */
#line 880 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_IP,         SA_FROM,	0); }
#line 10374 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 896: /* static_attr: GW  */
#line 881 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_IP,         SA_GW,	0); }
#line 10380 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 897: /* static_attr: NET  */
#line 882 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_NET,	  SA_NET,	1); }
#line 10386 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 898: /* static_attr: PROTO  */
#line 883 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_STRING,     SA_PROTO,	1); }
#line 10392 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 899: /* static_attr: SOURCE  */
#line 884 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_ENUM_RTS,   SA_SOURCE,	1); }
#line 10398 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 900: /* static_attr: SCOPE  */
#line 885 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_ENUM_SCOPE, SA_SCOPE,	0); }
#line 10404 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 901: /* static_attr: DEST  */
#line 886 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_ENUM_RTD,   SA_DEST,	0); }
#line 10410 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 902: /* static_attr: IFNAME  */
#line 887 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_STRING,     SA_IFNAME,	0); }
#line 10416 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 903: /* static_attr: IFINDEX  */
#line 888 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_INT,        SA_IFINDEX,	1); }
#line 10422 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 904: /* static_attr: WEIGHT  */
#line 889 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_INT,        SA_WEIGHT,	0); }
#line 10428 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 905: /* static_attr: PREFERENCE  */
#line 890 "/home/kern/bird/bird/filter/config.Y"
              { (yyval.fsa) = f_new_static_attr(T_INT,	  SA_PREF,	0); }
#line 10434 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 906: /* static_attr: GW_MPLS  */
#line 891 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_INT,        SA_GW_MPLS,	0); }
#line 10440 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 907: /* static_attr: GW_MPLS_STACK  */
#line 892 "/home/kern/bird/bird/filter/config.Y"
                 { (yyval.fsa) = f_new_static_attr(T_CLIST, SA_GW_MPLS_STACK,	0); }
#line 10446 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 908: /* static_attr: ONLINK  */
#line 893 "/home/kern/bird/bird/filter/config.Y"
           { (yyval.fsa) = f_new_static_attr(T_BOOL,       SA_ONLINK,	0); }
#line 10452 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 909: /* $@6: %empty  */
#line 896 "/home/kern/bird/bird/filter/config.Y"
                          { f_method_call_start((yyvsp[-1].x)); }
#line 10458 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 910: /* term_dot_method: term '.' $@6 method_name_cont  */
#line 896 "/home/kern/bird/bird/filter/config.Y"
                                                                        { f_method_call_end(); (yyval.x) = (yyvsp[0].x); }
#line 10464 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 911: /* method_name_cont: CF_SYM_METHOD_BARE  */
#line 898 "/home/kern/bird/bird/filter/config.Y"
                      {
     (yyval.x) = f_dispatch_method((yyvsp[0].s), FM.object, NULL, 1);
   }
#line 10472 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 912: /* $@7: %empty  */
#line 901 "/home/kern/bird/bird/filter/config.Y"
                      {
     f_method_call_args();
   }
#line 10480 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 913: /* method_name_cont: CF_SYM_METHOD_ARGS $@7 '(' var_list ')'  */
#line 903 "/home/kern/bird/bird/filter/config.Y"
                      {
     (yyval.x) = f_dispatch_method((yyvsp[-4].s), FM.object, (yyvsp[-1].x), 1);
   }
#line 10488 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 914: /* method_name_cont: static_attr  */
#line 906 "/home/kern/bird/bird/filter/config.Y"
               {
     if (FM.object->type != T_ROUTE)
       cf_error("Getting a route attribute from %s, need a route", f_type_name(FM.object->type));
     (yyval.x) = f_new_inst(FI_RTA_GET, FM.object, (yyvsp[0].fsa));
   }
#line 10498 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 915: /* method_name_cont: dynamic_attr  */
#line 911 "/home/kern/bird/bird/filter/config.Y"
                {
     if (FM.object->type != T_ROUTE)
       cf_error("Getting a route attribute from %s, need a route", f_type_name(FM.object->type));
     (yyval.x) = f_new_inst(FI_EA_GET, FM.object, (yyvsp[0].fda));
   }
#line 10508 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 916: /* term: '(' term ')'  */
#line 919 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = (yyvsp[-1].x); }
#line 10514 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 917: /* term: term '+' term  */
#line 920 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_ADD, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10520 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 918: /* term: term '-' term  */
#line 921 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_SUBTRACT, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10526 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 919: /* term: term '*' term  */
#line 922 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_MULTIPLY, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10532 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 920: /* term: term '/' term  */
#line 923 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_DIVIDE, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10538 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 921: /* term: term AND term  */
#line 924 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_AND, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10544 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 922: /* term: term OR term  */
#line 925 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_OR, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10550 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 923: /* term: term '=' term  */
#line 926 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_EQ, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10556 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 924: /* term: term NEQ term  */
#line 927 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_NEQ, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10562 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 925: /* term: term '<' term  */
#line 928 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_LT, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10568 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 926: /* term: term LEQ term  */
#line 929 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_LTE, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10574 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 927: /* term: term '>' term  */
#line 930 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_LT, (yyvsp[0].x), (yyvsp[-2].x)); }
#line 10580 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 928: /* term: term GEQ term  */
#line 931 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_LTE, (yyvsp[0].x), (yyvsp[-2].x)); }
#line 10586 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 929: /* term: term '~' term  */
#line 932 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_MATCH, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10592 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 930: /* term: term NMA term  */
#line 933 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_NOT_MATCH, (yyvsp[-2].x), (yyvsp[0].x)); }
#line 10598 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 931: /* term: '!' term  */
#line 934 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_NOT, (yyvsp[0].x)); }
#line 10604 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 932: /* term: DEFINED '(' term ')'  */
#line 935 "/home/kern/bird/bird/filter/config.Y"
                        { (yyval.x) = f_new_inst(FI_DEFINED, (yyvsp[-1].x)); }
#line 10610 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 933: /* term: symbol_value  */
#line 937 "/home/kern/bird/bird/filter/config.Y"
                  { (yyval.x) = (yyvsp[0].x); }
#line 10616 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 934: /* term: constant  */
#line 938 "/home/kern/bird/bird/filter/config.Y"
            { (yyval.x) = (yyvsp[0].x); }
#line 10622 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 935: /* term: constructor  */
#line 939 "/home/kern/bird/bird/filter/config.Y"
               { (yyval.x) = (yyvsp[0].x); }
#line 10628 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 936: /* term: static_attr  */
#line 941 "/home/kern/bird/bird/filter/config.Y"
               { (yyval.x) = f_new_inst(FI_RTA_GET, f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_ROUTE, .val.rte = NULL }), (yyvsp[0].fsa)); }
#line 10634 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 937: /* term: dynamic_attr  */
#line 943 "/home/kern/bird/bird/filter/config.Y"
                { (yyval.x) = f_new_inst(FI_EA_GET, f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_ROUTE, .val.rte = NULL }), (yyvsp[0].fda)); }
#line 10640 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 939: /* term: '+' EMPTY '+'  */
#line 947 "/home/kern/bird/bird/filter/config.Y"
                 { (yyval.x) = f_new_inst(FI_CONSTANT, val_empty(T_PATH)); }
#line 10646 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 940: /* term: '-' EMPTY '-'  */
#line 948 "/home/kern/bird/bird/filter/config.Y"
                 { (yyval.x) = f_new_inst(FI_CONSTANT, val_empty(T_CLIST)); }
#line 10652 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 941: /* term: '-' '-' EMPTY '-' '-'  */
#line 949 "/home/kern/bird/bird/filter/config.Y"
                         { (yyval.x) = f_new_inst(FI_CONSTANT, val_empty(T_ECLIST)); }
#line 10658 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 942: /* term: '-' '-' '-' EMPTY '-' '-' '-'  */
#line 950 "/home/kern/bird/bird/filter/config.Y"
                                 { (yyval.x) = f_new_inst(FI_CONSTANT, val_empty(T_LCLIST)); }
#line 10664 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 943: /* term: PREPEND '(' term ',' term ')'  */
#line 952 "/home/kern/bird/bird/filter/config.Y"
                                 { (yyval.x) = f_dispatch_method_x("prepend", (yyvsp[-3].x)->type, (yyvsp[-3].x), (yyvsp[-1].x)); }
#line 10670 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 944: /* term: ADD '(' term ',' term ')'  */
#line 953 "/home/kern/bird/bird/filter/config.Y"
                             { (yyval.x) = f_dispatch_method_x("add", (yyvsp[-3].x)->type, (yyvsp[-3].x), (yyvsp[-1].x)); }
#line 10676 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 945: /* term: DELETE '(' term ',' term ')'  */
#line 954 "/home/kern/bird/bird/filter/config.Y"
                                { (yyval.x) = f_dispatch_method_x("delete", (yyvsp[-3].x)->type, (yyvsp[-3].x), (yyvsp[-1].x)); }
#line 10682 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 946: /* term: FILTER '(' term ',' term ')'  */
#line 955 "/home/kern/bird/bird/filter/config.Y"
                                { (yyval.x) = f_dispatch_method_x("filter", (yyvsp[-3].x)->type, (yyvsp[-3].x), (yyvsp[-1].x)); }
#line 10688 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 947: /* term: ROA_CHECK '(' rtable ')'  */
#line 957 "/home/kern/bird/bird/filter/config.Y"
                            { (yyval.x) = f_new_inst(FI_ROA_CHECK_IMPLICIT, (yyvsp[-1].r)); }
#line 10694 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 948: /* term: ROA_CHECK '(' rtable ',' term ',' term ')'  */
#line 958 "/home/kern/bird/bird/filter/config.Y"
                                              { (yyval.x) = f_new_inst(FI_ROA_CHECK_EXPLICIT, (yyvsp[-3].x), (yyvsp[-1].x), (yyvsp[-5].r)); }
#line 10700 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 949: /* term: ASPA_CHECK '(' rtable ',' term ',' term ')'  */
#line 959 "/home/kern/bird/bird/filter/config.Y"
                                               { (yyval.x) = f_new_inst(FI_ASPA_CHECK_EXPLICIT, (yyvsp[-3].x), (yyvsp[-1].x), (yyvsp[-5].r)); }
#line 10706 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 950: /* term: FORMAT '(' term ')'  */
#line 961 "/home/kern/bird/bird/filter/config.Y"
                       {  (yyval.x) = f_new_inst(FI_FORMAT, (yyvsp[-1].x)); }
#line 10712 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 953: /* term_bs: FROM_HEX '(' term ')'  */
#line 968 "/home/kern/bird/bird/filter/config.Y"
                         { (yyval.x) = f_new_inst(FI_FROM_HEX, (yyvsp[-1].x)); }
#line 10718 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 954: /* break_command: ACCEPT  */
#line 972 "/home/kern/bird/bird/filter/config.Y"
          { (yyval.fret) = F_ACCEPT; }
#line 10724 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 955: /* break_command: REJECT  */
#line 973 "/home/kern/bird/bird/filter/config.Y"
          { (yyval.fret) = F_REJECT; }
#line 10730 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 956: /* break_command: ERROR  */
#line 974 "/home/kern/bird/bird/filter/config.Y"
         { (yyval.fret) = F_ERROR; }
#line 10736 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 957: /* var: type symbol '=' term ';'  */
#line 978 "/home/kern/bird/bird/filter/config.Y"
                            {
     struct symbol *sym = cf_define_symbol(new_config, (yyvsp[-3].s), SYM_VARIABLE | (yyvsp[-4].i), offset, f_new_var(sym_->scope));
     (yyval.x) = f_new_inst(FI_VAR_INIT, (yyvsp[-1].x), sym);
   }
#line 10745 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 958: /* var: type symbol ';'  */
#line 982 "/home/kern/bird/bird/filter/config.Y"
                   {
     struct symbol *sym = cf_define_symbol(new_config, (yyvsp[-1].s), SYM_VARIABLE | (yyvsp[-2].i), offset, f_new_var(sym_->scope));
     (yyval.x) = f_new_inst(FI_VAR_INIT0, sym);
   }
#line 10754 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 959: /* for_var: type symbol  */
#line 989 "/home/kern/bird/bird/filter/config.Y"
               { (yyval.s) = cf_define_symbol(new_config, (yyvsp[0].s), SYM_VARIABLE | (yyvsp[-1].i), offset, f_new_var(sym_->scope)); }
#line 10760 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 960: /* for_var: CF_SYM_KNOWN  */
#line 990 "/home/kern/bird/bird/filter/config.Y"
                { cf_error("Use of a pre-defined variable in for loop is not allowed"); }
#line 10766 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 961: /* cmd: '{' cmds_scoped '}'  */
#line 994 "/home/kern/bird/bird/filter/config.Y"
                       {
     (yyval.x) = (yyvsp[-1].x);
   }
#line 10774 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 962: /* cmd: IF term THEN cmd  */
#line 997 "/home/kern/bird/bird/filter/config.Y"
                    {
     (yyval.x) = f_new_inst(FI_CONDITION, (yyvsp[-2].x), (yyvsp[0].x), NULL);
   }
#line 10782 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 963: /* cmd: IF term THEN cmd ELSE cmd  */
#line 1000 "/home/kern/bird/bird/filter/config.Y"
                             {
     (yyval.x) = f_new_inst(FI_CONDITION, (yyvsp[-4].x), (yyvsp[-2].x), (yyvsp[0].x));
   }
#line 10790 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 964: /* $@8: %empty  */
#line 1003 "/home/kern/bird/bird/filter/config.Y"
       {
     /* Reserve space for walk data on stack */
     cf_push_block_scope(new_config);
     new_config->current_scope->slots += 2;
   }
#line 10800 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 965: /* $@9: %empty  */
#line 1009 "/home/kern/bird/bird/filter/config.Y"
   { this_for_scope = new_config->current_scope; new_config->current_scope = this_for_scope->next; }
#line 10806 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 966: /* $@10: %empty  */
#line 1011 "/home/kern/bird/bird/filter/config.Y"
   { new_config->current_scope = this_for_scope; this_for_scope = NULL; }
#line 10812 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 967: /* cmd: FOR $@8 for_var IN $@9 term $@10 DO cmd  */
#line 1012 "/home/kern/bird/bird/filter/config.Y"
          {
     cf_pop_block_scope(new_config);
     (yyval.x) = f_for_cycle((yyvsp[-6].s), (yyvsp[-3].x), (yyvsp[0].x));
   }
#line 10821 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 968: /* cmd: symbol_known '=' term ';'  */
#line 1016 "/home/kern/bird/bird/filter/config.Y"
                             {
     switch ((yyvsp[-3].s)->class) {
       case SYM_VARIABLE_RANGE:
	 (yyval.x) = f_new_inst(FI_VAR_SET, (yyvsp[-1].x), (yyvsp[-3].s));
	 break;
       case SYM_ATTRIBUTE:
	 (yyval.x) = f_new_inst(FI_EA_SET, (yyvsp[-1].x), *(yyvsp[-3].s)->attribute);
	 break;
       default:
	 cf_error("Can't assign to symbol %s", (yyvsp[-3].s)->name);
     }
   }
#line 10838 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 969: /* cmd: RETURN term ';'  */
#line 1028 "/home/kern/bird/bird/filter/config.Y"
                   {
     DBG( "Ook, we'll return the value\n" );
     if (!this_function)
       cf_error("Can't return from a non-function, use accept or reject instead.");
     if (this_function->function->return_type == T_VOID)
     {
       if ((yyvsp[-1].x)->type != T_VOID)
	 cf_warn("Inferring function %s return type from its return value: %s", this_function->name, f_type_name((yyvsp[-1].x)->type));
       ((struct f_line *) this_function->function)->return_type = (yyvsp[-1].x)->type;
     }
     else if (this_function->function->return_type != (yyvsp[-1].x)->type)
       cf_error("Can't return type %s from function %s, expected %s",
		f_type_name((yyvsp[-1].x)->type), this_function->name, f_type_name(this_function->function->return_type));

     (yyval.x) = f_new_inst(FI_RETURN, (yyvsp[-1].x));
   }
#line 10859 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 970: /* cmd: dynamic_attr '=' term ';'  */
#line 1044 "/home/kern/bird/bird/filter/config.Y"
                             {
     (yyval.x) = f_new_inst(FI_EA_SET, (yyvsp[-1].x), (yyvsp[-3].fda));
   }
#line 10867 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 971: /* cmd: static_attr '=' term ';'  */
#line 1047 "/home/kern/bird/bird/filter/config.Y"
                            {
     if ((yyvsp[-3].fsa).readonly)
       cf_error( "This static attribute is read-only.");
     (yyval.x) = f_new_inst(FI_RTA_SET, (yyvsp[-1].x), (yyvsp[-3].fsa));
   }
#line 10877 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 972: /* cmd: UNSET '(' dynamic_attr ')' ';'  */
#line 1052 "/home/kern/bird/bird/filter/config.Y"
                                  {
     (yyval.x) = f_new_inst(FI_EA_UNSET, (yyvsp[-2].fda));
   }
#line 10885 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 973: /* cmd: UNSET '(' symbol_known ')' ';'  */
#line 1055 "/home/kern/bird/bird/filter/config.Y"
                                  {
     switch ((yyvsp[-2].s)->class) {
       case SYM_ATTRIBUTE:
	 (yyval.x) = f_new_inst(FI_EA_UNSET, *(yyvsp[-2].s)->attribute);
	 break;
       default:
	 cf_error("Can't unset symbol %s", (yyvsp[-2].s)->name);
     }
 }
#line 10899 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 974: /* cmd: break_command var_list_r ';'  */
#line 1064 "/home/kern/bird/bird/filter/config.Y"
                                {
    (yyval.x) = f_print((yyvsp[-1].x), !!(yyvsp[-1].x), (yyvsp[-2].fret));
   }
#line 10907 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 975: /* cmd: PRINT var_list_r ';'  */
#line 1067 "/home/kern/bird/bird/filter/config.Y"
                        {
    (yyval.x) = f_print((yyvsp[-1].x), 1, F_NOP);
   }
#line 10915 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 976: /* cmd: PRINTN var_list_r ';'  */
#line 1070 "/home/kern/bird/bird/filter/config.Y"
                         {
    (yyval.x) = f_print((yyvsp[-1].x), 0, F_NOP);
   }
#line 10923 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 977: /* cmd: function_call ';'  */
#line 1073 "/home/kern/bird/bird/filter/config.Y"
                     { (yyval.x) = f_new_inst(FI_DROP_RESULT, (yyvsp[-1].x)); }
#line 10929 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 978: /* cmd: CASE term '{' switch_body '}'  */
#line 1074 "/home/kern/bird/bird/filter/config.Y"
                                 {
      (yyval.x) = f_new_inst(FI_SWITCH, (yyvsp[-3].x), (yyvsp[-1].e));
   }
#line 10937 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 979: /* $@11: %empty  */
#line 1077 "/home/kern/bird/bird/filter/config.Y"
              {
     f_method_call_start(f_lval_getter(&(yyvsp[-1].flv)));
   }
#line 10945 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 980: /* cmd: lvalue '.' $@11 method_name_cont ';'  */
#line 1079 "/home/kern/bird/bird/filter/config.Y"
                          {
     f_method_call_end();
     (yyval.x) = f_lval_setter(&(yyvsp[-4].flv), (yyvsp[-1].x));
   }
#line 10954 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 981: /* cmd: BT_ASSERT '(' get_cf_position term get_cf_position ')' ';'  */
#line 1083 "/home/kern/bird/bird/filter/config.Y"
                                                              { (yyval.x) = assert_done((yyvsp[-3].x), (yyvsp[-4].t) + 1, (yyvsp[-2].t) - 1); }
#line 10960 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 982: /* cmd: BT_CHECK_ASSIGN '(' get_cf_position lvalue get_cf_position ',' term ')' ';'  */
#line 1084 "/home/kern/bird/bird/filter/config.Y"
                                                                               { (yyval.x) = assert_assign(&(yyvsp[-5].flv), (yyvsp[-2].x), (yyvsp[-6].t) + 1, (yyvsp[-4].t) - 1); }
#line 10966 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 983: /* get_cf_position: %empty  */
#line 1088 "/home/kern/bird/bird/filter/config.Y"
{
  (yyval.t) = cf_text;
}
#line 10974 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 984: /* lvalue: CF_SYM_KNOWN  */
#line 1093 "/home/kern/bird/bird/filter/config.Y"
                {
     switch ((yyvsp[0].s)->class)
     {
       case SYM_VARIABLE_RANGE:
	 (yyval.flv) = (struct f_lval) { .type = F_LVAL_VARIABLE, .sym = (yyvsp[0].s), .rte = f_const_empty(T_ROUTE) };
         break;
       case SYM_ATTRIBUTE:
         (yyval.flv) = (struct f_lval) { .type = F_LVAL_EA, .da = *((yyvsp[0].s)->attribute), .rte = f_const_empty(T_ROUTE) };
	 break;
       default:
	 cf_error("Variable name or custom attribute name required");
     }
   }
#line 10992 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 985: /* lvalue: static_attr  */
#line 1106 "/home/kern/bird/bird/filter/config.Y"
               { (yyval.flv) = (struct f_lval) { .type = F_LVAL_SA, .sa = (yyvsp[0].fsa), .rte = f_const_empty(T_ROUTE) }; }
#line 10998 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 986: /* lvalue: dynamic_attr  */
#line 1107 "/home/kern/bird/bird/filter/config.Y"
                { (yyval.flv) = (struct f_lval) { .type = F_LVAL_EA, .da = (yyvsp[0].fda), .rte = f_const_empty(T_ROUTE) }; }
#line 11004 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 988: /* rtrid: ROUTER ID idval ';'  */
#line 169 "/home/kern/bird/bird/nest/config.Y"
                       { new_config->router_id = (yyvsp[-1].i32); }
#line 11010 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 989: /* rtrid: ROUTER ID FROM iface_patt ';'  */
#line 170 "/home/kern/bird/bird/nest/config.Y"
                                 { new_config->router_id_from = this_ipatt; }
#line 11016 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 991: /* hostname_override: HOSTNAME text ';'  */
#line 175 "/home/kern/bird/bird/nest/config.Y"
                                     { new_config->hostname = (yyvsp[-1].t); }
#line 11022 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 993: /* gr_opts: GRACEFUL RESTART WAIT expr ';'  */
#line 179 "/home/kern/bird/bird/nest/config.Y"
                                        { new_config->gr_wait = (yyvsp[-1].i); }
#line 11028 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 994: /* net_type_base: IPV4  */
#line 185 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.i) = NET_IP4; }
#line 11034 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 995: /* net_type_base: IPV6  */
#line 186 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.i) = NET_IP6; }
#line 11040 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 996: /* net_type_base: IPV6 SADR  */
#line 187 "/home/kern/bird/bird/nest/config.Y"
             { (yyval.i) = NET_IP6_SADR; }
#line 11046 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 997: /* net_type_base: VPN4  */
#line 188 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.i) = NET_VPN4; }
#line 11052 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 998: /* net_type_base: VPN6  */
#line 189 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.i) = NET_VPN6; }
#line 11058 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 999: /* net_type_base: ROA4  */
#line 190 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.i) = NET_ROA4; }
#line 11064 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1000: /* net_type_base: ROA6  */
#line 191 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.i) = NET_ROA6; }
#line 11070 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1001: /* net_type_base: FLOW4  */
#line 192 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.i) = NET_FLOW4; }
#line 11076 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1002: /* net_type_base: FLOW6  */
#line 193 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.i) = NET_FLOW6; }
#line 11082 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1003: /* net_type_base: ASPA  */
#line 194 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.i) = NET_ASPA; }
#line 11088 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1005: /* net_type: MPLS  */
#line 199 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.i) = NET_MPLS; }
#line 11094 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1008: /* table_start: net_type TABLE symbol  */
#line 209 "/home/kern/bird/bird/nest/config.Y"
                                   {
   this_table = rt_new_table((yyvsp[0].s), (yyvsp[-2].i));
   }
#line 11102 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1010: /* table_sorted: SORTED  */
#line 216 "/home/kern/bird/bird/nest/config.Y"
          { this_table->sorted = 1; }
#line 11108 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1011: /* table_opt: SORTED bool  */
#line 220 "/home/kern/bird/bird/nest/config.Y"
               { this_table->sorted = (yyvsp[0].i); }
#line 11114 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1012: /* table_opt: DEBUG debug_mask  */
#line 221 "/home/kern/bird/bird/nest/config.Y"
                    { this_table->debug = (yyvsp[0].i); }
#line 11120 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1013: /* table_opt: TRIE bool  */
#line 222 "/home/kern/bird/bird/nest/config.Y"
             {
     if (!net_val_match(this_table->addr_type, NB_IP | NB_VPN | NB_ROA | NB_IP6_SADR))
       cf_error("Trie option not supported for %s table", net_label[this_table->addr_type]);
     this_table->trie_used = (yyvsp[0].i);
   }
#line 11130 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1014: /* table_opt: MIN SETTLE TIME expr_us  */
#line 227 "/home/kern/bird/bird/nest/config.Y"
                           { this_table->min_settle_time = (yyvsp[0].time); }
#line 11136 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1015: /* table_opt: MAX SETTLE TIME expr_us  */
#line 228 "/home/kern/bird/bird/nest/config.Y"
                           { this_table->max_settle_time = (yyvsp[0].time); }
#line 11142 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1016: /* table_opt: GC THRESHOLD expr  */
#line 229 "/home/kern/bird/bird/nest/config.Y"
                     { this_table->gc_threshold = (yyvsp[0].i); }
#line 11148 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1017: /* table_opt: GC PERIOD expr_us  */
#line 230 "/home/kern/bird/bird/nest/config.Y"
                     { this_table->gc_period = (uint) (yyvsp[0].time); if ((yyvsp[0].time) > 3600 S_) cf_error("GC period must be at most 3600 s"); }
#line 11154 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1022: /* conf: proto  */
#line 246 "/home/kern/bird/bird/nest/config.Y"
            { proto_postconfig(); }
#line 11160 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1023: /* proto_start: PROTOCOL  */
#line 249 "/home/kern/bird/bird/nest/config.Y"
            { (yyval.i) = SYM_PROTO; }
#line 11166 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1024: /* proto_start: TEMPLATE  */
#line 250 "/home/kern/bird/bird/nest/config.Y"
            { (yyval.i) = SYM_TEMPLATE; }
#line 11172 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1025: /* proto_name: %empty  */
#line 254 "/home/kern/bird/bird/nest/config.Y"
               {
     struct symbol *s = cf_default_name(new_config, this_proto->protocol->template, &this_proto->protocol->name_counter);
     s->class = this_proto->class;
     s->proto = this_proto;
     this_proto->name = s->name;
     }
#line 11183 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1026: /* proto_name: symbol  */
#line 260 "/home/kern/bird/bird/nest/config.Y"
          {
     cf_define_symbol(new_config, (yyvsp[0].s), this_proto->class, proto, this_proto);
     this_proto->name = (yyvsp[0].s)->name;
   }
#line 11192 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1027: /* proto_name: FROM CF_SYM_KNOWN  */
#line 264 "/home/kern/bird/bird/nest/config.Y"
                     {
     if (((yyvsp[0].s)->class != SYM_TEMPLATE) && ((yyvsp[0].s)->class != SYM_PROTO)) cf_error("Template or protocol name expected");

     struct symbol *s = cf_default_name(new_config, this_proto->protocol->template, &this_proto->protocol->name_counter);
     s->class = this_proto->class;
     s->proto = this_proto;
     this_proto->name = s->name;

     proto_copy_config(this_proto, (yyvsp[0].s)->proto);
   }
#line 11207 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1028: /* proto_name: symbol FROM CF_SYM_KNOWN  */
#line 274 "/home/kern/bird/bird/nest/config.Y"
                            {
     if (((yyvsp[0].s)->class != SYM_TEMPLATE) && ((yyvsp[0].s)->class != SYM_PROTO)) cf_error("Template or protocol name expected");

     cf_define_symbol(new_config, (yyvsp[-2].s), this_proto->class, proto, this_proto);
     this_proto->name = (yyvsp[-2].s)->name;

     proto_copy_config(this_proto, (yyvsp[0].s)->proto);
   }
#line 11220 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1030: /* proto_item: DISABLED bool  */
#line 286 "/home/kern/bird/bird/nest/config.Y"
                 { this_proto->disabled = (yyvsp[0].i); }
#line 11226 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1031: /* proto_item: DEBUG debug_mask  */
#line 287 "/home/kern/bird/bird/nest/config.Y"
                    { this_proto->debug = (yyvsp[0].i); }
#line 11232 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1032: /* proto_item: MRTDUMP mrtdump_mask  */
#line 288 "/home/kern/bird/bird/nest/config.Y"
                        { this_proto->mrtdump = (yyvsp[0].i); }
#line 11238 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1033: /* proto_item: ROUTER ID idval  */
#line 289 "/home/kern/bird/bird/nest/config.Y"
                   { this_proto->router_id = (yyvsp[0].i32); }
#line 11244 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1034: /* proto_item: HOSTNAME text  */
#line 290 "/home/kern/bird/bird/nest/config.Y"
                 { this_proto->hostname = (yyvsp[0].t); }
#line 11250 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1035: /* proto_item: DESCRIPTION text  */
#line 291 "/home/kern/bird/bird/nest/config.Y"
                    { this_proto->dsc = (yyvsp[0].t); }
#line 11256 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1036: /* proto_item: VRF text  */
#line 292 "/home/kern/bird/bird/nest/config.Y"
            { this_proto->vrf = if_get_by_name((yyvsp[0].t)); this_proto->vrf_set = 1; }
#line 11262 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1037: /* proto_item: VRF DEFAULT  */
#line 293 "/home/kern/bird/bird/nest/config.Y"
               { this_proto->vrf = NULL; this_proto->vrf_set = 1; }
#line 11268 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1038: /* channel_start: net_type_base  */
#line 298 "/home/kern/bird/bird/nest/config.Y"
{
  (yyval.cc) = this_channel = channel_config_get(NULL, net_label[(yyvsp[0].i)], (yyvsp[0].i), this_proto);
}
#line 11276 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1039: /* channel_item_: TABLE rtable  */
#line 303 "/home/kern/bird/bird/nest/config.Y"
                {
     if (this_channel->net_type && ((yyvsp[0].r)->addr_type != this_channel->net_type))
       cf_error("Incompatible table type");
     this_channel->table = (yyvsp[0].r);
   }
#line 11286 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1040: /* channel_item_: IMPORT imexport  */
#line 308 "/home/kern/bird/bird/nest/config.Y"
                   { this_channel->in_filter = (yyvsp[0].f); }
#line 11292 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1041: /* channel_item_: EXPORT imexport  */
#line 309 "/home/kern/bird/bird/nest/config.Y"
                   { this_channel->out_filter = (yyvsp[0].f); }
#line 11298 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1042: /* channel_item_: RECEIVE LIMIT limit_spec  */
#line 310 "/home/kern/bird/bird/nest/config.Y"
                            { this_channel->rx_limit = (yyvsp[0].cl); }
#line 11304 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1043: /* channel_item_: IMPORT LIMIT limit_spec  */
#line 311 "/home/kern/bird/bird/nest/config.Y"
                           { this_channel->in_limit = (yyvsp[0].cl); }
#line 11310 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1044: /* channel_item_: EXPORT LIMIT limit_spec  */
#line 312 "/home/kern/bird/bird/nest/config.Y"
                           { this_channel->out_limit = (yyvsp[0].cl); }
#line 11316 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1045: /* channel_item_: PREFERENCE expr  */
#line 313 "/home/kern/bird/bird/nest/config.Y"
                   { this_channel->preference = (yyvsp[0].i); check_u16((yyvsp[0].i)); }
#line 11322 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1046: /* channel_item_: IMPORT KEEP FILTERED bool  */
#line 314 "/home/kern/bird/bird/nest/config.Y"
                             { this_channel->in_keep_filtered = (yyvsp[0].i); }
#line 11328 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1047: /* channel_item_: RPKI RELOAD bool  */
#line 315 "/home/kern/bird/bird/nest/config.Y"
                    { this_channel->rpki_reload = (yyvsp[0].i); }
#line 11334 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1049: /* channel_item: DEBUG debug_mask  */
#line 321 "/home/kern/bird/bird/nest/config.Y"
                    { this_channel->debug = (yyvsp[0].i); }
#line 11340 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1054: /* channel_end: %empty  */
#line 335 "/home/kern/bird/bird/nest/config.Y"
{
  if (!this_channel->table)
    cf_error("Routing table not specified");

  this_channel = NULL;
}
#line 11351 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1056: /* rtable: CF_SYM_KNOWN  */
#line 345 "/home/kern/bird/bird/nest/config.Y"
                     { cf_assert_symbol((yyvsp[0].s), SYM_TABLE); (yyval.r) = (yyvsp[0].s)->table; }
#line 11357 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1057: /* imexport: FILTER filter  */
#line 348 "/home/kern/bird/bird/nest/config.Y"
                 { (yyval.f) = (yyvsp[0].f); }
#line 11363 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1059: /* imexport: ALL  */
#line 350 "/home/kern/bird/bird/nest/config.Y"
       { (yyval.f) = FILTER_ACCEPT; }
#line 11369 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1060: /* imexport: NONE  */
#line 351 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.f) = FILTER_REJECT; }
#line 11375 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1061: /* limit_action: %empty  */
#line 355 "/home/kern/bird/bird/nest/config.Y"
                 { (yyval.i) = PLA_DISABLE; }
#line 11381 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1062: /* limit_action: ACTION WARN  */
#line 356 "/home/kern/bird/bird/nest/config.Y"
               { (yyval.i) = PLA_WARN; }
#line 11387 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1063: /* limit_action: ACTION BLOCK  */
#line 357 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = PLA_BLOCK; }
#line 11393 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1064: /* limit_action: ACTION RESTART  */
#line 358 "/home/kern/bird/bird/nest/config.Y"
                  { (yyval.i) = PLA_RESTART; }
#line 11399 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1065: /* limit_action: ACTION DISABLE  */
#line 359 "/home/kern/bird/bird/nest/config.Y"
                  { (yyval.i) = PLA_DISABLE; }
#line 11405 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1066: /* limit_spec: expr limit_action  */
#line 363 "/home/kern/bird/bird/nest/config.Y"
                     { (yyval.cl) = (struct channel_limit){ .limit = (yyvsp[-1].i), (yyval.cl).action = (yyvsp[0].i) }; }
#line 11411 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1067: /* limit_spec: OFF  */
#line 364 "/home/kern/bird/bird/nest/config.Y"
       { (yyval.cl) = (struct channel_limit){}; }
#line 11417 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1069: /* debug_default: DEBUG PROTOCOLS debug_mask  */
#line 371 "/home/kern/bird/bird/nest/config.Y"
                              { new_config->proto_default_debug = (yyvsp[0].i); }
#line 11423 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1070: /* debug_default: DEBUG CHANNELS debug_mask  */
#line 372 "/home/kern/bird/bird/nest/config.Y"
                             { new_config->channel_default_debug = (yyvsp[0].i); }
#line 11429 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1071: /* debug_default: DEBUG TABLES debug_mask  */
#line 373 "/home/kern/bird/bird/nest/config.Y"
                           { new_config->table_default_debug = (yyvsp[0].i); }
#line 11435 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1072: /* debug_default: DEBUG COMMANDS expr  */
#line 374 "/home/kern/bird/bird/nest/config.Y"
                       { new_config->cli_debug = (yyvsp[0].i); }
#line 11441 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1074: /* timeformat_base: TIMEFORMAT timeformat_which timeformat_spec ';'  */
#line 382 "/home/kern/bird/bird/nest/config.Y"
                                                   { *(yyvsp[-2].tfp) = (yyvsp[-1].tf); }
#line 11447 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1075: /* timeformat_which: ROUTE  */
#line 386 "/home/kern/bird/bird/nest/config.Y"
         { (yyval.tfp) = &new_config->tf_route; }
#line 11453 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1076: /* timeformat_which: PROTOCOL  */
#line 387 "/home/kern/bird/bird/nest/config.Y"
            { (yyval.tfp) = &new_config->tf_proto; }
#line 11459 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1077: /* timeformat_which: BASE  */
#line 388 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.tfp) = &new_config->tf_base; }
#line 11465 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1078: /* timeformat_which: LOG  */
#line 389 "/home/kern/bird/bird/nest/config.Y"
       { (yyval.tfp) = &new_config->tf_log; }
#line 11471 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1079: /* timeformat_spec: text  */
#line 393 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.tf) = (struct timeformat){(yyvsp[0].t), NULL, 0}; }
#line 11477 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1080: /* timeformat_spec: text expr text  */
#line 394 "/home/kern/bird/bird/nest/config.Y"
                  { (yyval.tf) = (struct timeformat){(yyvsp[-2].t), (yyvsp[0].t), (s64) (yyvsp[-1].i) S_}; }
#line 11483 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1081: /* timeformat_spec: ISO SHORT  */
#line 395 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.tf) = TM_ISO_SHORT_S; }
#line 11489 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1082: /* timeformat_spec: ISO SHORT MS  */
#line 396 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.tf) = TM_ISO_SHORT_MS; }
#line 11495 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1083: /* timeformat_spec: ISO SHORT US  */
#line 397 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.tf) = TM_ISO_SHORT_US; }
#line 11501 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1084: /* timeformat_spec: ISO LONG  */
#line 398 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.tf) = TM_ISO_LONG_S; }
#line 11507 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1085: /* timeformat_spec: ISO LONG MS  */
#line 399 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.tf) = TM_ISO_LONG_MS; }
#line 11513 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1086: /* timeformat_spec: ISO LONG US  */
#line 400 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.tf) = TM_ISO_LONG_US; }
#line 11519 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1087: /* iface_patt_node_init: %empty  */
#line 407 "/home/kern/bird/bird/nest/config.Y"
               {
     struct iface_patt_node *ipn = cfg_allocz(sizeof(struct iface_patt_node));
     add_tail(&this_ipatt->ipn_list, NODE ipn);
     this_ipn = ipn;
   }
#line 11529 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1088: /* iface_patt_node_body: TEXT  */
#line 415 "/home/kern/bird/bird/nest/config.Y"
        { this_ipn->pattern = (yyvsp[0].t); }
#line 11535 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1089: /* iface_patt_node_body: net_ip_  */
#line 416 "/home/kern/bird/bird/nest/config.Y"
           { this_ipn->prefix = (yyvsp[0].net); }
#line 11541 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1090: /* iface_patt_node_body: IP4  */
#line 417 "/home/kern/bird/bird/nest/config.Y"
       { net_fill_ip4(&(this_ipn->prefix), (yyvsp[0].ip4), IP4_MAX_PREFIX_LENGTH); }
#line 11547 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1091: /* iface_patt_node_body: IP6  */
#line 418 "/home/kern/bird/bird/nest/config.Y"
       { net_fill_ip6(&(this_ipn->prefix), (yyvsp[0].ip6), IP6_MAX_PREFIX_LENGTH); }
#line 11553 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1092: /* iface_patt_node_body: conf_expr  */
#line 419 "/home/kern/bird/bird/nest/config.Y"
             {
     if ((yyvsp[0].v).type == T_STRING)
       this_ipn->pattern = (yyvsp[0].v).val.s;
     else if ((yyvsp[0].v).type == T_IP)
       net_fill_ip_host(&(this_ipn->prefix), (yyvsp[0].v).val.ip);
     else if (((yyvsp[0].v).type == T_NET) && net_is_ip((yyvsp[0].v).val.net))
       this_ipn->prefix = * (yyvsp[0].v).val.net;
     else
       cf_error("String or IP address/prefix expected");
 }
#line 11568 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1093: /* iface_patt_node_body: text net_or_ipa  */
#line 429 "/home/kern/bird/bird/nest/config.Y"
                   { this_ipn->pattern = (yyvsp[-1].t); this_ipn->prefix = (yyvsp[0].net); }
#line 11574 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1094: /* iface_negate: %empty  */
#line 433 "/home/kern/bird/bird/nest/config.Y"
       { this_ipn->positive = 1; }
#line 11580 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1095: /* iface_negate: '-'  */
#line 434 "/home/kern/bird/bird/nest/config.Y"
       { this_ipn->positive = 0; }
#line 11586 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1099: /* iface_patt_list_nopx: iface_patt_list  */
#line 448 "/home/kern/bird/bird/nest/config.Y"
                                      { iface_patt_check(); }
#line 11592 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1100: /* iface_patt_init: %empty  */
#line 450 "/home/kern/bird/bird/nest/config.Y"
                 {
   /* Generic this_ipatt init */
   this_ipatt = cfg_allocz(sizeof(struct iface_patt));
   init_list(&this_ipatt->ipn_list);
 }
#line 11602 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1102: /* tos: CLASS expr  */
#line 462 "/home/kern/bird/bird/nest/config.Y"
              { (yyval.i) = (yyvsp[0].i) & 0xfc;        if ((yyvsp[0].i) > 255) cf_error("TX class must be in range 0-255"); }
#line 11608 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1103: /* tos: DSCP expr  */
#line 463 "/home/kern/bird/bird/nest/config.Y"
              { (yyval.i) = ((yyvsp[0].i) & 0x3f) << 2; if ((yyvsp[0].i) > 63)  cf_error("TX DSCP must be in range 0-63"); }
#line 11614 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1105: /* dev_proto_start: proto_start DIRECT  */
#line 470 "/home/kern/bird/bird/nest/config.Y"
                                    {
     this_proto = proto_config_new(&proto_device, (yyvsp[-1].i));
     init_list(&DIRECT_CFG->iface_list);
   }
#line 11623 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1110: /* dev_proto: dev_proto CHECK LINK bool ';'  */
#line 481 "/home/kern/bird/bird/nest/config.Y"
                                 { DIRECT_CFG->check_link = (yyvsp[-1].i); }
#line 11629 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1111: /* dev_iface_init: %empty  */
#line 485 "/home/kern/bird/bird/nest/config.Y"
               {
     this_ipatt = cfg_allocz(sizeof(struct iface_patt));
     add_tail(&DIRECT_CFG->iface_list, NODE this_ipatt);
     init_list(&this_ipatt->ipn_list);
   }
#line 11639 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1113: /* debug_mask: ALL  */
#line 499 "/home/kern/bird/bird/nest/config.Y"
       { (yyval.i) = ~0; }
#line 11645 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1114: /* debug_mask: OFF  */
#line 500 "/home/kern/bird/bird/nest/config.Y"
       { (yyval.i) = 0; }
#line 11651 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1115: /* debug_mask: '{' debug_list '}'  */
#line 501 "/home/kern/bird/bird/nest/config.Y"
                      { (yyval.i) = (yyvsp[-1].i); }
#line 11657 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1117: /* debug_list: debug_list ',' debug_flag  */
#line 506 "/home/kern/bird/bird/nest/config.Y"
                             { (yyval.i) = (yyvsp[-2].i) | (yyvsp[0].i); }
#line 11663 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1118: /* debug_flag: STATES  */
#line 510 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = D_STATES; }
#line 11669 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1119: /* debug_flag: ROUTES  */
#line 511 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = D_ROUTES; }
#line 11675 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1120: /* debug_flag: FILTERS  */
#line 512 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = D_FILTERS; }
#line 11681 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1121: /* debug_flag: INTERFACES  */
#line 513 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = D_IFACES; }
#line 11687 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1122: /* debug_flag: EVENTS  */
#line 514 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = D_EVENTS; }
#line 11693 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1123: /* debug_flag: PACKETS  */
#line 515 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = D_PACKETS; }
#line 11699 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1124: /* mrtdump_mask: ALL  */
#line 521 "/home/kern/bird/bird/nest/config.Y"
       { (yyval.i) = ~0; }
#line 11705 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1125: /* mrtdump_mask: OFF  */
#line 522 "/home/kern/bird/bird/nest/config.Y"
       { (yyval.i) = 0; }
#line 11711 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1126: /* mrtdump_mask: '{' mrtdump_list '}'  */
#line 523 "/home/kern/bird/bird/nest/config.Y"
                        { (yyval.i) = (yyvsp[-1].i); }
#line 11717 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1128: /* mrtdump_list: mrtdump_list ',' mrtdump_flag  */
#line 528 "/home/kern/bird/bird/nest/config.Y"
                                 { (yyval.i) = (yyvsp[-2].i) | (yyvsp[0].i); }
#line 11723 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1129: /* mrtdump_flag: STATES  */
#line 532 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = MD_STATES; }
#line 11729 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1130: /* mrtdump_flag: MESSAGES  */
#line 533 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = MD_MESSAGES; }
#line 11735 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1140: /* password_item_begin: pass_key bytestring_or_text  */
#line 560 "/home/kern/bird/bird/nest/config.Y"
{
  init_password_list();
  if ((yyvsp[0].v).type == T_BYTESTRING)
    init_password((yyvsp[0].v).val.bs->data, (yyvsp[0].v).val.bs->length, password_id++);
  else if ((yyvsp[0].v).type == T_STRING)
    init_password((yyvsp[0].v).val.s, strlen((yyvsp[0].v).val.s), password_id++);
  else bug("Bad bytestring_or_text");
}
#line 11748 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1141: /* password_item_params: %empty  */
#line 570 "/home/kern/bird/bird/nest/config.Y"
               { }
#line 11754 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1142: /* password_item_params: GENERATE FROM time ';' password_item_params  */
#line 571 "/home/kern/bird/bird/nest/config.Y"
                                               { this_p_item->genfrom = (yyvsp[-2].time); }
#line 11760 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1143: /* password_item_params: GENERATE TO time ';' password_item_params  */
#line 572 "/home/kern/bird/bird/nest/config.Y"
                                             { this_p_item->gento = (yyvsp[-2].time); }
#line 11766 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1144: /* password_item_params: ACCEPT FROM time ';' password_item_params  */
#line 573 "/home/kern/bird/bird/nest/config.Y"
                                             { this_p_item->accfrom = (yyvsp[-2].time); }
#line 11772 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1145: /* password_item_params: ACCEPT TO time ';' password_item_params  */
#line 574 "/home/kern/bird/bird/nest/config.Y"
                                           { this_p_item->accto = (yyvsp[-2].time); }
#line 11778 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1146: /* password_item_params: FROM time ';' password_item_params  */
#line 575 "/home/kern/bird/bird/nest/config.Y"
                                      { this_p_item->genfrom = this_p_item->accfrom = (yyvsp[-2].time); }
#line 11784 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1147: /* password_item_params: TO time ';' password_item_params  */
#line 576 "/home/kern/bird/bird/nest/config.Y"
                                    { this_p_item->gento = this_p_item->accto = (yyvsp[-2].time); }
#line 11790 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1148: /* password_item_params: ID expr ';' password_item_params  */
#line 577 "/home/kern/bird/bird/nest/config.Y"
                                    { this_p_item->id = (yyvsp[-2].i); if ((yyvsp[-2].i) > 255) cf_error("Password ID must be in range 0-255"); }
#line 11796 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1149: /* password_item_params: ALGORITHM password_algorithm ';' password_item_params  */
#line 578 "/home/kern/bird/bird/nest/config.Y"
                                                         { this_p_item->alg = (yyvsp[-2].i); }
#line 11802 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1150: /* password_algorithm: KEYED MD5  */
#line 582 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_MD5; }
#line 11808 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1151: /* password_algorithm: KEYED SHA1  */
#line 583 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_SHA1; }
#line 11814 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1152: /* password_algorithm: KEYED SHA256  */
#line 584 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_SHA256; }
#line 11820 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1153: /* password_algorithm: KEYED SHA384  */
#line 585 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_SHA384; }
#line 11826 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1154: /* password_algorithm: KEYED SHA512  */
#line 586 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_SHA512; }
#line 11832 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1155: /* password_algorithm: HMAC MD5  */
#line 587 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_HMAC_MD5; }
#line 11838 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1156: /* password_algorithm: HMAC SHA1  */
#line 588 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_HMAC_SHA1; }
#line 11844 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1157: /* password_algorithm: HMAC SHA256  */
#line 589 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_HMAC_SHA256; }
#line 11850 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1158: /* password_algorithm: HMAC SHA384  */
#line 590 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_HMAC_SHA384; }
#line 11856 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1159: /* password_algorithm: HMAC SHA512  */
#line 591 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_HMAC_SHA512; }
#line 11862 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1160: /* password_algorithm: BLAKE2S128  */
#line 592 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_BLAKE2S_128; }
#line 11868 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1161: /* password_algorithm: BLAKE2S256  */
#line 593 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_BLAKE2S_256; }
#line 11874 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1162: /* password_algorithm: BLAKE2B256  */
#line 594 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_BLAKE2B_256; }
#line 11880 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1163: /* password_algorithm: BLAKE2B512  */
#line 595 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = ALG_BLAKE2B_512; }
#line 11886 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1164: /* password_item_end: %empty  */
#line 599 "/home/kern/bird/bird/nest/config.Y"
{
  password_validate_length(this_p_item);
}
#line 11894 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1167: /* cmd_SHOW_STATUS: SHOW STATUS END  */
#line 612 "/home/kern/bird/bird/nest/config.Y"
{ cmd_show_status(); }
#line 11900 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1169: /* cmd_SHOW_MEMORY: SHOW MEMORY END  */
#line 615 "/home/kern/bird/bird/nest/config.Y"
{ cmd_show_memory(); }
#line 11906 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1171: /* cmd_SHOW_PROTOCOLS: SHOW PROTOCOLS proto_patt2 END  */
#line 618 "/home/kern/bird/bird/nest/config.Y"
{ proto_apply_cmd((yyvsp[-1].ps), proto_cmd_show, 0, 0); }
#line 11912 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1173: /* cmd_SHOW_PROTOCOLS_ALL: SHOW PROTOCOLS ALL proto_patt2 END  */
#line 621 "/home/kern/bird/bird/nest/config.Y"
{ proto_apply_cmd((yyvsp[-1].ps), proto_cmd_show, 0, 1); }
#line 11918 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1174: /* optproto: CF_SYM_KNOWN  */
#line 624 "/home/kern/bird/bird/nest/config.Y"
                { cf_assert_symbol((yyvsp[0].s), SYM_PROTO); (yyval.s) = (yyvsp[0].s); }
#line 11924 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1175: /* optproto: %empty  */
#line 625 "/home/kern/bird/bird/nest/config.Y"
               { (yyval.s) = NULL; }
#line 11930 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1177: /* cmd_SHOW_INTERFACES: SHOW INTERFACES END  */
#line 629 "/home/kern/bird/bird/nest/config.Y"
{ if_show(); }
#line 11936 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1179: /* cmd_SHOW_INTERFACES_SUMMARY: SHOW INTERFACES SUMMARY END  */
#line 632 "/home/kern/bird/bird/nest/config.Y"
{ if_show_summary(); }
#line 11942 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1181: /* cmd_SHOW_ROUTE: SHOW ROUTE r_args END  */
#line 636 "/home/kern/bird/bird/nest/config.Y"
{ rt_show((yyvsp[-1].ra)); }
#line 11948 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1182: /* r_args: %empty  */
#line 670 "/home/kern/bird/bird/nest/config.Y"
               {
     (yyval.ra) = cfg_allocz(sizeof(struct rt_show_data));
     init_list(&((yyval.ra)->tables));
     (yyval.ra)->filter = FILTER_ACCEPT;
     (yyval.ra)->running_on_config = config;
   }
#line 11959 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1183: /* r_args: r_args net_any  */
#line 676 "/home/kern/bird/bird/nest/config.Y"
                  {
     (yyval.ra) = (yyvsp[-1].ra);
     if ((yyval.ra)->addr) cf_error("Only one prefix expected");
     (yyval.ra)->addr = (yyvsp[0].net_ptr);
     (yyval.ra)->addr_mode = RSD_ADDR_EQUAL;
   }
#line 11970 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1184: /* r_args: r_args FOR r_args_for  */
#line 682 "/home/kern/bird/bird/nest/config.Y"
                         {
     (yyval.ra) = (yyvsp[-2].ra);
     if ((yyval.ra)->addr) cf_error("Only one prefix expected");
     (yyval.ra)->addr = (yyvsp[0].net_ptr);
     (yyval.ra)->addr_mode = RSD_ADDR_FOR;
   }
#line 11981 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1185: /* r_args: r_args IN net_any  */
#line 688 "/home/kern/bird/bird/nest/config.Y"
                     {
     (yyval.ra) = (yyvsp[-2].ra);
     if ((yyval.ra)->addr) cf_error("Only one prefix expected");
     if (!net_type_match((yyvsp[0].net_ptr), NB_IP)) cf_error("Only IP networks accepted for 'in' argument");
     (yyval.ra)->addr = (yyvsp[0].net_ptr);
     (yyval.ra)->addr_mode = RSD_ADDR_IN;
   }
#line 11993 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1186: /* r_args: r_args TABLE symbol_known  */
#line 695 "/home/kern/bird/bird/nest/config.Y"
                            {
     cf_assert_symbol((yyvsp[0].s), SYM_TABLE);
     (yyval.ra) = (yyvsp[-2].ra);
     rt_show_add_table((yyval.ra), (yyvsp[0].s)->table->table);
     (yyval.ra)->tables_defined_by = RSD_TDB_DIRECT;
   }
#line 12004 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1187: /* r_args: r_args TABLE ALL  */
#line 701 "/home/kern/bird/bird/nest/config.Y"
                    {
     struct rtable_config *t;
     (yyval.ra) = (yyvsp[-2].ra);
     WALK_LIST(t, config->tables)
       rt_show_add_table((yyval.ra), t->table);
     (yyval.ra)->tables_defined_by = RSD_TDB_ALL;
   }
#line 12016 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1188: /* r_args: r_args IMPORT TABLE channel_arg  */
#line 708 "/home/kern/bird/bird/nest/config.Y"
                                   {
     if (!(yyvsp[0].c)->in_table) cf_error("No import table in channel %s.%s", (yyvsp[0].c)->proto->name, (yyvsp[0].c)->name);
     rt_show_add_table((yyval.ra), (yyvsp[0].c)->in_table);
     (yyval.ra)->tables_defined_by = RSD_TDB_DIRECT;
   }
#line 12026 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1189: /* r_args: r_args EXPORT TABLE channel_arg  */
#line 713 "/home/kern/bird/bird/nest/config.Y"
                                   {
     if (!(yyvsp[0].c)->out_table) cf_error("No export table in channel %s.%s", (yyvsp[0].c)->proto->name, (yyvsp[0].c)->name);
     rt_show_add_table((yyval.ra), (yyvsp[0].c)->out_table);
     (yyval.ra)->tables_defined_by = RSD_TDB_DIRECT;
   }
#line 12036 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1190: /* r_args: r_args FILTER filter  */
#line 718 "/home/kern/bird/bird/nest/config.Y"
                        {
     (yyval.ra) = (yyvsp[-2].ra);
     if ((yyval.ra)->filter != FILTER_ACCEPT) cf_error("Filter specified twice");
     (yyval.ra)->filter = (yyvsp[0].f);
   }
#line 12046 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1191: /* r_args: r_args where_filter  */
#line 723 "/home/kern/bird/bird/nest/config.Y"
                       {
     (yyval.ra) = (yyvsp[-1].ra);
     if ((yyval.ra)->filter != FILTER_ACCEPT) cf_error("Filter specified twice");
     (yyval.ra)->filter = (yyvsp[0].f);
   }
#line 12056 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1192: /* r_args: r_args ALL  */
#line 728 "/home/kern/bird/bird/nest/config.Y"
              {
     (yyval.ra) = (yyvsp[-1].ra);
     (yyval.ra)->verbose = 1;
   }
#line 12065 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1193: /* r_args: r_args PRIMARY  */
#line 732 "/home/kern/bird/bird/nest/config.Y"
                  {
     (yyval.ra) = (yyvsp[-1].ra);
     (yyval.ra)->primary_only = 1;
   }
#line 12074 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1194: /* r_args: r_args FILTERED  */
#line 736 "/home/kern/bird/bird/nest/config.Y"
                   {
     (yyval.ra) = (yyvsp[-1].ra);
     (yyval.ra)->filtered = 1;
   }
#line 12083 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1195: /* r_args: r_args export_mode symbol_known  */
#line 740 "/home/kern/bird/bird/nest/config.Y"
                                   {
     cf_assert_symbol((yyvsp[0].s), SYM_PROTO);
     struct proto_config *c = (struct proto_config *) (yyvsp[0].s)->proto;
     (yyval.ra) = (yyvsp[-2].ra);
     if ((yyval.ra)->export_mode) cf_error("Export specified twice");
     if (!c->proto) cf_error("%s is not a protocol", (yyvsp[0].s)->name);
     (yyval.ra)->export_mode = (yyvsp[-1].i);
     (yyval.ra)->export_protocol = c->proto;
     (yyval.ra)->tables_defined_by = RSD_TDB_INDIRECT;
   }
#line 12098 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1196: /* r_args: r_args export_mode channel_arg  */
#line 750 "/home/kern/bird/bird/nest/config.Y"
                                  {
     (yyval.ra) = (yyvsp[-2].ra);
     if ((yyval.ra)->export_mode) cf_error("Export specified twice");
     (yyval.ra)->export_mode = (yyvsp[-1].i);
     (yyval.ra)->export_channel = (yyvsp[0].c);
     (yyval.ra)->tables_defined_by = RSD_TDB_INDIRECT;
   }
#line 12110 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1197: /* r_args: r_args PROTOCOL symbol_known  */
#line 757 "/home/kern/bird/bird/nest/config.Y"
                                {
     cf_assert_symbol((yyvsp[0].s), SYM_PROTO);
     struct proto_config *c = (struct proto_config *) (yyvsp[0].s)->proto;
     (yyval.ra) = (yyvsp[-2].ra);
     if ((yyval.ra)->show_protocol) cf_error("Protocol specified twice");
     if (!c->proto) cf_error("%s is not a protocol", (yyvsp[0].s)->name);
     (yyval.ra)->show_protocol = c->proto;
     (yyval.ra)->tables_defined_by = RSD_TDB_INDIRECT;
   }
#line 12124 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1198: /* r_args: r_args STATS  */
#line 766 "/home/kern/bird/bird/nest/config.Y"
                {
     (yyval.ra) = (yyvsp[-1].ra);
     (yyval.ra)->stats = 1;
   }
#line 12133 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1199: /* r_args: r_args COUNT  */
#line 770 "/home/kern/bird/bird/nest/config.Y"
                {
     (yyval.ra) = (yyvsp[-1].ra);
     (yyval.ra)->stats = 2;
   }
#line 12142 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1200: /* r_args_for: r_args_for_val  */
#line 777 "/home/kern/bird/bird/nest/config.Y"
                 {
    (yyval.net_ptr) = cfg_alloc((yyvsp[0].net).length);
    net_copy((yyval.net_ptr), &(yyvsp[0].net));
  }
#line 12151 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1204: /* r_args_for: VPN_RD IP4  */
#line 784 "/home/kern/bird/bird/nest/config.Y"
              {
    (yyval.net_ptr) = cfg_alloc(sizeof(net_addr_vpn4));
    net_fill_vpn4((yyval.net_ptr), (yyvsp[0].ip4), IP4_MAX_PREFIX_LENGTH, (yyvsp[-1].rd));
  }
#line 12160 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1205: /* r_args_for: VPN_RD IP6  */
#line 788 "/home/kern/bird/bird/nest/config.Y"
              {
    (yyval.net_ptr) = cfg_alloc(sizeof(net_addr_vpn6));
    net_fill_vpn6((yyval.net_ptr), (yyvsp[0].ip6), IP6_MAX_PREFIX_LENGTH, (yyvsp[-1].rd));
  }
#line 12169 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1206: /* r_args_for: IP6 FROM IP6  */
#line 792 "/home/kern/bird/bird/nest/config.Y"
                {
    (yyval.net_ptr) = cfg_alloc(sizeof(net_addr_ip6_sadr));
    net_fill_ip6_sadr((yyval.net_ptr), (yyvsp[-2].ip6), IP6_MAX_PREFIX_LENGTH, (yyvsp[0].ip6), IP6_MAX_PREFIX_LENGTH);
  }
#line 12178 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1207: /* r_args_for: CF_SYM_KNOWN  */
#line 796 "/home/kern/bird/bird/nest/config.Y"
                {
     if ((yyvsp[0].s)->class == (SYM_CONSTANT | T_IP))
     {
       (yyval.net_ptr) = cfg_alloc(ipa_is_ip4(SYM_VAL((yyvsp[0].s)).ip) ? sizeof(net_addr_ip4) : sizeof(net_addr_ip6));
       net_fill_ip_host((yyval.net_ptr), SYM_VAL((yyvsp[0].s)).ip);
     }
     else if (((yyvsp[0].s)->class == (SYM_CONSTANT | T_NET)) && net_type_match(SYM_VAL((yyvsp[0].s)).net, NB_IP | NB_VPN))
       (yyval.net_ptr) = (net_addr *) SYM_VAL((yyvsp[0].s)).net; /* Avoid const warning */
     else
       cf_error("IP address or network constant expected");
   }
#line 12194 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1210: /* r_args_for_val: IP4  */
#line 812 "/home/kern/bird/bird/nest/config.Y"
       { net_fill_ip4(&((yyval.net)), (yyvsp[0].ip4), IP4_MAX_PREFIX_LENGTH); }
#line 12200 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1211: /* r_args_for_val: IP6  */
#line 813 "/home/kern/bird/bird/nest/config.Y"
       { net_fill_ip6(&((yyval.net)), (yyvsp[0].ip6), IP6_MAX_PREFIX_LENGTH); }
#line 12206 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1212: /* export_mode: PREEXPORT  */
#line 816 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = RSEM_PREEXPORT; }
#line 12212 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1213: /* export_mode: EXPORT  */
#line 817 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = RSEM_EXPORT; }
#line 12218 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1214: /* export_mode: NOEXPORT  */
#line 818 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = RSEM_NOEXPORT; }
#line 12224 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1215: /* export_mode: EXPORTED  */
#line 819 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.i) = RSEM_EXPORTED; }
#line 12230 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1216: /* channel_sym: IPV4  */
#line 824 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "ipv4"; }
#line 12236 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1217: /* channel_sym: IPV4_MC  */
#line 825 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "ipv4-mc"; }
#line 12242 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1218: /* channel_sym: IPV4_MPLS  */
#line 826 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "ipv4-mpls"; }
#line 12248 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1219: /* channel_sym: IPV6  */
#line 827 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "ipv6"; }
#line 12254 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1220: /* channel_sym: IPV6_MC  */
#line 828 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "ipv6-mc"; }
#line 12260 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1221: /* channel_sym: IPV6_MPLS  */
#line 829 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "ipv6-mpls"; }
#line 12266 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1222: /* channel_sym: IPV6_SADR  */
#line 830 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "ipv6-sadr"; }
#line 12272 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1223: /* channel_sym: VPN4  */
#line 831 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "vpn4"; }
#line 12278 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1224: /* channel_sym: VPN4_MC  */
#line 832 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "vpn4-mc"; }
#line 12284 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1225: /* channel_sym: VPN4_MPLS  */
#line 833 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "vpn4-mpls"; }
#line 12290 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1226: /* channel_sym: VPN6  */
#line 834 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "vpn6"; }
#line 12296 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1227: /* channel_sym: VPN6_MC  */
#line 835 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "vpn6-mc"; }
#line 12302 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1228: /* channel_sym: VPN6_MPLS  */
#line 836 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "vpn6-mpls"; }
#line 12308 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1229: /* channel_sym: ROA4  */
#line 837 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "roa4"; }
#line 12314 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1230: /* channel_sym: ROA6  */
#line 838 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "roa6"; }
#line 12320 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1231: /* channel_sym: FLOW4  */
#line 839 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "flow4"; }
#line 12326 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1232: /* channel_sym: FLOW6  */
#line 840 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "flow6"; }
#line 12332 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1233: /* channel_sym: MPLS  */
#line 841 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "mpls"; }
#line 12338 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1234: /* channel_sym: ASPA  */
#line 842 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "aspa"; }
#line 12344 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1235: /* channel_sym: PRI  */
#line 843 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "pri"; }
#line 12350 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1236: /* channel_sym: SEC  */
#line 844 "/home/kern/bird/bird/nest/config.Y"
                { (yyval.t) = "sec"; }
#line 12356 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1237: /* channel_arg: CF_SYM_KNOWN '.' channel_sym  */
#line 848 "/home/kern/bird/bird/nest/config.Y"
                                {
     cf_assert_symbol((yyvsp[-2].s), SYM_PROTO);
     struct proto *p =  (yyvsp[-2].s)->proto->proto;
     if (!p) cf_error("%s is not a protocol", (yyvsp[-2].s)->name);
     (yyval.c) = proto_find_channel_by_name(p, (yyvsp[0].t));
     if (!(yyval.c)) cf_error("Channel %s.%s not found", (yyvsp[-2].s)->name, (yyvsp[0].t));
   }
#line 12368 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1239: /* cmd_SHOW_SYMBOLS: SHOW SYMBOLS sym_args END  */
#line 859 "/home/kern/bird/bird/nest/config.Y"
{ cmd_show_symbols((yyvsp[-1].sd)); }
#line 12374 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1240: /* sym_args: %empty  */
#line 868 "/home/kern/bird/bird/nest/config.Y"
               {
     (yyval.sd) = cfg_allocz(sizeof(struct sym_show_data));
   }
#line 12382 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1241: /* sym_args: sym_args TABLE  */
#line 871 "/home/kern/bird/bird/nest/config.Y"
                  { (yyval.sd) = (yyvsp[-1].sd); (yyval.sd)->type = SYM_TABLE; }
#line 12388 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1242: /* sym_args: sym_args FILTER  */
#line 872 "/home/kern/bird/bird/nest/config.Y"
                   { (yyval.sd) = (yyvsp[-1].sd); (yyval.sd)->type = SYM_FILTER; }
#line 12394 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1243: /* sym_args: sym_args FUNCTION  */
#line 873 "/home/kern/bird/bird/nest/config.Y"
                     { (yyval.sd) = (yyvsp[-1].sd); (yyval.sd)->type = SYM_FUNCTION; }
#line 12400 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1244: /* sym_args: sym_args PROTOCOL  */
#line 874 "/home/kern/bird/bird/nest/config.Y"
                     { (yyval.sd) = (yyvsp[-1].sd); (yyval.sd)->type = SYM_PROTO; }
#line 12406 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1245: /* sym_args: sym_args TEMPLATE  */
#line 875 "/home/kern/bird/bird/nest/config.Y"
                     { (yyval.sd) = (yyvsp[-1].sd); (yyval.sd)->type = SYM_TEMPLATE; }
#line 12412 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1246: /* sym_args: sym_args CF_SYM_KNOWN  */
#line 876 "/home/kern/bird/bird/nest/config.Y"
                         { (yyval.sd) = (yyvsp[-1].sd); (yyval.sd)->sym = (yyvsp[0].s); }
#line 12418 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1248: /* cmd_DUMP_RESOURCES: DUMP RESOURCES text END  */
#line 881 "/home/kern/bird/bird/nest/config.Y"
{ cmd_dump_file(this_cli, (yyvsp[-1].t), "resources", resource_dump); }
#line 12424 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1250: /* cmd_DUMP_SOCKETS: DUMP SOCKETS text END  */
#line 883 "/home/kern/bird/bird/nest/config.Y"
{ cmd_dump_file(this_cli, (yyvsp[-1].t), "sockets", sk_dump_all); }
#line 12430 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1252: /* cmd_DUMP_AO_KEYS: DUMP AO KEYS text END  */
#line 885 "/home/kern/bird/bird/nest/config.Y"
{ cmd_dump_file(this_cli, (yyvsp[-1].t), "AO keys", sk_dump_ao_all); }
#line 12436 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1254: /* cmd_DUMP_EVENTS: DUMP EVENTS text END  */
#line 887 "/home/kern/bird/bird/nest/config.Y"
{ cmd_dump_file(this_cli, (yyvsp[-1].t), "event log", io_log_dump); }
#line 12442 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1256: /* cmd_DUMP_INTERFACES: DUMP INTERFACES text END  */
#line 889 "/home/kern/bird/bird/nest/config.Y"
{ cmd_dump_file(this_cli, (yyvsp[-1].t), "interfaces", if_dump_all); }
#line 12448 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1258: /* cmd_DUMP_NEIGHBORS: DUMP NEIGHBORS text END  */
#line 891 "/home/kern/bird/bird/nest/config.Y"
{ cmd_dump_file(this_cli, (yyvsp[-1].t), "neighbor cache", neigh_dump_all); }
#line 12454 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1260: /* cmd_DUMP_ATTRIBUTES: DUMP ATTRIBUTES text END  */
#line 893 "/home/kern/bird/bird/nest/config.Y"
{ cmd_dump_file(this_cli, (yyvsp[-1].t), "attribute cache", rta_dump_all); }
#line 12460 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1262: /* cmd_DUMP_ROUTES: DUMP ROUTES text END  */
#line 895 "/home/kern/bird/bird/nest/config.Y"
{ cmd_dump_file(this_cli, (yyvsp[-1].t), "routing tables", rt_dump_all); }
#line 12466 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1264: /* cmd_DUMP_PROTOCOLS: DUMP PROTOCOLS text END  */
#line 897 "/home/kern/bird/bird/nest/config.Y"
{ cmd_dump_file(this_cli, (yyvsp[-1].t), "protocols", protos_dump_all); }
#line 12472 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1266: /* cmd_DUMP_FILTER_ALL: DUMP FILTER ALL text END  */
#line 899 "/home/kern/bird/bird/nest/config.Y"
{ cmd_dump_file(this_cli, (yyvsp[-1].t), "filter bytecode", filters_dump_all); }
#line 12478 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1268: /* cmd_EVAL: EVAL term END  */
#line 902 "/home/kern/bird/bird/nest/config.Y"
{ cmd_eval(f_linearize((yyvsp[-1].x), 1)); }
#line 12484 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1270: /* cmd_ECHO: ECHO echo_mask echo_size END  */
#line 905 "/home/kern/bird/bird/nest/config.Y"
                                       {
  cli_set_log_echo(this_cli, (yyvsp[-2].i), (yyvsp[-1].i));
  cli_msg(0, "");
}
#line 12493 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1271: /* echo_mask: ALL  */
#line 911 "/home/kern/bird/bird/nest/config.Y"
       { (yyval.i) = ~0; }
#line 12499 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1272: /* echo_mask: OFF  */
#line 912 "/home/kern/bird/bird/nest/config.Y"
       { (yyval.i) = 0; }
#line 12505 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1273: /* echo_mask: '{' log_mask_list '}'  */
#line 913 "/home/kern/bird/bird/nest/config.Y"
                         { (yyval.i) = (yyvsp[-1].i); }
#line 12511 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1274: /* echo_size: %empty  */
#line 917 "/home/kern/bird/bird/nest/config.Y"
               { (yyval.i) = 4096; }
#line 12517 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1275: /* echo_size: expr  */
#line 918 "/home/kern/bird/bird/nest/config.Y"
        {
     if ((yyvsp[0].i) < 256 || (yyvsp[0].i) > 65536) cf_error("Invalid log buffer size");
     (yyval.i) = (yyvsp[0].i);
   }
#line 12526 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1277: /* cmd_DISABLE: DISABLE proto_patt opttext END  */
#line 925 "/home/kern/bird/bird/nest/config.Y"
{ proto_apply_cmd((yyvsp[-2].ps), proto_cmd_disable, 1, (uintptr_t) (yyvsp[-1].t)); }
#line 12532 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1279: /* cmd_ENABLE: ENABLE proto_patt opttext END  */
#line 927 "/home/kern/bird/bird/nest/config.Y"
{ proto_apply_cmd((yyvsp[-2].ps), proto_cmd_enable, 1, (uintptr_t) (yyvsp[-1].t)); }
#line 12538 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1281: /* cmd_RESTART: RESTART proto_patt opttext END  */
#line 929 "/home/kern/bird/bird/nest/config.Y"
{ proto_apply_cmd((yyvsp[-2].ps), proto_cmd_restart, 1, (uintptr_t) (yyvsp[-1].t)); }
#line 12544 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1283: /* cmd_RELOAD: RELOAD proto_patt END  */
#line 931 "/home/kern/bird/bird/nest/config.Y"
{ proto_apply_cmd((yyvsp[-1].ps), proto_cmd_reload, 1, CMD_RELOAD); }
#line 12550 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1285: /* cmd_RELOAD_IN: RELOAD IN proto_patt END  */
#line 933 "/home/kern/bird/bird/nest/config.Y"
{ proto_apply_cmd((yyvsp[-1].ps), proto_cmd_reload, 1, CMD_RELOAD_IN); }
#line 12556 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1287: /* cmd_RELOAD_OUT: RELOAD OUT proto_patt END  */
#line 935 "/home/kern/bird/bird/nest/config.Y"
{ proto_apply_cmd((yyvsp[-1].ps), proto_cmd_reload, 1, CMD_RELOAD_OUT); }
#line 12562 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1289: /* cmd_DEBUG: DEBUG debug_args END  */
#line 939 "/home/kern/bird/bird/nest/config.Y"
{ /* Done in debug_args */  }
#line 12568 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1290: /* debug_args: proto_patt debug_mask  */
#line 951 "/home/kern/bird/bird/nest/config.Y"
                         { proto_apply_cmd((yyvsp[-1].ps), proto_cmd_debug, 1, (yyvsp[0].i));  }
#line 12574 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1291: /* debug_args: channel_arg debug_mask  */
#line 952 "/home/kern/bird/bird/nest/config.Y"
                          { channel_cmd_debug((yyvsp[-1].c), (yyvsp[0].i)); }
#line 12580 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1293: /* cmd_MRTDUMP: MRTDUMP proto_patt mrtdump_mask END  */
#line 957 "/home/kern/bird/bird/nest/config.Y"
{ proto_apply_cmd((yyvsp[-2].ps), proto_cmd_mrtdump, 1, (yyvsp[-1].i)); }
#line 12586 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1295: /* cmd_RESTRICT: RESTRICT END  */
#line 960 "/home/kern/bird/bird/nest/config.Y"
{ this_cli->restricted = 1; cli_msg(16, "Access restricted"); }
#line 12592 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1297: /* cmd_TIMEFORMAT: TIMEFORMAT timeformat_spec END  */
#line 964 "/home/kern/bird/bird/nest/config.Y"
{ cli_set_timeformat(this_cli, (yyvsp[-1].tf)); }
#line 12598 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1298: /* proto_patt: CF_SYM_KNOWN  */
#line 973 "/home/kern/bird/bird/nest/config.Y"
                { cf_assert_symbol((yyvsp[0].s), SYM_PROTO); (yyval.ps).ptr = (yyvsp[0].s); (yyval.ps).patt = 0; }
#line 12604 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1299: /* proto_patt: ALL  */
#line 974 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.ps).ptr = NULL; (yyval.ps).patt = 1; }
#line 12610 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1300: /* proto_patt: TEXT  */
#line 975 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.ps).ptr = (yyvsp[0].t); (yyval.ps).patt = 1; }
#line 12616 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1301: /* proto_patt2: CF_SYM_KNOWN  */
#line 979 "/home/kern/bird/bird/nest/config.Y"
                { cf_assert_symbol((yyvsp[0].s), SYM_PROTO); (yyval.ps).ptr = (yyvsp[0].s); (yyval.ps).patt = 0; }
#line 12622 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1302: /* proto_patt2: %empty  */
#line 980 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.ps).ptr = NULL; (yyval.ps).patt = 1; }
#line 12628 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1303: /* proto_patt2: TEXT  */
#line 981 "/home/kern/bird/bird/nest/config.Y"
        { (yyval.ps).ptr = (yyvsp[0].t); (yyval.ps).patt = 1; }
#line 12634 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1304: /* dynamic_attr: IGP_METRIC  */
#line 984 "/home/kern/bird/bird/nest/config.Y"
                         { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_GEN_IGP_METRIC); }
#line 12640 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1305: /* dynamic_attr: ASPA_PROVIDERS  */
#line 986 "/home/kern/bird/bird/nest/config.Y"
                             { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT_SET, T_CLIST, EA_ASPA_PROVIDERS); }
#line 12646 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1306: /* dynamic_attr: MPLS_LABEL  */
#line 988 "/home/kern/bird/bird/nest/config.Y"
                          { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_MPLS_LABEL); }
#line 12652 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1307: /* dynamic_attr: MPLS_POLICY  */
#line 989 "/home/kern/bird/bird/nest/config.Y"
                          { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_ENUM_MPLS_POLICY, EA_MPLS_POLICY); }
#line 12658 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1308: /* dynamic_attr: MPLS_CLASS  */
#line 990 "/home/kern/bird/bird/nest/config.Y"
                          { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_MPLS_CLASS); }
#line 12664 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1311: /* mpls_domain_start: MPLS DOMAIN symbol  */
#line 35 "/home/kern/bird/bird/nest/mpls.Y"
                                      { this_mpls_domain = mpls_domain_config_new((yyvsp[0].s)); }
#line 12670 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1317: /* mpls_domain_end: %empty  */
#line 51 "/home/kern/bird/bird/nest/mpls.Y"
                 { mpls_domain_postconfig(this_mpls_domain); this_mpls_domain = NULL; }
#line 12676 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1319: /* mpls_range_start: LABEL RANGE symbol  */
#line 57 "/home/kern/bird/bird/nest/mpls.Y"
{
  if (((yyvsp[0].s)->class == SYM_KEYWORD) && ((yyvsp[0].s)->keyword->value == STATIC))
    this_mpls_range = this_mpls_domain->static_range;
  else if (((yyvsp[0].s)->class == SYM_KEYWORD) && ((yyvsp[0].s)->keyword->value == DYNAMIC))
    this_mpls_range = this_mpls_domain->dynamic_range;
  else
    this_mpls_range = mpls_range_config_new(this_mpls_domain, (yyvsp[0].s));
}
#line 12689 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1320: /* mpls_range_opt: START expr  */
#line 67 "/home/kern/bird/bird/nest/mpls.Y"
              { this_mpls_range->start = (yyvsp[0].i); if ((yyvsp[0].i) >= MPLS_MAX_LABEL) cf_error("MPLS label range start must be less than 2^20"); }
#line 12695 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1321: /* mpls_range_opt: LENGTH expr  */
#line 68 "/home/kern/bird/bird/nest/mpls.Y"
               { this_mpls_range->length = (yyvsp[0].i); if ((yyvsp[0].i) >= MPLS_MAX_LABEL) cf_error("MPLS label range length must be less than 2^20"); if (!(yyvsp[0].i)) cf_error("MPLS label range length must be nonzero"); }
#line 12701 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1326: /* mpls_range_end: %empty  */
#line 82 "/home/kern/bird/bird/nest/mpls.Y"
{
  struct mpls_range_config *r = this_mpls_range;

  if ((r->start == (uint) -1) || (r->length == (uint) -1))
    cf_error("MPLS label range start and length must be specified");

  if (r->start + r->length > MPLS_MAX_LABEL)
    cf_error("MPLS label range end must be less than 2^20");

  this_mpls_range = NULL;
}
#line 12717 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1328: /* mpls_channel_start: MPLS  */
#line 98 "/home/kern/bird/bird/nest/mpls.Y"
{
  (yyval.cc) = this_channel = channel_config_get(&channel_mpls, net_label[NET_MPLS], NET_MPLS, this_proto);

  if (EMPTY_LIST(new_config->mpls_domains))
  {
    int counter = 0;
    mpls_domain_config_new(cf_default_name(new_config, "mpls%d", &counter));
    cf_warn("No MPLS domain defined");
  }

  /* Default values for new channel */
  if (!MPLS_CC->domain)
  {
    MPLS_CC->domain = cf_default_mpls_domain(new_config);
    MPLS_CC->label_policy = MPLS_POLICY_PREFIX;
  }
}
#line 12739 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1329: /* mpls_label_policy: STATIC  */
#line 117 "/home/kern/bird/bird/nest/mpls.Y"
          { (yyval.i) = MPLS_POLICY_STATIC; }
#line 12745 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1330: /* mpls_label_policy: PREFIX  */
#line 118 "/home/kern/bird/bird/nest/mpls.Y"
          { (yyval.i) = MPLS_POLICY_PREFIX; }
#line 12751 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1331: /* mpls_label_policy: AGGREGATE  */
#line 119 "/home/kern/bird/bird/nest/mpls.Y"
             { (yyval.i) = MPLS_POLICY_AGGREGATE; }
#line 12757 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1332: /* mpls_label_policy: VRF  */
#line 120 "/home/kern/bird/bird/nest/mpls.Y"
       { (yyval.i) = MPLS_POLICY_VRF; }
#line 12763 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1334: /* mpls_channel_opt: DOMAIN symbol_known  */
#line 125 "/home/kern/bird/bird/nest/mpls.Y"
                       { cf_assert_symbol((yyvsp[0].s), SYM_MPLS_DOMAIN); MPLS_CC->domain = (yyvsp[0].s)->mpls_domain; }
#line 12769 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1335: /* mpls_channel_opt: LABEL RANGE symbol_known  */
#line 126 "/home/kern/bird/bird/nest/mpls.Y"
                            { cf_assert_symbol((yyvsp[0].s), SYM_MPLS_RANGE); MPLS_CC->range = (yyvsp[0].s)->mpls_range; }
#line 12775 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1336: /* mpls_channel_opt: LABEL RANGE STATIC  */
#line 127 "/home/kern/bird/bird/nest/mpls.Y"
                       { MPLS_CC->range = MPLS_CC->domain->static_range; }
#line 12781 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1337: /* mpls_channel_opt: LABEL RANGE DYNAMIC  */
#line 128 "/home/kern/bird/bird/nest/mpls.Y"
                       { MPLS_CC->range = MPLS_CC->domain->dynamic_range; }
#line 12787 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1338: /* mpls_channel_opt: LABEL POLICY mpls_label_policy  */
#line 129 "/home/kern/bird/bird/nest/mpls.Y"
                                  { MPLS_CC->label_policy = (yyvsp[0].i); }
#line 12793 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1343: /* $@12: %empty  */
#line 142 "/home/kern/bird/bird/nest/mpls.Y"
                  { mpls_channel_postconfig(this_channel); }
#line 12799 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1345: /* show_mpls_ranges_args: %empty  */
#line 147 "/home/kern/bird/bird/nest/mpls.Y"
   {
     if (EMPTY_LIST(config->mpls_domains))
       cf_error("No MPLS domain defined");

     (yyval.msrc) = cfg_allocz(sizeof(struct mpls_show_ranges_cmd));
   }
#line 12810 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1346: /* show_mpls_ranges_args: show_mpls_ranges_args symbol_known  */
#line 154 "/home/kern/bird/bird/nest/mpls.Y"
   {
     if ((yyvsp[0].s)->class == SYM_MPLS_DOMAIN)
     {
       if ((yyval.msrc)->domain)
	cf_error("Only one MPLS domain expected");

       (yyval.msrc)->domain = (yyvsp[0].s)->mpls_domain;
     }
     else if ((yyvsp[0].s)->class == SYM_MPLS_RANGE)
     {
       if ((yyval.msrc)->range)
	cf_error("Only one MPLS label range expected");

       if ((yyval.msrc)->domain != (yyvsp[0].s)->mpls_range->domain)
	cf_error("MPLS label range from different MPLS domain");

       (yyval.msrc)->domain = (yyvsp[0].s)->mpls_range->domain;
       (yyval.msrc)->range = (yyvsp[0].s)->mpls_range;
     }
     else
       cf_error("MPLS domain or label range expected");
   }
#line 12837 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1347: /* show_mpls_ranges_args: show_mpls_ranges_args STATIC  */
#line 177 "/home/kern/bird/bird/nest/mpls.Y"
   {
     if ((yyval.msrc)->range)
       cf_error("Only one MPLS label range expected");

     (yyval.msrc)->domain = (yyval.msrc)->domain ?: cf_default_mpls_domain(config);
     (yyval.msrc)->range = (yyval.msrc)->domain->static_range;
   }
#line 12849 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1348: /* show_mpls_ranges_args: show_mpls_ranges_args DYNAMIC  */
#line 185 "/home/kern/bird/bird/nest/mpls.Y"
   {
     if ((yyval.msrc)->range)
       cf_error("Only one MPLS label range expected");

     (yyval.msrc)->domain = (yyval.msrc)->domain ?: cf_default_mpls_domain(config);
     (yyval.msrc)->range = (yyval.msrc)->domain->dynamic_range;
   }
#line 12861 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1350: /* cmd_SHOW_MPLS_RANGES: SHOW MPLS RANGES show_mpls_ranges_args END  */
#line 195 "/home/kern/bird/bird/nest/mpls.Y"
{ mpls_show_ranges((yyvsp[-1].msrc)); }
#line 12867 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1352: /* aggregator_proto_start: proto_start AGGREGATOR  */
#line 32 "/home/kern/bird/bird/proto/aggregator/config.Y"
{
  this_proto = proto_config_new(&proto_aggregator, (yyvsp[-1].i));
  this_channel = AGGREGATOR_CFG->src = channel_config_new(NULL, "source", 0, this_proto);
  AGGREGATOR_CFG->dst = channel_config_new(NULL, "destination", 0, this_proto);

  AGGREGATOR_CFG->src->ra_mode = AGGREGATOR_CFG->dst->ra_mode = RA_ANY;
}
#line 12879 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1355: /* aggregator_proto_item: PEER TABLE rtable  */
#line 43 "/home/kern/bird/bird/proto/aggregator/config.Y"
                     { AGGREGATOR_CFG->dst->table = (yyvsp[0].r); }
#line 12885 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1356: /* aggregator_proto_item: AGGREGATE ON aggr_list  */
#line 44 "/home/kern/bird/bird/proto/aggregator/config.Y"
                          {
    if (AGGREGATOR_CFG->aggr_on)
      cf_error("Only one aggregate on clause allowed");

    bool net_present = 0;
    int count = 0;

    for (const struct aggr_item_node *item = (yyvsp[0].ai); item; item = item->next) {
//      log(L_WARN "type %d sacode %d", item->i.type, item->i.sa.sa_code);
      if (item->i.type == AGGR_ITEM_STATIC_ATTR && item->i.sa.sa_code == SA_NET)
	net_present = 1;

      count++;
    }

   if (!net_present)
     cf_error("'NET' must be present");

   AGGREGATOR_CFG->aggr_on = cfg_alloc(sizeof(struct aggr_item) * count);

   int pos = 0;
   for (const struct aggr_item_node *item = (yyvsp[0].ai); item; item = item->next) {
     if (item->i.type == AGGR_ITEM_DYNAMIC_ATTR)
       AGGREGATOR_CFG->aggr_on_da_count++;

     AGGREGATOR_CFG->aggr_on[pos++] = item->i;
   }

   AGGREGATOR_CFG->aggr_on_count = pos;
 }
#line 12920 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1357: /* $@13: %empty  */
#line 74 "/home/kern/bird/bird/proto/aggregator/config.Y"
            {
   cf_push_block_scope(new_config);
   cf_create_symbol(new_config, "routes", SYM_VARIABLE | T_ROUTES_BLOCK, offset, f_new_var(sym_->scope));
 }
#line 12929 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1358: /* aggregator_proto_item: MERGE BY $@13 function_body  */
#line 77 "/home/kern/bird/bird/proto/aggregator/config.Y"
                 {
   cf_pop_block_scope(new_config);
   (yyvsp[0].fl)->args++;
   AGGREGATOR_CFG->merge_by = (yyvsp[0].fl);
 }
#line 12939 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1363: /* aggr_list: aggr_list ',' aggr_item  */
#line 90 "/home/kern/bird/bird/proto/aggregator/config.Y"
                           {
       if ((yyvsp[0].ai) == NULL) {
         (yyval.ai) = (yyvsp[-2].ai);
       } else {
         (yyval.ai) = (yyvsp[0].ai);
         (yyval.ai)->next = (yyvsp[-2].ai);
       }
   }
#line 12952 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1364: /* aggr_item: '(' term ')'  */
#line 101 "/home/kern/bird/bird/proto/aggregator/config.Y"
                {
       (yyval.ai) = AGGR_ITEM_ALLOC;
       (yyval.ai)->i.type = AGGR_ITEM_TERM;
       (yyval.ai)->i.line = f_linearize((yyvsp[-1].x), 1);
    }
#line 12962 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1365: /* aggr_item: CF_SYM_KNOWN  */
#line 106 "/home/kern/bird/bird/proto/aggregator/config.Y"
                 {
      switch ((yyvsp[0].s)->class) {
        case SYM_ATTRIBUTE:
          (yyval.ai) = AGGR_ITEM_ALLOC;
          (yyval.ai)->i.type = AGGR_ITEM_DYNAMIC_ATTR;
          (yyval.ai)->i.da = *(yyvsp[0].s)->attribute;
          break;
        case SYM_CONSTANT_RANGE:
          (yyval.ai) = NULL;
          break;
        default:
          cf_error("Can't aggregate on symbol type %s.", cf_symbol_class_name((yyvsp[0].s)));
      }
    }
#line 12981 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1366: /* aggr_item: dynamic_attr  */
#line 120 "/home/kern/bird/bird/proto/aggregator/config.Y"
                 {
      (yyval.ai) = AGGR_ITEM_ALLOC;
      (yyval.ai)->i.type = AGGR_ITEM_DYNAMIC_ATTR;
      (yyval.ai)->i.da = (yyvsp[0].fda);
    }
#line 12991 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1367: /* aggr_item: static_attr  */
#line 125 "/home/kern/bird/bird/proto/aggregator/config.Y"
                {
      (yyval.ai) = AGGR_ITEM_ALLOC;
      (yyval.ai)->i.type = AGGR_ITEM_STATIC_ATTR;
      (yyval.ai)->i.sa = (yyvsp[0].fsa);
    }
#line 13001 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1369: /* bfd_proto_start: proto_start BFD  */
#line 39 "/home/kern/bird/bird/proto/bfd/config.Y"
{
  this_proto = proto_config_new(&proto_bfd, (yyvsp[-1].i));
  init_list(&BFD_CFG->patt_list);
  init_list(&BFD_CFG->neigh_list);
  BFD_CFG->accept_ipv4 = BFD_CFG->accept_ipv6 = 1;
  BFD_CFG->accept_direct = BFD_CFG->accept_multihop = 1;
}
#line 13013 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1375: /* bfd_proto_item: STRICT BIND bool  */
#line 53 "/home/kern/bird/bird/proto/bfd/config.Y"
                    { BFD_CFG->strict_bind = (yyvsp[0].i); }
#line 13019 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1376: /* bfd_proto_item: ZERO UDP6 CHECKSUM RX bool  */
#line 54 "/home/kern/bird/bird/proto/bfd/config.Y"
                              { BFD_CFG->zero_udp6_checksum_rx = (yyvsp[0].i); }
#line 13025 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1380: /* bfd_accept_item: IPV4  */
#line 67 "/home/kern/bird/bird/proto/bfd/config.Y"
                        { BFD_CFG->accept_ipv4 = 1;  BFD_CFG->accept_ipv6 = 0; }
#line 13031 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1381: /* bfd_accept_item: IPV6  */
#line 68 "/home/kern/bird/bird/proto/bfd/config.Y"
                        { BFD_CFG->accept_ipv4 = 0;  BFD_CFG->accept_ipv6 = 1; }
#line 13037 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1382: /* bfd_accept_item: DIRECT  */
#line 69 "/home/kern/bird/bird/proto/bfd/config.Y"
                        { BFD_CFG->accept_direct = 1;  BFD_CFG->accept_multihop = 0; }
#line 13043 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1383: /* bfd_accept_item: MULTIHOP  */
#line 70 "/home/kern/bird/bird/proto/bfd/config.Y"
                        { BFD_CFG->accept_direct = 0;  BFD_CFG->accept_multihop = 1; }
#line 13049 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1384: /* bfd_accept: %empty  */
#line 74 "/home/kern/bird/bird/proto/bfd/config.Y"
   {
     BFD_CFG->accept_ipv4 = BFD_CFG->accept_ipv6 = 1;
     BFD_CFG->accept_direct = BFD_CFG->accept_multihop = 1;
   }
#line 13058 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1386: /* bfd_iface_start: %empty  */
#line 82 "/home/kern/bird/bird/proto/bfd/config.Y"
{
  this_ipatt = cfg_allocz(sizeof(struct bfd_iface_config));
  add_tail(&BFD_CFG->patt_list, NODE this_ipatt);
  init_list(&this_ipatt->ipn_list);

  BFD_IFACE->min_rx_int = BFD_DEFAULT_MIN_RX_INT;
  BFD_IFACE->min_tx_int = BFD_DEFAULT_MIN_TX_INT;
  BFD_IFACE->idle_tx_int = BFD_DEFAULT_IDLE_TX_INT;
  BFD_IFACE->multiplier = BFD_DEFAULT_MULTIPLIER;

  reset_passwords();
}
#line 13075 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1387: /* bfd_iface_finish: %empty  */
#line 96 "/home/kern/bird/bird/proto/bfd/config.Y"
{
  BFD_IFACE->passwords = get_passwords();

  if (!BFD_IFACE->auth_type != !BFD_IFACE->passwords)
    cf_warn("Authentication and password options should be used together");

  if (BFD_IFACE->passwords)
  {
    struct password_item *pass;
    WALK_LIST(pass, *BFD_IFACE->passwords)
    {
      if (pass->alg)
        cf_error("Password algorithm option not available in BFD protocol");

      pass->alg = bfd_auth_type_to_hash_alg[BFD_IFACE->auth_type];
    }
  }
}
#line 13098 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1388: /* bfd_iface_item: INTERVAL expr_us  */
#line 116 "/home/kern/bird/bird/proto/bfd/config.Y"
                    { BFD_IFACE->min_rx_int = BFD_IFACE->min_tx_int = (yyvsp[0].time); }
#line 13104 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1389: /* bfd_iface_item: MIN RX INTERVAL expr_us  */
#line 117 "/home/kern/bird/bird/proto/bfd/config.Y"
                           { BFD_IFACE->min_rx_int = (yyvsp[0].time); }
#line 13110 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1390: /* bfd_iface_item: MIN TX INTERVAL expr_us  */
#line 118 "/home/kern/bird/bird/proto/bfd/config.Y"
                           { BFD_IFACE->min_tx_int = (yyvsp[0].time); }
#line 13116 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1391: /* bfd_iface_item: IDLE TX INTERVAL expr_us  */
#line 119 "/home/kern/bird/bird/proto/bfd/config.Y"
                            { BFD_IFACE->idle_tx_int = (yyvsp[0].time); }
#line 13122 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1392: /* bfd_iface_item: MULTIPLIER expr  */
#line 120 "/home/kern/bird/bird/proto/bfd/config.Y"
                   { BFD_IFACE->multiplier = (yyvsp[0].i); }
#line 13128 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1393: /* bfd_iface_item: PASSIVE bool  */
#line 121 "/home/kern/bird/bird/proto/bfd/config.Y"
                { BFD_IFACE->passive = (yyvsp[0].i); }
#line 13134 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1394: /* bfd_iface_item: AUTHENTICATION bfd_auth_type  */
#line 122 "/home/kern/bird/bird/proto/bfd/config.Y"
                                { BFD_IFACE->auth_type = (yyvsp[0].i); }
#line 13140 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1395: /* bfd_iface_item: password_list  */
#line 123 "/home/kern/bird/bird/proto/bfd/config.Y"
                 {}
#line 13146 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1396: /* bfd_auth_type: NONE  */
#line 127 "/home/kern/bird/bird/proto/bfd/config.Y"
                         { (yyval.i) = BFD_AUTH_NONE; }
#line 13152 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1397: /* bfd_auth_type: SIMPLE  */
#line 128 "/home/kern/bird/bird/proto/bfd/config.Y"
                         { (yyval.i) = BFD_AUTH_SIMPLE; }
#line 13158 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1398: /* bfd_auth_type: KEYED MD5  */
#line 129 "/home/kern/bird/bird/proto/bfd/config.Y"
                         { (yyval.i) = BFD_AUTH_KEYED_MD5; }
#line 13164 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1399: /* bfd_auth_type: KEYED SHA1  */
#line 130 "/home/kern/bird/bird/proto/bfd/config.Y"
                         { (yyval.i) = BFD_AUTH_KEYED_SHA1; }
#line 13170 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1400: /* bfd_auth_type: METICULOUS KEYED MD5  */
#line 131 "/home/kern/bird/bird/proto/bfd/config.Y"
                         { (yyval.i) = BFD_AUTH_METICULOUS_KEYED_MD5; }
#line 13176 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1401: /* bfd_auth_type: METICULOUS KEYED SHA1  */
#line 132 "/home/kern/bird/bird/proto/bfd/config.Y"
                         { (yyval.i) = BFD_AUTH_METICULOUS_KEYED_SHA1; }
#line 13182 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1407: /* bfd_multihop: bfd_iface_start bfd_iface_opt_list bfd_iface_finish  */
#line 150 "/home/kern/bird/bird/proto/bfd/config.Y"
{ BFD_CFG->multihop = BFD_IFACE; }
#line 13188 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1408: /* bfd_neigh_iface: %empty  */
#line 154 "/home/kern/bird/bird/proto/bfd/config.Y"
               { (yyval.iface) = NULL; }
#line 13194 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1409: /* bfd_neigh_iface: '%' symbol  */
#line 155 "/home/kern/bird/bird/proto/bfd/config.Y"
              { (yyval.iface) = if_get_by_name((yyvsp[0].s)->name); }
#line 13200 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1410: /* bfd_neigh_iface: DEV text  */
#line 156 "/home/kern/bird/bird/proto/bfd/config.Y"
            { (yyval.iface) = if_get_by_name((yyvsp[0].t)); }
#line 13206 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1411: /* bfd_neigh_local: %empty  */
#line 160 "/home/kern/bird/bird/proto/bfd/config.Y"
               { (yyval.a) = IPA_NONE; }
#line 13212 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1412: /* bfd_neigh_local: LOCAL ipa  */
#line 161 "/home/kern/bird/bird/proto/bfd/config.Y"
             { (yyval.a) = (yyvsp[0].a); }
#line 13218 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1413: /* bfd_neigh_multihop: %empty  */
#line 165 "/home/kern/bird/bird/proto/bfd/config.Y"
               { (yyval.i) = 0; }
#line 13224 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1414: /* bfd_neigh_multihop: MULTIHOP bool  */
#line 166 "/home/kern/bird/bird/proto/bfd/config.Y"
                 { (yyval.i) = (yyvsp[0].i); }
#line 13230 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1415: /* bfd_neighbor: ipa bfd_neigh_iface bfd_neigh_local bfd_neigh_multihop  */
#line 170 "/home/kern/bird/bird/proto/bfd/config.Y"
{
  this_bfd_neighbor = cfg_allocz(sizeof(struct bfd_neighbor));
  add_tail(&BFD_CFG->neigh_list, NODE this_bfd_neighbor);

  BFD_NEIGHBOR->addr = (yyvsp[-3].a);
  BFD_NEIGHBOR->local = (yyvsp[-1].a);
  BFD_NEIGHBOR->iface = (yyvsp[-2].iface);
  BFD_NEIGHBOR->multihop = (yyvsp[0].i);

  if ((yyvsp[0].i) && (yyvsp[-2].iface))
    cf_error("Neighbor cannot set both interface and multihop");

  if ((yyvsp[0].i) && ipa_zero((yyvsp[-1].a)))
    cf_error("Multihop neighbor requires specified local address");
}
#line 13250 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1416: /* bfd_item: INTERVAL expr_us  */
#line 190 "/home/kern/bird/bird/proto/bfd/config.Y"
                    { this_bfd_opts->min_rx_int = this_bfd_opts->min_tx_int = (yyvsp[0].time); }
#line 13256 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1417: /* bfd_item: MIN RX INTERVAL expr_us  */
#line 191 "/home/kern/bird/bird/proto/bfd/config.Y"
                           { this_bfd_opts->min_rx_int = (yyvsp[0].time); }
#line 13262 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1418: /* bfd_item: MIN TX INTERVAL expr_us  */
#line 192 "/home/kern/bird/bird/proto/bfd/config.Y"
                           { this_bfd_opts->min_tx_int = (yyvsp[0].time); }
#line 13268 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1419: /* bfd_item: IDLE TX INTERVAL expr_us  */
#line 193 "/home/kern/bird/bird/proto/bfd/config.Y"
                            { this_bfd_opts->idle_tx_int = (yyvsp[0].time); }
#line 13274 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1420: /* bfd_item: MULTIPLIER expr  */
#line 194 "/home/kern/bird/bird/proto/bfd/config.Y"
                   { this_bfd_opts->multiplier = (yyvsp[0].i); }
#line 13280 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1421: /* bfd_item: PASSIVE bool  */
#line 195 "/home/kern/bird/bird/proto/bfd/config.Y"
                { this_bfd_opts->passive = (yyvsp[0].i); this_bfd_opts->passive_set = 1; }
#line 13286 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1422: /* bfd_item: GRACEFUL  */
#line 196 "/home/kern/bird/bird/proto/bfd/config.Y"
            { this_bfd_opts->mode = BGP_BFD_GRACEFUL; }
#line 13292 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1423: /* bfd_item: AUTHENTICATION bfd_auth_type  */
#line 197 "/home/kern/bird/bird/proto/bfd/config.Y"
                                { this_bfd_opts->auth_type = (yyvsp[0].i); }
#line 13298 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1424: /* bfd_item: password_list  */
#line 198 "/home/kern/bird/bird/proto/bfd/config.Y"
                 {}
#line 13304 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1427: /* bfd_opts_start: %empty  */
#line 207 "/home/kern/bird/bird/proto/bfd/config.Y"
{ reset_passwords(); }
#line 13310 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1428: /* bfd_opts_end: %empty  */
#line 210 "/home/kern/bird/bird/proto/bfd/config.Y"
{
  this_bfd_opts->passwords = get_passwords();

  if (!this_bfd_opts->auth_type != !this_bfd_opts->passwords)
    cf_warn("Authentication and password options should be used together");

  if (this_bfd_opts->passwords)
  {
    struct password_item *pass;
    WALK_LIST(pass, *this_bfd_opts->passwords)
    {
      if (pass->alg)
        cf_error("Password algorithm option not available in BFD protocol");

      pass->alg = bfd_auth_type_to_hash_alg[this_bfd_opts->auth_type];
    }
  }
}
#line 13333 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1431: /* cmd_SHOW_BFD_SESSIONS: SHOW BFD SESSIONS bfd_show_sessions_args END  */
#line 237 "/home/kern/bird/bird/proto/bfd/config.Y"
{ PROTO_WALK_CMD((yyvsp[-1].bssc)->name, &proto_bfd, p) bfd_show_sessions(p, (yyvsp[-1].bssc)); }
#line 13339 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1432: /* bfd_show_sessions_args: %empty  */
#line 249 "/home/kern/bird/bird/proto/bfd/config.Y"
               { (yyval.bssc) = cfg_allocz(sizeof(struct bfd_show_sessions_cmd)); }
#line 13345 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1433: /* bfd_show_sessions_args: bfd_show_sessions_args CF_SYM_KNOWN  */
#line 250 "/home/kern/bird/bird/proto/bfd/config.Y"
                                       { cf_assert_symbol((yyvsp[0].s), SYM_PROTO); (yyval.bssc)->name = (yyvsp[0].s); }
#line 13351 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1434: /* bfd_show_sessions_args: bfd_show_sessions_args ADDRESS net_or_ipa  */
#line 251 "/home/kern/bird/bird/proto/bfd/config.Y"
                                             { net_copy(&((yyval.bssc)->address), &((yyvsp[0].net))); }
#line 13357 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1435: /* bfd_show_sessions_args: bfd_show_sessions_args INTERFACE text  */
#line 252 "/home/kern/bird/bird/proto/bfd/config.Y"
                                         { (yyval.bssc)->iface = if_get_by_name((yyvsp[0].t)); }
#line 13363 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1436: /* bfd_show_sessions_args: bfd_show_sessions_args DEV text  */
#line 253 "/home/kern/bird/bird/proto/bfd/config.Y"
                                   { (yyval.bssc)->iface = if_get_by_name((yyvsp[0].t)); }
#line 13369 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1437: /* bfd_show_sessions_args: bfd_show_sessions_args ALL  */
#line 254 "/home/kern/bird/bird/proto/bfd/config.Y"
                              { (yyval.bssc)->verbose = 1; }
#line 13375 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1438: /* bfd_show_sessions_args: bfd_show_sessions_args IPV4  */
#line 255 "/home/kern/bird/bird/proto/bfd/config.Y"
                               { (yyval.bssc)->ipv4 = 1; if ((yyval.bssc)->ipv6) cf_error("Options 'ipv4' and 'ipv6' are mutually exclusive"); }
#line 13381 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1439: /* bfd_show_sessions_args: bfd_show_sessions_args IPV6  */
#line 256 "/home/kern/bird/bird/proto/bfd/config.Y"
                               { (yyval.bssc)->ipv6 = 1; if ((yyval.bssc)->ipv4) cf_error("Options 'ipv4' and 'ipv6' are mutually exclusive"); }
#line 13387 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1440: /* bfd_show_sessions_args: bfd_show_sessions_args DIRECT  */
#line 257 "/home/kern/bird/bird/proto/bfd/config.Y"
                                 { (yyval.bssc)->direct = 1; if ((yyval.bssc)->multihop) cf_error("Options 'direct' and 'multihop' are mutually exclusive"); }
#line 13393 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1441: /* bfd_show_sessions_args: bfd_show_sessions_args MULTIHOP  */
#line 258 "/home/kern/bird/bird/proto/bfd/config.Y"
                                   { (yyval.bssc)->multihop = 1; if ((yyval.bssc)->direct) cf_error("Options 'direct' and 'multihop' are mutually exclusive"); }
#line 13399 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1443: /* babel_proto_start: proto_start BABEL  */
#line 37 "/home/kern/bird/bird/proto/babel/config.Y"
{
  this_proto = proto_config_new(&proto_babel, (yyvsp[-1].i));
  init_list(&BABEL_CFG->iface_list);
  BABEL_CFG->hold_time = 1 S_;
}
#line 13409 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1447: /* babel_proto_item: RANDOMIZE ROUTER ID bool  */
#line 47 "/home/kern/bird/bird/proto/babel/config.Y"
                            { BABEL_CFG->randomize_router_id = (yyvsp[0].i); }
#line 13415 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1451: /* babel_iface_start: %empty  */
#line 60 "/home/kern/bird/bird/proto/babel/config.Y"
{
  this_ipatt = cfg_allocz(sizeof(struct babel_iface_config));
  add_tail(&BABEL_CFG->iface_list, NODE this_ipatt);
  init_list(&this_ipatt->ipn_list);
  reset_passwords();

  BABEL_IFACE->port = BABEL_PORT;
  BABEL_IFACE->type = BABEL_IFACE_TYPE_WIRED;
  BABEL_IFACE->limit = BABEL_HELLO_LIMIT;
  BABEL_IFACE->tx_tos = IP_PREC_INTERNET_CONTROL;
  BABEL_IFACE->tx_priority = sk_priority_control;
  BABEL_IFACE->rtt_min = BABEL_RTT_MIN;
  BABEL_IFACE->rtt_max = BABEL_RTT_MAX;
  BABEL_IFACE->rtt_decay = BABEL_RTT_DECAY;
  BABEL_IFACE->rtt_send = 1;
  BABEL_IFACE->check_link = 1;
  BABEL_IFACE->ext_next_hop = 1;
}
#line 13438 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1452: /* babel_iface_finish: %empty  */
#line 81 "/home/kern/bird/bird/proto/babel/config.Y"
{
  if (BABEL_IFACE->type == BABEL_IFACE_TYPE_WIRELESS)
  {
    if (!BABEL_IFACE->hello_interval)
      BABEL_IFACE->hello_interval = BABEL_HELLO_INTERVAL_WIRELESS;
    if (!BABEL_IFACE->rxcost)
      BABEL_IFACE->rxcost = BABEL_RXCOST_WIRELESS;
  }
  else
  {
    if (!BABEL_IFACE->hello_interval)
      BABEL_IFACE->hello_interval = BABEL_HELLO_INTERVAL_WIRED;
    if (!BABEL_IFACE->rxcost)
      BABEL_IFACE->rxcost = BABEL_RXCOST_WIRED;
    if (BABEL_IFACE->type == BABEL_IFACE_TYPE_TUNNEL && !BABEL_IFACE->rtt_cost)
      BABEL_IFACE->rtt_cost = BABEL_RXCOST_RTT;
  }

  if (BABEL_IFACE->rtt_cost && !BABEL_IFACE->rtt_send)
    cf_error("Can't set RTT cost when sending timestamps is disabled");

  if (BABEL_IFACE->rtt_min >= BABEL_IFACE->rtt_max)
    cf_error("Min RTT must be smaller than max RTT");

  /* Make sure we do not overflow the 16-bit centisec fields */
  if (!BABEL_IFACE->update_interval)
    BABEL_IFACE->update_interval = MIN_(BABEL_IFACE->hello_interval*BABEL_UPDATE_INTERVAL_FACTOR, BABEL_MAX_INTERVAL);
  BABEL_IFACE->ihu_interval = MIN_(BABEL_IFACE->hello_interval*BABEL_IHU_INTERVAL_FACTOR, BABEL_MAX_INTERVAL);

  BABEL_CFG->hold_time = MAX_(BABEL_CFG->hold_time, BABEL_IFACE->update_interval*BABEL_HOLD_TIME_FACTOR);

  BABEL_IFACE->passwords = get_passwords();

  if (!BABEL_IFACE->auth_type != !BABEL_IFACE->passwords)
    cf_error("Authentication and password options should be used together");

  if (BABEL_IFACE->passwords)
  {
    struct password_item *pass;
    uint len = 0, i = 0;

    WALK_LIST(pass, *BABEL_IFACE->passwords)
    {
      /* Set default crypto algorithm (HMAC-SHA256) */
      if (!pass->alg)
	pass->alg = ALG_HMAC_SHA256;

      if (!((pass->alg & ALG_HMAC) ||
	    (pass->alg == ALG_BLAKE2S_128) ||
	    (pass->alg == ALG_BLAKE2S_256) ||
	    (pass->alg == ALG_BLAKE2B_256) ||
	    (pass->alg == ALG_BLAKE2B_512)))
	cf_error("Only HMAC and Blake2 algorithms are supported");

      len += mac_type_length(pass->alg);
      i++;
    }

    BABEL_IFACE->mac_num_keys = i;
    BABEL_IFACE->mac_total_len = len;
  }

}
#line 13506 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1454: /* babel_iface_item: PORT expr  */
#line 147 "/home/kern/bird/bird/proto/babel/config.Y"
             { BABEL_IFACE->port = (yyvsp[0].i); if (((yyvsp[0].i)<1) || ((yyvsp[0].i)>65535)) cf_error("Invalid port number"); }
#line 13512 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1455: /* babel_iface_item: RXCOST expr  */
#line 148 "/home/kern/bird/bird/proto/babel/config.Y"
               { BABEL_IFACE->rxcost = (yyvsp[0].i); if (((yyvsp[0].i)<1) || ((yyvsp[0].i)>65535)) cf_error("Invalid rxcost"); }
#line 13518 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1456: /* babel_iface_item: LIMIT expr  */
#line 149 "/home/kern/bird/bird/proto/babel/config.Y"
              { BABEL_IFACE->limit = (yyvsp[0].i); if (((yyvsp[0].i)<1) || ((yyvsp[0].i)>16)) cf_error("Limit must be in range 1-16"); }
#line 13524 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1457: /* babel_iface_item: TYPE WIRED  */
#line 150 "/home/kern/bird/bird/proto/babel/config.Y"
              { BABEL_IFACE->type = BABEL_IFACE_TYPE_WIRED; }
#line 13530 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1458: /* babel_iface_item: TYPE WIRELESS  */
#line 151 "/home/kern/bird/bird/proto/babel/config.Y"
                 { BABEL_IFACE->type = BABEL_IFACE_TYPE_WIRELESS; }
#line 13536 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1459: /* babel_iface_item: TYPE TUNNEL  */
#line 152 "/home/kern/bird/bird/proto/babel/config.Y"
               { BABEL_IFACE->type = BABEL_IFACE_TYPE_TUNNEL; }
#line 13542 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1460: /* babel_iface_item: HELLO INTERVAL expr_us  */
#line 153 "/home/kern/bird/bird/proto/babel/config.Y"
                          { BABEL_IFACE->hello_interval = (yyvsp[0].time); if (((yyvsp[0].time)<BABEL_MIN_INTERVAL) || ((yyvsp[0].time)>BABEL_MAX_INTERVAL)) cf_error("Hello interval must be in range 10 ms - 655 s"); }
#line 13548 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1461: /* babel_iface_item: UPDATE INTERVAL expr_us  */
#line 154 "/home/kern/bird/bird/proto/babel/config.Y"
                           { BABEL_IFACE->update_interval = (yyvsp[0].time); if (((yyvsp[0].time)<BABEL_MIN_INTERVAL) || ((yyvsp[0].time)>BABEL_MAX_INTERVAL)) cf_error("Update interval must be in range 10 ms - 655 s"); }
#line 13554 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1462: /* babel_iface_item: RX BUFFER expr  */
#line 155 "/home/kern/bird/bird/proto/babel/config.Y"
                  { BABEL_IFACE->rx_buffer = (yyvsp[0].i); if (((yyvsp[0].i)<256) || ((yyvsp[0].i)>65535)) cf_error("RX buffer must be in range 256-65535"); }
#line 13560 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1463: /* babel_iface_item: TX LENGTH expr  */
#line 156 "/home/kern/bird/bird/proto/babel/config.Y"
                  { BABEL_IFACE->tx_length = (yyvsp[0].i); if (((yyvsp[0].i)<256) || ((yyvsp[0].i)>65535)) cf_error("TX length must be in range 256-65535"); }
#line 13566 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1464: /* babel_iface_item: TX tos  */
#line 157 "/home/kern/bird/bird/proto/babel/config.Y"
          { BABEL_IFACE->tx_tos = (yyvsp[0].i); }
#line 13572 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1465: /* babel_iface_item: TX PRIORITY expr  */
#line 158 "/home/kern/bird/bird/proto/babel/config.Y"
                    { BABEL_IFACE->tx_priority = (yyvsp[0].i); }
#line 13578 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1466: /* babel_iface_item: CHECK LINK bool  */
#line 159 "/home/kern/bird/bird/proto/babel/config.Y"
                   { BABEL_IFACE->check_link = (yyvsp[0].i); }
#line 13584 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1467: /* babel_iface_item: NEXT HOP IPV4 ipa  */
#line 160 "/home/kern/bird/bird/proto/babel/config.Y"
                     { BABEL_IFACE->next_hop_ip4 = (yyvsp[0].a); if (!ipa_is_ip4((yyvsp[0].a))) cf_error("Must be an IPv4 address"); }
#line 13590 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1468: /* babel_iface_item: NEXT HOP IPV6 ipa  */
#line 161 "/home/kern/bird/bird/proto/babel/config.Y"
                     { BABEL_IFACE->next_hop_ip6 = (yyvsp[0].a); if (!ipa_is_ip6((yyvsp[0].a))) cf_error("Must be an IPv6 address"); }
#line 13596 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1469: /* babel_iface_item: NEXT HOP PREFER NATIVE  */
#line 162 "/home/kern/bird/bird/proto/babel/config.Y"
                          { BABEL_IFACE->next_hop_prefer = BABEL_NHP_NATIVE; }
#line 13602 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1470: /* babel_iface_item: NEXT HOP PREFER IPV6  */
#line 163 "/home/kern/bird/bird/proto/babel/config.Y"
                        { BABEL_IFACE->next_hop_prefer = BABEL_NHP_IP6; }
#line 13608 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1471: /* babel_iface_item: EXTENDED NEXT HOP bool  */
#line 164 "/home/kern/bird/bird/proto/babel/config.Y"
                          { BABEL_IFACE->ext_next_hop = (yyvsp[0].i); }
#line 13614 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1472: /* babel_iface_item: AUTHENTICATION NONE  */
#line 165 "/home/kern/bird/bird/proto/babel/config.Y"
                       { BABEL_IFACE->auth_type = BABEL_AUTH_NONE; }
#line 13620 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1473: /* babel_iface_item: AUTHENTICATION MAC  */
#line 166 "/home/kern/bird/bird/proto/babel/config.Y"
                      { BABEL_IFACE->auth_type = BABEL_AUTH_MAC; BABEL_IFACE->auth_permissive = 0; }
#line 13626 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1474: /* babel_iface_item: AUTHENTICATION MAC PERMISSIVE  */
#line 167 "/home/kern/bird/bird/proto/babel/config.Y"
                                 { BABEL_IFACE->auth_type = BABEL_AUTH_MAC; BABEL_IFACE->auth_permissive = 1; }
#line 13632 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1475: /* babel_iface_item: RTT MIN expr_us  */
#line 168 "/home/kern/bird/bird/proto/babel/config.Y"
                   { BABEL_IFACE->rtt_min = (yyvsp[0].time); }
#line 13638 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1476: /* babel_iface_item: RTT MAX expr_us  */
#line 169 "/home/kern/bird/bird/proto/babel/config.Y"
                   { BABEL_IFACE->rtt_max = (yyvsp[0].time); }
#line 13644 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1477: /* babel_iface_item: RTT COST expr  */
#line 170 "/home/kern/bird/bird/proto/babel/config.Y"
                 { BABEL_IFACE->rtt_cost = (yyvsp[0].i); if ((yyvsp[0].i) >= BABEL_INFINITY) cf_error("RTT cost must be < 65535"); }
#line 13650 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1478: /* babel_iface_item: RTT DECAY expr  */
#line 171 "/home/kern/bird/bird/proto/babel/config.Y"
                  { BABEL_IFACE->rtt_decay = (yyvsp[0].i); if (((yyvsp[0].i) < 1) || ((yyvsp[0].i) > 256)) cf_error("RTT decay must be between 1-256"); }
#line 13656 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1479: /* babel_iface_item: SEND TIMESTAMPS bool  */
#line 172 "/home/kern/bird/bird/proto/babel/config.Y"
                        { BABEL_IFACE->rtt_send = (yyvsp[0].i); }
#line 13662 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1486: /* dynamic_attr: BABEL_METRIC  */
#line 190 "/home/kern/bird/bird/proto/babel/config.Y"
                           { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_BABEL_METRIC); }
#line 13668 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1488: /* cmd_SHOW_BABEL_INTERFACES: SHOW BABEL INTERFACES optproto opttext END  */
#line 195 "/home/kern/bird/bird/proto/babel/config.Y"
{ PROTO_WALK_CMD((yyvsp[-2].s), &proto_babel, p) babel_show_interfaces(p, (yyvsp[-1].t)); }
#line 13674 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1490: /* cmd_SHOW_BABEL_NEIGHBORS: SHOW BABEL NEIGHBORS optproto opttext END  */
#line 198 "/home/kern/bird/bird/proto/babel/config.Y"
{ PROTO_WALK_CMD((yyvsp[-2].s), &proto_babel, p) babel_show_neighbors(p, (yyvsp[-1].t)); }
#line 13680 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1492: /* cmd_SHOW_BABEL_ENTRIES: SHOW BABEL ENTRIES optproto opttext END  */
#line 201 "/home/kern/bird/bird/proto/babel/config.Y"
{ PROTO_WALK_CMD((yyvsp[-2].s), &proto_babel, p) babel_show_entries(p); }
#line 13686 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1494: /* cmd_SHOW_BABEL_ROUTES: SHOW BABEL ROUTES optproto opttext END  */
#line 204 "/home/kern/bird/bird/proto/babel/config.Y"
{ PROTO_WALK_CMD((yyvsp[-2].s), &proto_babel, p)  babel_show_routes(p); }
#line 13692 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1496: /* bgp_proto_start: proto_start BGP  */
#line 56 "/home/kern/bird/bird/proto/bgp/config.Y"
                                 {
     this_proto = proto_config_new(&proto_bgp, (yyvsp[-1].i));
     BGP_CFG->local_port = BGP_PORT;
     BGP_CFG->remote_port = BGP_PORT;
     BGP_CFG->multihop = -1;	/* undefined */
     BGP_CFG->hold_time = 240;
     BGP_CFG->initial_hold_time = 240;
     BGP_CFG->compare_path_lengths = 1;
     BGP_CFG->igp_metric = 1;
     BGP_CFG->connect_delay_time = 5;
     BGP_CFG->connect_retry_time = 120;
     BGP_CFG->error_amnesia_time = 300;
     BGP_CFG->error_delay_time_min = 60;
     BGP_CFG->error_delay_time_max = 300;
     BGP_CFG->enable_refresh = 1;
     BGP_CFG->enable_enhanced_refresh = 1;
     BGP_CFG->enable_as4 = 1;
     BGP_CFG->enable_hostname = 0;
     BGP_CFG->capabilities = 2;
     BGP_CFG->interpret_communities = 1;
     BGP_CFG->allow_as_sets = 0;
     BGP_CFG->default_local_pref = 100;
     BGP_CFG->gr_mode = BGP_GR_AWARE;
     BGP_CFG->gr_time = 120;
     BGP_CFG->min_gr_time = 0;
     BGP_CFG->max_gr_time = ~0U;
     BGP_CFG->llgr_mode = -1;
     BGP_CFG->llgr_time = 3600;
     BGP_CFG->min_llgr_time = 0;
     BGP_CFG->max_llgr_time = ~0U;
     BGP_CFG->setkey = 1;
     BGP_CFG->local_role = BGP_ROLE_UNDEFINED;
     BGP_CFG->dynamic_name = "dynbgp";
     BGP_CFG->check_link = -1;
     BGP_CFG->send_hold_time = -1;
   }
#line 13733 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1498: /* bgp_loc_opts: bgp_loc_opts PORT expr  */
#line 96 "/home/kern/bird/bird/proto/bgp/config.Y"
                          { BGP_CFG->local_port = (yyvsp[0].i); if (((yyvsp[0].i)<1) || ((yyvsp[0].i)>65535)) cf_error("Invalid port number"); }
#line 13739 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1499: /* bgp_loc_opts: bgp_loc_opts AS expr  */
#line 97 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { BGP_CFG->local_as = (yyvsp[0].i); }
#line 13745 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1501: /* bgp_nbr_opts: bgp_nbr_opts PORT expr  */
#line 102 "/home/kern/bird/bird/proto/bgp/config.Y"
                          { BGP_CFG->remote_port = (yyvsp[0].i); if (((yyvsp[0].i)<1) || ((yyvsp[0].i)>65535)) cf_error("Invalid port number"); }
#line 13751 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1502: /* bgp_nbr_opts: bgp_nbr_opts AS expr  */
#line 103 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { BGP_CFG->remote_as = (yyvsp[0].i); }
#line 13757 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1503: /* bgp_nbr_opts: bgp_nbr_opts INTERNAL  */
#line 104 "/home/kern/bird/bird/proto/bgp/config.Y"
                         { BGP_CFG->peer_type = BGP_PT_INTERNAL; }
#line 13763 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1504: /* bgp_nbr_opts: bgp_nbr_opts EXTERNAL  */
#line 105 "/home/kern/bird/bird/proto/bgp/config.Y"
                         { BGP_CFG->peer_type = BGP_PT_EXTERNAL; }
#line 13769 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1505: /* bgp_cease_mask: bool  */
#line 110 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.i) = (yyvsp[0].i) ? ~(1 << 7) : 0; }
#line 13775 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1506: /* bgp_cease_mask: '{' bgp_cease_list '}'  */
#line 111 "/home/kern/bird/bird/proto/bgp/config.Y"
                          { (yyval.i) = (yyvsp[-1].i); }
#line 13781 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1508: /* bgp_cease_list: bgp_cease_list ',' bgp_cease_flag  */
#line 116 "/home/kern/bird/bird/proto/bgp/config.Y"
                                     { (yyval.i) = (yyvsp[-2].i) | (yyvsp[0].i); }
#line 13787 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1509: /* bgp_cease_flag: CEASE  */
#line 120 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { (yyval.i) = 1 << 0; }
#line 13793 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1510: /* bgp_cease_flag: PREFIX LIMIT HIT  */
#line 121 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { (yyval.i) = 1 << 1; }
#line 13799 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1511: /* bgp_cease_flag: ADMINISTRATIVE SHUTDOWN  */
#line 122 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { (yyval.i) = 1 << 2; }
#line 13805 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1512: /* bgp_cease_flag: PEER DECONFIGURED  */
#line 123 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { (yyval.i) = 1 << 3; }
#line 13811 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1513: /* bgp_cease_flag: ADMINISTRATIVE RESET  */
#line 124 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { (yyval.i) = 1 << 4; }
#line 13817 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1514: /* bgp_cease_flag: CONNECTION REJECTED  */
#line 125 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { (yyval.i) = 1 << 5; }
#line 13823 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1515: /* bgp_cease_flag: CONFIGURATION CHANGE  */
#line 126 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { (yyval.i) = 1 << 6; }
#line 13829 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1516: /* bgp_cease_flag: CONNECTION COLLISION  */
#line 127 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { (yyval.i) = 1 << 7; }
#line 13835 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1517: /* bgp_cease_flag: OUT OF RESOURCES  */
#line 128 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { (yyval.i) = 1 << 8; }
#line 13841 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1518: /* bgp_auth_type: NONE  */
#line 132 "/home/kern/bird/bird/proto/bgp/config.Y"
                { (yyval.i) = BGP_AUTH_NONE; }
#line 13847 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1519: /* bgp_auth_type: MD5  */
#line 133 "/home/kern/bird/bird/proto/bgp/config.Y"
                { (yyval.i) = BGP_AUTH_MD5; }
#line 13853 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1520: /* bgp_auth_type: AO  */
#line 134 "/home/kern/bird/bird/proto/bgp/config.Y"
                { (yyval.i) = BGP_AUTH_AO; }
#line 13859 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1521: /* bgp_role_name: PEER  */
#line 138 "/home/kern/bird/bird/proto/bgp/config.Y"
             { (yyval.i) = BGP_ROLE_PEER; }
#line 13865 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1522: /* bgp_role_name: PROVIDER  */
#line 139 "/home/kern/bird/bird/proto/bgp/config.Y"
             { (yyval.i) = BGP_ROLE_PROVIDER; }
#line 13871 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1523: /* bgp_role_name: CUSTOMER  */
#line 140 "/home/kern/bird/bird/proto/bgp/config.Y"
             { (yyval.i) = BGP_ROLE_CUSTOMER; }
#line 13877 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1524: /* bgp_role_name: RS_SERVER  */
#line 141 "/home/kern/bird/bird/proto/bgp/config.Y"
             { (yyval.i) = BGP_ROLE_RS_SERVER; }
#line 13883 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1525: /* bgp_role_name: RS_CLIENT  */
#line 142 "/home/kern/bird/bird/proto/bgp/config.Y"
             { (yyval.i) = BGP_ROLE_RS_CLIENT; }
#line 13889 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1531: /* bgp_proto: bgp_proto LOCAL ipa ipa_scope bgp_loc_opts ';'  */
#line 151 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                  {
     BGP_CFG->local_ip = (yyvsp[-3].a);
     if ((yyvsp[-2].iface)) BGP_CFG->iface = (yyvsp[-2].iface);
   }
#line 13898 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1533: /* bgp_proto: bgp_proto NEIGHBOR ipa ipa_scope bgp_nbr_opts ';'  */
#line 156 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                     {
     if (ipa_nonzero(BGP_CFG->remote_ip) || BGP_CFG->remote_range)
       cf_error("Only one neighbor per BGP instance is allowed");
     BGP_CFG->remote_ip = (yyvsp[-3].a);
     if ((yyvsp[-2].iface)) BGP_CFG->iface = (yyvsp[-2].iface);
   }
#line 13909 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1534: /* bgp_proto: bgp_proto NEIGHBOR RANGE net_ip bgp_nbr_opts ';'  */
#line 162 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                    {
     if (ipa_nonzero(BGP_CFG->remote_ip) || BGP_CFG->remote_range)
       cf_error("Only one neighbor per BGP instance is allowed");
     net_addr *n = cfg_alloc((yyvsp[-2].net).length);
     net_copy(n, &((yyvsp[-2].net)));
     BGP_CFG->remote_range = n;
   }
#line 13921 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1535: /* bgp_proto: bgp_proto INTERFACE text ';'  */
#line 169 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { BGP_CFG->iface = if_get_by_name((yyvsp[-1].t)); }
#line 13927 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1536: /* bgp_proto: bgp_proto RR CLUSTER ID idval ';'  */
#line 170 "/home/kern/bird/bird/proto/bgp/config.Y"
                                     { BGP_CFG->rr_cluster_id = (yyvsp[-1].i32); }
#line 13933 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1537: /* bgp_proto: bgp_proto RR CLIENT bool ';'  */
#line 171 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { BGP_CFG->rr_client = (yyvsp[-1].i); }
#line 13939 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1538: /* bgp_proto: bgp_proto RS CLIENT bool ';'  */
#line 172 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { BGP_CFG->rs_client = (yyvsp[-1].i); }
#line 13945 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1539: /* bgp_proto: bgp_proto CONFEDERATION expr ';'  */
#line 173 "/home/kern/bird/bird/proto/bgp/config.Y"
                                    { BGP_CFG->confederation = (yyvsp[-1].i); }
#line 13951 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1540: /* bgp_proto: bgp_proto CONFEDERATION MEMBER bool ';'  */
#line 174 "/home/kern/bird/bird/proto/bgp/config.Y"
                                           { BGP_CFG->confederation_member = (yyvsp[-1].i); }
#line 13957 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1541: /* bgp_proto: bgp_proto HOLD TIME expr ';'  */
#line 175 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { BGP_CFG->hold_time = (yyvsp[-1].i); if (((yyvsp[-1].i) && (yyvsp[-1].i)<3) || ((yyvsp[-1].i)>65535)) cf_error("Hold time must be in range 3-65535 or zero"); }
#line 13963 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1542: /* bgp_proto: bgp_proto MIN HOLD TIME expr ';'  */
#line 176 "/home/kern/bird/bird/proto/bgp/config.Y"
                                    { BGP_CFG->min_hold_time = (yyvsp[-1].i); }
#line 13969 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1543: /* bgp_proto: bgp_proto STARTUP HOLD TIME expr ';'  */
#line 177 "/home/kern/bird/bird/proto/bgp/config.Y"
                                        { BGP_CFG->initial_hold_time = (yyvsp[-1].i); }
#line 13975 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1544: /* bgp_proto: bgp_proto DIRECT ';'  */
#line 178 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { BGP_CFG->multihop = 0; }
#line 13981 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1545: /* bgp_proto: bgp_proto MULTIHOP ';'  */
#line 179 "/home/kern/bird/bird/proto/bgp/config.Y"
                          { BGP_CFG->multihop = 64; }
#line 13987 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1546: /* bgp_proto: bgp_proto MULTIHOP expr ';'  */
#line 180 "/home/kern/bird/bird/proto/bgp/config.Y"
                               { BGP_CFG->multihop = (yyvsp[-1].i); if (((yyvsp[-1].i)<1) || ((yyvsp[-1].i)>255)) cf_error("Multihop must be in range 1-255"); }
#line 13993 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1547: /* bgp_proto: bgp_proto DYNAMIC NAME text ';'  */
#line 181 "/home/kern/bird/bird/proto/bgp/config.Y"
                                   {
     if (strchr((yyvsp[-1].t), '%')) cf_error("Forbidden character '%%' in dynamic name");
     if (strlen((yyvsp[-1].t)) > (SYM_MAX_LEN - 16)) cf_error("Dynamic name too long");
     BGP_CFG->dynamic_name = (yyvsp[-1].t);
   }
#line 14003 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1548: /* bgp_proto: bgp_proto DYNAMIC NAME DIGITS expr ';'  */
#line 186 "/home/kern/bird/bird/proto/bgp/config.Y"
                                          { BGP_CFG->dynamic_name_digits = (yyvsp[-1].i); if ((yyvsp[-1].i)>10) cf_error("Dynamic name digits must be at most 10"); }
#line 14009 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1549: /* bgp_proto: bgp_proto STRICT BIND bool ';'  */
#line 187 "/home/kern/bird/bird/proto/bgp/config.Y"
                                  { BGP_CFG->strict_bind = (yyvsp[-1].i); }
#line 14015 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1550: /* bgp_proto: bgp_proto FREE BIND bool ';'  */
#line 188 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { BGP_CFG->free_bind = (yyvsp[-1].i); }
#line 14021 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1551: /* bgp_proto: bgp_proto PATH METRIC bool ';'  */
#line 189 "/home/kern/bird/bird/proto/bgp/config.Y"
                                  { BGP_CFG->compare_path_lengths = (yyvsp[-1].i); }
#line 14027 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1552: /* bgp_proto: bgp_proto MED METRIC bool ';'  */
#line 190 "/home/kern/bird/bird/proto/bgp/config.Y"
                                 { BGP_CFG->med_metric = (yyvsp[-1].i); }
#line 14033 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1553: /* bgp_proto: bgp_proto IGP METRIC bool ';'  */
#line 191 "/home/kern/bird/bird/proto/bgp/config.Y"
                                 { BGP_CFG->igp_metric = (yyvsp[-1].i); }
#line 14039 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1554: /* bgp_proto: bgp_proto PREFER OLDER bool ';'  */
#line 192 "/home/kern/bird/bird/proto/bgp/config.Y"
                                   { BGP_CFG->prefer_older = (yyvsp[-1].i); }
#line 14045 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1555: /* bgp_proto: bgp_proto DETERMINISTIC MED bool ';'  */
#line 193 "/home/kern/bird/bird/proto/bgp/config.Y"
                                        { BGP_CFG->deterministic_med = (yyvsp[-1].i); }
#line 14051 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1556: /* bgp_proto: bgp_proto DEFAULT BGP_MED expr ';'  */
#line 194 "/home/kern/bird/bird/proto/bgp/config.Y"
                                      { BGP_CFG->default_med = (yyvsp[-1].i); }
#line 14057 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1557: /* bgp_proto: bgp_proto DEFAULT BGP_LOCAL_PREF expr ';'  */
#line 195 "/home/kern/bird/bird/proto/bgp/config.Y"
                                             { BGP_CFG->default_local_pref = (yyvsp[-1].i); }
#line 14063 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1558: /* bgp_proto: bgp_proto SOURCE ADDRESS ipa ';'  */
#line 196 "/home/kern/bird/bird/proto/bgp/config.Y"
                                    { BGP_CFG->local_ip = (yyvsp[-1].a); }
#line 14069 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1559: /* bgp_proto: bgp_proto START DELAY TIME expr ';'  */
#line 197 "/home/kern/bird/bird/proto/bgp/config.Y"
                                       { BGP_CFG->connect_delay_time = (yyvsp[-1].i); cf_warn("%s: Start delay time option is deprecated, use connect delay time", this_proto->name); }
#line 14075 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1560: /* bgp_proto: bgp_proto CONNECT DELAY TIME expr ';'  */
#line 198 "/home/kern/bird/bird/proto/bgp/config.Y"
                                         { BGP_CFG->connect_delay_time = (yyvsp[-1].i); }
#line 14081 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1561: /* bgp_proto: bgp_proto CONNECT RETRY TIME expr ';'  */
#line 199 "/home/kern/bird/bird/proto/bgp/config.Y"
                                         { BGP_CFG->connect_retry_time = (yyvsp[-1].i); }
#line 14087 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1562: /* bgp_proto: bgp_proto KEEPALIVE TIME expr ';'  */
#line 200 "/home/kern/bird/bird/proto/bgp/config.Y"
                                     { BGP_CFG->keepalive_time = (yyvsp[-1].i); if (((yyvsp[-1].i)<1) || ((yyvsp[-1].i)>65535)) cf_error("Keepalive time must be in range 1-65535"); }
#line 14093 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1563: /* bgp_proto: bgp_proto MIN KEEPALIVE TIME expr ';'  */
#line 201 "/home/kern/bird/bird/proto/bgp/config.Y"
                                         { BGP_CFG->min_keepalive_time = (yyvsp[-1].i); }
#line 14099 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1564: /* bgp_proto: bgp_proto SEND HOLD TIME expr ';'  */
#line 202 "/home/kern/bird/bird/proto/bgp/config.Y"
                                    { BGP_CFG->send_hold_time = (yyvsp[-1].i); }
#line 14105 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1565: /* bgp_proto: bgp_proto ERROR FORGET TIME expr ';'  */
#line 203 "/home/kern/bird/bird/proto/bgp/config.Y"
                                        { BGP_CFG->error_amnesia_time = (yyvsp[-1].i); }
#line 14111 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1566: /* bgp_proto: bgp_proto ERROR WAIT TIME expr ',' expr ';'  */
#line 204 "/home/kern/bird/bird/proto/bgp/config.Y"
                                               { BGP_CFG->error_delay_time_min = (yyvsp[-3].i); BGP_CFG->error_delay_time_max = (yyvsp[-1].i); }
#line 14117 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1567: /* bgp_proto: bgp_proto DISABLE AFTER ERROR bool ';'  */
#line 205 "/home/kern/bird/bird/proto/bgp/config.Y"
                                          { BGP_CFG->disable_after_error = (yyvsp[-1].i); }
#line 14123 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1568: /* bgp_proto: bgp_proto DISABLE AFTER CEASE bgp_cease_mask ';'  */
#line 206 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                    { BGP_CFG->disable_after_cease = (yyvsp[-1].i); }
#line 14129 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1569: /* bgp_proto: bgp_proto ENABLE ROUTE REFRESH bool ';'  */
#line 207 "/home/kern/bird/bird/proto/bgp/config.Y"
                                           { BGP_CFG->enable_refresh = (yyvsp[-1].i); }
#line 14135 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1570: /* bgp_proto: bgp_proto ENABLE ENHANCED ROUTE REFRESH bool ';'  */
#line 208 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                    { BGP_CFG->enable_enhanced_refresh = (yyvsp[-1].i); }
#line 14141 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1571: /* bgp_proto: bgp_proto ENABLE AS4 bool ';'  */
#line 209 "/home/kern/bird/bird/proto/bgp/config.Y"
                                 { BGP_CFG->enable_as4 = (yyvsp[-1].i); }
#line 14147 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1572: /* bgp_proto: bgp_proto ENABLE EXTENDED MESSAGES bool ';'  */
#line 210 "/home/kern/bird/bird/proto/bgp/config.Y"
                                               { BGP_CFG->enable_extended_messages = (yyvsp[-1].i); }
#line 14153 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1573: /* bgp_proto: bgp_proto ADVERTISE HOSTNAME bool ';'  */
#line 211 "/home/kern/bird/bird/proto/bgp/config.Y"
                                         { BGP_CFG->enable_hostname = (yyvsp[-1].i); }
#line 14159 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1574: /* bgp_proto: bgp_proto REQUIRE ROUTE REFRESH bool ';'  */
#line 212 "/home/kern/bird/bird/proto/bgp/config.Y"
                                            { BGP_CFG->require_refresh = (yyvsp[-1].i); }
#line 14165 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1575: /* bgp_proto: bgp_proto REQUIRE ENHANCED ROUTE REFRESH bool ';'  */
#line 213 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                     { BGP_CFG->require_enhanced_refresh = (yyvsp[-1].i); }
#line 14171 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1576: /* bgp_proto: bgp_proto REQUIRE AS4 bool ';'  */
#line 214 "/home/kern/bird/bird/proto/bgp/config.Y"
                                  { BGP_CFG->require_as4 = (yyvsp[-1].i); }
#line 14177 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1577: /* bgp_proto: bgp_proto REQUIRE EXTENDED MESSAGES bool ';'  */
#line 215 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                { BGP_CFG->require_extended_messages = (yyvsp[-1].i); }
#line 14183 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1578: /* bgp_proto: bgp_proto REQUIRE HOSTNAME bool ';'  */
#line 216 "/home/kern/bird/bird/proto/bgp/config.Y"
                                       { BGP_CFG->require_hostname = (yyvsp[-1].i); }
#line 14189 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1579: /* bgp_proto: bgp_proto REQUIRE GRACEFUL RESTART bool ';'  */
#line 217 "/home/kern/bird/bird/proto/bgp/config.Y"
                                               { BGP_CFG->require_gr = (yyvsp[-1].i); }
#line 14195 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1580: /* bgp_proto: bgp_proto REQUIRE LONG LIVED GRACEFUL RESTART bool ';'  */
#line 218 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                          { BGP_CFG->require_llgr = (yyvsp[-1].i); }
#line 14201 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1581: /* bgp_proto: bgp_proto CAPABILITIES bool ';'  */
#line 219 "/home/kern/bird/bird/proto/bgp/config.Y"
                                   { BGP_CFG->capabilities = (yyvsp[-1].i); }
#line 14207 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1582: /* bgp_proto: bgp_proto AUTHENTICATION bgp_auth_type ';'  */
#line 220 "/home/kern/bird/bird/proto/bgp/config.Y"
                                              { BGP_CFG->auth_type = (yyvsp[-1].i); }
#line 14213 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1584: /* bgp_proto: bgp_proto PASSWORD text ';'  */
#line 222 "/home/kern/bird/bird/proto/bgp/config.Y"
                               { BGP_CFG->password = (yyvsp[-1].t); }
#line 14219 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1585: /* bgp_proto: bgp_proto SETKEY bool ';'  */
#line 223 "/home/kern/bird/bird/proto/bgp/config.Y"
                             { BGP_CFG->setkey = (yyvsp[-1].i); }
#line 14225 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1586: /* bgp_proto: bgp_proto PASSIVE bool ';'  */
#line 224 "/home/kern/bird/bird/proto/bgp/config.Y"
                              { BGP_CFG->passive = (yyvsp[-1].i); }
#line 14231 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1587: /* bgp_proto: bgp_proto INTERPRET COMMUNITIES bool ';'  */
#line 225 "/home/kern/bird/bird/proto/bgp/config.Y"
                                            { BGP_CFG->interpret_communities = (yyvsp[-1].i); }
#line 14237 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1588: /* bgp_proto: bgp_proto ALLOW LOCAL AS ';'  */
#line 226 "/home/kern/bird/bird/proto/bgp/config.Y"
                                { BGP_CFG->allow_local_as = -1; }
#line 14243 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1589: /* bgp_proto: bgp_proto ALLOW LOCAL AS expr ';'  */
#line 227 "/home/kern/bird/bird/proto/bgp/config.Y"
                                     { BGP_CFG->allow_local_as = (yyvsp[-1].i); }
#line 14249 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1590: /* bgp_proto: bgp_proto ALLOW BGP_LOCAL_PREF bool ';'  */
#line 228 "/home/kern/bird/bird/proto/bgp/config.Y"
                                           { BGP_CFG->allow_local_pref = (yyvsp[-1].i); }
#line 14255 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1591: /* bgp_proto: bgp_proto ALLOW BGP_MED bool ';'  */
#line 229 "/home/kern/bird/bird/proto/bgp/config.Y"
                                    { BGP_CFG->allow_med = (yyvsp[-1].i); }
#line 14261 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1592: /* bgp_proto: bgp_proto ALLOW AS SETS bool ';'  */
#line 230 "/home/kern/bird/bird/proto/bgp/config.Y"
                                    { BGP_CFG->allow_as_sets = (yyvsp[-1].i); }
#line 14267 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1593: /* bgp_proto: bgp_proto GRACEFUL RESTART bool ';'  */
#line 231 "/home/kern/bird/bird/proto/bgp/config.Y"
                                       { BGP_CFG->gr_mode = (yyvsp[-1].i); }
#line 14273 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1594: /* bgp_proto: bgp_proto GRACEFUL RESTART AWARE ';'  */
#line 232 "/home/kern/bird/bird/proto/bgp/config.Y"
                                        { BGP_CFG->gr_mode = BGP_GR_AWARE; }
#line 14279 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1595: /* bgp_proto: bgp_proto GRACEFUL RESTART TIME expr ';'  */
#line 233 "/home/kern/bird/bird/proto/bgp/config.Y"
                                            { BGP_CFG->gr_time = (yyvsp[-1].i); if ((yyvsp[-1].i) >= (1 << 12)) cf_error("Graceful restart time must be less than 4096"); }
#line 14285 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1596: /* bgp_proto: bgp_proto MIN GRACEFUL RESTART TIME expr ';'  */
#line 234 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                { BGP_CFG->min_gr_time = (yyvsp[-1].i); if ((yyvsp[-1].i) >= (1 << 12)) cf_error("Min graceful restart time must be less than 4096"); }
#line 14291 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1597: /* bgp_proto: bgp_proto MAX GRACEFUL RESTART TIME expr ';'  */
#line 235 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                { BGP_CFG->max_gr_time = (yyvsp[-1].i); if ((yyvsp[-1].i) >= (1 << 12)) cf_error("Max graceful restart time must be less than 4096"); }
#line 14297 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1598: /* bgp_proto: bgp_proto LONG LIVED GRACEFUL RESTART bool ';'  */
#line 236 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                  { BGP_CFG->llgr_mode = (yyvsp[-1].i); }
#line 14303 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1599: /* bgp_proto: bgp_proto LONG LIVED GRACEFUL RESTART AWARE ';'  */
#line 237 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                   { BGP_CFG->llgr_mode = BGP_LLGR_AWARE; }
#line 14309 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1600: /* bgp_proto: bgp_proto LONG LIVED STALE TIME expr ';'  */
#line 238 "/home/kern/bird/bird/proto/bgp/config.Y"
                                            { BGP_CFG->llgr_time = (yyvsp[-1].i); if ((yyvsp[-1].i) >= (1 << 24)) cf_error("Long-lived stale time must be less than 2^24"); }
#line 14315 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1601: /* bgp_proto: bgp_proto MIN LONG LIVED STALE TIME expr ';'  */
#line 239 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                { BGP_CFG->min_llgr_time = (yyvsp[-1].i); if ((yyvsp[-1].i) >= (1 << 24)) cf_error("Min long-lived stale time must be less than 2^24"); }
#line 14321 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1602: /* bgp_proto: bgp_proto MAX LONG LIVED STALE TIME expr ';'  */
#line 240 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                { BGP_CFG->max_llgr_time = (yyvsp[-1].i); if ((yyvsp[-1].i) >= (1 << 24)) cf_error("Max long-lived stale time must be less than 2^24"); }
#line 14327 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1603: /* bgp_proto: bgp_proto TTL SECURITY bool ';'  */
#line 241 "/home/kern/bird/bird/proto/bgp/config.Y"
                                   { BGP_CFG->ttl_security = (yyvsp[-1].i); }
#line 14333 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1604: /* bgp_proto: bgp_proto CHECK LINK bool ';'  */
#line 242 "/home/kern/bird/bird/proto/bgp/config.Y"
                                 { BGP_CFG->check_link = (yyvsp[-1].i); }
#line 14339 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1605: /* bgp_proto: bgp_proto BFD bool ';'  */
#line 243 "/home/kern/bird/bird/proto/bgp/config.Y"
                          { if ((yyvsp[-1].i)) init_bfd_opts(&BGP_CFG->bfd); else BGP_CFG->bfd = NULL; }
#line 14345 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1606: /* bgp_proto: bgp_proto BFD GRACEFUL ';'  */
#line 244 "/home/kern/bird/bird/proto/bgp/config.Y"
                              { init_bfd_opts(&BGP_CFG->bfd); BGP_CFG->bfd->mode = BGP_BFD_GRACEFUL; }
#line 14351 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1607: /* $@14: %empty  */
#line 245 "/home/kern/bird/bird/proto/bgp/config.Y"
                 { open_bfd_opts(&BGP_CFG->bfd); }
#line 14357 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1608: /* $@15: %empty  */
#line 245 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                            { close_bfd_opts(); }
#line 14363 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1610: /* bgp_proto: bgp_proto ENFORCE FIRST AS bool ';'  */
#line 246 "/home/kern/bird/bird/proto/bgp/config.Y"
                                       { BGP_CFG->enforce_first_as = (yyvsp[-1].i); }
#line 14369 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1611: /* bgp_proto: bgp_proto LOCAL ROLE bgp_role_name ';'  */
#line 247 "/home/kern/bird/bird/proto/bgp/config.Y"
                                          { BGP_CFG->local_role = (yyvsp[-1].i); }
#line 14375 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1612: /* bgp_proto: bgp_proto REQUIRE ROLES bool ';'  */
#line 248 "/home/kern/bird/bird/proto/bgp/config.Y"
                                    { BGP_CFG->require_roles = (yyvsp[-1].i); }
#line 14381 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1613: /* bgp_proto: bgp_proto DISABLE RX bool ';'  */
#line 249 "/home/kern/bird/bird/proto/bgp/config.Y"
                                 { BGP_CFG->disable_rx = (yyvsp[-1].i); }
#line 14387 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1614: /* bgp_afi: IPV4  */
#line 253 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_IPV4; }
#line 14393 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1615: /* bgp_afi: IPV6  */
#line 254 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_IPV6; }
#line 14399 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1616: /* bgp_afi: IPV4 MULTICAST  */
#line 255 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_IPV4_MC; }
#line 14405 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1617: /* bgp_afi: IPV6 MULTICAST  */
#line 256 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_IPV6_MC; }
#line 14411 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1618: /* bgp_afi: IPV4 MPLS  */
#line 257 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_IPV4_MPLS; }
#line 14417 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1619: /* bgp_afi: IPV6 MPLS  */
#line 258 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_IPV6_MPLS; }
#line 14423 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1620: /* bgp_afi: VPN4 MPLS  */
#line 259 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_VPN4_MPLS; }
#line 14429 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1621: /* bgp_afi: VPN6 MPLS  */
#line 260 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_VPN6_MPLS; }
#line 14435 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1622: /* bgp_afi: VPN4 MULTICAST  */
#line 261 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_VPN4_MC; }
#line 14441 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1623: /* bgp_afi: VPN6 MULTICAST  */
#line 262 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_VPN6_MC; }
#line 14447 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1624: /* bgp_afi: FLOW4  */
#line 263 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_FLOW4; }
#line 14453 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1625: /* bgp_afi: FLOW6  */
#line 264 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { (yyval.i32) = BGP_AF_FLOW6; }
#line 14459 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1626: /* tcp_ao_key_start: KEY  */
#line 267 "/home/kern/bird/bird/proto/bgp/config.Y"
                      {
  this_ao_key = cfg_allocz(sizeof(struct ao_config));
  *next_ao_key = this_ao_key;
  next_ao_key = &(this_ao_key->next);

  this_ao_key->key.send_id = -1;
  this_ao_key->key.recv_id = -1;
  this_ao_key->key.algorithm = ALG_HMAC_SHA1;
}
#line 14473 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1627: /* tcp_ao_key_opt: ID expr ';'  */
#line 278 "/home/kern/bird/bird/proto/bgp/config.Y"
               {
     if ((yyvsp[-1].i) > 255)
       cf_error("Key ID must be in range 0-255");
     this_ao_key->key.send_id = (yyvsp[-1].i);
     this_ao_key->key.recv_id = (yyvsp[-1].i);
   }
#line 14484 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1628: /* tcp_ao_key_opt: SEND ID expr ';'  */
#line 284 "/home/kern/bird/bird/proto/bgp/config.Y"
                    {
     if ((yyvsp[-1].i) > 255)
       cf_error("Send ID must be in range 0-255");
     this_ao_key->key.send_id = (yyvsp[-1].i);
   }
#line 14494 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1629: /* tcp_ao_key_opt: RECV ID expr ';'  */
#line 289 "/home/kern/bird/bird/proto/bgp/config.Y"
                    {
     if ((yyvsp[-1].i) > 255)
       cf_error("Recv ID must be in range 0-255");
     this_ao_key->key.recv_id = (yyvsp[-1].i);
   }
#line 14504 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1630: /* tcp_ao_key_opt: ALGORITHM tcp_ao_algorithm ';'  */
#line 294 "/home/kern/bird/bird/proto/bgp/config.Y"
                                  {
     if (!tcp_ao_alg_known((yyvsp[-1].i)))
       cf_error("Unknown algorithm for TCP-AO");
     this_ao_key->key.algorithm = (yyvsp[-1].i);
   }
#line 14514 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1631: /* tcp_ao_key_opt: SECRET bytestring_or_text ';'  */
#line 299 "/home/kern/bird/bird/proto/bgp/config.Y"
                                 {
     if ((yyvsp[-1].v).type == T_BYTESTRING)
     {
       this_ao_key->key.key = (yyvsp[-1].v).val.bs->data;
       this_ao_key->key.keylen = (yyvsp[-1].v).val.bs->length;
     }
     else if ((yyvsp[-1].v).type == T_STRING)
     {
       this_ao_key->key.key = (yyvsp[-1].v).val.s;
       this_ao_key->key.keylen = strlen((yyvsp[-1].v).val.s);
     }
     else bug("Bad bytestring_or_text");

     if (this_ao_key->key.keylen > AO_MAX_KEY_LENGTH)
       cf_error("TCP-AO secret too long");
   }
#line 14535 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1632: /* tcp_ao_key_opt: DEPRECATED ';'  */
#line 315 "/home/kern/bird/bird/proto/bgp/config.Y"
                  {
     if (this_ao_key->key.preference > 0)
       cf_error("Key cannot be both preferred and deprecated");
     this_ao_key->key.preference = -1;
   }
#line 14545 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1633: /* tcp_ao_key_opt: PREFERRED ';'  */
#line 320 "/home/kern/bird/bird/proto/bgp/config.Y"
                 {
     if (this_ao_key->key.preference < 0)
       cf_error("Key cannot be both preferred and deprecated");
     this_ao_key->key.preference = 1;
   }
#line 14555 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1634: /* tcp_ao_algorithm: password_algorithm  */
#line 328 "/home/kern/bird/bird/proto/bgp/config.Y"
                      { (yyval.i) = (yyvsp[0].i); }
#line 14561 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1635: /* tcp_ao_algorithm: CMAC AES128  */
#line 329 "/home/kern/bird/bird/proto/bgp/config.Y"
               { (yyval.i) = ALG_CMAC_AES128_AO; }
#line 14567 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1638: /* tcp_ao_key_end: %empty  */
#line 337 "/home/kern/bird/bird/proto/bgp/config.Y"
                {
  struct ao_config *key = this_ao_key;
  this_ao_key = NULL;

  if (key->key.send_id == -1)
    cf_error("No key Send ID");
  if (key->key.recv_id == -1)
    cf_error("No key Recv ID");
  if (!key->key.key || !key->key.keylen)
    cf_error("No secret defined for key %i/%i", key->key.send_id, key->key.recv_id);
}
#line 14583 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1641: /* tcp_ao_keys: tcp_ao_keys tcp_ao_key ';'  */
#line 353 "/home/kern/bird/bird/proto/bgp/config.Y"
                              { }
#line 14589 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1642: /* $@16: %empty  */
#line 357 "/home/kern/bird/bird/proto/bgp/config.Y"
       { next_ao_key = &(BGP_CFG->ao_keys); }
#line 14595 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1643: /* tcp_ao_key_list: '{' $@16 tcp_ao_keys '}'  */
#line 357 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                              { next_ao_key = NULL; }
#line 14601 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1644: /* tcp_ao_end: %empty  */
#line 361 "/home/kern/bird/bird/proto/bgp/config.Y"
{
  char used_aos_id_send[256];
  char used_aos_id_recv[256];
  memset(used_aos_id_send, 0, sizeof(char)*256);
  memset(used_aos_id_recv, 0, sizeof(char)*256);

  for (struct ao_config *key = BGP_CFG->ao_keys; key; key = key->next)
  {
    if (used_aos_id_send[key->key.send_id])
      cf_error("Multiple keys with Send ID %i", key->key.send_id);
    used_aos_id_send[key->key.send_id] = 1;

    if (used_aos_id_recv[key->key.recv_id])
      cf_error("Multiple keys with Recv ID %i", key->key.recv_id);
    used_aos_id_recv[key->key.recv_id] = 1;
  }
}
#line 14623 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1645: /* bgp_channel_start: bgp_afi  */
#line 380 "/home/kern/bird/bird/proto/bgp/config.Y"
{
  const struct bgp_af_desc *desc = bgp_get_af_desc((yyvsp[0].i32));

  if (!desc)
    cf_error("Unknown AFI/SAFI");

  this_channel = channel_config_get(&channel_bgp, desc->name, desc->net, this_proto);

  /* New channel */
  if (!BGP_CC->desc)
  {
    BGP_CC->c.in_filter = FILTER_UNDEF;
    BGP_CC->c.out_filter = FILTER_UNDEF;
    BGP_CC->c.ra_mode = RA_UNDEF;
    BGP_CC->afi = (yyvsp[0].i32);
    BGP_CC->desc = desc;
    BGP_CC->next_hop_keep = 0xff; /* undefined */
    BGP_CC->gr_able = 0xff;	/* undefined */
    BGP_CC->llgr_able = 0xff;	/* undefined */
    BGP_CC->llgr_time = ~0U;	/* undefined */
    BGP_CC->min_llgr_time = ~0U; /* undefined */
    BGP_CC->max_llgr_time = ~0U; /* undefined */
    BGP_CC->aigp = 0xff;	/* undefined */
  }
}
#line 14653 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1646: /* bgp_nh: bool  */
#line 407 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.i) = (yyvsp[0].i); }
#line 14659 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1647: /* bgp_nh: IBGP  */
#line 408 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.i) = NH_IBGP; }
#line 14665 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1648: /* bgp_nh: EBGP  */
#line 409 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.i) = NH_EBGP; }
#line 14671 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1649: /* bgp_llnh: NATIVE  */
#line 413 "/home/kern/bird/bird/proto/bgp/config.Y"
          { (yyval.i) = LLNH_NATIVE; }
#line 14677 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1650: /* bgp_llnh: SINGLE  */
#line 414 "/home/kern/bird/bird/proto/bgp/config.Y"
          { (yyval.i) = LLNH_SINGLE; }
#line 14683 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1651: /* bgp_llnh: DOUBLE  */
#line 415 "/home/kern/bird/bird/proto/bgp/config.Y"
          { (yyval.i) = LLNH_DOUBLE; }
#line 14689 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1656: /* bgp_channel_item: NEXT HOP ADDRESS ipa  */
#line 422 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { BGP_CC->next_hop_addr = (yyvsp[0].a); }
#line 14695 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1657: /* bgp_channel_item: NEXT HOP SELF bgp_nh  */
#line 423 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { BGP_CC->next_hop_self = (yyvsp[0].i); }
#line 14701 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1658: /* bgp_channel_item: NEXT HOP KEEP bgp_nh  */
#line 424 "/home/kern/bird/bird/proto/bgp/config.Y"
                        { BGP_CC->next_hop_keep = (yyvsp[0].i); }
#line 14707 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1659: /* bgp_channel_item: NEXT HOP PREFER GLOBAL  */
#line 425 "/home/kern/bird/bird/proto/bgp/config.Y"
                          { BGP_CC->next_hop_prefer = NHP_GLOBAL; }
#line 14713 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1660: /* bgp_channel_item: NEXT HOP PREFER LOCAL  */
#line 426 "/home/kern/bird/bird/proto/bgp/config.Y"
                          { BGP_CC->next_hop_prefer = NHP_LOCAL;  }
#line 14719 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1661: /* bgp_channel_item: LINK LOCAL NEXT HOP FORMAT bgp_llnh  */
#line 427 "/home/kern/bird/bird/proto/bgp/config.Y"
                                       { BGP_CC->llnh_format = (yyvsp[0].i); }
#line 14725 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1662: /* bgp_channel_item: MANDATORY bool  */
#line 428 "/home/kern/bird/bird/proto/bgp/config.Y"
                  { BGP_CC->mandatory = (yyvsp[0].i); }
#line 14731 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1663: /* bgp_channel_item: MISSING LLADDR bgp_lladdr  */
#line 429 "/home/kern/bird/bird/proto/bgp/config.Y"
                             { cf_warn("%s.%s: Missing lladdr option is deprecated and ignored, remove it", this_proto->name, this_channel->name); }
#line 14737 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1664: /* bgp_channel_item: GATEWAY DIRECT  */
#line 430 "/home/kern/bird/bird/proto/bgp/config.Y"
                  { BGP_CC->gw_mode = GW_DIRECT; }
#line 14743 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1665: /* bgp_channel_item: GATEWAY RECURSIVE  */
#line 431 "/home/kern/bird/bird/proto/bgp/config.Y"
                     { BGP_CC->gw_mode = GW_RECURSIVE; }
#line 14749 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1666: /* bgp_channel_item: SECONDARY bool  */
#line 432 "/home/kern/bird/bird/proto/bgp/config.Y"
                  { BGP_CC->secondary = (yyvsp[0].i); }
#line 14755 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1667: /* bgp_channel_item: VALIDATE bool  */
#line 433 "/home/kern/bird/bird/proto/bgp/config.Y"
                 {
    BGP_CC->validate = (yyvsp[0].i);
    if (BGP_SAFI(BGP_CC->afi) != BGP_SAFI_FLOW)
      cf_error("Validate option limited to flowspec channels");
   }
#line 14765 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1668: /* bgp_channel_item: GRACEFUL RESTART bool  */
#line 438 "/home/kern/bird/bird/proto/bgp/config.Y"
                         { BGP_CC->gr_able = (yyvsp[0].i); }
#line 14771 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1669: /* bgp_channel_item: LONG LIVED GRACEFUL RESTART bool  */
#line 439 "/home/kern/bird/bird/proto/bgp/config.Y"
                                    { BGP_CC->llgr_able = (yyvsp[0].i); }
#line 14777 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1670: /* bgp_channel_item: LONG LIVED STALE TIME expr  */
#line 440 "/home/kern/bird/bird/proto/bgp/config.Y"
                              { BGP_CC->llgr_time = (yyvsp[0].i); if ((yyvsp[0].i) >= (1 << 24)) cf_error("Long-lived stale time must be less than 2^24"); }
#line 14783 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1671: /* bgp_channel_item: MIN LONG LIVED STALE TIME expr  */
#line 441 "/home/kern/bird/bird/proto/bgp/config.Y"
                                  { BGP_CC->min_llgr_time = (yyvsp[0].i); if ((yyvsp[0].i) >= (1 << 24)) cf_error("Min long-lived stale time must be less than 2^24"); }
#line 14789 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1672: /* bgp_channel_item: MAX LONG LIVED STALE TIME expr  */
#line 442 "/home/kern/bird/bird/proto/bgp/config.Y"
                                  { BGP_CC->max_llgr_time = (yyvsp[0].i); if ((yyvsp[0].i) >= (1 << 24)) cf_error("Max long-lived stale time must be less than 2^24"); }
#line 14795 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1673: /* bgp_channel_item: EXTENDED NEXT HOP bool  */
#line 443 "/home/kern/bird/bird/proto/bgp/config.Y"
                          { BGP_CC->ext_next_hop = (yyvsp[0].i); }
#line 14801 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1674: /* bgp_channel_item: REQUIRE EXTENDED NEXT HOP bool  */
#line 444 "/home/kern/bird/bird/proto/bgp/config.Y"
                                  { BGP_CC->require_ext_next_hop = (yyvsp[0].i);  if (BGP_AFI(BGP_CC->afi) != BGP_AFI_IPV4) cf_warn("Require extended next hop option ignored for non-IPv4 channels"); }
#line 14807 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1675: /* bgp_channel_item: ADD PATHS RX  */
#line 445 "/home/kern/bird/bird/proto/bgp/config.Y"
                { BGP_CC->add_path = BGP_ADD_PATH_RX; }
#line 14813 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1676: /* bgp_channel_item: ADD PATHS TX  */
#line 446 "/home/kern/bird/bird/proto/bgp/config.Y"
                { BGP_CC->add_path = BGP_ADD_PATH_TX; }
#line 14819 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1677: /* bgp_channel_item: ADD PATHS bool  */
#line 447 "/home/kern/bird/bird/proto/bgp/config.Y"
                  { BGP_CC->add_path = (yyvsp[0].i) ? BGP_ADD_PATH_FULL : 0; }
#line 14825 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1678: /* bgp_channel_item: REQUIRE ADD PATHS bool  */
#line 448 "/home/kern/bird/bird/proto/bgp/config.Y"
                          { BGP_CC->require_add_path = (yyvsp[0].i); }
#line 14831 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1679: /* bgp_channel_item: IMPORT TABLE bool  */
#line 449 "/home/kern/bird/bird/proto/bgp/config.Y"
                     { BGP_CC->import_table = (yyvsp[0].i); }
#line 14837 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1680: /* bgp_channel_item: EXPORT TABLE bool  */
#line 450 "/home/kern/bird/bird/proto/bgp/config.Y"
                     { BGP_CC->export_table = (yyvsp[0].i); }
#line 14843 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1681: /* bgp_channel_item: AIGP bool  */
#line 451 "/home/kern/bird/bird/proto/bgp/config.Y"
             { BGP_CC->aigp = (yyvsp[0].i); BGP_CC->aigp_originate = 0; }
#line 14849 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1682: /* bgp_channel_item: AIGP ORIGINATE  */
#line 452 "/home/kern/bird/bird/proto/bgp/config.Y"
                  { BGP_CC->aigp = 1; BGP_CC->aigp_originate = 1; }
#line 14855 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1683: /* bgp_channel_item: COST expr  */
#line 453 "/home/kern/bird/bird/proto/bgp/config.Y"
             { BGP_CC->cost = (yyvsp[0].i); if ((yyvsp[0].i) < 1) cf_error("Cost must be positive"); }
#line 14861 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1684: /* bgp_channel_item: IGP TABLE rtable  */
#line 454 "/home/kern/bird/bird/proto/bgp/config.Y"
                    {
    if (BGP_CC->desc->no_igp)
      cf_error("IGP table not allowed here");

    if ((yyvsp[0].r)->addr_type == NET_IP4)
      BGP_CC->igp_table_ip4 = (yyvsp[0].r);
    else if ((yyvsp[0].r)->addr_type == NET_IP6)
      BGP_CC->igp_table_ip6 = (yyvsp[0].r);
    else
      cf_error("Mismatched IGP table type");
   }
#line 14877 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1685: /* bgp_channel_item: BASE TABLE rtable  */
#line 465 "/home/kern/bird/bird/proto/bgp/config.Y"
                     {
    if (BGP_SAFI(BGP_CC->afi) != BGP_SAFI_FLOW)
      cf_error("Base table option limited to flowspec channels");

    if (((BGP_CC->afi == BGP_AF_FLOW4) && ((yyvsp[0].r)->addr_type == NET_IP4)) ||
        ((BGP_CC->afi == BGP_AF_FLOW6) && ((yyvsp[0].r)->addr_type == NET_IP6)))
      BGP_CC->base_table = (yyvsp[0].r);
    else
      cf_error("Mismatched base table type");
   }
#line 14892 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1690: /* bgp_channel_end: %empty  */
#line 488 "/home/kern/bird/bird/proto/bgp/config.Y"
{
  if (!this_channel->table)
    cf_error("Routing table not specified");

  this_channel = NULL;
}
#line 14903 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1692: /* dynamic_attr: BGP_ORIGIN  */
#line 499 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_ENUM_BGP_ORIGIN, EA_CODE(PROTOCOL_BGP, BA_ORIGIN));	(yyval.fda).flags = BAF_TRANSITIVE; }
#line 14909 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1693: /* dynamic_attr: BGP_PATH  */
#line 501 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_AS_PATH, T_PATH, EA_CODE(PROTOCOL_BGP, BA_AS_PATH));		(yyval.fda).flags = BAF_TRANSITIVE; }
#line 14915 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1694: /* dynamic_attr: BGP_NEXT_HOP  */
#line 503 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_IP_ADDRESS, T_IP, EA_CODE(PROTOCOL_BGP, BA_NEXT_HOP));	(yyval.fda).flags = BAF_TRANSITIVE; }
#line 14921 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1695: /* dynamic_attr: BGP_MED  */
#line 505 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_CODE(PROTOCOL_BGP, BA_MULTI_EXIT_DISC));	(yyval.fda).flags = BAF_OPTIONAL; }
#line 14927 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1696: /* dynamic_attr: BGP_LOCAL_PREF  */
#line 507 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_CODE(PROTOCOL_BGP, BA_LOCAL_PREF));		(yyval.fda).flags = BAF_TRANSITIVE; }
#line 14933 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1697: /* dynamic_attr: BGP_ATOMIC_AGGR  */
#line 509 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_OPAQUE, T_ENUM_EMPTY, EA_CODE(PROTOCOL_BGP, BA_ATOMIC_AGGR)); (yyval.fda).flags = BAF_TRANSITIVE; }
#line 14939 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1698: /* dynamic_attr: BGP_AGGREGATOR  */
#line 511 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_OPAQUE, T_ENUM_EMPTY, EA_CODE(PROTOCOL_BGP, BA_AGGREGATOR));	(yyval.fda).flags = BAF_OPTIONAL | BAF_TRANSITIVE; }
#line 14945 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1699: /* dynamic_attr: BGP_COMMUNITY  */
#line 513 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT_SET, T_CLIST, EA_CODE(PROTOCOL_BGP, BA_COMMUNITY));	(yyval.fda).flags = BAF_OPTIONAL | BAF_TRANSITIVE; }
#line 14951 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1700: /* dynamic_attr: BGP_ORIGINATOR_ID  */
#line 515 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_ROUTER_ID, T_QUAD, EA_CODE(PROTOCOL_BGP, BA_ORIGINATOR_ID));	(yyval.fda).flags = BAF_OPTIONAL; }
#line 14957 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1701: /* dynamic_attr: BGP_CLUSTER_LIST  */
#line 517 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT_SET, T_CLIST, EA_CODE(PROTOCOL_BGP, BA_CLUSTER_LIST));	(yyval.fda).flags = BAF_OPTIONAL; }
#line 14963 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1702: /* dynamic_attr: BGP_EXT_COMMUNITY  */
#line 519 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_EC_SET, T_ECLIST, EA_CODE(PROTOCOL_BGP, BA_EXT_COMMUNITY));	(yyval.fda).flags = BAF_OPTIONAL | BAF_TRANSITIVE; }
#line 14969 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1703: /* dynamic_attr: BGP_AIGP  */
#line 521 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_OPAQUE, T_ENUM_EMPTY, EA_CODE(PROTOCOL_BGP, BA_AIGP));	(yyval.fda).flags = BAF_OPTIONAL; }
#line 14975 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1704: /* dynamic_attr: BGP_LARGE_COMMUNITY  */
#line 523 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_LC_SET, T_LCLIST, EA_CODE(PROTOCOL_BGP, BA_LARGE_COMMUNITY)); (yyval.fda).flags = BAF_OPTIONAL | BAF_TRANSITIVE; }
#line 14981 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1705: /* dynamic_attr: BGP_OTC  */
#line 525 "/home/kern/bird/bird/proto/bgp/config.Y"
        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_CODE(PROTOCOL_BGP, BA_ONLY_TO_CUSTOMER));	(yyval.fda).flags = BAF_OPTIONAL | BAF_TRANSITIVE; }
#line 14987 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1706: /* custom_attr: ATTRIBUTE BGP expr type symbol ';'  */
#line 527 "/home/kern/bird/bird/proto/bgp/config.Y"
                                                {
  if ((yyvsp[-3].i) > 255 || (yyvsp[-3].i) < 1)
    cf_error("Invalid attribute number (Given %i, must be 1-255)", (yyvsp[-3].i));
  if ((yyvsp[-2].i) != T_BYTESTRING)
    cf_error("Attribute type must be bytestring, not %s", f_type_name((yyvsp[-2].i)));
  if (bgp_attr_name((yyvsp[-3].i)))
    cf_error("Attribute BGP.%d already known as %s", (yyvsp[-3].i), bgp_attr_name((yyvsp[-3].i)));

  struct f_dynamic_attr *a = cfg_alloc(sizeof(struct f_dynamic_attr));
  *a = f_new_dynamic_attr(f_type_attr((yyvsp[-2].i)), T_BYTESTRING, EA_CODE(PROTOCOL_BGP, (yyvsp[-3].i)));
  a->flags = BAF_TRANSITIVE | BAF_OPTIONAL;
  cf_define_symbol(new_config, (yyvsp[-1].s), SYM_ATTRIBUTE, attribute, a);
}
#line 15005 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1707: /* term: ASPA_CHECK_DOWNSTREAM '(' rtable ')'  */
#line 544 "/home/kern/bird/bird/proto/bgp/config.Y"
                                           { (yyval.x) =
  f_new_inst(FI_ASPA_CHECK_EXPLICIT,
      f_new_inst(FI_EA_GET,
	f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_ROUTE, .val.rte = NULL, }),
	f_new_dynamic_attr(EAF_TYPE_AS_PATH, T_PATH, EA_CODE(PROTOCOL_BGP, BA_AS_PATH))
      ),
      f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_BOOL, .val.i = 0, }),
      (yyvsp[-1].r)
  );
}
#line 15020 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1708: /* term: ASPA_CHECK_UPSTREAM '(' rtable ')'  */
#line 555 "/home/kern/bird/bird/proto/bgp/config.Y"
                                         { (yyval.x) =
  f_new_inst(FI_ASPA_CHECK_EXPLICIT,
      f_new_inst(FI_EA_GET,
	f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_ROUTE, .val.rte = NULL, }),
	f_new_dynamic_attr(EAF_TYPE_AS_PATH, T_PATH, EA_CODE(PROTOCOL_BGP, BA_AS_PATH))
      ),
      f_new_inst(FI_CONSTANT, (struct f_val) { .type = T_BOOL, .val.i = 1, }),
      (yyvsp[-1].r)
  );
}
#line 15035 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1710: /* l3vpn_channel_start: net_type_base  */
#line 53 "/home/kern/bird/bird/proto/l3vpn/config.Y"
{
  /* Redefining proto_channel to change default values */
  (yyval.cc) = this_channel = channel_config_get(NULL, net_label[(yyvsp[0].i)], (yyvsp[0].i), this_proto);
  if (!this_channel->copy)
  {
    this_channel->out_filter = FILTER_ACCEPT;
    this_channel->preference = net_val_match((yyvsp[0].i), NB_IP) ?
      DEF_PREF_L3VPN_IMPORT :
      DEF_PREF_L3VPN_EXPORT;
  }
}
#line 15051 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1712: /* l3vpn_proto_start: proto_start L3VPN  */
#line 68 "/home/kern/bird/bird/proto/l3vpn/config.Y"
{
  this_proto = proto_config_new(&proto_l3vpn, (yyvsp[-1].i));
}
#line 15059 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1716: /* l3vpn_proto_item: RD VPN_RD  */
#line 77 "/home/kern/bird/bird/proto/l3vpn/config.Y"
             { L3VPN_CFG->rd = (yyvsp[0].rd); }
#line 15065 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1717: /* l3vpn_proto_item: ROUTE DISTINGUISHER VPN_RD  */
#line 78 "/home/kern/bird/bird/proto/l3vpn/config.Y"
                              { L3VPN_CFG->rd = (yyvsp[0].rd); }
#line 15071 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1718: /* l3vpn_proto_item: IMPORT TARGET l3vpn_targets  */
#line 79 "/home/kern/bird/bird/proto/l3vpn/config.Y"
                               { L3VPN_CFG->import_target = (yyvsp[0].e); }
#line 15077 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1719: /* l3vpn_proto_item: EXPORT TARGET l3vpn_targets  */
#line 80 "/home/kern/bird/bird/proto/l3vpn/config.Y"
                               { L3VPN_CFG->export_target = (yyvsp[0].e); }
#line 15083 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1720: /* l3vpn_proto_item: ROUTE TARGET l3vpn_targets  */
#line 81 "/home/kern/bird/bird/proto/l3vpn/config.Y"
                              { L3VPN_CFG->import_target = L3VPN_CFG->export_target = (yyvsp[0].e); }
#line 15089 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1724: /* l3vpn_targets: ec_item  */
#line 94 "/home/kern/bird/bird/proto/l3vpn/config.Y"
           { f_tree_only_rt((yyvsp[0].e)); (yyval.e) = (yyvsp[0].e); }
#line 15095 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1725: /* l3vpn_targets: '[' ec_items ']'  */
#line 95 "/home/kern/bird/bird/proto/l3vpn/config.Y"
                    { f_tree_only_rt((yyvsp[-1].e)); (yyval.e) = build_tree((yyvsp[-1].e)); }
#line 15101 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1727: /* mrt_proto_start: proto_start MRT  */
#line 29 "/home/kern/bird/bird/proto/mrt/config.Y"
{
  this_proto = proto_config_new(&proto_mrt, (yyvsp[-1].i));
}
#line 15109 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1729: /* mrt_proto_item: TABLE rtable  */
#line 35 "/home/kern/bird/bird/proto/mrt/config.Y"
                        { MRT_CFG->table_cf = (yyvsp[0].r); }
#line 15115 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1730: /* mrt_proto_item: TABLE TEXT  */
#line 36 "/home/kern/bird/bird/proto/mrt/config.Y"
                        { MRT_CFG->table_expr = (yyvsp[0].t); }
#line 15121 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1731: /* mrt_proto_item: FILTER filter  */
#line 37 "/home/kern/bird/bird/proto/mrt/config.Y"
                        { MRT_CFG->filter = (yyvsp[0].f); }
#line 15127 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1732: /* mrt_proto_item: where_filter  */
#line 38 "/home/kern/bird/bird/proto/mrt/config.Y"
                        { MRT_CFG->filter = (yyvsp[0].f); }
#line 15133 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1733: /* mrt_proto_item: FILENAME text  */
#line 39 "/home/kern/bird/bird/proto/mrt/config.Y"
                        { MRT_CFG->filename = (yyvsp[0].t); }
#line 15139 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1734: /* mrt_proto_item: PERIOD expr  */
#line 40 "/home/kern/bird/bird/proto/mrt/config.Y"
                        { MRT_CFG->period = (yyvsp[0].i); }
#line 15145 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1735: /* mrt_proto_item: ALWAYS ADD PATH bool  */
#line 41 "/home/kern/bird/bird/proto/mrt/config.Y"
                        { MRT_CFG->always_add_path = (yyvsp[0].i); }
#line 15151 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1738: /* mrt_proto: mrt_proto_start proto_name '{' mrt_proto_opts '}'  */
#line 50 "/home/kern/bird/bird/proto/mrt/config.Y"
                                                     { mrt_check_config(this_proto); }
#line 15157 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1740: /* cmd_MRT_DUMP: MRT DUMP mrt_dump_args END  */
#line 54 "/home/kern/bird/bird/proto/mrt/config.Y"
{ mrt_dump_cmd((yyvsp[-1].md)); }
#line 15163 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1741: /* mrt_dump_args: %empty  */
#line 62 "/home/kern/bird/bird/proto/mrt/config.Y"
               { (yyval.md) = cfg_allocz(sizeof(struct mrt_dump_data)); }
#line 15169 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1742: /* mrt_dump_args: mrt_dump_args TABLE rtable  */
#line 63 "/home/kern/bird/bird/proto/mrt/config.Y"
                                { (yyval.md) = (yyvsp[-2].md); (yyval.md)->table_ptr = (yyvsp[0].r)->table; }
#line 15175 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1743: /* mrt_dump_args: mrt_dump_args TABLE TEXT  */
#line 64 "/home/kern/bird/bird/proto/mrt/config.Y"
                                { (yyval.md) = (yyvsp[-2].md); (yyval.md)->table_expr = (yyvsp[0].t); }
#line 15181 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1744: /* mrt_dump_args: mrt_dump_args FILTER filter  */
#line 65 "/home/kern/bird/bird/proto/mrt/config.Y"
                                { (yyval.md) = (yyvsp[-2].md); (yyval.md)->filter = (yyvsp[0].f); }
#line 15187 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1745: /* mrt_dump_args: mrt_dump_args where_filter  */
#line 66 "/home/kern/bird/bird/proto/mrt/config.Y"
                                { (yyval.md) = (yyvsp[-1].md); (yyval.md)->filter = (yyvsp[0].f); }
#line 15193 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1746: /* mrt_dump_args: mrt_dump_args TO text  */
#line 67 "/home/kern/bird/bird/proto/mrt/config.Y"
                                { (yyval.md) = (yyvsp[-2].md); (yyval.md)->filename = (yyvsp[0].t); }
#line 15199 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1747: /* proto: ospf_proto '}'  */
#line 212 "/home/kern/bird/bird/proto/ospf/config.Y"
                      { ospf_proto_finish(); }
#line 15205 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1748: /* ospf_variant: OSPF  */
#line 215 "/home/kern/bird/bird/proto/ospf/config.Y"
           { (yyval.i) = 1; }
#line 15211 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1749: /* ospf_variant: OSPF V2  */
#line 216 "/home/kern/bird/bird/proto/ospf/config.Y"
           { (yyval.i) = 1; }
#line 15217 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1750: /* ospf_variant: OSPF V3  */
#line 217 "/home/kern/bird/bird/proto/ospf/config.Y"
           { (yyval.i) = 0; }
#line 15223 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1751: /* ospf_proto_start: proto_start ospf_variant  */
#line 221 "/home/kern/bird/bird/proto/ospf/config.Y"
{
  this_proto = proto_config_new(&proto_ospf, (yyvsp[-1].i));
  this_proto->net_type = (yyvsp[0].i) ? NET_IP4 : 0;

  init_list(&OSPF_CFG->area_list);
  init_list(&OSPF_CFG->vlink_list);
  OSPF_CFG->ecmp = rt_default_ecmp;
  OSPF_CFG->tick = OSPF_DEFAULT_TICK;
  OSPF_CFG->ospf2 = (yyvsp[0].i);
  OSPF_CFG->af_ext = !(yyvsp[0].i);
  OSPF_CFG->gr_mode = OSPF_GR_AWARE;
  OSPF_CFG->gr_time = OSPF_DEFAULT_GR_TIME;
}
#line 15241 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1754: /* ospf_af_mc: %empty  */
#line 241 "/home/kern/bird/bird/proto/ospf/config.Y"
             { (yyval.i) = 0; }
#line 15247 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1755: /* ospf_af_mc: MULTICAST  */
#line 242 "/home/kern/bird/bird/proto/ospf/config.Y"
             { (yyval.i) = 1; }
#line 15253 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1756: /* ospf_channel_start: net_type ospf_af_mc  */
#line 247 "/home/kern/bird/bird/proto/ospf/config.Y"
{
  /* TODO: change name for multicast channels */
  (yyval.cc) = this_channel = channel_config_get(NULL, net_label[(yyvsp[-1].i)], (yyvsp[-1].i), this_proto);

  /* Save the multicast flag */
  OSPF_CFG->af_mc = (yyvsp[0].i);
}
#line 15265 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1759: /* ospf_proto_item: ospf_channel  */
#line 259 "/home/kern/bird/bird/proto/ospf/config.Y"
                { this_proto->net_type = (yyvsp[0].cc)->net_type; }
#line 15271 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1760: /* ospf_proto_item: RFC1583COMPAT bool  */
#line 260 "/home/kern/bird/bird/proto/ospf/config.Y"
                      { OSPF_CFG->rfc1583 = (yyvsp[0].i); }
#line 15277 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1761: /* ospf_proto_item: RFC5838 bool  */
#line 261 "/home/kern/bird/bird/proto/ospf/config.Y"
                { OSPF_CFG->af_ext = (yyvsp[0].i); if (!ospf_cfg_is_v3()) cf_error("RFC5838 option requires OSPFv3"); }
#line 15283 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1762: /* ospf_proto_item: VPN PE bool  */
#line 262 "/home/kern/bird/bird/proto/ospf/config.Y"
               { OSPF_CFG->vpn_pe = (yyvsp[0].i); }
#line 15289 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1763: /* ospf_proto_item: STUB ROUTER bool  */
#line 263 "/home/kern/bird/bird/proto/ospf/config.Y"
                    { OSPF_CFG->stub_router = (yyvsp[0].i); }
#line 15295 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1764: /* ospf_proto_item: GRACEFUL RESTART bool  */
#line 264 "/home/kern/bird/bird/proto/ospf/config.Y"
                         { OSPF_CFG->gr_mode = (yyvsp[0].i); }
#line 15301 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1765: /* ospf_proto_item: GRACEFUL RESTART AWARE  */
#line 265 "/home/kern/bird/bird/proto/ospf/config.Y"
                          { OSPF_CFG->gr_mode = OSPF_GR_AWARE; }
#line 15307 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1766: /* ospf_proto_item: GRACEFUL RESTART TIME expr  */
#line 266 "/home/kern/bird/bird/proto/ospf/config.Y"
                              { OSPF_CFG->gr_time = (yyvsp[0].i); if (((yyvsp[0].i) < 1) || ((yyvsp[0].i) > 1800)) cf_error("Graceful restart time must be in range 1-1800"); }
#line 15313 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1767: /* ospf_proto_item: ECMP bool  */
#line 267 "/home/kern/bird/bird/proto/ospf/config.Y"
             { OSPF_CFG->ecmp = (yyvsp[0].i) ? OSPF_DEFAULT_ECMP_LIMIT : 0; }
#line 15319 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1768: /* ospf_proto_item: ECMP bool LIMIT expr  */
#line 268 "/home/kern/bird/bird/proto/ospf/config.Y"
                        { OSPF_CFG->ecmp = (yyvsp[-2].i) ? (yyvsp[0].i) : 0; }
#line 15325 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1769: /* ospf_proto_item: MERGE EXTERNAL bool  */
#line 269 "/home/kern/bird/bird/proto/ospf/config.Y"
                       { OSPF_CFG->merge_external = (yyvsp[0].i); }
#line 15331 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1770: /* ospf_proto_item: TICK expr  */
#line 270 "/home/kern/bird/bird/proto/ospf/config.Y"
             { OSPF_CFG->tick = (yyvsp[0].i); if((yyvsp[0].i) <= 0) cf_error("Tick must be greater than zero"); }
#line 15337 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1771: /* ospf_proto_item: INSTANCE ID expr  */
#line 271 "/home/kern/bird/bird/proto/ospf/config.Y"
                    { OSPF_CFG->instance_id = (yyvsp[0].i); OSPF_CFG->instance_id_set = 1; if ((yyvsp[0].i) > 255) cf_error("Instance ID must be in range 0-255"); }
#line 15343 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1773: /* ospf_area_start: AREA idval  */
#line 275 "/home/kern/bird/bird/proto/ospf/config.Y"
                            {
  this_area = cfg_allocz(sizeof(struct ospf_area_config));
  add_tail(&OSPF_CFG->area_list, NODE this_area);
  this_area->areaid = (yyvsp[0].i32);
  this_area->default_cost = OSPF_DEFAULT_STUB_COST;
  this_area->type = OPT_E;
  this_area->transint = OSPF_DEFAULT_TRANSINT;

  init_list(&this_area->patt_list);
  init_list(&this_area->net_list);
  init_list(&this_area->enet_list);
  init_list(&this_area->stubnet_list);
 }
#line 15361 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1774: /* ospf_area: ospf_area_start '{' ospf_area_opts '}'  */
#line 290 "/home/kern/bird/bird/proto/ospf/config.Y"
                                                  { ospf_area_finish(); }
#line 15367 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1777: /* ospf_area_item: STUB bool  */
#line 299 "/home/kern/bird/bird/proto/ospf/config.Y"
             { this_area->type = (yyvsp[0].i) ? 0 : OPT_E; /* We should remove the option */ }
#line 15373 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1778: /* ospf_area_item: NSSA  */
#line 300 "/home/kern/bird/bird/proto/ospf/config.Y"
        { this_area->type = OPT_N; }
#line 15379 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1779: /* ospf_area_item: SUMMARY bool  */
#line 301 "/home/kern/bird/bird/proto/ospf/config.Y"
                { this_area->summary = (yyvsp[0].i); }
#line 15385 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1780: /* ospf_area_item: DEFAULT NSSA bool  */
#line 302 "/home/kern/bird/bird/proto/ospf/config.Y"
                     { this_area->default_nssa = (yyvsp[0].i); }
#line 15391 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1781: /* ospf_area_item: DEFAULT COST expr  */
#line 303 "/home/kern/bird/bird/proto/ospf/config.Y"
                     { this_area->default_cost = (yyvsp[0].i); ospf_check_defcost((yyvsp[0].i)); }
#line 15397 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1782: /* ospf_area_item: DEFAULT COST2 expr  */
#line 304 "/home/kern/bird/bird/proto/ospf/config.Y"
                      { this_area->default_cost = (yyvsp[0].i) | LSA_EXT3_EBIT; ospf_check_defcost((yyvsp[0].i)); }
#line 15403 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1783: /* ospf_area_item: STUB COST expr  */
#line 305 "/home/kern/bird/bird/proto/ospf/config.Y"
                  { this_area->default_cost = (yyvsp[0].i); ospf_check_defcost((yyvsp[0].i)); }
#line 15409 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1784: /* ospf_area_item: TRANSLATOR bool  */
#line 306 "/home/kern/bird/bird/proto/ospf/config.Y"
                   { this_area->translator = (yyvsp[0].i); }
#line 15415 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1785: /* ospf_area_item: TRANSLATOR STABILITY expr  */
#line 307 "/home/kern/bird/bird/proto/ospf/config.Y"
                             { this_area->transint = (yyvsp[0].i); }
#line 15421 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1786: /* $@17: %empty  */
#line 308 "/home/kern/bird/bird/proto/ospf/config.Y"
            { this_nets = &this_area->net_list; }
#line 15427 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1788: /* $@18: %empty  */
#line 309 "/home/kern/bird/bird/proto/ospf/config.Y"
            { this_nets = &this_area->enet_list; }
#line 15433 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1795: /* ospf_stubnet_start: net_ip  */
#line 321 "/home/kern/bird/bird/proto/ospf/config.Y"
          {
     this_stubnet = cfg_allocz(sizeof(struct ospf_stubnet_config));
     add_tail(&this_area->stubnet_list, NODE this_stubnet);
     this_stubnet->prefix = (yyvsp[0].net);
     this_stubnet->cost = COST_D;
   }
#line 15444 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1798: /* ospf_stubnet_item: HIDDEN bool  */
#line 335 "/home/kern/bird/bird/proto/ospf/config.Y"
               { this_stubnet->hidden = (yyvsp[0].i); }
#line 15450 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1799: /* ospf_stubnet_item: SUMMARY bool  */
#line 336 "/home/kern/bird/bird/proto/ospf/config.Y"
                { this_stubnet->summary = (yyvsp[0].i); }
#line 15456 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1800: /* ospf_stubnet_item: COST expr  */
#line 337 "/home/kern/bird/bird/proto/ospf/config.Y"
             { this_stubnet->cost = (yyvsp[0].i); }
#line 15462 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1801: /* ospf_vlink: ospf_vlink_start ospf_instance_id '{' ospf_vlink_opts '}'  */
#line 341 "/home/kern/bird/bird/proto/ospf/config.Y"
                                                             { ospf_iface_finish(); }
#line 15468 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1802: /* ospf_vlink: ospf_vlink_start ospf_instance_id  */
#line 342 "/home/kern/bird/bird/proto/ospf/config.Y"
                                     { ospf_iface_finish(); }
#line 15474 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1806: /* ospf_vlink_item: HELLO expr  */
#line 351 "/home/kern/bird/bird/proto/ospf/config.Y"
              { OSPF_PATT->helloint = (yyvsp[0].i) ; if (((yyvsp[0].i)<=0) || ((yyvsp[0].i)>65535)) cf_error("Hello interval must be in range 1-65535"); }
#line 15480 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1807: /* ospf_vlink_item: RETRANSMIT expr  */
#line 352 "/home/kern/bird/bird/proto/ospf/config.Y"
                   { OSPF_PATT->rxmtint = (yyvsp[0].i) ; if ((yyvsp[0].i)<=1) cf_error("Retransmit int must be greater than one"); }
#line 15486 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1808: /* ospf_vlink_item: TRANSMIT DELAY expr  */
#line 353 "/home/kern/bird/bird/proto/ospf/config.Y"
                       { OSPF_PATT->inftransdelay = (yyvsp[0].i) ; if (((yyvsp[0].i)<=0) || ((yyvsp[0].i)>65535)) cf_error("Transmit delay must be in range 1-65535"); }
#line 15492 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1809: /* ospf_vlink_item: WAIT expr  */
#line 354 "/home/kern/bird/bird/proto/ospf/config.Y"
             { OSPF_PATT->waitint = (yyvsp[0].i) ; if ((yyvsp[0].i)<=1) cf_error("Wait interval must be greater than one"); }
#line 15498 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1810: /* ospf_vlink_item: DEAD expr  */
#line 355 "/home/kern/bird/bird/proto/ospf/config.Y"
             { OSPF_PATT->deadint = (yyvsp[0].i) ; if ((yyvsp[0].i)<=1) cf_error("Dead interval must be greater than one"); }
#line 15504 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1811: /* ospf_vlink_item: DEAD COUNT expr  */
#line 356 "/home/kern/bird/bird/proto/ospf/config.Y"
                   { OSPF_PATT->deadc = (yyvsp[0].i) ; if ((yyvsp[0].i)<=1) cf_error("Dead count must be greater than one"); }
#line 15510 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1812: /* ospf_vlink_item: AUTHENTICATION NONE  */
#line 357 "/home/kern/bird/bird/proto/ospf/config.Y"
                       { OSPF_PATT->autype = OSPF_AUTH_NONE;  }
#line 15516 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1813: /* ospf_vlink_item: AUTHENTICATION SIMPLE  */
#line 358 "/home/kern/bird/bird/proto/ospf/config.Y"
                         { OSPF_PATT->autype = OSPF_AUTH_SIMPLE; ospf_check_auth(); }
#line 15522 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1814: /* ospf_vlink_item: AUTHENTICATION CRYPTOGRAPHIC  */
#line 359 "/home/kern/bird/bird/proto/ospf/config.Y"
                                { OSPF_PATT->autype = OSPF_AUTH_CRYPT; }
#line 15528 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1816: /* ospf_vlink_start: VIRTUAL LINK idval  */
#line 364 "/home/kern/bird/bird/proto/ospf/config.Y"
 {
  if (this_area->areaid == 0) cf_error("Virtual link cannot be in backbone");
  this_ipatt = cfg_allocz(sizeof(struct ospf_iface_patt));
  add_tail(&OSPF_CFG->vlink_list, NODE this_ipatt);
  init_list(&this_ipatt->ipn_list);
  OSPF_PATT->voa = this_area->areaid;
  OSPF_PATT->vid = (yyvsp[0].i32);
  OSPF_PATT->helloint = HELLOINT_D;
  OSPF_PATT->rxmtint = RXMTINT_D;
  OSPF_PATT->inftransdelay = INFTRANSDELAY_D;
  OSPF_PATT->deadc = DEADC_D;
  OSPF_PATT->type = OSPF_IT_VLINK;
  init_list(&OSPF_PATT->nbma_list);
  reset_passwords();
 }
#line 15548 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1817: /* ospf_iface_item: COST expr  */
#line 382 "/home/kern/bird/bird/proto/ospf/config.Y"
             { OSPF_PATT->cost = (yyvsp[0].i) ; if (((yyvsp[0].i)<=0) || ((yyvsp[0].i)>65535)) cf_error("Cost must be in range 1-65535"); }
#line 15554 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1818: /* ospf_iface_item: HELLO expr  */
#line 383 "/home/kern/bird/bird/proto/ospf/config.Y"
              { OSPF_PATT->helloint = (yyvsp[0].i) ; if (((yyvsp[0].i)<=0) || ((yyvsp[0].i)>65535)) cf_error("Hello interval must be in range 1-65535"); }
#line 15560 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1819: /* ospf_iface_item: POLL expr  */
#line 384 "/home/kern/bird/bird/proto/ospf/config.Y"
             { OSPF_PATT->pollint = (yyvsp[0].i) ; if ((yyvsp[0].i)<=0) cf_error("Poll int must be greater than zero"); }
#line 15566 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1820: /* ospf_iface_item: RETRANSMIT expr  */
#line 385 "/home/kern/bird/bird/proto/ospf/config.Y"
                   { OSPF_PATT->rxmtint = (yyvsp[0].i) ; if ((yyvsp[0].i)<=1) cf_error("Retransmit int must be greater than one"); }
#line 15572 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1821: /* ospf_iface_item: WAIT expr  */
#line 386 "/home/kern/bird/bird/proto/ospf/config.Y"
             { OSPF_PATT->waitint = (yyvsp[0].i) ; if ((yyvsp[0].i)<=1) cf_error("Wait interval must be greater than one"); }
#line 15578 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1822: /* ospf_iface_item: DEAD expr  */
#line 387 "/home/kern/bird/bird/proto/ospf/config.Y"
             { OSPF_PATT->deadint = (yyvsp[0].i) ; if ((yyvsp[0].i)<=1) cf_error("Dead interval must be greater than one"); }
#line 15584 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1823: /* ospf_iface_item: DEAD COUNT expr  */
#line 388 "/home/kern/bird/bird/proto/ospf/config.Y"
                   { OSPF_PATT->deadc = (yyvsp[0].i) ; if ((yyvsp[0].i)<=1) cf_error("Dead count must be greater than one"); }
#line 15590 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1824: /* ospf_iface_item: TYPE BROADCAST  */
#line 389 "/home/kern/bird/bird/proto/ospf/config.Y"
                  { OSPF_PATT->type = OSPF_IT_BCAST ; }
#line 15596 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1825: /* ospf_iface_item: TYPE BCAST  */
#line 390 "/home/kern/bird/bird/proto/ospf/config.Y"
              { OSPF_PATT->type = OSPF_IT_BCAST ; }
#line 15602 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1826: /* ospf_iface_item: TYPE NONBROADCAST  */
#line 391 "/home/kern/bird/bird/proto/ospf/config.Y"
                     { OSPF_PATT->type = OSPF_IT_NBMA ; }
#line 15608 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1827: /* ospf_iface_item: TYPE NBMA  */
#line 392 "/home/kern/bird/bird/proto/ospf/config.Y"
             { OSPF_PATT->type = OSPF_IT_NBMA ; }
#line 15614 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1828: /* ospf_iface_item: TYPE POINTOPOINT  */
#line 393 "/home/kern/bird/bird/proto/ospf/config.Y"
                    { OSPF_PATT->type = OSPF_IT_PTP ; }
#line 15620 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1829: /* ospf_iface_item: TYPE PTP  */
#line 394 "/home/kern/bird/bird/proto/ospf/config.Y"
            { OSPF_PATT->type = OSPF_IT_PTP ; }
#line 15626 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1830: /* ospf_iface_item: TYPE POINTOMULTIPOINT  */
#line 395 "/home/kern/bird/bird/proto/ospf/config.Y"
                         { OSPF_PATT->type = OSPF_IT_PTMP ; }
#line 15632 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1831: /* ospf_iface_item: TYPE PTMP  */
#line 396 "/home/kern/bird/bird/proto/ospf/config.Y"
             { OSPF_PATT->type = OSPF_IT_PTMP ; }
#line 15638 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1832: /* ospf_iface_item: REAL BROADCAST bool  */
#line 397 "/home/kern/bird/bird/proto/ospf/config.Y"
                       { OSPF_PATT->real_bcast = (yyvsp[0].i); if (!ospf_cfg_is_v2()) cf_error("Real broadcast option requires OSPFv2"); }
#line 15644 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1833: /* ospf_iface_item: PTP NETMASK bool  */
#line 398 "/home/kern/bird/bird/proto/ospf/config.Y"
                    { OSPF_PATT->ptp_netmask = (yyvsp[0].i); if (!ospf_cfg_is_v2()) cf_error("PtP netmask option requires OSPFv2"); }
#line 15650 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1834: /* ospf_iface_item: PTP ADDRESS bool  */
#line 399 "/home/kern/bird/bird/proto/ospf/config.Y"
                    { OSPF_PATT->ptp_address = (yyvsp[0].i); if (!ospf_cfg_is_v2()) cf_error("PtP address option requires OSPFv2"); }
#line 15656 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1835: /* ospf_iface_item: TRANSMIT DELAY expr  */
#line 400 "/home/kern/bird/bird/proto/ospf/config.Y"
                       { OSPF_PATT->inftransdelay = (yyvsp[0].i) ; if (((yyvsp[0].i)<=0) || ((yyvsp[0].i)>65535)) cf_error("Transmit delay must be in range 1-65535"); }
#line 15662 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1836: /* ospf_iface_item: PRIORITY expr  */
#line 401 "/home/kern/bird/bird/proto/ospf/config.Y"
                 { OSPF_PATT->priority = (yyvsp[0].i) ; if ((yyvsp[0].i)>255) cf_error("Priority must be in range 0-255"); }
#line 15668 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1837: /* ospf_iface_item: STRICT NONBROADCAST bool  */
#line 402 "/home/kern/bird/bird/proto/ospf/config.Y"
                            { OSPF_PATT->strictnbma = (yyvsp[0].i) ; }
#line 15674 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1838: /* ospf_iface_item: STUB bool  */
#line 403 "/home/kern/bird/bird/proto/ospf/config.Y"
             { OSPF_PATT->stub = (yyvsp[0].i) ; }
#line 15680 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1839: /* ospf_iface_item: CHECK LINK bool  */
#line 404 "/home/kern/bird/bird/proto/ospf/config.Y"
                   { OSPF_PATT->check_link = (yyvsp[0].i); }
#line 15686 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1840: /* ospf_iface_item: ECMP WEIGHT expr  */
#line 405 "/home/kern/bird/bird/proto/ospf/config.Y"
                    { OSPF_PATT->ecmp_weight = (yyvsp[0].i) - 1; if (((yyvsp[0].i)<1) || ((yyvsp[0].i)>256)) cf_error("ECMP weight must be in range 1-256"); }
#line 15692 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1841: /* ospf_iface_item: LINK LSA SUPPRESSION bool  */
#line 406 "/home/kern/bird/bird/proto/ospf/config.Y"
                             { OSPF_PATT->link_lsa_suppression = (yyvsp[0].i); if (!ospf_cfg_is_v3()) cf_error("Link LSA suppression option requires OSPFv3"); }
#line 15698 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1843: /* ospf_iface_item: AUTHENTICATION NONE  */
#line 408 "/home/kern/bird/bird/proto/ospf/config.Y"
                       { OSPF_PATT->autype = OSPF_AUTH_NONE; }
#line 15704 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1844: /* ospf_iface_item: AUTHENTICATION SIMPLE  */
#line 409 "/home/kern/bird/bird/proto/ospf/config.Y"
                         { OSPF_PATT->autype = OSPF_AUTH_SIMPLE; ospf_check_auth(); }
#line 15710 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1845: /* ospf_iface_item: AUTHENTICATION CRYPTOGRAPHIC  */
#line 410 "/home/kern/bird/bird/proto/ospf/config.Y"
                                { OSPF_PATT->autype = OSPF_AUTH_CRYPT; }
#line 15716 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1846: /* ospf_iface_item: RX BUFFER NORMAL  */
#line 411 "/home/kern/bird/bird/proto/ospf/config.Y"
                    { OSPF_PATT->rx_buffer = 0; }
#line 15722 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1847: /* ospf_iface_item: RX BUFFER LARGE  */
#line 412 "/home/kern/bird/bird/proto/ospf/config.Y"
                   { OSPF_PATT->rx_buffer = OSPF_MAX_PKT_SIZE; }
#line 15728 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1848: /* ospf_iface_item: RX BUFFER expr  */
#line 413 "/home/kern/bird/bird/proto/ospf/config.Y"
                  { OSPF_PATT->rx_buffer = (yyvsp[0].i); if (((yyvsp[0].i) < OSPF_MIN_PKT_SIZE) || ((yyvsp[0].i) > OSPF_MAX_PKT_SIZE)) cf_error("Buffer size must be in range 256-65535"); }
#line 15734 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1849: /* ospf_iface_item: TX tos  */
#line 414 "/home/kern/bird/bird/proto/ospf/config.Y"
          { OSPF_PATT->tx_tos = (yyvsp[0].i); }
#line 15740 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1850: /* ospf_iface_item: TX PRIORITY expr  */
#line 415 "/home/kern/bird/bird/proto/ospf/config.Y"
                    { OSPF_PATT->tx_priority = (yyvsp[0].i); }
#line 15746 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1851: /* ospf_iface_item: TX LENGTH expr  */
#line 416 "/home/kern/bird/bird/proto/ospf/config.Y"
                  { OSPF_PATT->tx_length = (yyvsp[0].i); if (((yyvsp[0].i) < OSPF_MIN_PKT_SIZE) || ((yyvsp[0].i) > OSPF_MAX_PKT_SIZE)) cf_error("TX length must be in range 256-65535"); }
#line 15752 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1852: /* ospf_iface_item: TTL SECURITY bool  */
#line 417 "/home/kern/bird/bird/proto/ospf/config.Y"
                     { OSPF_PATT->ttl_security = (yyvsp[0].i); }
#line 15758 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1853: /* ospf_iface_item: TTL SECURITY TX ONLY  */
#line 418 "/home/kern/bird/bird/proto/ospf/config.Y"
                        { OSPF_PATT->ttl_security = 2; }
#line 15764 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1854: /* ospf_iface_item: BFD bool  */
#line 419 "/home/kern/bird/bird/proto/ospf/config.Y"
            { OSPF_PATT->bfd = (yyvsp[0].i); cf_check_bfd((yyvsp[0].i)); }
#line 15770 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1859: /* pref_base: net_ip  */
#line 431 "/home/kern/bird/bird/proto/ospf/config.Y"
 {
   this_pref = cfg_allocz(sizeof(struct area_net_config));
   add_tail(this_nets, NODE this_pref);
   this_pref->prefix = (yyvsp[0].net);
 }
#line 15780 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1861: /* pref_opt: HIDDEN  */
#line 440 "/home/kern/bird/bird/proto/ospf/config.Y"
          { this_pref->hidden = 1; }
#line 15786 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1862: /* pref_opt: TAG expr  */
#line 441 "/home/kern/bird/bird/proto/ospf/config.Y"
            { this_pref->tag = (yyvsp[0].i); }
#line 15792 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1865: /* nbma_eligible: %empty  */
#line 450 "/home/kern/bird/bird/proto/ospf/config.Y"
             { (yyval.i) = 0; }
#line 15798 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1866: /* nbma_eligible: ELIGIBLE  */
#line 451 "/home/kern/bird/bird/proto/ospf/config.Y"
            { (yyval.i) = 1; }
#line 15804 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1867: /* nbma_item: ipa nbma_eligible ';'  */
#line 455 "/home/kern/bird/bird/proto/ospf/config.Y"
 {
   this_nbma = cfg_allocz(sizeof(struct nbma_node));
   add_tail(&OSPF_PATT->nbma_list, NODE this_nbma);
   this_nbma->ip=(yyvsp[-2].a);
   this_nbma->eligible=(yyvsp[-1].i);
 }
#line 15815 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1868: /* ospf_iface_start: %empty  */
#line 464 "/home/kern/bird/bird/proto/ospf/config.Y"
 {
  this_ipatt = cfg_allocz(sizeof(struct ospf_iface_patt));
  add_tail(&this_area->patt_list, NODE this_ipatt);
  init_list(&this_ipatt->ipn_list);
  OSPF_PATT->cost = COST_D;
  OSPF_PATT->helloint = HELLOINT_D;
  OSPF_PATT->pollint = POLLINT_D;
  OSPF_PATT->rxmtint = RXMTINT_D;
  OSPF_PATT->inftransdelay = INFTRANSDELAY_D;
  OSPF_PATT->priority = PRIORITY_D;
  OSPF_PATT->deadc = DEADC_D;
  OSPF_PATT->type = OSPF_IT_UNDEF;
  init_list(&OSPF_PATT->nbma_list);
  OSPF_PATT->check_link = 1;
  OSPF_PATT->ptp_netmask = 2; /* not specified */
  OSPF_PATT->ptp_address = 2; /* not specified */
  OSPF_PATT->tx_tos = IP_PREC_INTERNET_CONTROL;
  OSPF_PATT->tx_priority = sk_priority_control;
  reset_passwords();
 }
#line 15840 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1870: /* ospf_instance_id: INSTANCE expr  */
#line 488 "/home/kern/bird/bird/proto/ospf/config.Y"
                 { OSPF_PATT->instance_id = (yyvsp[0].i); OSPF_PATT->instance_id_set = 1; if ((yyvsp[0].i) > 255) cf_error("Instance ID must be in range 0-255"); }
#line 15846 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1871: /* $@19: %empty  */
#line 492 "/home/kern/bird/bird/proto/ospf/config.Y"
                   { if (ospf_cfg_is_v3()) iface_patt_check(); }
#line 15852 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1877: /* ospf_iface: ospf_iface_start ospf_iface_patt_list ospf_iface_opt_list  */
#line 506 "/home/kern/bird/bird/proto/ospf/config.Y"
                                                            { ospf_iface_finish(); }
#line 15858 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1878: /* dynamic_attr: OSPF_METRIC1  */
#line 509 "/home/kern/bird/bird/proto/ospf/config.Y"
                           { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_OSPF_METRIC1); }
#line 15864 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1879: /* dynamic_attr: OSPF_METRIC2  */
#line 510 "/home/kern/bird/bird/proto/ospf/config.Y"
                           { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_OSPF_METRIC2); }
#line 15870 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1880: /* dynamic_attr: OSPF_TAG  */
#line 511 "/home/kern/bird/bird/proto/ospf/config.Y"
                       { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_OSPF_TAG); }
#line 15876 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1881: /* dynamic_attr: OSPF_ROUTER_ID  */
#line 512 "/home/kern/bird/bird/proto/ospf/config.Y"
                             { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_ROUTER_ID, T_QUAD, EA_OSPF_ROUTER_ID); }
#line 15882 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1883: /* cmd_SHOW_OSPF: SHOW OSPF optproto END  */
#line 516 "/home/kern/bird/bird/proto/ospf/config.Y"
{ PROTO_WALK_CMD((yyvsp[-1].s), &proto_ospf, p) ospf_sh(p); }
#line 15888 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1885: /* cmd_SHOW_OSPF_NEIGHBORS: SHOW OSPF NEIGHBORS optproto opttext END  */
#line 519 "/home/kern/bird/bird/proto/ospf/config.Y"
{ PROTO_WALK_CMD((yyvsp[-2].s), &proto_ospf, p) ospf_sh_neigh(p, (yyvsp[-1].t)); }
#line 15894 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1887: /* cmd_SHOW_OSPF_INTERFACE: SHOW OSPF INTERFACE optproto opttext END  */
#line 522 "/home/kern/bird/bird/proto/ospf/config.Y"
{ PROTO_WALK_CMD((yyvsp[-2].s), &proto_ospf, p) ospf_sh_iface(p, (yyvsp[-1].t)); }
#line 15900 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1889: /* cmd_SHOW_OSPF_TOPOLOGY: SHOW OSPF TOPOLOGY optproto opttext END  */
#line 527 "/home/kern/bird/bird/proto/ospf/config.Y"
{ ospf_sh_state(proto_get_named((yyvsp[-2].s), &proto_ospf), 0, 1); }
#line 15906 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1891: /* cmd_SHOW_OSPF_TOPOLOGY_ALL: SHOW OSPF TOPOLOGY ALL optproto opttext END  */
#line 530 "/home/kern/bird/bird/proto/ospf/config.Y"
{ ospf_sh_state(proto_get_named((yyvsp[-2].s), &proto_ospf), 0, 0); }
#line 15912 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1893: /* cmd_SHOW_OSPF_STATE: SHOW OSPF STATE optproto opttext END  */
#line 535 "/home/kern/bird/bird/proto/ospf/config.Y"
{ ospf_sh_state(proto_get_named((yyvsp[-2].s), &proto_ospf), 1, 1); }
#line 15918 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1895: /* cmd_SHOW_OSPF_STATE_ALL: SHOW OSPF STATE ALL optproto opttext END  */
#line 538 "/home/kern/bird/bird/proto/ospf/config.Y"
{ ospf_sh_state(proto_get_named((yyvsp[-2].s), &proto_ospf), 1, 0); }
#line 15924 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1897: /* cmd_SHOW_OSPF_LSADB: SHOW OSPF LSADB lsadb_args END  */
#line 542 "/home/kern/bird/bird/proto/ospf/config.Y"
{
  if (!(yyvsp[-1].ld)->proto)
    (yyvsp[-1].ld)->proto = (struct ospf_proto *) proto_get_named(NULL, &proto_ospf);

  ospf_sh_lsadb((yyvsp[-1].ld));
}
#line 15935 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1898: /* lsadb_args: %empty  */
#line 558 "/home/kern/bird/bird/proto/ospf/config.Y"
               {
     (yyval.ld) = cfg_allocz(sizeof(struct lsadb_show_data));
   }
#line 15943 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1899: /* lsadb_args: lsadb_args GLOBAL  */
#line 561 "/home/kern/bird/bird/proto/ospf/config.Y"
                     { (yyval.ld) = (yyvsp[-1].ld); (yyval.ld)->scope = LSA_SCOPE_AS; }
#line 15949 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1900: /* lsadb_args: lsadb_args AREA idval  */
#line 562 "/home/kern/bird/bird/proto/ospf/config.Y"
                         { (yyval.ld) = (yyvsp[-2].ld); (yyval.ld)->scope = LSA_SCOPE_AREA; (yyval.ld)->area = (yyvsp[0].i32); }
#line 15955 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1901: /* lsadb_args: lsadb_args LINK  */
#line 563 "/home/kern/bird/bird/proto/ospf/config.Y"
                   { (yyval.ld) = (yyvsp[-1].ld); (yyval.ld)->scope = 1; /* hack, 0 is no filter */ }
#line 15961 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1902: /* lsadb_args: lsadb_args TYPE expr  */
#line 564 "/home/kern/bird/bird/proto/ospf/config.Y"
                        { (yyval.ld) = (yyvsp[-2].ld); (yyval.ld)->type = (yyvsp[0].i); }
#line 15967 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1903: /* lsadb_args: lsadb_args LSID idval  */
#line 565 "/home/kern/bird/bird/proto/ospf/config.Y"
                         { (yyval.ld) = (yyvsp[-2].ld); (yyval.ld)->lsid = (yyvsp[0].i32); }
#line 15973 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1904: /* lsadb_args: lsadb_args SELF  */
#line 566 "/home/kern/bird/bird/proto/ospf/config.Y"
                   { (yyval.ld) = (yyvsp[-1].ld); (yyval.ld)->router = SH_ROUTER_SELF; }
#line 15979 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1905: /* lsadb_args: lsadb_args ROUTER idval  */
#line 567 "/home/kern/bird/bird/proto/ospf/config.Y"
                           { (yyval.ld) = (yyvsp[-2].ld); (yyval.ld)->router = (yyvsp[0].i32); }
#line 15985 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1906: /* lsadb_args: lsadb_args CF_SYM_KNOWN  */
#line 568 "/home/kern/bird/bird/proto/ospf/config.Y"
                           { cf_assert_symbol((yyvsp[0].s), SYM_PROTO); (yyval.ld) = (yyvsp[-1].ld); (yyval.ld)->proto = (struct ospf_proto *) proto_get_named((yyvsp[0].s), &proto_ospf); }
#line 15991 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1908: /* perf_proto_start: proto_start PERF  */
#line 27 "/home/kern/bird/bird/proto/perf/config.Y"
{
  this_proto = proto_config_new(&proto_perf, (yyvsp[-1].i));
  PERF_CFG->from = 10;
  PERF_CFG->to = 20;
  PERF_CFG->repeat = 4;
  PERF_CFG->threshold_max = 500 MS_;
  PERF_CFG->threshold_min = 1 MS_;
  PERF_CFG->attrs_per_rte = 0;
  PERF_CFG->keep = 0;
  PERF_CFG->mode = PERF_MODE_IMPORT;
}
#line 16007 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1912: /* perf_proto_item: proto_channel  */
#line 46 "/home/kern/bird/bird/proto/perf/config.Y"
                 { this_proto->net_type = (yyvsp[0].cc)->net_type; }
#line 16013 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1913: /* perf_proto_item: EXP FROM expr  */
#line 47 "/home/kern/bird/bird/proto/perf/config.Y"
                 { PERF_CFG->from = (yyvsp[0].i); }
#line 16019 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1914: /* perf_proto_item: EXP TO expr  */
#line 48 "/home/kern/bird/bird/proto/perf/config.Y"
               { PERF_CFG->to = (yyvsp[0].i); }
#line 16025 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1915: /* perf_proto_item: REPEAT expr  */
#line 49 "/home/kern/bird/bird/proto/perf/config.Y"
               { PERF_CFG->repeat = (yyvsp[0].i); }
#line 16031 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1916: /* perf_proto_item: THRESHOLD MIN expr_us  */
#line 50 "/home/kern/bird/bird/proto/perf/config.Y"
                         { PERF_CFG->threshold_min = (yyvsp[0].time); }
#line 16037 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1917: /* perf_proto_item: THRESHOLD MAX expr_us  */
#line 51 "/home/kern/bird/bird/proto/perf/config.Y"
                         { PERF_CFG->threshold_max = (yyvsp[0].time); }
#line 16043 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1918: /* perf_proto_item: ATTRIBUTES expr  */
#line 52 "/home/kern/bird/bird/proto/perf/config.Y"
                   { PERF_CFG->attrs_per_rte = (yyvsp[0].i); }
#line 16049 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1919: /* perf_proto_item: KEEP bool  */
#line 53 "/home/kern/bird/bird/proto/perf/config.Y"
             { PERF_CFG->keep = (yyvsp[0].i); }
#line 16055 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1920: /* perf_proto_item: MODE IMPORT  */
#line 54 "/home/kern/bird/bird/proto/perf/config.Y"
               { PERF_CFG->mode = PERF_MODE_IMPORT; }
#line 16061 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1921: /* perf_proto_item: MODE EXPORT  */
#line 55 "/home/kern/bird/bird/proto/perf/config.Y"
               { PERF_CFG->mode = PERF_MODE_EXPORT; }
#line 16067 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1922: /* proto: pipe_proto '}'  */
#line 23 "/home/kern/bird/bird/proto/pipe/config.Y"
                      { this_channel = NULL; }
#line 16073 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1923: /* $@20: %empty  */
#line 26 "/home/kern/bird/bird/proto/pipe/config.Y"
{
  this_proto = proto_config_new(&proto_pipe, (yyvsp[-1].i));
}
#line 16081 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1924: /* pipe_proto_start: proto_start PIPE $@20 proto_name  */
#line 30 "/home/kern/bird/bird/proto/pipe/config.Y"
{
  this_channel = proto_cf_main_channel(this_proto);
  if (!this_channel) {
    this_channel = channel_config_new(NULL, NULL, 0, this_proto);
    this_channel->in_filter = FILTER_ACCEPT;
    this_channel->out_filter = FILTER_ACCEPT;
  }
}
#line 16094 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1928: /* pipe_proto: pipe_proto PEER TABLE rtable ';'  */
#line 43 "/home/kern/bird/bird/proto/pipe/config.Y"
                                    { PIPE_CFG->peer = (yyvsp[-1].r); }
#line 16100 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1930: /* radv_proto_start: proto_start RADV  */
#line 56 "/home/kern/bird/bird/proto/radv/config.Y"
{
  this_proto = proto_config_new(&proto_radv, (yyvsp[-1].i));
  this_proto->net_type = NET_IP6;

  init_list(&RADV_CFG->patt_list);
  init_list(&RADV_CFG->pref_list);
  init_list(&RADV_CFG->rdnss_list);
  init_list(&RADV_CFG->dnssl_list);
  init_list(&RADV_CFG->custom_list);
}
#line 16115 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1934: /* radv_proto_item: PREFIX radv_prefix  */
#line 71 "/home/kern/bird/bird/proto/radv/config.Y"
                      { add_tail(&RADV_CFG->pref_list, NODE this_radv_prefix); }
#line 16121 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1935: /* $@21: %empty  */
#line 72 "/home/kern/bird/bird/proto/radv/config.Y"
         { init_list(&radv_dns_list); }
#line 16127 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1936: /* radv_proto_item: RDNSS $@21 radv_rdnss  */
#line 72 "/home/kern/bird/bird/proto/radv/config.Y"
                                                   { add_tail_list(&RADV_CFG->rdnss_list, &radv_dns_list); }
#line 16133 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1937: /* $@22: %empty  */
#line 73 "/home/kern/bird/bird/proto/radv/config.Y"
         { init_list(&radv_dns_list); }
#line 16139 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1938: /* radv_proto_item: DNSSL $@22 radv_dnssl  */
#line 73 "/home/kern/bird/bird/proto/radv/config.Y"
                                                   { add_tail_list(&RADV_CFG->dnssl_list, &radv_dns_list); }
#line 16145 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1939: /* radv_proto_item: CUSTOM OPTION TYPE expr VALUE bytestring  */
#line 74 "/home/kern/bird/bird/proto/radv/config.Y"
                                            { radv_add_to_custom_list(&RADV_CFG->custom_list, (yyvsp[-2].i), (yyvsp[0].bs)); }
#line 16151 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1940: /* radv_proto_item: TRIGGER net_ip6  */
#line 75 "/home/kern/bird/bird/proto/radv/config.Y"
                   { RADV_CFG->trigger = (yyvsp[0].net); }
#line 16157 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1941: /* radv_proto_item: PROPAGATE ROUTES bool  */
#line 76 "/home/kern/bird/bird/proto/radv/config.Y"
                         { RADV_CFG->propagate_routes = (yyvsp[0].i); }
#line 16163 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1945: /* radv_iface_start: %empty  */
#line 89 "/home/kern/bird/bird/proto/radv/config.Y"
{
  this_ipatt = cfg_allocz(sizeof(struct radv_iface_config));
  add_tail(&RADV_CFG->patt_list, NODE this_ipatt);
  init_list(&this_ipatt->ipn_list);
  init_list(&RADV_IFACE->pref_list);
  init_list(&RADV_IFACE->rdnss_list);
  init_list(&RADV_IFACE->dnssl_list);
  init_list(&RADV_IFACE->custom_list);

  RADV_IFACE->min_ra_int = (u32) -1; /* undefined */
  RADV_IFACE->max_ra_int = DEFAULT_MAX_RA_INT;
  RADV_IFACE->min_delay = DEFAULT_MIN_DELAY;
  RADV_IFACE->prefix_linger_time = (u32) -1;
  RADV_IFACE->route_linger_time = (u32) -1;
  RADV_IFACE->current_hop_limit = DEFAULT_CURRENT_HOP_LIMIT;
  RADV_IFACE->default_lifetime = (u32) -1;
  RADV_IFACE->default_lifetime_sensitive = 1;
  RADV_IFACE->default_preference = RA_PREF_MEDIUM;
  RADV_IFACE->route_lifetime = (u32) -1;
  RADV_IFACE->route_lifetime_sensitive = 0;
  RADV_IFACE->route_preference = RA_PREF_MEDIUM;
}
#line 16190 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1946: /* radv_iface_item: MIN RA INTERVAL expr  */
#line 113 "/home/kern/bird/bird/proto/radv/config.Y"
                        { RADV_IFACE->min_ra_int = (yyvsp[0].i); if ((yyvsp[0].i) < 3) cf_error("Min RA interval must be at least 3"); }
#line 16196 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1947: /* radv_iface_item: MAX RA INTERVAL expr  */
#line 114 "/home/kern/bird/bird/proto/radv/config.Y"
                        { RADV_IFACE->max_ra_int = (yyvsp[0].i); if (((yyvsp[0].i) < 4) || ((yyvsp[0].i) > 1800)) cf_error("Max RA interval must be in range 4-1800"); }
#line 16202 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1948: /* radv_iface_item: MIN DELAY expr  */
#line 115 "/home/kern/bird/bird/proto/radv/config.Y"
                  { RADV_IFACE->min_delay = (yyvsp[0].i); if ((yyvsp[0].i) <= 0) cf_error("Min delay must be positive"); }
#line 16208 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1949: /* radv_iface_item: SOLICITED RA UNICAST bool  */
#line 116 "/home/kern/bird/bird/proto/radv/config.Y"
                             { RADV_IFACE->solicited_ra_unicast = (yyvsp[0].i); }
#line 16214 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1950: /* radv_iface_item: MANAGED bool  */
#line 117 "/home/kern/bird/bird/proto/radv/config.Y"
                { RADV_IFACE->managed = (yyvsp[0].i); }
#line 16220 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1951: /* radv_iface_item: OTHER CONFIG bool  */
#line 118 "/home/kern/bird/bird/proto/radv/config.Y"
                     { RADV_IFACE->other_config = (yyvsp[0].i); }
#line 16226 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1952: /* radv_iface_item: LINK MTU expr  */
#line 119 "/home/kern/bird/bird/proto/radv/config.Y"
                 { RADV_IFACE->link_mtu = (yyvsp[0].i); }
#line 16232 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1953: /* radv_iface_item: REACHABLE TIME expr  */
#line 120 "/home/kern/bird/bird/proto/radv/config.Y"
                       { RADV_IFACE->reachable_time = (yyvsp[0].i); if ((yyvsp[0].i) > 3600000) cf_error("Reachable time must be in range 0-3600000"); }
#line 16238 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1954: /* radv_iface_item: RETRANS TIMER expr  */
#line 121 "/home/kern/bird/bird/proto/radv/config.Y"
                      { RADV_IFACE->retrans_timer = (yyvsp[0].i); }
#line 16244 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1955: /* radv_iface_item: CURRENT HOP LIMIT expr  */
#line 122 "/home/kern/bird/bird/proto/radv/config.Y"
                          { RADV_IFACE->current_hop_limit = (yyvsp[0].i); if ((yyvsp[0].i) > 255) cf_error("Current hop limit must be in range 0-255"); }
#line 16250 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1956: /* radv_iface_item: DEFAULT LIFETIME expr radv_sensitive  */
#line 123 "/home/kern/bird/bird/proto/radv/config.Y"
                                        {
     RADV_IFACE->default_lifetime = (yyvsp[-1].i);
     if ((yyvsp[-1].i) > 9000)  cf_error("Default lifetime must be in range 0-9000");
     if ((yyvsp[0].i) != (uint) -1) RADV_IFACE->default_lifetime_sensitive = (yyvsp[0].i);
   }
#line 16260 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1957: /* radv_iface_item: ROUTE LIFETIME expr radv_sensitive  */
#line 128 "/home/kern/bird/bird/proto/radv/config.Y"
                                      {
     RADV_IFACE->route_lifetime = (yyvsp[-1].i);
     if ((yyvsp[0].i) != (uint) -1) RADV_IFACE->route_lifetime_sensitive = (yyvsp[0].i);
   }
#line 16269 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1958: /* radv_iface_item: DEFAULT PREFERENCE radv_preference  */
#line 132 "/home/kern/bird/bird/proto/radv/config.Y"
                                      { RADV_IFACE->default_preference = (yyvsp[0].i); }
#line 16275 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1959: /* radv_iface_item: ROUTE PREFERENCE radv_preference  */
#line 133 "/home/kern/bird/bird/proto/radv/config.Y"
                                    { RADV_IFACE->route_preference = (yyvsp[0].i); }
#line 16281 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1960: /* radv_iface_item: PREFIX LINGER TIME expr  */
#line 134 "/home/kern/bird/bird/proto/radv/config.Y"
                           { RADV_IFACE->prefix_linger_time = (yyvsp[0].i); }
#line 16287 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1961: /* radv_iface_item: ROUTE LINGER TIME expr  */
#line 135 "/home/kern/bird/bird/proto/radv/config.Y"
                          { RADV_IFACE->route_linger_time = (yyvsp[0].i); }
#line 16293 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1962: /* radv_iface_item: PREFIX radv_prefix  */
#line 136 "/home/kern/bird/bird/proto/radv/config.Y"
                      { add_tail(&RADV_IFACE->pref_list, NODE this_radv_prefix); }
#line 16299 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1963: /* $@23: %empty  */
#line 137 "/home/kern/bird/bird/proto/radv/config.Y"
         { init_list(&radv_dns_list); }
#line 16305 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1964: /* radv_iface_item: RDNSS $@23 radv_rdnss  */
#line 137 "/home/kern/bird/bird/proto/radv/config.Y"
                                                   { add_tail_list(&RADV_IFACE->rdnss_list, &radv_dns_list); }
#line 16311 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1965: /* $@24: %empty  */
#line 138 "/home/kern/bird/bird/proto/radv/config.Y"
         { init_list(&radv_dns_list); }
#line 16317 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1966: /* radv_iface_item: DNSSL $@24 radv_dnssl  */
#line 138 "/home/kern/bird/bird/proto/radv/config.Y"
                                                   { add_tail_list(&RADV_IFACE->dnssl_list, &radv_dns_list); }
#line 16323 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1967: /* radv_iface_item: CUSTOM OPTION TYPE expr VALUE bytestring  */
#line 139 "/home/kern/bird/bird/proto/radv/config.Y"
                                            { radv_add_to_custom_list(&RADV_IFACE->custom_list, (yyvsp[-2].i), (yyvsp[0].bs)); }
#line 16329 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1968: /* radv_iface_item: RDNSS LOCAL bool  */
#line 140 "/home/kern/bird/bird/proto/radv/config.Y"
                    { RADV_IFACE->rdnss_local = (yyvsp[0].i); }
#line 16335 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1969: /* radv_iface_item: DNSSL LOCAL bool  */
#line 141 "/home/kern/bird/bird/proto/radv/config.Y"
                    { RADV_IFACE->dnssl_local = (yyvsp[0].i); }
#line 16341 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1970: /* radv_iface_item: CUSTOM OPTION LOCAL bool  */
#line 142 "/home/kern/bird/bird/proto/radv/config.Y"
                            { RADV_IFACE->custom_local = (yyvsp[0].i); }
#line 16347 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1971: /* radv_preference: LOW  */
#line 146 "/home/kern/bird/bird/proto/radv/config.Y"
       { (yyval.i) = RA_PREF_LOW; }
#line 16353 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1972: /* radv_preference: MEDIUM  */
#line 147 "/home/kern/bird/bird/proto/radv/config.Y"
          { (yyval.i) = RA_PREF_MEDIUM; }
#line 16359 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1973: /* radv_preference: HIGH  */
#line 148 "/home/kern/bird/bird/proto/radv/config.Y"
        { (yyval.i) = RA_PREF_HIGH; }
#line 16365 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1974: /* radv_iface_finish: %empty  */
#line 151 "/home/kern/bird/bird/proto/radv/config.Y"
{
  struct radv_iface_config *ic = RADV_IFACE;

  if (ic->min_ra_int == (u32) -1)
    ic->min_ra_int = MAX_(ic->max_ra_int / 3, 3);

  if (ic->default_lifetime == (u32) -1)
    ic->default_lifetime = 3 * ic->max_ra_int;

  if (ic->route_lifetime == (u32) -1)
    ic->route_lifetime = 3 * ic->max_ra_int;

  if (ic->prefix_linger_time == (u32) -1)
    ic->prefix_linger_time = 3 * ic->max_ra_int;

  if (ic->route_linger_time == (u32) -1)
    ic->route_linger_time = 3 * ic->max_ra_int;

  if ((ic->min_ra_int > 3) &&
      (ic->min_ra_int > (ic->max_ra_int * 3 / 4)))
    cf_error("Min RA interval must be at most 3/4 * Max RA interval");

  if ((ic->default_lifetime > 0) && (ic->default_lifetime < ic->max_ra_int))
    cf_error("Default lifetime must be either 0 or at least Max RA interval");

  if ((ic->route_lifetime > 0) && (ic->route_lifetime < ic->max_ra_int))
    cf_error("Route lifetime must be either 0 or at least Max RA interval");

  if ((ic->prefix_linger_time > 0) && (ic->prefix_linger_time < ic->max_ra_int))
    cf_error("Prefix linger time must be either 0 or at least Max RA interval");

  if ((ic->route_linger_time > 0) && (ic->route_linger_time < ic->max_ra_int))
    cf_error("Route linger time must be either 0 or at least Max RA interval");

  RADV_CFG->max_linger_time = MAX_(RADV_CFG->max_linger_time, ic->route_linger_time);
}
#line 16406 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1980: /* radv_prefix_start: net_ip6  */
#line 204 "/home/kern/bird/bird/proto/radv/config.Y"
{
  this_radv_prefix = cfg_allocz(sizeof(struct radv_prefix_config));
  RADV_PREFIX->prefix = *(net_addr_ip6 *) &((yyvsp[0].net));

  RADV_PREFIX->onlink = 1;
  RADV_PREFIX->autonomous = 1;
  RADV_PREFIX->valid_lifetime = DEFAULT_VALID_LIFETIME;
  RADV_PREFIX->preferred_lifetime = DEFAULT_PREFERRED_LIFETIME;
}
#line 16420 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1981: /* radv_prefix_item: SKIP bool  */
#line 215 "/home/kern/bird/bird/proto/radv/config.Y"
             { RADV_PREFIX->skip = (yyvsp[0].i); }
#line 16426 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1982: /* radv_prefix_item: ONLINK bool  */
#line 216 "/home/kern/bird/bird/proto/radv/config.Y"
               { RADV_PREFIX->onlink = (yyvsp[0].i); }
#line 16432 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1983: /* radv_prefix_item: AUTONOMOUS bool  */
#line 217 "/home/kern/bird/bird/proto/radv/config.Y"
                   { RADV_PREFIX->autonomous = (yyvsp[0].i); }
#line 16438 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1984: /* radv_prefix_item: VALID LIFETIME expr radv_sensitive  */
#line 218 "/home/kern/bird/bird/proto/radv/config.Y"
                                      {
     RADV_PREFIX->valid_lifetime = (yyvsp[-1].i);
     if ((yyvsp[0].i) != (uint) -1) RADV_PREFIX->valid_lifetime_sensitive = (yyvsp[0].i);
   }
#line 16447 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1985: /* radv_prefix_item: PREFERRED LIFETIME expr radv_sensitive  */
#line 222 "/home/kern/bird/bird/proto/radv/config.Y"
                                          {
     RADV_PREFIX->preferred_lifetime = (yyvsp[-1].i);
     if ((yyvsp[0].i) != (uint) -1) RADV_PREFIX->preferred_lifetime_sensitive = (yyvsp[0].i);
   }
#line 16456 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1986: /* radv_prefix_finish: %empty  */
#line 229 "/home/kern/bird/bird/proto/radv/config.Y"
{
  if (RADV_PREFIX->preferred_lifetime > RADV_PREFIX->valid_lifetime)
    cf_error("Preferred lifetime must be at most Valid lifetime");

  if (RADV_PREFIX->valid_lifetime_sensitive > RADV_PREFIX->preferred_lifetime_sensitive)
    cf_error("Valid lifetime sensitive requires that Preferred lifetime is sensitive too");
}
#line 16468 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1992: /* radv_rdnss_node: ipa  */
#line 253 "/home/kern/bird/bird/proto/radv/config.Y"
{
  struct radv_rdnss_config *cf = cfg_allocz(sizeof(struct radv_rdnss_config));
  add_tail(&radv_dns_list, NODE cf);

  cf->server = (yyvsp[0].a);
  cf->lifetime_mult = DEFAULT_DNS_LIFETIME_MULT;
}
#line 16480 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1993: /* radv_rdnss_start: %empty  */
#line 262 "/home/kern/bird/bird/proto/radv/config.Y"
{
  RADV_RDNSS->lifetime = 0;
  RADV_RDNSS->lifetime_mult = DEFAULT_DNS_LIFETIME_MULT;
}
#line 16489 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1996: /* radv_rdnss_item: LIFETIME radv_mult  */
#line 269 "/home/kern/bird/bird/proto/radv/config.Y"
                      { RADV_RDNSS->lifetime = (yyvsp[0].i); RADV_RDNSS->lifetime_mult = radv_mult_val; }
#line 16495 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 1997: /* radv_rdnss_finish: %empty  */
#line 273 "/home/kern/bird/bird/proto/radv/config.Y"
{
  if (EMPTY_LIST(radv_dns_list))
    cf_error("No nameserver in RDNSS section");

  struct radv_rdnss_config *cf;
  WALK_LIST(cf, radv_dns_list)
  {
    cf->lifetime = RADV_RDNSS->lifetime;
    cf->lifetime_mult = RADV_RDNSS->lifetime_mult;
  }
}
#line 16511 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2002: /* radv_dnssl_node: text  */
#line 297 "/home/kern/bird/bird/proto/radv/config.Y"
{
  struct radv_dnssl_config *cf = cfg_allocz(sizeof(struct radv_dnssl_config));
  add_tail(&radv_dns_list, NODE cf);

  cf->domain = (yyvsp[0].t);
  cf->lifetime_mult = DEFAULT_DNS_LIFETIME_MULT;

  if (radv_process_domain(cf) < 0)
    cf_error("Invalid domain dame");
}
#line 16526 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2003: /* radv_dnssl_start: %empty  */
#line 309 "/home/kern/bird/bird/proto/radv/config.Y"
{
  RADV_DNSSL->lifetime = 0;
  RADV_DNSSL->lifetime_mult = DEFAULT_DNS_LIFETIME_MULT;
}
#line 16535 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2006: /* radv_dnssl_item: LIFETIME radv_mult  */
#line 316 "/home/kern/bird/bird/proto/radv/config.Y"
                      { RADV_DNSSL->lifetime = (yyvsp[0].i); RADV_DNSSL->lifetime_mult = radv_mult_val; }
#line 16541 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2007: /* radv_dnssl_finish: %empty  */
#line 320 "/home/kern/bird/bird/proto/radv/config.Y"
{
  if (EMPTY_LIST(radv_dns_list))
    cf_error("No domain in DNSSL section");

  struct radv_dnssl_config *cf;
  WALK_LIST(cf, radv_dns_list)
  {
    cf->lifetime = RADV_DNSSL->lifetime;
    cf->lifetime_mult = RADV_DNSSL->lifetime_mult;
  }
}
#line 16557 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2012: /* radv_mult: expr  */
#line 344 "/home/kern/bird/bird/proto/radv/config.Y"
        { (yyval.i) = (yyvsp[0].i); radv_mult_val = 0; }
#line 16563 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2013: /* radv_mult: MULT expr  */
#line 345 "/home/kern/bird/bird/proto/radv/config.Y"
             { (yyval.i) = 0; radv_mult_val = (yyvsp[0].i); if (((yyvsp[0].i) < 1) || ((yyvsp[0].i) > 254)) cf_error("Multiplier must be in range 1-254"); }
#line 16569 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2014: /* radv_sensitive: %empty  */
#line 349 "/home/kern/bird/bird/proto/radv/config.Y"
               { (yyval.i) = (uint) -1; }
#line 16575 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2015: /* radv_sensitive: SENSITIVE bool  */
#line 350 "/home/kern/bird/bird/proto/radv/config.Y"
                  { (yyval.i) = (yyvsp[0].i); }
#line 16581 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2016: /* dynamic_attr: RA_PREFERENCE  */
#line 353 "/home/kern/bird/bird/proto/radv/config.Y"
                            { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_ENUM_RA_PREFERENCE, EA_RA_PREFERENCE); }
#line 16587 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2017: /* dynamic_attr: RA_LIFETIME  */
#line 354 "/home/kern/bird/bird/proto/radv/config.Y"
                          { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_RA_LIFETIME); }
#line 16593 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2019: /* rip_variant: RIP  */
#line 50 "/home/kern/bird/bird/proto/rip/config.Y"
          { (yyval.i) = 1; }
#line 16599 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2020: /* rip_variant: RIP NG  */
#line 51 "/home/kern/bird/bird/proto/rip/config.Y"
          { (yyval.i) = 0; }
#line 16605 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2021: /* rip_proto_start: proto_start rip_variant  */
#line 55 "/home/kern/bird/bird/proto/rip/config.Y"
{
  this_proto = proto_config_new(&proto_rip, (yyvsp[-1].i));
  this_proto->net_type = (yyvsp[0].i) ? NET_IP4 : NET_IP6;

  init_list(&RIP_CFG->patt_list);
  RIP_CFG->rip2 = (yyvsp[0].i);
  RIP_CFG->ecmp = rt_default_ecmp;
  RIP_CFG->infinity = RIP_DEFAULT_INFINITY;
  RIP_CFG->min_timeout_time = 60 S_;
  RIP_CFG->max_garbage_time = 60 S_;
}
#line 16621 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2024: /* rip_proto_item: ECMP bool  */
#line 70 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_CFG->ecmp = (yyvsp[0].i) ? RIP_DEFAULT_ECMP_LIMIT : 0; }
#line 16627 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2025: /* rip_proto_item: ECMP bool LIMIT expr  */
#line 71 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_CFG->ecmp = (yyvsp[-2].i) ? (yyvsp[0].i) : 0; }
#line 16633 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2026: /* rip_proto_item: INFINITY expr  */
#line 72 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_CFG->infinity = (yyvsp[0].i); }
#line 16639 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2031: /* rip_iface_start: %empty  */
#line 86 "/home/kern/bird/bird/proto/rip/config.Y"
{
  this_ipatt = cfg_allocz(sizeof(struct rip_iface_config));
  add_tail(&RIP_CFG->patt_list, NODE this_ipatt);
  init_list(&this_ipatt->ipn_list);
  reset_passwords();

  RIP_IFACE->metric = 1;
  RIP_IFACE->port = rip_cfg_is_v2() ? RIP_PORT : RIP_NG_PORT;
  RIP_IFACE->version = rip_cfg_is_v2() ? RIP_V2 : RIP_V1;
  RIP_IFACE->split_horizon = 1;
  RIP_IFACE->poison_reverse = 1;
  RIP_IFACE->check_zero = 1;
  RIP_IFACE->check_link = 1;
  RIP_IFACE->ttl_security = rip_cfg_is_v2() ? 0 : 1;
  RIP_IFACE->rx_buffer = rip_cfg_is_v2() ? RIP_MAX_PKT_LENGTH : 0;
  RIP_IFACE->tx_length = rip_cfg_is_v2() ? RIP_MAX_PKT_LENGTH : 0;
  RIP_IFACE->tx_tos = IP_PREC_INTERNET_CONTROL;
  RIP_IFACE->tx_priority = sk_priority_control;
  RIP_IFACE->update_time = RIP_DEFAULT_UPDATE_TIME;
  RIP_IFACE->timeout_time = RIP_DEFAULT_TIMEOUT_TIME;
  RIP_IFACE->garbage_time = RIP_DEFAULT_GARBAGE_TIME;
  RIP_IFACE->rxmt_time = RIP_DEFAULT_RXMT_TIME;
}
#line 16667 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2032: /* rip_iface_finish: %empty  */
#line 111 "/home/kern/bird/bird/proto/rip/config.Y"
{
  /* Default mode is broadcast for RIPv1, multicast for RIPv2 and RIPng */
  if (!RIP_IFACE->mode)
    RIP_IFACE->mode = (rip_cfg_is_v2() && (RIP_IFACE->version == RIP_V1)) ?
      RIP_IM_BROADCAST : RIP_IM_MULTICAST;

  RIP_IFACE->passwords = get_passwords();

  if (!RIP_IFACE->auth_type != !RIP_IFACE->passwords)
    cf_warn("Authentication and password options should be used together");

  if (RIP_IFACE->passwords)
  {
    struct password_item *pass;
    WALK_LIST(pass, *RIP_IFACE->passwords)
    {
      if (pass->alg && (RIP_IFACE->auth_type != RIP_AUTH_CRYPTO))
	cf_error("Password algorithm option requires cryptographic authentication");

      /* Set default crypto algorithm (MD5) */
      if (!pass->alg && (RIP_IFACE->auth_type == RIP_AUTH_CRYPTO))
	pass->alg = ALG_MD5;
    }
  }

  RIP_CFG->min_timeout_time = MIN_(RIP_CFG->min_timeout_time, RIP_IFACE->timeout_time);
  RIP_CFG->max_garbage_time = MAX_(RIP_CFG->max_garbage_time, RIP_IFACE->garbage_time);
}
#line 16700 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2033: /* rip_iface_item: METRIC expr  */
#line 141 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->metric = (yyvsp[0].i); if (((yyvsp[0].i)<1) || ((yyvsp[0].i)>255)) cf_error("Metric must be in range 1-255"); }
#line 16706 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2034: /* rip_iface_item: MODE MULTICAST  */
#line 142 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->mode = RIP_IM_MULTICAST; }
#line 16712 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2035: /* rip_iface_item: MODE BROADCAST  */
#line 143 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->mode = RIP_IM_BROADCAST; if (rip_cfg_is_ng()) cf_error("Broadcast not supported in RIPng"); }
#line 16718 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2036: /* rip_iface_item: PASSIVE bool  */
#line 144 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->passive = (yyvsp[0].i); }
#line 16724 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2037: /* rip_iface_item: ADDRESS ipa  */
#line 145 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->address = (yyvsp[0].a); if (ipa_is_ip4((yyvsp[0].a)) != rip_cfg_is_v2()) cf_error("IP address version mismatch"); }
#line 16730 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2038: /* rip_iface_item: PORT expr  */
#line 146 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->port = (yyvsp[0].i); if (((yyvsp[0].i)<1) || ((yyvsp[0].i)>65535)) cf_error("Invalid port number"); }
#line 16736 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2039: /* rip_iface_item: VERSION expr  */
#line 147 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->version = (yyvsp[0].i);
			  if (rip_cfg_is_ng()) cf_error("Version not supported in RIPng");
			  if (((yyvsp[0].i) != RIP_V1) && ((yyvsp[0].i) != RIP_V2)) cf_error("Unsupported version");
			}
#line 16745 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2040: /* rip_iface_item: VERSION ONLY bool  */
#line 151 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->version_only = (yyvsp[0].i); }
#line 16751 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2041: /* rip_iface_item: SPLIT HORIZON bool  */
#line 152 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->split_horizon = (yyvsp[0].i); }
#line 16757 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2042: /* rip_iface_item: POISON REVERSE bool  */
#line 153 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->poison_reverse = (yyvsp[0].i); }
#line 16763 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2043: /* rip_iface_item: CHECK ZERO bool  */
#line 154 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->check_zero = (yyvsp[0].i); }
#line 16769 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2044: /* rip_iface_item: DEMAND CIRCUIT bool  */
#line 155 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->demand_circuit = (yyvsp[0].i); }
#line 16775 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2045: /* rip_iface_item: UPDATE TIME expr  */
#line 156 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->update_time = (yyvsp[0].i) S_; if ((yyvsp[0].i)<=0) cf_error("Update time must be positive"); }
#line 16781 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2046: /* rip_iface_item: TIMEOUT TIME expr  */
#line 157 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->timeout_time = (yyvsp[0].i) S_; if ((yyvsp[0].i)<=0) cf_error("Timeout time must be positive"); }
#line 16787 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2047: /* rip_iface_item: GARBAGE TIME expr  */
#line 158 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->garbage_time = (yyvsp[0].i) S_; if ((yyvsp[0].i)<=0) cf_error("Garbage time must be positive"); }
#line 16793 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2048: /* rip_iface_item: RETRANSMIT TIME expr_us  */
#line 159 "/home/kern/bird/bird/proto/rip/config.Y"
                           { RIP_IFACE->rxmt_time = (yyvsp[0].time); if ((yyvsp[0].time)<=0) cf_error("Retransmit time must be positive"); }
#line 16799 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2049: /* rip_iface_item: ECMP WEIGHT expr  */
#line 160 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->ecmp_weight = (yyvsp[0].i) - 1; if (((yyvsp[0].i)<1) || ((yyvsp[0].i)>256)) cf_error("ECMP weight must be in range 1-256"); }
#line 16805 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2050: /* rip_iface_item: RX BUFFER expr  */
#line 161 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->rx_buffer = (yyvsp[0].i); if (((yyvsp[0].i)<256) || ((yyvsp[0].i)>65535)) cf_error("RX length must be in range 256-65535"); }
#line 16811 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2051: /* rip_iface_item: TX LENGTH expr  */
#line 162 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->tx_length = (yyvsp[0].i); if (((yyvsp[0].i)<256) || ((yyvsp[0].i)>65535)) cf_error("TX length must be in range 256-65535"); }
#line 16817 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2052: /* rip_iface_item: TX tos  */
#line 163 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->tx_tos = (yyvsp[0].i); }
#line 16823 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2053: /* rip_iface_item: TX PRIORITY expr  */
#line 164 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->tx_priority = (yyvsp[0].i); }
#line 16829 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2054: /* rip_iface_item: TTL SECURITY bool  */
#line 165 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->ttl_security = (yyvsp[0].i); }
#line 16835 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2055: /* rip_iface_item: TTL SECURITY TX ONLY  */
#line 166 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->ttl_security = 2; }
#line 16841 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2056: /* rip_iface_item: CHECK LINK bool  */
#line 167 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->check_link = (yyvsp[0].i); }
#line 16847 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2057: /* rip_iface_item: BFD bool  */
#line 168 "/home/kern/bird/bird/proto/rip/config.Y"
                        { RIP_IFACE->bfd = (yyvsp[0].i); cf_check_bfd((yyvsp[0].i)); }
#line 16853 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2058: /* rip_iface_item: AUTHENTICATION rip_auth  */
#line 169 "/home/kern/bird/bird/proto/rip/config.Y"
                           { RIP_IFACE->auth_type = (yyvsp[0].i); if ((yyvsp[0].i)) rip_check_auth(); }
#line 16859 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2059: /* rip_iface_item: password_list  */
#line 170 "/home/kern/bird/bird/proto/rip/config.Y"
                        { rip_check_auth(); }
#line 16865 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2060: /* rip_auth: NONE  */
#line 174 "/home/kern/bird/bird/proto/rip/config.Y"
                        { (yyval.i) = RIP_AUTH_NONE; }
#line 16871 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2061: /* rip_auth: PLAINTEXT  */
#line 175 "/home/kern/bird/bird/proto/rip/config.Y"
                        { (yyval.i) = RIP_AUTH_PLAIN; }
#line 16877 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2062: /* rip_auth: CRYPTOGRAPHIC  */
#line 176 "/home/kern/bird/bird/proto/rip/config.Y"
                        { (yyval.i) = RIP_AUTH_CRYPTO; }
#line 16883 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2063: /* rip_auth: MD5  */
#line 177 "/home/kern/bird/bird/proto/rip/config.Y"
                        { (yyval.i) = RIP_AUTH_CRYPTO; }
#line 16889 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2069: /* dynamic_attr: RIP_METRIC  */
#line 194 "/home/kern/bird/bird/proto/rip/config.Y"
                         { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_RIP_METRIC); }
#line 16895 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2070: /* dynamic_attr: RIP_TAG  */
#line 195 "/home/kern/bird/bird/proto/rip/config.Y"
                      { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_RIP_TAG); }
#line 16901 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2072: /* cmd_SHOW_RIP_INTERFACES: SHOW RIP INTERFACES optproto opttext END  */
#line 200 "/home/kern/bird/bird/proto/rip/config.Y"
{ PROTO_WALK_CMD((yyvsp[-2].s), &proto_rip, p) rip_show_interfaces(p, (yyvsp[-1].t)); }
#line 16907 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2074: /* cmd_SHOW_RIP_NEIGHBORS: SHOW RIP NEIGHBORS optproto opttext END  */
#line 203 "/home/kern/bird/bird/proto/rip/config.Y"
{ PROTO_WALK_CMD((yyvsp[-2].s), &proto_rip, p) rip_show_neighbors(p, (yyvsp[-1].t)); }
#line 16913 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2076: /* rpki_proto_start: proto_start RPKI  */
#line 45 "/home/kern/bird/bird/proto/rpki/config.Y"
                                   {
  this_proto = proto_config_new(&proto_rpki, (yyvsp[-1].i));
  RPKI_CFG->retry_interval = RPKI_RETRY_INTERVAL;
  RPKI_CFG->refresh_interval = RPKI_REFRESH_INTERVAL;
  RPKI_CFG->expire_interval = RPKI_EXPIRE_INTERVAL;
  RPKI_CFG->min_version = 0;
  RPKI_CFG->max_version = RPKI_MAX_VERSION;
}
#line 16926 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2077: /* rpki_proto: rpki_proto_start proto_name '{' rpki_proto_opts '}'  */
#line 54 "/home/kern/bird/bird/proto/rpki/config.Y"
                                                                { rpki_check_config(RPKI_CFG); }
#line 16932 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2085: /* rpki_proto_item: LOCAL ADDRESS ipa  */
#line 67 "/home/kern/bird/bird/proto/rpki/config.Y"
                     { RPKI_CFG->local_ip = (yyvsp[0].a); }
#line 16938 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2087: /* rpki_proto_item: REFRESH rpki_keep_interval expr  */
#line 69 "/home/kern/bird/bird/proto/rpki/config.Y"
                                   {
     if (rpki_check_refresh_interval((yyvsp[0].i)))
       cf_error(rpki_check_refresh_interval((yyvsp[0].i)));
     RPKI_CFG->refresh_interval = (yyvsp[0].i);
     RPKI_CFG->keep_refresh_interval = (yyvsp[-1].i);
   }
#line 16949 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2088: /* rpki_proto_item: RETRY rpki_keep_interval expr  */
#line 75 "/home/kern/bird/bird/proto/rpki/config.Y"
                                 {
     if (rpki_check_retry_interval((yyvsp[0].i)))
       cf_error(rpki_check_retry_interval((yyvsp[0].i)));
     RPKI_CFG->retry_interval = (yyvsp[0].i);
     RPKI_CFG->keep_retry_interval = (yyvsp[-1].i);
   }
#line 16960 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2089: /* rpki_proto_item: EXPIRE rpki_keep_interval expr  */
#line 81 "/home/kern/bird/bird/proto/rpki/config.Y"
                                  {
     if (rpki_check_expire_interval((yyvsp[0].i)))
       cf_error(rpki_check_expire_interval((yyvsp[0].i)));
     RPKI_CFG->expire_interval = (yyvsp[0].i);
     RPKI_CFG->keep_expire_interval = (yyvsp[-1].i);
   }
#line 16971 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2090: /* rpki_proto_item: IGNORE MAX LENGTH bool  */
#line 87 "/home/kern/bird/bird/proto/rpki/config.Y"
                          { RPKI_CFG->ignore_max_length = (yyvsp[0].i); }
#line 16977 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2091: /* rpki_proto_item: MIN VERSION expr  */
#line 88 "/home/kern/bird/bird/proto/rpki/config.Y"
                    {
     if ((yyvsp[0].i) > RPKI_MAX_VERSION) cf_error("RPKI version %u unsupported, min version must be in range 0-%u", (yyvsp[0].i), RPKI_MAX_VERSION);
     RPKI_CFG->min_version = (yyvsp[0].i);
   }
#line 16986 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2092: /* rpki_proto_item: MAX VERSION expr  */
#line 92 "/home/kern/bird/bird/proto/rpki/config.Y"
                    {
     if ((yyvsp[0].i) > RPKI_MAX_VERSION) cf_error("RPKI version %u unsupported, max version must be in range 0-%u", (yyvsp[0].i), RPKI_MAX_VERSION);
     RPKI_CFG->max_version = (yyvsp[0].i);
   }
#line 16995 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2093: /* rpki_keep_interval: %empty  */
#line 99 "/home/kern/bird/bird/proto/rpki/config.Y"
             { (yyval.i) = 0; }
#line 17001 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2094: /* rpki_keep_interval: KEEP  */
#line 100 "/home/kern/bird/bird/proto/rpki/config.Y"
        { (yyval.i) = 1; }
#line 17007 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2095: /* rpki_proto_item_port: PORT expr  */
#line 103 "/home/kern/bird/bird/proto/rpki/config.Y"
                                { check_u16((yyvsp[0].i)); RPKI_CFG->port = (yyvsp[0].i); }
#line 17013 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2096: /* rpki_cache_addr: text_or_ipa  */
#line 106 "/home/kern/bird/bird/proto/rpki/config.Y"
{
  rpki_check_unused_hostname();
  if ((yyvsp[0].v).type == T_STRING)
    RPKI_CFG->hostname = (yyvsp[0].v).val.s;
  else if ((yyvsp[0].v).type == T_IP)
  {
    RPKI_CFG->ip = (yyvsp[0].v).val.ip;

    /* Ensure hostname is filled */
    char *hostname = cfg_allocz(INET6_ADDRSTRLEN + 1);
    bsnprintf(hostname, INET6_ADDRSTRLEN+1, "%I", RPKI_CFG->ip);
    RPKI_CFG->hostname = hostname;
  }
  else bug("Bad text_or_ipa");
}
#line 17033 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2099: /* rpki_transport_tcp_init: %empty  */
#line 128 "/home/kern/bird/bird/proto/rpki/config.Y"
{
  rpki_check_unused_transport();
  RPKI_CFG->tr_config.spec = cfg_allocz(sizeof(struct rpki_tr_tcp_config));
  RPKI_CFG->tr_config.type = RPKI_TR_TCP;
}
#line 17043 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2104: /* rpki_transport_tcp_item: AUTHENTICATION NONE  */
#line 145 "/home/kern/bird/bird/proto/rpki/config.Y"
                        { RPKI_TR_TCP_CFG->auth_type = RPKI_TCP_AUTH_NONE; }
#line 17049 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2105: /* rpki_transport_tcp_item: AUTHENTICATION MD5  */
#line 146 "/home/kern/bird/bird/proto/rpki/config.Y"
                        { RPKI_TR_TCP_CFG->auth_type = RPKI_TCP_AUTH_MD5; }
#line 17055 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2106: /* rpki_transport_tcp_item: PASSWORD text  */
#line 147 "/home/kern/bird/bird/proto/rpki/config.Y"
                        { RPKI_TR_TCP_CFG->password = (yyvsp[0].t); }
#line 17061 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2107: /* rpki_transport_tcp_check: %empty  */
#line 151 "/home/kern/bird/bird/proto/rpki/config.Y"
{
  if (!RPKI_TR_TCP_CFG->auth_type != !RPKI_TR_TCP_CFG->password)
    cf_error("Authentication and password options should be used together");
}
#line 17070 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2108: /* rpki_transport_ssh_init: %empty  */
#line 157 "/home/kern/bird/bird/proto/rpki/config.Y"
{
#if HAVE_LIBSSH
  rpki_check_unused_transport();
  RPKI_CFG->tr_config.spec = cfg_allocz(sizeof(struct rpki_tr_ssh_config));
  RPKI_CFG->tr_config.type = RPKI_TR_SSH;
#else
  cf_error("This build doesn't support SSH");
#endif
}
#line 17084 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2111: /* rpki_transport_ssh_item: BIRD PRIVATE KEY text  */
#line 173 "/home/kern/bird/bird/proto/rpki/config.Y"
                          { RPKI_TR_SSH_CFG->bird_private_key = (yyvsp[0].t); }
#line 17090 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2112: /* rpki_transport_ssh_item: REMOTE PUBLIC KEY text  */
#line 174 "/home/kern/bird/bird/proto/rpki/config.Y"
                          { RPKI_TR_SSH_CFG->cache_public_key = (yyvsp[0].t); }
#line 17096 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2113: /* rpki_transport_ssh_item: USER text  */
#line 175 "/home/kern/bird/bird/proto/rpki/config.Y"
                          { RPKI_TR_SSH_CFG->user = (yyvsp[0].t); }
#line 17102 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2114: /* rpki_transport_ssh_check: %empty  */
#line 179 "/home/kern/bird/bird/proto/rpki/config.Y"
{
  if (RPKI_TR_SSH_CFG->user == NULL)
    cf_error("User must be set");
}
#line 17111 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2116: /* static_proto_start: proto_start STATIC  */
#line 59 "/home/kern/bird/bird/proto/static/config.Y"
{
  this_proto = proto_config_new(&proto_static, (yyvsp[-1].i));
  init_list(&STATIC_CFG->routes);
}
#line 17120 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2119: /* static_proto: static_proto proto_channel ';'  */
#line 67 "/home/kern/bird/bird/proto/static/config.Y"
                                  { this_proto->net_type = (yyvsp[-1].cc)->net_type; }
#line 17126 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2121: /* static_proto: static_proto CHECK LINK bool ';'  */
#line 69 "/home/kern/bird/bird/proto/static/config.Y"
                                    { STATIC_CFG->check_link = (yyvsp[-1].i); }
#line 17132 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2122: /* static_proto: static_proto IGP TABLE rtable ';'  */
#line 70 "/home/kern/bird/bird/proto/static/config.Y"
                                     {
    if ((yyvsp[-1].r)->addr_type == NET_IP4)
      STATIC_CFG->igp_table_ip4 = (yyvsp[-1].r);
    else if ((yyvsp[-1].r)->addr_type == NET_IP6)
      STATIC_CFG->igp_table_ip6 = (yyvsp[-1].r);
    else
      cf_error("Incompatible IGP table type");
   }
#line 17145 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2123: /* static_proto: static_proto stat_route stat_route_opt_list ';'  */
#line 78 "/home/kern/bird/bird/proto/static/config.Y"
                                                   { static_route_finish(); }
#line 17151 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2124: /* $@25: %empty  */
#line 82 "/home/kern/bird/bird/proto/static/config.Y"
                    {
      this_snh = static_nexthop_new();
      if ((yyvsp[0].v).type == T_IP)
        this_snh->via = (yyvsp[0].v).val.ip;
      else if ((yyvsp[0].v).type == T_STRING)
        this_snh->iface = if_get_by_name((yyvsp[0].v).val.s);
    }
#line 17163 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2125: /* stat_nexthop: VIA text_or_ipa $@25 ipa_scope  */
#line 88 "/home/kern/bird/bird/proto/static/config.Y"
                {
      if ((yyvsp[-2].v).type == T_IP)
        this_snh->iface = (yyvsp[0].iface);
      else if ((yyvsp[0].iface))
        cf_error("syntax error, unexpected '%'");
    }
#line 17174 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2126: /* stat_nexthop: stat_nexthop DEV text  */
#line 94 "/home/kern/bird/bird/proto/static/config.Y"
                          {
      this_snh->iface = if_get_by_name((yyvsp[0].t));
    }
#line 17182 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2127: /* stat_nexthop: stat_nexthop MPLS label_stack  */
#line 97 "/home/kern/bird/bird/proto/static/config.Y"
                                  {
    this_snh->mls = (yyvsp[0].mls);
  }
#line 17190 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2128: /* stat_nexthop: stat_nexthop ONLINK bool  */
#line 100 "/home/kern/bird/bird/proto/static/config.Y"
                             {
    this_snh->onlink = (yyvsp[0].i);
    if (this_snh->use_bfd && this_snh->onlink)
      cf_error("Options 'bfd' and 'onlink' cannot be combined");
  }
#line 17200 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2129: /* stat_nexthop: stat_nexthop WEIGHT expr  */
#line 105 "/home/kern/bird/bird/proto/static/config.Y"
                             {
    this_snh->weight = (yyvsp[0].i) - 1;
    if (((yyvsp[0].i)<1) || ((yyvsp[0].i)>256)) cf_error("Weight must be in range 1-256");
  }
#line 17209 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2130: /* stat_nexthop: stat_nexthop BFD bool  */
#line 109 "/home/kern/bird/bird/proto/static/config.Y"
                          {
    this_snh->use_bfd = (yyvsp[0].i); cf_check_bfd((yyvsp[0].i));
    if (this_snh->use_bfd && this_snh->onlink)
      cf_error("Options 'bfd' and 'onlink' cannot be combined");
  }
#line 17219 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2134: /* stat_mpls: MPLS expr  */
#line 123 "/home/kern/bird/bird/proto/static/config.Y"
             { this_srt->mpls_label = (yyvsp[0].i); if ((yyvsp[0].i) >= MPLS_MAX_LABEL) cf_error("MPLS label must be less than 2^20"); }
#line 17225 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2135: /* $@26: %empty  */
#line 126 "/home/kern/bird/bird/proto/static/config.Y"
                           {
     this_srt = cfg_allocz(sizeof(struct static_route));
     add_tail(&STATIC_CFG->routes, &this_srt->n);
     this_srt->net = (yyvsp[0].net_ptr);
     this_srt->mpls_label = (uint) -1;
     this_srt_cmds = NULL;
     this_srt_last_cmd = NULL;
     this_srt->mp_next = NULL;
     this_snh = NULL;
  }
#line 17240 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2138: /* stat_route: stat_route0 RECURSIVE ipa  */
#line 140 "/home/kern/bird/bird/proto/static/config.Y"
                             {
      this_srt->dest = RTDX_RECURSIVE;
      this_srt->via = (yyvsp[0].a);
   }
#line 17249 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2139: /* stat_route: stat_route0 RECURSIVE ipa MPLS label_stack  */
#line 144 "/home/kern/bird/bird/proto/static/config.Y"
                                              {
      this_srt->dest = RTDX_RECURSIVE;
      this_srt->via = (yyvsp[-2].a);
      this_srt->mls = (yyvsp[0].mls);
   }
#line 17259 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2140: /* stat_route: stat_route0  */
#line 149 "/home/kern/bird/bird/proto/static/config.Y"
                                { this_srt->dest = RTD_NONE; }
#line 17265 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2141: /* stat_route: stat_route0 DROP  */
#line 150 "/home/kern/bird/bird/proto/static/config.Y"
                                { this_srt->dest = RTD_BLACKHOLE; }
#line 17271 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2142: /* stat_route: stat_route0 REJECT  */
#line 151 "/home/kern/bird/bird/proto/static/config.Y"
                                { this_srt->dest = RTD_UNREACHABLE; }
#line 17277 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2143: /* stat_route: stat_route0 BLACKHOLE  */
#line 152 "/home/kern/bird/bird/proto/static/config.Y"
                                { this_srt->dest = RTD_BLACKHOLE; }
#line 17283 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2144: /* stat_route: stat_route0 UNREACHABLE  */
#line 153 "/home/kern/bird/bird/proto/static/config.Y"
                                { this_srt->dest = RTD_UNREACHABLE; }
#line 17289 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2145: /* stat_route: stat_route0 PROHIBIT  */
#line 154 "/home/kern/bird/bird/proto/static/config.Y"
                                { this_srt->dest = RTD_PROHIBIT; }
#line 17295 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2146: /* $@27: %empty  */
#line 155 "/home/kern/bird/bird/proto/static/config.Y"
                         {
    if (this_srt->net->type != NET_ASPA) cf_error("Provider settings available only for ASPA");
    this_srt->aspa = cfg_alloc(sizeof (adata) + (this_srt_aspa_max = 8) * sizeof (u32));
    this_srt->aspa->length = 0;
   }
#line 17305 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2148: /* stat_route: stat_route0 TRANSIT  */
#line 160 "/home/kern/bird/bird/proto/static/config.Y"
                       {
    if (this_srt->net->type != NET_ASPA) cf_error("Transit settings available only for ASPA");
    /* Allocate an explicit zero */
    this_srt->aspa = cfg_alloc(sizeof (adata) + sizeof (u32));
    this_srt->aspa->length = sizeof(u32);
    ((u32 *) this_srt->aspa->data)[0] = 0;
   }
#line 17317 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2149: /* stat_aspa_provider: expr  */
#line 169 "/home/kern/bird/bird/proto/static/config.Y"
                         {
  if (this_srt->aspa->length == this_srt_aspa_max * sizeof(u32))
  {
    adata *new = cfg_alloc(sizeof (adata) + (this_srt_aspa_max * 2) * sizeof (u32));
    memcpy(new, this_srt->aspa, this_srt->aspa->length + sizeof(adata));
    this_srt->aspa = new;
    this_srt_aspa_max *= 2;
  }

  ((u32 *) this_srt->aspa->data)[this_srt->aspa->length / sizeof(u32)] = (yyvsp[0].i);
  this_srt->aspa->length += sizeof(u32);
}
#line 17334 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2152: /* stat_route_item: cmd  */
#line 185 "/home/kern/bird/bird/proto/static/config.Y"
       {
     if (this_srt_last_cmd)
       this_srt_last_cmd->next = (yyvsp[0].x);
     else
       this_srt_cmds = (yyvsp[0].x);
     this_srt_last_cmd = (yyvsp[0].x);
   }
#line 17346 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2158: /* cmd_SHOW_STATIC: SHOW STATIC optproto END  */
#line 206 "/home/kern/bird/bird/proto/static/config.Y"
{ PROTO_WALK_CMD((yyvsp[-1].s), &proto_static, p) static_show(p); }
#line 17352 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2160: /* kern_sys_item: KERNEL TABLE expr  */
#line 34 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                     { THIS_KRT->sys.table_id = (yyvsp[0].i); }
#line 17358 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2161: /* kern_sys_item: METRIC expr  */
#line 35 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
               { THIS_KRT->sys.metric = (yyvsp[0].i); }
#line 17364 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2162: /* kern_sys_item: NETLINK RX BUFFER expr  */
#line 36 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                          { THIS_KRT->sys.netlink_rx_buffer = (yyvsp[0].i); }
#line 17370 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2163: /* dynamic_attr: KRT_PREFSRC  */
#line 39 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_IP_ADDRESS, T_IP, EA_KRT_PREFSRC); }
#line 17376 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2164: /* dynamic_attr: KRT_REALM  */
#line 40 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_REALM); }
#line 17382 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2165: /* dynamic_attr: KRT_SCOPE  */
#line 41 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                        { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_SCOPE); }
#line 17388 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2166: /* dynamic_attr: KRT_MTU  */
#line 43 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_MTU); }
#line 17394 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2167: /* dynamic_attr: KRT_WINDOW  */
#line 44 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_WINDOW); }
#line 17400 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2168: /* dynamic_attr: KRT_RTT  */
#line 45 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_RTT); }
#line 17406 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2169: /* dynamic_attr: KRT_RTTVAR  */
#line 46 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_RTTVAR); }
#line 17412 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2170: /* dynamic_attr: KRT_SSTHRESH  */
#line 47 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_SSTHRESH); }
#line 17418 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2171: /* dynamic_attr: KRT_SSTRESH  */
#line 48 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_SSTHRESH);
				  cf_warn("Attribute krt_sstresh is deprecated (typo), use krt_ssthresh"); }
#line 17425 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2172: /* dynamic_attr: KRT_CWND  */
#line 50 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_CWND); }
#line 17431 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2173: /* dynamic_attr: KRT_ADVMSS  */
#line 51 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_ADVMSS); }
#line 17437 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2174: /* dynamic_attr: KRT_REORDERING  */
#line 52 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_REORDERING); }
#line 17443 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2175: /* dynamic_attr: KRT_HOPLIMIT  */
#line 53 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_HOPLIMIT); }
#line 17449 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2176: /* dynamic_attr: KRT_INITCWND  */
#line 54 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_INITCWND); }
#line 17455 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2177: /* dynamic_attr: KRT_RTO_MIN  */
#line 55 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_RTO_MIN); }
#line 17461 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2178: /* dynamic_attr: KRT_INITRWND  */
#line 56 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_INITRWND); }
#line 17467 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2179: /* dynamic_attr: KRT_QUICKACK  */
#line 57 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_QUICKACK); }
#line 17473 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2180: /* dynamic_attr: KRT_CONGCTL  */
#line 58 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_STRING, T_STRING, EA_KRT_CONGCTL); }
#line 17479 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2181: /* dynamic_attr: KRT_FASTOPEN_NO_COOKIE  */
#line 59 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                     { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_FASTOPEN_NO_COOKIE); }
#line 17485 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2182: /* dynamic_attr: KRT_LOCK_MTU  */
#line 63 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(2, T_BOOL, EA_KRT_LOCK); }
#line 17491 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2183: /* dynamic_attr: KRT_LOCK_WINDOW  */
#line 64 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(3, T_BOOL, EA_KRT_LOCK); }
#line 17497 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2184: /* dynamic_attr: KRT_LOCK_RTT  */
#line 65 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(4, T_BOOL, EA_KRT_LOCK); }
#line 17503 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2185: /* dynamic_attr: KRT_LOCK_RTTVAR  */
#line 66 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(5, T_BOOL, EA_KRT_LOCK); }
#line 17509 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2186: /* dynamic_attr: KRT_LOCK_SSTHRESH  */
#line 67 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(6, T_BOOL, EA_KRT_LOCK); }
#line 17515 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2187: /* dynamic_attr: KRT_LOCK_SSTRESH  */
#line 68 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(6, T_BOOL, EA_KRT_LOCK);
				  cf_warn("Attribute krt_lock_sstresh is deprecated (typo), use krt_lock_ssthresh"); }
#line 17522 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2188: /* dynamic_attr: KRT_LOCK_CWND  */
#line 70 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(7, T_BOOL, EA_KRT_LOCK); }
#line 17528 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2189: /* dynamic_attr: KRT_LOCK_ADVMSS  */
#line 71 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(8, T_BOOL, EA_KRT_LOCK); }
#line 17534 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2190: /* dynamic_attr: KRT_LOCK_REORDERING  */
#line 72 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                  { (yyval.fda) = f_new_dynamic_attr_bit(9, T_BOOL, EA_KRT_LOCK); }
#line 17540 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2191: /* dynamic_attr: KRT_LOCK_HOPLIMIT  */
#line 73 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(10, T_BOOL, EA_KRT_LOCK); }
#line 17546 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2192: /* dynamic_attr: KRT_LOCK_INITCWND  */
#line 74 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(11, T_BOOL, EA_KRT_LOCK); }
#line 17552 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2193: /* dynamic_attr: KRT_LOCK_RTO_MIN  */
#line 76 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(13, T_BOOL, EA_KRT_LOCK); }
#line 17558 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2194: /* dynamic_attr: KRT_LOCK_INITRWND  */
#line 77 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(14, T_BOOL, EA_KRT_LOCK); }
#line 17564 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2195: /* dynamic_attr: KRT_LOCK_QUICKACK  */
#line 78 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(15, T_BOOL, EA_KRT_LOCK); }
#line 17570 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2196: /* dynamic_attr: KRT_LOCK_CONGCTL  */
#line 79 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(16, T_BOOL, EA_KRT_LOCK); }
#line 17576 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2197: /* dynamic_attr: KRT_LOCK_FASTOPEN_NO_COOKIE  */
#line 80 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                          { (yyval.fda) = f_new_dynamic_attr_bit(17, T_BOOL, EA_KRT_LOCK); }
#line 17582 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2198: /* dynamic_attr: KRT_FEATURE_ECN  */
#line 82 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                { (yyval.fda) = f_new_dynamic_attr_bit(0, T_BOOL, EA_KRT_FEATURES); }
#line 17588 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2199: /* dynamic_attr: KRT_FEATURE_ALLFRAG  */
#line 83 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
                                  { (yyval.fda) = f_new_dynamic_attr_bit(3, T_BOOL, EA_KRT_FEATURES); }
#line 17594 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2202: /* log_begin: %empty  */
#line 36 "/home/kern/bird/bird/sysdep/unix/config.Y"
           { this_log = cfg_allocz(sizeof(struct log_config)); }
#line 17600 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2203: /* log_config: LOG log_begin log_file log_mask ';'  */
#line 38 "/home/kern/bird/bird/sysdep/unix/config.Y"
                                                {
    this_log->mask = (yyvsp[-1].i);
    add_tail(&new_config->logfiles, &this_log->n);
  }
#line 17609 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2204: /* syslog_name: NAME text  */
#line 45 "/home/kern/bird/bird/sysdep/unix/config.Y"
             { (yyval.t) = (yyvsp[0].t); }
#line 17615 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2205: /* syslog_name: %empty  */
#line 46 "/home/kern/bird/bird/sysdep/unix/config.Y"
   { (yyval.t) = bird_name; }
#line 17621 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2207: /* log_limit: expr text  */
#line 51 "/home/kern/bird/bird/sysdep/unix/config.Y"
             { this_log->limit = (yyvsp[-1].i); this_log->backup = (yyvsp[0].t); }
#line 17627 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2208: /* log_file: text log_limit  */
#line 55 "/home/kern/bird/bird/sysdep/unix/config.Y"
                  {
     if (!parse_and_exit)
     {
       this_log->rf = rf_open(new_config->pool, (yyvsp[-1].t), "a");
       if (!this_log->rf) cf_error("Unable to open log file '%s': %m", (yyvsp[-1].t));
       this_log->fh = rf_file(this_log->rf);
     }
     this_log->pos = -1;
     this_log->filename = (yyvsp[-1].t);
   }
#line 17642 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2209: /* log_file: SYSLOG syslog_name  */
#line 65 "/home/kern/bird/bird/sysdep/unix/config.Y"
                      { this_log->fh = NULL; new_config->syslog_name = (yyvsp[0].t); }
#line 17648 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2210: /* log_file: STDERR  */
#line 66 "/home/kern/bird/bird/sysdep/unix/config.Y"
          { this_log->fh = stderr; }
#line 17654 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2211: /* log_file: UDP log_udp_host log_udp_port  */
#line 67 "/home/kern/bird/bird/sysdep/unix/config.Y"
                                 {
     this_log->udp_flag = 1;

     if (!parse_and_exit)
       log_open_udp(this_log, new_config->pool);
   }
#line 17665 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2212: /* log_udp_host: text_or_ipa  */
#line 76 "/home/kern/bird/bird/sysdep/unix/config.Y"
{
  if ((yyvsp[0].v).type == T_STRING)
    this_log->host = (yyvsp[0].v).val.s;
  else if ((yyvsp[0].v).type == T_IP)
    this_log->ip = (yyvsp[0].v).val.ip;
  else bug("Bad text_or_ipa");
}
#line 17677 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2213: /* log_udp_port: %empty  */
#line 85 "/home/kern/bird/bird/sysdep/unix/config.Y"
                { this_log->port = 514; }
#line 17683 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2214: /* log_udp_port: PORT expr  */
#line 86 "/home/kern/bird/bird/sysdep/unix/config.Y"
              { check_u16((yyvsp[0].i)); this_log->port = (yyvsp[0].i); }
#line 17689 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2215: /* log_mask: ALL  */
#line 90 "/home/kern/bird/bird/sysdep/unix/config.Y"
       { (yyval.i) = ~0; }
#line 17695 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2216: /* log_mask: '{' log_mask_list '}'  */
#line 91 "/home/kern/bird/bird/sysdep/unix/config.Y"
                         { (yyval.i) = (yyvsp[-1].i); }
#line 17701 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2217: /* log_mask_list: log_cat  */
#line 95 "/home/kern/bird/bird/sysdep/unix/config.Y"
           { (yyval.i) = 1 << (yyvsp[0].i); }
#line 17707 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2218: /* log_mask_list: log_mask_list ',' log_cat  */
#line 96 "/home/kern/bird/bird/sysdep/unix/config.Y"
                             { (yyval.i) = (yyvsp[-2].i) | (1 << (yyvsp[0].i)); }
#line 17713 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2219: /* log_cat: DEBUG  */
#line 100 "/home/kern/bird/bird/sysdep/unix/config.Y"
         { (yyval.i) = L_DEBUG[0]; }
#line 17719 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2220: /* log_cat: TRACE  */
#line 101 "/home/kern/bird/bird/sysdep/unix/config.Y"
         { (yyval.i) = L_TRACE[0]; }
#line 17725 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2221: /* log_cat: INFO  */
#line 102 "/home/kern/bird/bird/sysdep/unix/config.Y"
        { (yyval.i) = L_INFO[0]; }
#line 17731 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2222: /* log_cat: REMOTE  */
#line 103 "/home/kern/bird/bird/sysdep/unix/config.Y"
          { (yyval.i) = L_REMOTE[0]; }
#line 17737 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2223: /* log_cat: WARNING  */
#line 104 "/home/kern/bird/bird/sysdep/unix/config.Y"
           { (yyval.i) = L_WARN[0]; }
#line 17743 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2224: /* log_cat: ERROR  */
#line 105 "/home/kern/bird/bird/sysdep/unix/config.Y"
         { (yyval.i) = L_ERR[0]; }
#line 17749 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2225: /* log_cat: AUTH  */
#line 106 "/home/kern/bird/bird/sysdep/unix/config.Y"
        { (yyval.i) = L_AUTH[0]; }
#line 17755 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2226: /* log_cat: FATAL  */
#line 107 "/home/kern/bird/bird/sysdep/unix/config.Y"
         { (yyval.i) = L_FATAL[0]; }
#line 17761 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2227: /* log_cat: BUG  */
#line 108 "/home/kern/bird/bird/sysdep/unix/config.Y"
       { (yyval.i) = L_BUG[0]; }
#line 17767 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2229: /* mrtdump_base: MRTDUMP PROTOCOLS mrtdump_mask ';'  */
#line 115 "/home/kern/bird/bird/sysdep/unix/config.Y"
                                      { new_config->proto_default_mrtdump = (yyvsp[-1].i); }
#line 17773 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2230: /* mrtdump_base: MRTDUMP text ';'  */
#line 116 "/home/kern/bird/bird/sysdep/unix/config.Y"
                    {
     if (!parse_and_exit)
     {
       struct rfile *f = rf_open(new_config->pool, (yyvsp[-1].t), "a");
       if (!f) cf_error("Unable to open MRTDump file '%s': %m", (yyvsp[-1].t));
       new_config->mrtdump_file = rf_fileno(f);
     }
   }
#line 17786 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2232: /* cli: CLI text cli_opts  */
#line 128 "/home/kern/bird/bird/sysdep/unix/config.Y"
                       {
  this_cli_config->name = (yyvsp[-1].t);
  cli_config_add_tail(&new_config->cli, this_cli_config);
  this_cli_config = NULL;
}
#line 17796 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2235: /* cli_opts_begin: %empty  */
#line 136 "/home/kern/bird/bird/sysdep/unix/config.Y"
                {
  this_cli_config = cfg_alloc(sizeof *this_cli_config);
  *this_cli_config = (typeof (*this_cli_config)) {
    .config = new_config,
    .mode = 0660,
  };
}
#line 17808 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2237: /* cli_opts_block: cli_opts_block RESTRICT ';'  */
#line 146 "/home/kern/bird/bird/sysdep/unix/config.Y"
                              { this_cli_config->restricted = 1; }
#line 17814 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2239: /* debug_unix: DEBUG LATENCY bool  */
#line 152 "/home/kern/bird/bird/sysdep/unix/config.Y"
                      { new_config->latency_debug = (yyvsp[0].i); }
#line 17820 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2240: /* debug_unix: DEBUG LATENCY LIMIT expr_us  */
#line 153 "/home/kern/bird/bird/sysdep/unix/config.Y"
                               { new_config->latency_limit = (yyvsp[0].time); }
#line 17826 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2241: /* debug_unix: WATCHDOG WARNING expr_us  */
#line 154 "/home/kern/bird/bird/sysdep/unix/config.Y"
                            { new_config->watchdog_warning = (yyvsp[0].time); }
#line 17832 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2242: /* debug_unix: WATCHDOG TIMEOUT expr_us  */
#line 155 "/home/kern/bird/bird/sysdep/unix/config.Y"
                            { new_config->watchdog_timeout = ((yyvsp[0].time) + 999999) TO_S; }
#line 17838 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2244: /* cmd_CONFIGURE: CONFIGURE cfg_name cfg_timeout END  */
#line 164 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ cmd_reconfig((yyvsp[-2].t), RECONFIG_HARD, (yyvsp[-1].i)); }
#line 17844 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2246: /* cmd_CONFIGURE_SOFT: CONFIGURE SOFT cfg_name cfg_timeout END  */
#line 167 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ cmd_reconfig((yyvsp[-2].t), RECONFIG_SOFT, (yyvsp[-1].i)); }
#line 17850 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2248: /* cmd_CONFIGURE_CONFIRM: CONFIGURE CONFIRM END  */
#line 174 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ cmd_reconfig_confirm(); }
#line 17856 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2250: /* cmd_CONFIGURE_UNDO: CONFIGURE UNDO END  */
#line 177 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ cmd_reconfig_undo(); }
#line 17862 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2252: /* cmd_CONFIGURE_STATUS: CONFIGURE STATUS END  */
#line 180 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ cmd_reconfig_status(); }
#line 17868 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2254: /* cmd_CONFIGURE_CHECK: CONFIGURE CHECK cfg_name END  */
#line 183 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ cmd_check_config((yyvsp[-1].t)); }
#line 17874 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2256: /* cmd_DOWN: DOWN END  */
#line 186 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ cmd_shutdown(); }
#line 17880 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2258: /* cmd_GRACEFUL_RESTART: GRACEFUL RESTART END  */
#line 191 "/home/kern/bird/bird/sysdep/unix/config.Y"
{ cmd_graceful_restart(); }
#line 17886 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2259: /* cfg_name: %empty  */
#line 195 "/home/kern/bird/bird/sysdep/unix/config.Y"
               { (yyval.t) = NULL; }
#line 17892 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2261: /* cfg_timeout: %empty  */
#line 200 "/home/kern/bird/bird/sysdep/unix/config.Y"
               { (yyval.i) = 0; }
#line 17898 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2262: /* cfg_timeout: TIMEOUT  */
#line 201 "/home/kern/bird/bird/sysdep/unix/config.Y"
           { (yyval.i) = UNIX_DEFAULT_CONFIGURE_TIMEOUT; }
#line 17904 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2263: /* cfg_timeout: TIMEOUT expr  */
#line 202 "/home/kern/bird/bird/sysdep/unix/config.Y"
                { (yyval.i) = (yyvsp[0].i); }
#line 17910 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2265: /* kern_proto_start: proto_start KERNEL  */
#line 45 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                                     {
     this_proto = krt_init_config((yyvsp[-1].i));
}
#line 17918 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2268: /* kern_learn: bool  */
#line 54 "/home/kern/bird/bird/sysdep/unix/krt.Y"
        { (yyval.i) = (yyvsp[0].i) ? KRT_LEARN_ALIEN : KRT_LEARN_NONE; }
#line 17924 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2269: /* kern_learn: ALL  */
#line 55 "/home/kern/bird/bird/sysdep/unix/krt.Y"
        { (yyval.i) = KRT_LEARN_ALL; }
#line 17930 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2270: /* kern_mp_limit: %empty  */
#line 59 "/home/kern/bird/bird/sysdep/unix/krt.Y"
               { (yyval.i) = KRT_DEFAULT_ECMP_LIMIT; }
#line 17936 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2271: /* kern_mp_limit: LIMIT expr  */
#line 60 "/home/kern/bird/bird/sysdep/unix/krt.Y"
               { (yyval.i) = (yyvsp[0].i); if (((yyvsp[0].i) <= 0) || ((yyvsp[0].i) > 255)) cf_error("Merge paths limit must be in range 1-255"); }
#line 17942 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2275: /* kern_item: kern_channel  */
#line 71 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                { this_proto->net_type = (yyvsp[0].cc)->net_type; }
#line 17948 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2276: /* kern_item: PERSIST bool  */
#line 72 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                { THIS_KRT->persist = (yyvsp[0].i); }
#line 17954 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2277: /* kern_item: SCAN TIME expr  */
#line 73 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                  {
      /* Scan time of 0 means scan on startup only */
      THIS_KRT->scan_time = (yyvsp[0].i) S_;
   }
#line 17963 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2278: /* kern_item: LEARN kern_learn  */
#line 77 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                    {
      THIS_KRT->learn = (yyvsp[0].i);
#ifndef KRT_ALLOW_LEARN
      if ((yyvsp[0].i))
	cf_error("Learning of kernel routes not supported on this platform");
#endif
   }
#line 17975 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2279: /* kern_item: GRACEFUL RESTART bool  */
#line 84 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                         { THIS_KRT->graceful_restart = (yyvsp[0].i); }
#line 17981 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2280: /* kern_item: MERGE PATHS bool kern_mp_limit  */
#line 85 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                                  {
      THIS_KRT->merge_paths = (yyvsp[-1].i) ? (yyvsp[0].i) : 0;
#ifndef KRT_ALLOW_MERGE_PATHS
      if ((yyvsp[-1].i))
	cf_error("Path merging not supported on this platform");
#endif
   }
#line 17993 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2282: /* kif_proto_start: proto_start DEVICE  */
#line 98 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                                    { this_proto = kif_init_config((yyvsp[-1].i)); }
#line 17999 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2287: /* kif_item: SCAN TIME expr  */
#line 107 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                  {
      /* Scan time of 0 means scan on startup only */
      THIS_KIF->scan_time = (yyvsp[0].i) S_;
   }
#line 18008 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2288: /* kif_iface_start: %empty  */
#line 114 "/home/kern/bird/bird/sysdep/unix/krt.Y"
{
  this_ipatt = cfg_allocz(sizeof(struct kif_iface_config));
  add_tail(&THIS_KIF->iface_list, NODE this_ipatt);
  init_list(&this_ipatt->ipn_list);
}
#line 18018 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2289: /* kif_iface_item: PREFERRED ipa  */
#line 121 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                 { kif_set_preferred((yyvsp[0].a)); }
#line 18024 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2295: /* dynamic_attr: KRT_SOURCE  */
#line 138 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                         { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_SOURCE); }
#line 18030 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;

  case 2296: /* dynamic_attr: KRT_METRIC  */
#line 139 "/home/kern/bird/bird/sysdep/unix/krt.Y"
                         { (yyval.fda) = f_new_dynamic_attr(EAF_TYPE_INT, T_INT, EA_KRT_METRIC); }
#line 18036 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"
    break;


#line 18040 "/home/kern/bird/bird/build/conf/cf-parse.tab.c"

        default: break;
      }
    if (yychar_backup != yychar)
      YY_LAC_DISCARD ("yychar change");
  }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      {
        yypcontext_t yyctx
          = {yyssp, yyesa, &yyes, &yyes_capacity, yytoken};
        char const *yymsgp = YY_("syntax error");
        int yysyntax_error_status;
        if (yychar != YYEMPTY)
          YY_LAC_ESTABLISH;
        yysyntax_error_status = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
        if (yysyntax_error_status == 0)
          yymsgp = yymsg;
        else if (yysyntax_error_status == -1)
          {
            if (yymsg != yymsgbuf)
              YYSTACK_FREE (yymsg);
            yymsg = YY_CAST (char *,
                             YYSTACK_ALLOC (YY_CAST (YYSIZE_T, yymsg_alloc)));
            if (yymsg)
              {
                yysyntax_error_status
                  = yysyntax_error (&yymsg_alloc, &yymsg, &yyctx);
                yymsgp = yymsg;
              }
            else
              {
                yymsg = yymsgbuf;
                yymsg_alloc = sizeof yymsgbuf;
                yysyntax_error_status = YYENOMEM;
              }
          }
        yyerror (yymsgp);
        if (yysyntax_error_status == YYENOMEM)
          YYNOMEM;
      }
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= YYEOF)
        {
          /* Return failure if at end of input.  */
          if (yychar == YYEOF)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  /* If the stack popping above didn't lose the initial context for the
     current lookahead token, the shift below will for sure.  */
  YY_LAC_DISCARD ("error recovery");

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
  if (yyes != yyesa)
    YYSTACK_FREE (yyes);
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
  return yyresult;
}

#line 61 "/home/kern/bird/bird/conf/gen_parser.m4"

#line 536 "/home/kern/bird/bird/conf/confbase.Y"
/* C Code from /home/kern/bird/bird/conf/confbase.Y */

#line 206 "/home/kern/bird/bird/conf/flowspec.Y"
/* C Code from /home/kern/bird/bird/conf/flowspec.Y */

#line 993 "/home/kern/bird/bird/nest/config.Y"
/* C Code from /home/kern/bird/bird/nest/config.Y */

#line 198 "/home/kern/bird/bird/nest/mpls.Y"
/* C Code from /home/kern/bird/bird/nest/mpls.Y */

#line 132 "/home/kern/bird/bird/proto/aggregator/config.Y"
/* C Code from /home/kern/bird/bird/proto/aggregator/config.Y */

#line 262 "/home/kern/bird/bird/proto/bfd/config.Y"
/* C Code from /home/kern/bird/bird/proto/bfd/config.Y */

#line 206 "/home/kern/bird/bird/proto/babel/config.Y"
/* C Code from /home/kern/bird/bird/proto/babel/config.Y */

#line 566 "/home/kern/bird/bird/proto/bgp/config.Y"
/* C Code from /home/kern/bird/bird/proto/bgp/config.Y */

#line 99 "/home/kern/bird/bird/proto/l3vpn/config.Y"
/* C Code from /home/kern/bird/bird/proto/l3vpn/config.Y */

#line 71 "/home/kern/bird/bird/proto/mrt/config.Y"
/* C Code from /home/kern/bird/bird/proto/mrt/config.Y */

#line 571 "/home/kern/bird/bird/proto/ospf/config.Y"
/* C Code from /home/kern/bird/bird/proto/ospf/config.Y */

#line 59 "/home/kern/bird/bird/proto/perf/config.Y"
/* C Code from /home/kern/bird/bird/proto/perf/config.Y */

#line 46 "/home/kern/bird/bird/proto/pipe/config.Y"
/* C Code from /home/kern/bird/bird/proto/pipe/config.Y */

#line 356 "/home/kern/bird/bird/proto/radv/config.Y"
/* C Code from /home/kern/bird/bird/proto/radv/config.Y */

#line 206 "/home/kern/bird/bird/proto/rip/config.Y"
/* C Code from /home/kern/bird/bird/proto/rip/config.Y */

#line 184 "/home/kern/bird/bird/proto/rpki/config.Y"
/* C Code from /home/kern/bird/bird/proto/rpki/config.Y */

#line 208 "/home/kern/bird/bird/proto/static/config.Y"
/* C Code from /home/kern/bird/bird/proto/static/config.Y */

#line 86 "/home/kern/bird/bird/sysdep/linux/netlink.Y"
/* C Code from /home/kern/bird/bird/sysdep/linux/netlink.Y */

#line 205 "/home/kern/bird/bird/sysdep/unix/config.Y"
/* C Code from /home/kern/bird/bird/sysdep/unix/config.Y */

#line 141 "/home/kern/bird/bird/sysdep/unix/krt.Y"
/* C Code from /home/kern/bird/bird/sysdep/unix/krt.Y */

