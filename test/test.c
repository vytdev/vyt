#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../vyt.h"
#include "../mem.h"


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
  size_t len = (size_t)ftell(fp);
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


  struct timespec ts_start, ts_end;
  clock_gettime(CLOCK_MONOTONIC, &ts_start);


  struct vmem M = {0};
  struct vyt V = {0};
  V.M = &M;

  /* allocate part */
  pgent_t *ent = vmem_pmap(&M, 0x1, len, VMAP_EXEC);
  if (!ent) {
    fprintf(stderr, "vmem_pmap: failed\n");
    return 1;
  }
  memcpy(ent->ptr, code, len);


  V.pc = 0x20000;
  signed val = vyt_exec(&V);


  /* deallocate M */
  vmem_deallocate(&M);


  clock_gettime(CLOCK_MONOTONIC, &ts_end);
  intmax_t elapsed_sec = ts_end.tv_sec - ts_start.tv_sec;
  long elapsed_nsec = ts_end.tv_nsec - ts_start.tv_nsec;
  int64_t elapsed = elapsed_sec * 1000000000 + elapsed_nsec;

  double avg_ns = (double)elapsed / (double)V.count;
  double mips = 1e3 / avg_ns;

  printf("time benchmark\n");
  printf("  elapsed  %jd.%09ld secs\n", elapsed_sec, elapsed_nsec);
  printf("  count    %"PRIu64"\n", V.count);
  printf("  avg tpi  %.6lf ns/inst\n", avg_ns);
  printf("  rate     %.5lf MIPS\n", mips);

  print_stats(&V, val);
  return 0;
}


void print_stats(struct vyt *V, signed val)
{
  printf("vm ended [%d]: %s\n", val, vyt_describe(val));

  for (int i = 0; i < VYT_GPRCOUNT; i++)
    printf("  r%-7d %016"PRIx64"  % "PRId64"\n",
        i, V->R[i], V->R[i]);

  printf("  status   %016"PRIx64"  ", V->status);
  if (V->status & Nf) printf(" N");
  if (V->status & Zf) printf(" Z");
  if (V->status & Cf) printf(" C");
  if (V->status & Vf) printf(" V");
  if (!V->status) printf(" [N/A]");
  fputc('\n', stdout);

  #define print(name) \
    (printf("  %-8s %016"PRIx64"  % "PRId64"\n", \
           #name, V->name, V->name))
  print(pc);
  print(count);
}
