#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "vas.h"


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

  /* generate the mnemonic checks from opcodes.h */
  #define D(m,e,o) \
    if (strncmp(T.src, #m, T.len) == 0) { \
      buf32[i++] = opass_##m (L, &T); \
      goto line_end; \
    }
  #include "../libvyt2/opcodes.h"
  #undef D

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
