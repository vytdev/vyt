/*
 * vyt2 -- A language virtual machine.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VYT2_
#define VYT2_ 1

#include <stdint.h>

#include "opcodes.h"


#define REG_COUNT 32
#define INST_COUNT 288  /* 32 + 256 */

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


struct vyt {
  void *code;
  uint64_t code_len;
  uint64_t cseg;
  uint64_t pc;
  uint64_t status;
  uint64_t R[REG_COUNT];
};


/* Execute the next instructions. */
signed vyt_exec(struct vyt *V);

/* Get a description of the given exception value. */
const char *vyt_describe(signed excep_val);

#endif /* VYT2_ */
