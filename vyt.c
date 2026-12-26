/*
 * vyt.c -- vyt implementation.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "vyt.h"


const char *vyt_describe(signed e_val)
{
  if (e_val < 0)
    e_val = -e_val;
  switch (e_val) {
    case VOK:         return "Ok";
    case VHOST:       return "Host invoked";
    case VSEGV:       return "Segmentation fault";
    case VINST:       return "Illegal instruction";
    case VDEBUG:      return "Debug";
    default:          return "Unknown";
  }
}


#define R         (V->R)
#define status    (V->status)
#define pc        (V->pc)
#define count     (V->count)
#define cseg      (V->cseg)
#define code      (V->code)
#define code_len  (V->code_len)

#define sign_extend(v,b,s) \
    (((v) ^ ((uint64_t)(s) << ((b) - 1))) \
          - ((uint64_t)(s) << ((b) - 1)))

signed vyt_exec(struct vyt *restrict V)
{
  uint32_t I;

  void *_disp_tab[VYT_INSTCOUNT];
  for (int i = 0; i < VYT_INSTCOUNT; i++)
    _disp_tab[i] = &&_illegal;
  #define D(m,e,op) _disp_tab[O_##m] = &&_op_##m;
  #include "opcodes.h"
  #undef D


  #define next goto _dispatch

  _dispatch:
  if (getseg(pc) != cseg)
    return -VSEGV;          /* TODO: refetch new segment */
  if (getoff(pc) + 4 > code_len)
    return -VSEGV;
  I = *(uint32_t*)(code + getoff(pc));
  pc += 4;
  count++;
  goto *_disp_tab[opinst(I)];


  #define DEF(m) _op_##m:
  #include "ops/index.def"
  #undef DEF


  _illegal:
  return -VINST;
}
