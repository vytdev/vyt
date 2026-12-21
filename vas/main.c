#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "parse.h"


int main(int argc, char **argv)
{
  if (argc < 2) {
    fprintf(stderr, "usage: %s <source>\n", argv[0]);
    return 1;
  }

  FILE *fp = fopen(argv[1], "rb");
  if (!fp) {
    perror("fopen");
    return 1;
  }

  fseek(fp, 0, SEEK_END);
  size_t len = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  char *src = (char *)malloc(len);
  if (!src) {
    perror("malloc");
    return 1;
  }

  if (fread(src, 1, len, fp) != len) {
    perror("fread");
    return 1;
  }

  lexer_t L;
  token_t T;
  T.type = T_INV;
  lex_init(&L, src, len);

  while (T.type != T_EOF) {
    lex_next(&L, &T);
    print_token(&L, &T);
  }
}
