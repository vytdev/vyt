/*
 * vyt.c -- vyt implementation.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "vyt.h"
#include "mem.h"


const char *vyt_describe(signed e_val)
{
  if (e_val < 0)
    e_val = -e_val;
  switch (e_val) {
    case VOK:         return "Ok";
    case VERROR:      return "VM error";
    case VHOST:       return "Host invoked";
    case VPAGEF:      return "Page fault";
    case VINST:       return "Illegal instruction";
    case VDEBUG:      return "Debug";
    default:          return "Unknown";
  }
}



/* define shorthands */
#define R         (V->R)
#define status    (V->status)
#define pc        (V->pc)
#define count     (V->count)

/* sign extend 'v' of b-bits, if s = 1 */
#define sign_extend(v,b,s) \
    (((v) ^ ((uint64_t)(s) << ((b) - 1))) \
          - ((uint64_t)(s) << ((b) - 1)))


signed vyt_exec(struct vyt *VYT_RESTRICT V)
{
  uint32_t I;
  uint64_t cvpn;
  uint8_t *code = NULL;
  uint32_t code_len;

#ifndef VYT_COMPAT
  void *_disp_tab[VYT_INSTCOUNT];
  for (int i = 0; i < VYT_INSTCOUNT; i++)
    _disp_tab[i] = &&_illegal;
# define D(m,e,op) _disp_tab[O_##m] = &&_op_##m;
# include "opcodes.h"
# undef D
#endif


# define next goto _dispatch
  _dispatch:
  if (!code || getpage(pc) != cvpn) {
    /* TODO: implement release */
    pgmeta_t meta;
    pgent_t *ent = pg_fetch(V->M, getpage(pc), &meta);

    if (!ent || !(meta & META_X))
      return -VPAGEF;
    code_len = meta_end(meta) + 1;
    code = ent->ptr;
    cvpn = getpage(pc);
  }

  if (getoff(pc) > code_len - 4)        /* code_len will never be <4 */
    return -VPAGEF;
  I = *(uint32_t*)(code + getoff(pc));  /* TODO: proper read32 */
  pc += 4;
  count++;

#ifdef VYT_COMPAT       /* full compat with ANSI C */
  switch (opinst(I)) {
#   define DEF(m) case O_##m:
#   include "ops/index.def"
#   undef DEF
    default: return -VINST;
  }
#else         /* use computed gotos for fast dispatch */
  goto *_disp_tab[opinst(I)];

# define DEF(m) _op_##m:
# include "ops/index.def"
# undef DEF

  _illegal:
  return -VINST;
#endif
}
