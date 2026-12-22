#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "vas.h"


int main(int argc, char **argv)
{
  if (argc < 3) {
    fprintf(stderr, "usage: %s <source> <bin>\n", argv[0]);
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

  fclose(fp);



  fp = fopen(argv[2], "wb");
  if (!fp) {
    perror("fopen");
    return 1;
  }


  #define BUFFSIZE 4096
  char buf[BUFFSIZE];

  lexer_t L;
  lex_init(&L, src, len);

  int size, total_size = 0;
  while ((size = codegen(&L, buf, BUFFSIZE)) != 0) {
    if (fwrite(buf, 1, size, fp) != size) {
      perror("fwrite");
      return 1;
    }
    total_size += size;
  }

  printf("generated %u bytes (%s)\n", total_size, argv[2]);
  return 0;
}
