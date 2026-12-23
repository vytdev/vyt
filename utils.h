/*
 * utils.h -- Implementation utilities.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#ifndef VYT_UTILS_
#define VYT_UTILS_ 1


#include "vyt.h"
#include "inst.h"

#include <stdint.h>


/* sign-extend a value */
#define sign_extend(v,b,s) (            \
    ((v) ^ ((uint64_t)(s) << ((b)-1)) ) \
         - ((uint64_t)(s) << ((b)-1))   \
  )

/* give all ops and extended ops a unique flat id */
#define get_opval(e, op) ((e) * 32 + (op))
#define extract_opval(I) (e_bit((I)) ? (op_ext((I)) + 32) : op((I)))


/* read 32-bit int, little-endian */
#ifdef VYT_COMPAT
#  define read32le(b) (\
       (uint32_t)(b)[0]        | \
      ((uint32_t)(b)[1] << 8)  | \
      ((uint32_t)(b)[2] << 16) | \
      ((uint32_t)(b)[3] << 24)   \
    )
#else
#  define read32le(b) (*(uint32_t*)(b))     /* this is fast */
#endif

/* TODO: guard these and make sure these would work */


#endif /* VYT_UTILS_ */
