/*
 * inst.h -- Macros and constants.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VYT2_INST_
#define VYT2_INST_ 1


#include <stdint.h>

#define MASK_EBIT    ((uint32_t)0x1)
#define MASK_OP      ((uint32_t)0x1F)
#define MASK_OPEXT   ((uint32_t)0xFF)
#define MASK_FUNC3   ((uint32_t)0x7)
#define MASK_REG     ((uint32_t)0x1F)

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

/* decoding macros */
#define e_bit(I)   (((I) >> POS_EBIT ) & MASK_EBIT )
#define op(I)      (((I) >> POS_OP   ) & MASK_OP   )
#define op_ext(I)  (((I) >> POS_OPEXT) & MASK_OPEXT)
#define func3(I)   (((I) >> POS_FUNC3) & MASK_FUNC3)
#define regA(I)    (((I) >> POS_REGA ) & MASK_REG  )
#define regB(I)    (((I) >> POS_REGB ) & MASK_REG  )
#define regC(I)    (((I) >> POS_REGC ) & MASK_REG  )

/* encoding macros */
#define w_ebit(v)  (((v) & MASK_EBIT ) << POS_EBIT )
#define w_op(v)    (((v) & MASK_OP   ) << POS_OP   )
#define w_opext(v) (((v) & MASK_OPEXT) << POS_OPEXT)
#define w_func3(v) (((v) & MASK_FUNC3) << POS_FUNC3)
#define w_regA(v)  (((v) & MASK_REG  ) << POS_REGA )
#define w_regB(v)  (((v) & MASK_REG  ) << POS_REGB )
#define w_regC(v)  (((v) & MASK_REG  ) << POS_REGC )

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

#endif /* VYT2_INST_ */
