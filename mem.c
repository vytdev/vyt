#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
#include "mem.h"


/* TODO: actually make this correct */


void *vmem_alloc(struct vmem *M, void *old, size_t size)
{
  if (size == 0) {
    if (old != NULL)
      free(old);
    return NULL;
  }

  /* C17 says that the returned ptr of malloc must be aligned to
     the *fundamental alignment requirement*, which is essential
     for our page directories. */
  if (old == NULL) {
    M->alloc_count++;
    return malloc(size);
  }

  return realloc(old, size);
}



/* recursive helper for vmem_deallocate */
static void vmem_deallocate_helper(struct vmem *M, void *ptr, int lvl)
{
  if (!ptr)
    return;

  /* deallocate pgent_t* */
  if (lvl == 0) {
    pgent_t *tab = ptr;
    for (int i = 0; i < (2<<9); i++)
      vmem_alloc(M, tab[i].ptr, 0);
  }

  /* deallocate pgdir_t* */
  else {
    int size = lvl == 4 ? (2<<11) : (2<<9);
    pgdir_t *dir = (pgdir_t*)ptr;
    for (int i = 0; i < size; i++)
      vmem_deallocate_helper(M, dir[i], lvl - 1);
  }

  vmem_alloc(M, ptr, 0);
}



void vmem_deallocate(struct vmem *M)
{
  vmem_deallocate_helper(M, M->topdir, 4);
}



pgent_t *vmem_lookup_page_entry(struct vmem *M, uint64_t vpn)
{
  void *lvl;
  pgent_t *ent;

  /* Note:

     I am relying on the fact that modern CPUs (such as x86-64 and
     AArch64) guarantees no torn reads (partial reads that contain
     both old and new data) if the data is properly aligned.

     This way we can avoid atomics completely. */

  lvl =  M->topdir;                   /* PD4 */
  if (!lvl) return NULL;
  lvl = *pg_dir(lvl, val_PD4(vpn));   /* PD3 */
  if (!lvl) return NULL;
  lvl = *pg_dir(lvl, val_PD3(vpn));   /* PD2 */
  if (!lvl) return NULL;
  lvl = *pg_dir(lvl, val_PD2(vpn));   /* PD1 */
  if (!lvl) return NULL;
  lvl = *pg_dir(lvl, val_PD1(vpn));   /* PT0 */
  if (!lvl) return NULL;
  ent =  pg_ent(lvl, val_PT0(vpn));   /* entry ptr */

  return ent;
}



pgent_t *vmem_create_page_entry(struct vmem *M, uint64_t vpn)
{
  void *lvl;
  pgdir_t *curr;

  /* TODO: acquire directory write lock */

#define get_dir(dir, size) do {       \
    curr = (dir);                     \
    if (*curr == NULL) {              \
      lvl = vmem_alloc(M, NULL, (size)); \
      if (!lvl) {                     \
        /* TODO: release lock */      \
        return NULL;                  \
      }                               \
      memset(lvl, 0, (size));         \
      *curr = lvl;                    \
    }                                 \
    else                              \
      lvl = *curr;                    \
  } while (0)

  get_dir(&M->topdir,                (2<<11) * sizeof(pgdir_t)); /* PD4 */
  get_dir(pg_dir(lvl, val_PD4(vpn)), (2<<9)  * sizeof(pgdir_t)); /* PD3 */
  get_dir(pg_dir(lvl, val_PD3(vpn)), (2<<9)  * sizeof(pgdir_t)); /* PD2 */
  get_dir(pg_dir(lvl, val_PD2(vpn)), (2<<9)  * sizeof(pgdir_t)); /* PD1 */
  get_dir(pg_dir(lvl, val_PD1(vpn)), (2<<9)  * sizeof(pgent_t)); /* PT0 */

#undef get_dir

  /* TODO: release lock */
  return pg_ent(lvl, val_PT0(vpn));   /* entry ptr */
}
