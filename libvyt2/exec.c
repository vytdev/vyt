#include "vyt2.h"
#include "inst.h"
#include "utils.h"


/* TODO: handle endianess and fix undefined behavior */

signed vyt_exec(struct vyt *V)
{
  /* localize everything from V */
  void *code =          V->code;
  uint64_t code_len =   V->code_len;
  uint64_t cseg =       V->cseg;
  uint64_t pc =         V->pc;
  uint64_t status =     V->status;
  uint64_t *R =         V->R;

  uint32_t I;
  int16_t excep_num;

  /* build the dispatch table */
  static void *_dispatch[INST_COUNT];
  for (int i = 0; i < INST_COUNT; i++)
    _dispatch[i] = &&_invalid;
  #define D(m, e, op) _dispatch[V_##m] = &&op_##m;
  #include "opcodes.h"
  #undef D

  /* a few flow control macros */
  #define throw(val) do {   \
      excep_num = (val);    \
      goto _exit;           \
    } while (0)
  #define next do {                         \
      if (pc >= code_len) throw(V_BOUNDS);  \
      I = *(uint32_t*)(code + (pc++ << 2)); \
      goto *_dispatch[e_bit(I) ? (op_ext(I) + 32) : op(I)]; \
    } while (0)

  next;

  /* include the actual instructions */
  #define DEF(m) op_##m:
  #include "ops/_index.vdef"
  #undef DEF

  _invalid:
  excep_num = V_INST;
  _exit:
  V->code =       code;
  V->code_len =   code_len;
  V->cseg =       cseg;
  V->pc =         pc;
  V->status =     status;
  return excep_num;
}
