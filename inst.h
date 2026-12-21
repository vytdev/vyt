/*
 * inst.h -- Instruction encoding/decoding helpers.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VYT2_INST_
#define VYT2_INST_ 1


#include <stdint.h>

#define MASK_EBIT    ((uint32_t)0x1)
#define MASK_OP      ((uint32_t)0x1F)
#define MASK_FUNC3   ((uint32_t)0x7)
#define MASK_REG     ((uint32_t)0x1F)

#define MASK_IMM8    ((uint32_t)0xFF)
#define MASK_IMM13   ((uint32_t)0x1FFF)
#define MASK_IMM18   ((uint32_t)0x3FFFF)
#define MASK_IMM23   ((uint32_t)0x7FFFFF)
#define MASK_IMM26   ((uint32_t)0x3FFFFFF)

#define POS_EBIT     31
#define POS_OP       26
#define POS_FUNC3    23
#define POS_REGA     18
#define POS_REGB     13
#define POS_REGC     8

/* decoding macros */

#define e_bit(I)   (((I) >> POS_EBIT ) & MASK_EBIT )
#define op(I)      (((I) >> POS_OP   ) & MASK_OP   )
#define func3(I)   (((I) >> POS_FUNC3) & MASK_FUNC3)
#define regA(I)    (((I) >> POS_REGA ) & MASK_REG  )
#define regB(I)    (((I) >> POS_REGB ) & MASK_REG  )
#define regC(I)    (((I) >> POS_REGC ) & MASK_REG  )

/* encoding macros */

#define w_ebit(v)  (((v) & MASK_EBIT ) << POS_EBIT )
#define w_op(v)    (((v) & MASK_OP   ) << POS_OP   )
#define w_func3(v) (((v) & MASK_FUNC3) << POS_FUNC3)
#define w_regA(v)  (((v) & MASK_REG  ) << POS_REGA )
#define w_regB(v)  (((v) & MASK_REG  ) << POS_REGB )
#define w_regC(v)  (((v) & MASK_REG  ) << POS_REGC )

/* both decoding and encoding */

#define imm8(I)    ((I) & MASK_IMM8 )
#define imm13(I)   ((I) & MASK_IMM13)
#define imm18(I)   ((I) & MASK_IMM18)
#define imm23(I)   ((I) & MASK_IMM23)
#define imm26(I)   ((I) & MASK_IMM26)

#endif /* VYT2_INST_ */
