#include "mem.h"
#include <stdatomic.h>


/* TODO: refactor this; this is conplete mess */


pgent_t *vmem_pmap(struct vmem *M, uint64_t vpn, uint64_t size, int flags)
{
  pgent_t *ent;
  pgmeta_t val;

  if (size == 0)
    return NULL;
  if (size > OFFSET_MASK)
    size = OFFSET_MASK + 1;

  /* get page entry */
  ent = vmem_lookup_page_entry(M, vpn);
  if (!ent)
    ent = vmem_create_page_entry(M, vpn);
  if (!ent)
    return NULL;

  /* only an unmapped page can be mapped */
  val = w_meta_state(META_UNMAPPED);

  /* set to mapping */
  if (!atomic_compare_exchange_strong(
        &ent->meta, &val, w_meta_state(META_MAPPING)))
    return NULL;

  ent->ptr = vmem_alloc(M, NULL, size);
  if (!ent->ptr) {
    atomic_store(&ent->meta, w_meta_state(META_UNMAPPED));
    return NULL;
  }

  val = w_meta_state(META_MAPPED);
  if (flags & VMAP_EXEC)    val |= META_X;
  if (flags & VMAP_WRITE)   val |= META_W;
  val |= w_meta_end(size - 1);
  val |= w_meta_refnum(0);

  /* make sure ent->ptr is set before ent->meta */
  atomic_store_explicit(&ent->meta, val, memory_order_release);

  return ent;
}



void vmem_punmap(struct vmem *M, uint64_t vpn)
{
  pgent_t *ent = vmem_lookup_page_entry(M, vpn);
  pgmeta_t old, new;

  if (!ent)
    return;

  /* only a mapped page can be unmapped */
  old = atomic_load(&ent->meta);

  /* set unmapping; prevents new fetchers */
  do {
    if (meta_state(old) != META_MAPPED)
      return;
    new = w_meta_state(META_UNMAPPING) | meta_nostate(old);
  }
  while (!atomic_compare_exchange_weak(&ent->meta, &old, new));

  /* if refnum == 0, immediately deallocate */
  if (meta_refnum(new) == 0) {
    vmem_alloc(M, ent->ptr, 0);
    ent->ptr = NULL;
    atomic_store(&ent->meta, w_meta_state(META_UNMAPPED));
  }
}



pgent_t *pg_fetch(struct vmem *M, uint64_t vpn, pgmeta_t *meta_v)
{
  pgent_t *ent = vmem_lookup_page_entry(M, vpn);
  pgmeta_t old, new;

  if (!ent)
    return NULL;

  old = atomic_load(&ent->meta);

  do {
    if (meta_state(old) != META_MAPPED)
      return NULL;
    if (meta_refnum(old) == META_REFNUM_MASK)
      return NULL;
    new = old + 1;
  }
  while (!atomic_compare_exchange_weak_explicit(
        &ent->meta, &old, new, memory_order_acquire, memory_order_relaxed));

  if (meta_v)
    *meta_v = new;
  return ent;
}



void pg_release(struct vmem *M, pgent_t *ent)
{
  pgmeta_t old, new;

  if (!ent)
    return;

  old = atomic_load(&ent->meta);

  do {
    if (meta_state(old) != META_MAPPED &&
        meta_state(old) != META_UNMAPPING)
      return;
    if (meta_refnum(old) == 0)
      return;
    new = old - 1;
  }
  while (!atomic_compare_exchange_weak(&ent->meta, &old, new));

  /* this is the last user */
  if (meta_state(old) == META_UNMAPPING &&
      meta_refnum(new) == 0){
    vmem_alloc(M, ent->ptr, 0);
    ent->ptr = NULL;
    atomic_store(&ent->meta, w_meta_state(META_UNMAPPED));
  }
}
