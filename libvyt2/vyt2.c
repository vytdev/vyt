/*
 * vyt2.c -- Code for vyt2's essential functions.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "vyt2.h"


const char *vyt_describe(signed excep_val)
{
  if (excep_val < 0)
    excep_val = -excep_val;
  switch (excep_val) {
    case V_OK:        return "no error";
    case V_HOST:      return "host invoked";
    case V_REF:       return "invalid reference";
    case V_BOUNDS:    return "access out-of-bounds";
    case V_INST:      return "illegal instruction";
    case V_DEBUG:     return "debug";
    default:          return "unknown";
  }
}
