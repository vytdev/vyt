/*
 * vyt2 -- A language virtual machine.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VYT2_
#define VYT2_ 1

#include <stdint.h>


#define REG_COUNT    32
#define INST_COUNT  288    /* 32 + 256 */

/* control reg indices */
#define C_STATUS      0    /* NZCV + others */
#define C_PC          1    /* pc */
#define C_CSEG        2    /* code segment */

/* status bits; bits 4-15 are reserved */
#define Nf   0x0001
#define Zf   0x0002
#define Cf   0x0004
#define Vf   0x0008

/* exception values */
#define V_OK          0    /* no error */
#define V_HOST        1    /* host invoked */
#define V_REF         2    /* invalid reference */
#define V_BOUNDS      3    /* access out-of-bounds */
#define V_INST        4    /* illegal instruction */
#define V_DEBUG       5    /* debug */


enum vyt_op {
#define D(m,e,op) V_##m = e * 32 + op,
#include "opcodes.h"
#undef D
__vyt_op_end   /* ANSI C complains about trailing comma */
};


/* vyt2 single-thread execution context. */
struct vyt {
  void    *code;          /* An array of 4-byte instructions. */
  uint64_t code_len;      /* Number of instructions in 'code'. */
  uint64_t cseg;          /* Code segment reference number. */
  uint64_t pc;            /* Program counter. */
  uint64_t status;        /* Program state. */
  uint64_t R[REG_COUNT];  /* General purpose registers. */
};


/* Execute the next instructions. */
signed vyt_exec(struct vyt *V);

/* Describe the given exception number. */
const char *vyt_describe(signed excep_val);

#endif /* VYT2_ */
