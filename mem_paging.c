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
  if (ent->meta != w_meta_state(META_UNMAPPED))
    return NULL;

  ent->ptr = vmem_alloc(M, NULL, size);
  if (!ent->ptr) {
    ent->meta = w_meta_state(META_UNMAPPED);
    return NULL;
  }

  val = w_meta_state(META_MAPPED);
  if (flags & VMAP_EXEC)    val |= META_X;
  if (flags & VMAP_WRITE)   val |= META_W;
  val |= w_meta_end(size - 1);
  val |= w_meta_refnum(0);

  /* make sure ent->ptr is set before ent->meta */
  ent->meta = val;

  return ent;
}



void vmem_punmap(struct vmem *M, uint64_t vpn)
{
  pgent_t *ent = vmem_lookup_page_entry(M, vpn);
  if (!ent)
    return;

  /* only a mapped page can be unmapped */
  if (meta_state(ent->meta) != META_MAPPED)
    return;

  /* if refnum == 0, immediately deallocate */
  if (meta_refnum(ent->meta) == 0) {
    vmem_alloc(M, ent->ptr, 0);
    ent->ptr = NULL;
    ent->meta = w_meta_state(META_UNMAPPED);
  }
}



pgent_t *pg_fetch(struct vmem *M, uint64_t vpn, pgmeta_t *meta_v)
{
  pgent_t *ent = vmem_lookup_page_entry(M, vpn);
  pgmeta_t meta;

  if (!ent)
    return NULL;

  meta = ent->meta;
  if (meta_state(meta) != META_MAPPED)
    return NULL;
  if (meta_refnum(meta) == META_REFNUM_MASK)
    return NULL;
  meta++;

  ent->meta = meta;
  if (meta_v)
    *meta_v = meta;
  return ent;
}



void pg_release(struct vmem *M, pgent_t *ent)
{
  pgmeta_t meta;

  if (!ent)
    return;

  meta = ent->meta;
  if (meta_state(meta) != META_MAPPED)
    return;
  if (meta_refnum(meta) == 0)
    return;
  meta--;

  ent->meta = meta;

  /* this is the last user */
  if (meta_refnum(meta) == 0) {
    vmem_alloc(M, ent->ptr, 0);
    ent->ptr = NULL;
    ent->meta = w_meta_state(META_UNMAPPED);
  }
}
