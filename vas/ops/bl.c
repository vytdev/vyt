#include "../vas.h"

DEF_ASM(bl) {
  lex_next(L, T);

  int negate = 0;
  if (T->type == T_DASH) {
    negate = 1;
    lex_next(L, T);
  }

  expect(T, T_NUMBER);

  int64_t val = (int64_t)parse_num(T);   /* reinterpret */
  if (negate)
    val = -val;

  /* check bounds */
  if (val > ((2<<25)-1) || val < -(2<<25)) {
    printf("vas: warning: value too big; only including the first 26\n"
           "     bits: %#"PRIx64"\n\n", val & MASK_IMM26);
    print_token(T);
  }

  return w_op(0x01) | (val & MASK_IMM26);
}
