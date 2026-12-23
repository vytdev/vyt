/*
 * vyt -- A language virtual machine.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VYT_
#define VYT_ 1

#include <stdint.h>


#define REG_COUNT    32
#define INST_COUNT  288    /* 32 + 256 */

/* control reg indices */
#define C_STATUS     32    /* status */
#define C_PC         33    /* pc */
#define C_CSEG       34    /* cseg,code,code_len */
#define C_E_VAL      35    /* e_val */
#define C_COUNT      36    /* count */

/* status bits; bits 4-15 are reserved */
#define Nf      0x0001
#define Zf      0x0002
#define Cf      0x0004
#define Vf      0x0008

/* exception values */
#define V_OK          0    /* Ok */
#define V_HOST        1    /* Host invoked */
#define V_REF         2    /* Invalid reference */
#define V_BOUNDS      3    /* Access out-of-bounds */
#define V_INST        4    /* Illegal instruction */
#define V_DEBUG       5    /* Debug */


enum vyt_op {
#define D(m,e,op) V_##m = e * 32 + op,
#include "opcodes.h"
#undef D
__vyt_op_end   /* ANSI C complains about trailing comma */
};


/* vyt single-thread execution context. */
struct vyt {
  uint64_t R[REG_COUNT];   /* General purpose registers. */
  uint64_t status;         /* Status flags. */
  uint64_t pc;             /* Program counter. */
  uint64_t cseg;           /* Code segment reference number. */
  void    *code;           /* Instruction array. */
  uint64_t code_len;       /* Number of instructions in 'code'. */
  int16_t  e_val;          /* Exception number. */
  uint64_t count;          /* Dispatch count. */
};


/* Execute the next instructions. */
signed vyt_exec(struct vyt *V);

/* Describe the given exception number. */
const char *vyt_describe(signed excep_val);

#endif /* VYT_ */
