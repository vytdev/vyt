/*
 * utils.h -- Implementation utilities.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VYT2_UTILS_
#define VYT2_UTILS_ 1


#include <stdint.h>

/* sign-extend a value */
#define sign_extend(v,b,s) (            \
    ((v) ^ ((uint64_t)(s) << ((b)-1)) ) \
         - ((uint64_t)(s) << ((b)-1))   \
  )

#endif /* VYT2_UTILS_ */
