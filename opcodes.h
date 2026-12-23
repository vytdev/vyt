/*
 * opcodes.h -- Header to auto-generate stuff needing op infos.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

/* This header is only used to auto-generate values automatically.
   Only include this if you really need it. */

#ifndef D
#define D(m,e,op)
#endif


/* D(mnemonic,  e,  op)    -- do not add semicolon/comma */

D(trap,         0,  0x00)
D(bl,           0,  0x01)

D(mask,         1,  0x00)
