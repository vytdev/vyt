#include "vyt2.h"


static const char *descriptions[] = {
  [V_OK] =       "no error",
  [V_HOST] =     "host invoked",
  [V_REF] =      "invalid reference",
  [V_BOUNDS] =   "access out-of-bounds",
  [V_INST] =     "illegal instruction",
  [V_DEBUG] =    "debug",
};

static const int count = sizeof(descriptions) /
                  sizeof(descriptions[0]);

const char *vyt_describe(signed excep_val)
{
  if (excep_val < 0)
    excep_val = -excep_val;
  if (count <= excep_val)
    return "unknown";
  return descriptions[excep_val];
}
