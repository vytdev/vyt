#include "../vas.h"

DEF_ASM(trap) {
  lex_next(L, T);
  expect(T, T_NUMBER);

  uint64_t val = parse_num(T);

  /* check bounds */
  if (val > ((2<<10)-1)) {
    printf("vas: warning: value too big; only including the first ten\n"
           "     bits: %#"PRIx64"\n\n", val & 0x3FF);
    print_token(T);
  }

  return w_op(0x00) | (val & 0x3FF);
}
