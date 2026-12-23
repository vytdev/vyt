/*
 * exec.c -- Main interpreter for vyt.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "vyt.h"
#include "utils.h"


/*
  Accessible names:

    R, status, pc, cseg, code, code_len, e_val, count
                  as defined in doc/exec.txt, and vyt.h.
    I             the current instruction.

  Helpers:

    throw(val)    set e_val = val, then return to host.
    next          dispatch the next instruction.

  Labels; not intended for def codes' use:

    _begin        points at the top of the switch.
    _illegal      catches invalid op codes.
    _end          save vars back to V, then exit.
    _op_name      label for the ops' def code.
 */


signed vyt_exec(struct vyt *V)
{
  /* localize stuff from V to allow the compiler to do
     better optimizations */
  uint64_t *R =         V->R;
  uint64_t status =     V->status;
  uint64_t pc =         V->pc;
  uint64_t cseg =       V->cseg;
  uint8_t *code =       V->code;
  uint64_t code_len =   V->code_len;
  int16_t  e_val =      V->e_val;
  uint64_t count =      V->count;

  register uint32_t I = 0;


  /* set e_val = val, then return to host. */
  #define throw(val) do {   \
      e_val = (val);        \
      goto _end;            \
    } while (0)

#ifdef VYT_COMPAT
  /* use switch */

  #define next goto _begin

  _begin:
  if (pc >= code_len) throw(-V_BOUNDS);
  I = read32le(code + (pc << 2));
  pc++; count++;

  switch (extract_opval(I)) {
    #define DEF(m) case V_##m:
    #include "ops/index.def"
    #undef DEF
    default: throw(-V_INST);
  }

#else
  /* use computed gotos */

  /* build the dispatch table */
  void *_dispatch[INST_COUNT];
  for (int i = 0; i < INST_COUNT; i++)
    _dispatch[i] = &&_illegal;
  #define D(m, e, op) _dispatch[V_##m] = &&_op_##m;
  #include "opcodes.h"
  #undef D

  #define next do {                         \
      if (pc >= code_len) throw(-V_BOUNDS); \
      I = read32le(code + (pc << 2));       \
      pc++; count++;                        \
      goto *_dispatch[extract_opval(I)];    \
    } while (0)

  next;

  #define DEF(m) _op_##m:
  #include "ops/index.def"
  #undef DEF

  _illegal:
  e_val = -V_INST;
  goto _end;

#endif


  _end:
  /* write back local vars to V */
  V->status =     status;
  V->pc =         pc;
  V->cseg =       cseg;
  V->code =       code;
  V->code_len =   code_len;
  V->e_val =      e_val;
  V->count =      count;

  /* signed guarantees a minimum of 16-bits; I just
     don't want the return type name of this func to
     sound soo verbose. */
  return e_val;
}
