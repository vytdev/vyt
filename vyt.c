/*
 * vyt.c -- Code for vyt's essential functions.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include "vyt.h"


const char *vyt_describe(signed excep_val)
{
  if (excep_val < 0)
    excep_val = -excep_val;
  switch (excep_val) {
    case V_OK:        return "Ok";
    case V_HOST:      return "Host invoked";
    case V_REF:       return "Invalid reference";
    case V_BOUNDS:    return "Access out-of-bounds";
    case V_INST:      return "Illegal instruction";
    case V_DEBUG:     return "Debug";
    default:          return "Unknown";
  }
}
