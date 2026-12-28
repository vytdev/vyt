#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../mem.h"


typedef struct timespec vtimer_t;

void start_timer(vtimer_t *timer);
void end_timer(vtimer_t *timer, char *name, uint64_t ops);




int main(int argc, char **argv)
{
  uint64_t ops = 131072;
  struct vmem M = {0};
  uint64_t sparse_mul = 1;
  vtimer_t T;


  if (argc > 1)
    sparse_mul = strtoull(argv[1], NULL, 0);

  start_timer(&T);
  for (uint64_t i = 0; i < ops; i++)
    vmem_create_page_entry(&M, i * sparse_mul);
  end_timer(&T, "vmem_create_page_entry", ops);


  start_timer(&T);
  for (uint64_t i = 0; i < ops; i++)
    vmem_lookup_page_entry(&M, i * sparse_mul);
  end_timer(&T, "vmem_lookup_page_entry", ops);


  start_timer(&T);
  for (uint64_t i = 0; i < ops; i++)
    vmem_pmap(&M, i * sparse_mul, 1, 0);
  end_timer(&T, "vmem_pmap", ops);


  pgmeta_t meta;
  pgent_t *buf[ops];

  start_timer(&T);
  for (uint64_t i = 0; i < ops; i++)
    buf[i] = pg_fetch(&M, i * sparse_mul, &meta);
  end_timer(&T, "pg_fetch", ops);


  start_timer(&T);
  for (uint64_t i = 0; i < ops; i++)
    pg_release(&M, buf[i]);
  end_timer(&T, "pg_release", ops);


  start_timer(&T);
  for (uint64_t i = 0; i < ops; i++)
    vmem_punmap(&M, i * sparse_mul);
  end_timer(&T, "vmem_punmap", ops);


  start_timer(&T);
  vmem_deallocate(&M);
  end_timer(&T, "vmem_deallocate", M.alloc_count);

  return 0;
}





void start_timer(vtimer_t *timer)
{
  clock_gettime(CLOCK_MONOTONIC, timer);
}



void end_timer(vtimer_t *timer, char *name, uint64_t ops)
{
  struct timespec ts_end;

  clock_gettime(CLOCK_MONOTONIC, &ts_end);
  uint64_t elapsed_sec = (uint64_t)(ts_end.tv_sec - timer->tv_sec);
  uint64_t elapsed_nsec = (uint64_t)(ts_end.tv_nsec - timer->tv_nsec);
  uint64_t elapsed = elapsed_sec * 1000000000 + elapsed_nsec;

  double avg_ns = (double)elapsed / (double)ops;
  double mips = 1e3 / avg_ns;

  printf("benchmark for: %s\n", name);
  printf("  elapsed  %"PRIu64".%09"PRIu64" secs\n",
        elapsed_sec, elapsed_nsec);
  printf("  count    %"PRIu64"\n", ops);
  printf("  avg      %.6lf ns/op\n", avg_ns);
  printf("  rate     %.5lf M op/s\n", mips);
}
