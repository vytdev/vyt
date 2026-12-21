#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "vas.h"


static void expect(token_t *T, ttype_t expect)
{
  if (T->type != expect) {
    printf("vas: syntax error\n\n");
    print_token(T);
    exit(1);
  }
}


#define DEF(name) static uint32_t do_##name (lexer_t *L, token_t *T)


DEF(trap) {
  return 0;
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
  expect(&T, T_OP);

  #define opcase(name) \
    if (strncmp(T.src, #name, T.len) == 0) { \
      buf32[i++] = do_##name (L, &T); \
      goto curr; \
    }

  opcase(trap);

  /* TODO: must end with LF; support operands */

  /* unknown mnemonic */
  printf("vas: unknown mnemonic: ");
  fwrite(T.src, 1, T.len, stdout);
  printf("\n\n");
  print_token(&T);
  exit(1);
}
