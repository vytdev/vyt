/*
 * vyt -- A language virtual machine.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VYT_
#define VYT_ 1

#include <stdint.h>


#define GPR_COUNT    32

/* status bits; bits 4-15 are reserved */
#define Nf      0x0001
#define Zf      0x0002
#define Cf      0x0004
#define Vf      0x0008

/* exception values */
#define V_OK          0    /* Ok */
#define V_HOST        1    /* Host invoked */
#define V_SEGV        2    /* Segmentation fault */
#define V_INST        3    /* Illegal instruction */
#define V_DEBUG       4    /* Debug */


/* address offset and ref width */
#define VYT_OFF_WIDTH 37
#define VYT_REF_WIDTH (64 - VYT_OFF_WIDTH)

#define VYT_OFF_MASK  (((uint64_t)1 << VYT_OFF_WIDTH) - 1)
#define VYT_REF_MASK  (((uint64_t)1 << VYT_REF_WIDTH) - 1)

#define vyt_getoff(v_addr)  ((v_addr) & VYT_OFF_MASK)
#define vyt_getref(v_addr) (((v_addr) >> VYT_OFF_WIDTH) & VYT_REF_MASK)


enum vyt_op {
#define D(m,e,op) V_##m = (e) * 32 + (op),
#include "opcodes.h"
#undef D
vyt_op_end__   /* ANSI C complains about trailing comma */
};


/* vyt single-thread execution context. */
struct vyt {
  uint64_t R[GPR_COUNT];   /* General purpose registers. */
  uint64_t status;         /* Status flags. */
  uint64_t pc;             /* Program counter. */
  uint64_t count;          /* Dispatch count. */

  uint64_t cseg;           /* Loaded code segment reference no. */
  uint64_t code_len;       /* Number of instructions in 'code'. */
  void    *code;           /* Loaded instruction array. */
};



/* for compat-only */
#ifdef VYT_COMPAT
#  define VYT_RESTRICT
#else
#  define VYT_RESTRICT restrict
#endif


/* Execute the next instructions. */
signed vyt_exec(struct vyt *VYT_RESTRICT V);

/* Describe the given exception number. */
const char *vyt_describe(signed e_val);

#endif /* VYT_ */
