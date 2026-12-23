#include <inttypes.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../vyt.h"


void print_stats(struct vyt *V, signed val);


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
  memset(&V, 0, sizeof(V));
  V.code = code;
  V.code_len = len >> 2;
  V.cseg = 1;

  signed val = vyt_exec(&V);

  print_stats(&V, val);
  return 0;
}


void print_stats(struct vyt *V, signed val)
{
  printf("vm ended [%d]: %s\n", val, vyt_describe(val));

  for (int i = 0; i < REG_COUNT; i++)
    printf("  r%-4d    %016"PRIx64"  % "PRId64"\n",
        i, V->R[i], V->R[i]);

  printf("  status   %016"PRIx64"  ", V->status);
  if (V->status & Nf) printf(" N");
  if (V->status & Zf) printf(" Z");
  if (V->status & Cf) printf(" C");
  if (V->status & Vf) printf(" V");
  if (!V->status) printf(" [N/A]");
  fputc('\n', stdout);
  printf("  pc       %016"PRIx64"  % "PRId64"\n", V->pc,    V->pc);
  printf("  cseg     %016"PRIx64"  % "PRId64"\n", V->cseg,  V->cseg);
  printf("  e_val                %04"PRIx16"  % "PRId16"\n",
                                                  V->e_val, V->e_val);
  printf("  count    %016"PRIx64"  % "PRId64"\n", V->count, V->count);
}
