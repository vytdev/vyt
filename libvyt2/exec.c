/*
 * exec.c -- Main interpreter for vyt2.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "vyt2.h"
#include "utils.h"


signed vyt_exec(struct vyt *V)
{
  /* localize stuff from V to allow the compiler to place
     them into cpu registers */
  uint8_t *code =       V->code;
  uint64_t code_len =   V->code_len;
  uint64_t cseg =       V->cseg;
  uint64_t pc =         V->pc;
  uint64_t status =     V->status;
  uint64_t *R =         V->R;

  uint32_t I;
  signed excep_num;

#ifdef ANSIC

  #define throw(val) do {   \
      excep_num = (val);    \
      goto _exit;           \
    } while (0)
  #define next goto _begin

  _begin:
  if (pc >= code_len) throw(-V_BOUNDS);
  I = read32le(code + (pc << 2));
  pc++;

  switch (extract_opval(I)) {
    #define DEF(m) case V_##m:
    #include "ops/_index.vdef"
    #undef DEF
    default: goto _invalid;
  }

#else
  /* use computed gotos */

  /* build the dispatch table */
  void *_dispatch[INST_COUNT];
  for (int i = 0; i < INST_COUNT; i++)
    _dispatch[i] = &&_invalid;
  #define D(m, e, op) _dispatch[V_##m] = &&op_##m;
  #include "opcodes.h"
  #undef D

  /* a few flow control macros */
  #define throw(val) do {   \
      excep_num = (val);    \
      goto _exit;           \
    } while (0)
  #define next do {                         \
      if (pc >= code_len) throw(-V_BOUNDS); \
      I = read32le(code + (pc << 2));       \
      pc++;                                 \
      goto *_dispatch[extract_opval(I)];    \
    } while (0)

  next;

  /* the op steps */
  #define DEF(m) op_##m:
  #include "ops/_index.vdef"
  #undef DEF

#endif

  _invalid:
  excep_num = -V_INST;
  _exit:
  V->code =       code;
  V->code_len =   code_len;
  V->cseg =       cseg;
  V->pc =         pc;
  V->status =     status;
  return excep_num;
}
