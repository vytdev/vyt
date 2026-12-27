/*
 * vyt -- A language virtual machine.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VYT_
#define VYT_ 1

#include <stdint.h>


/* restrict */
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
# define VYT_RESTRICT restrict
#elif defined(__GNUC__) || defined(__clang__)
# define VYT_RESTRICT __restrict__
#elif defined(_MSC_VER)
# define VYT_RESTRICT __restrict
#else
# define VYT_RESTRICT
#endif


#define MASK_EBIT    ((uint32_t)0x1)
#define MASK_OP      ((uint32_t)0x1F)
#define MASK_OPEXT   ((uint32_t)0xFF)
#define MASK_FUNC3   ((uint32_t)0x7)
#define MASK_REG     ((uint32_t)0x1F)

#define MASK_IMM3    ((uint32_t)0x7)
#define MASK_IMM8    ((uint32_t)0xFF)
#define MASK_IMM13   ((uint32_t)0x1FFF)
#define MASK_IMM18   ((uint32_t)0x3FFFF)
#define MASK_IMM23   ((uint32_t)0x7FFFFF)
#define MASK_IMM26   ((uint32_t)0x3FFFFFF)

#define POS_EBIT     31
#define POS_OP       26
#define POS_OPEXT    23
#define POS_FUNC3    23
#define POS_REGA     18
#define POS_REGB     13
#define POS_REGC     8
#define POS_REGD     3

/* decoding macros */
#define e_bit(I)   (((I) >> POS_EBIT ) & MASK_EBIT )
#define op(I)      (((I) >> POS_OP   ) & MASK_OP   )
#define op_ext(I)  (((I) >> POS_OPEXT) & MASK_OPEXT)
#define func3(I)   (((I) >> POS_FUNC3) & MASK_FUNC3)
#define regA(I)    (((I) >> POS_REGA ) & MASK_REG  )
#define regB(I)    (((I) >> POS_REGB ) & MASK_REG  )
#define regC(I)    (((I) >> POS_REGC ) & MASK_REG  )
#define regD(I)    (((I) >> POS_REGD ) & MASK_REG  )

/* encoding macros */
#define w_op(v)    (((v) & MASK_OP   ) << POS_OP   )
#define w_opext(v) ((((v) & MASK_OPEXT) << POS_OPEXT) | (1 << POS_EBIT))
#define w_func3(v) (((v) & MASK_FUNC3) << POS_FUNC3)
#define w_regA(v)  (((v) & MASK_REG  ) << POS_REGA )
#define w_regB(v)  (((v) & MASK_REG  ) << POS_REGB )
#define w_regC(v)  (((v) & MASK_REG  ) << POS_REGC )
#define w_regD(v)  (((v) & MASK_REG  ) << POS_REGD )


/* status bits */
#define Nf      0x0001     /* negative */
#define Zf      0x0002     /* zero */
#define Cf      0x0004     /* signed */
#define Vf      0x0008     /* overflow */

/* exception values */
#define VOK           0    /* Ok */
#define VHOST         1    /* Host invoked */
#define VPAGEF        2    /* Page fault */
#define VINST         3    /* Illegal instruction */
#define VDEBUG        4    /* Debug */


/* address offset and pagenum width */
#define OFFSET_WIDTH   17  /* offset width */
#define PAGENUM_WIDTH  47  /* 64-17=47; page number width */

#define OFFSET_MASK   (((uint64_t)1 << OFFSET_WIDTH)  - 1)
#define PAGENUM_MASK  (((uint64_t)1 << PAGENUM_WIDTH) - 1)

#define getoff(v_addr)   ((v_addr) & OFFSET_MASK)
#define getpage(v_addr) (((v_addr) >> OFFSET_WIDTH) & PAGENUM_MASK)


#define VYT_INSTCOUNT    288   /* 32 (normal) + 256 (extended) */
#define VYT_GPRCOUNT     32    /* 32 general purpose registers */

/* identify all ops from both normal and extended formats uniquely */
#define opval(e,op)  ((e) * 32 + (op))
#define opinst(I)  (e_bit(I) ? op_ext(I) + 32 : op(I))


/* opcodes */
typedef enum {          /* use 'O_mnemonic'; i.e., 'O_trap' */
#define D(m,e,op) O_##m = opval((e), (op)),
#include "opcodes.h"
#undef D
opcode_end__   /* ANSI C complains about trailing comma */
} opcode_t;

/* vyt single-thread execution context. */
struct vyt {
  uint64_t R[VYT_GPRCOUNT];   /* general purpose registers */
  uint64_t status;      /* status flags */
  uint64_t pc;          /* program counter */
  uint64_t count;       /* dispatch counter */

  uint64_t cpage;       /* current code page number */
  uint64_t code_len;    /* current code array length */
  uint8_t *code;        /* current code array */
};


/* Describe the given exception number. */
const char *vyt_describe(signed e_val);

/* Execute the next instructions. */
signed vyt_exec(struct vyt *VYT_RESTRICT V);

#endif /* VYT_ */
