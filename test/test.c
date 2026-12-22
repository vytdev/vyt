#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../libvyt2/vyt2.h"


int main(int argc, char **argv)
{
  if (argc < 2) {
    fprintf(stderr, "usage: %s BINFILE\n", argv[0]);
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

  len -= len % 4;
  void *code = malloc(len);
  if (!code) {
    perror("malloc");
    return 1;
  }

  if (fread(code, 1, len, fp) != len) {
    perror("fread");
    return 1;
  }

  fclose(fp);



  struct vyt V;
  V.code = code;
  V.code_len = len >> 2;
  V.cseg = 1;
  V.pc = 0;
  V.status = 0;
  memset(V.R, 0, sizeof(uint64_t) * 32);

  signed val = vyt_exec(&V);

  printf("vyt2 ended [%d]: %s\n", val, vyt_describe(val));
  printf("  cseg      %#"PRIx64"\n", V.cseg);
  printf("  pc        %#"PRIx64"\n", V.pc);
  printf("  status    %#"PRIx64"\n", V.status);

  for (int i = 0; i < REG_COUNT; i++)
    printf("  r%-2d   %#16"PRIx64"    %"PRId64"\n",
        i, V.R[i], V.R[i]);

  return 1;
}
