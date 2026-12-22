#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "vas.h"


static void expect(token_t *T, ttype_t expect)
{
  if (T->type != expect) {
    printf("vas: expected '%s', got '%s'\n\n",
        ttype_name[expect], ttype_name[T->type]);
    print_token(T);
    exit(1);
  }
}


#define DEF(name) static uint32_t do_##name (lexer_t *L, token_t *T)


DEF(trap) {
  lex_next(L, T);
  expect(T, T_NUMBER);

  uint64_t val = parse_num(T);

  /* check bounds */
  if (val > ((2<<10)-1)) {
    printf("vas: warning: value too big; only including the first ten\n"
           "     bits: %#"PRIx64"\n\n", val & 0x3FF);
    print_token(T);
  }

  return val & 0x3FF;
}



int codegen(lexer_t *L, void *buf, int size)
{
  token_t T;
  int i = 0, max = size / 4;
  uint32_t *buf32 = buf;   /* TODO: fix this */

  curr:
  if (i >= max)
    return i * 4;
  lex_next(L, &T);
  if (T.type == T_EOF)
    return i * 4;
  if (T.type == T_LINE)    /* skip empty lines */
    goto curr;
  expect(&T, T_OP);

  #define opcase(name) \
    if (strncmp(T.src, #name, T.len) == 0) { \
      buf32[i++] = do_##name (L, &T); \
      goto line_end; \
    }

  opcase(trap);

  /* unknown mnemonic */
  printf("vas: unknown mnemonic: ");
  fwrite(T.src, 1, T.len, stdout);
  printf("\n\n");
  print_token(&T);
  exit(1);

  /* stuff must end with a line feed */
  line_end:
  lex_next(L, &T);
  expect(&T, T_LINE);
  goto curr;
}
