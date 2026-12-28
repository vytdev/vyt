/*
 * mem.h -- vyt memory management unit.
 *
 * Copyright (C) 2026 Vincent Yanzee J. Tan
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

/* The implementation uses 4 levels of page directory (PD4 to PD1)
   ending with a page table (PT0) to sparsely represent all 47 bits of
   virtual page number (vpn). */

#ifndef VYT_MEM_
#define VYT_MEM_ 1

#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>


/* address offset and pagenum width */
#define OFFSET_WIDTH   17  /* offset width */
#define PAGENUM_WIDTH  47  /* 64-17=47; page number width */

#define OFFSET_MASK   (((uint64_t)1 << OFFSET_WIDTH)  - 1)
#define PAGENUM_MASK  (((uint64_t)1 << PAGENUM_WIDTH) - 1)

#define getoff(v_addr)   ((v_addr) & OFFSET_MASK)
#define getpage(v_addr) (((v_addr) >> OFFSET_WIDTH) & PAGENUM_MASK)


/* vyt memory struct */
struct vmem {
  void    *topdir;        /* PD4 */
  uint64_t alloc_count;
  uint64_t curr_size;
  uint64_t curr_pages;
};

/* Allocate (or reallocate 'old') memory of 'size'. */
void *vmem_alloc(struct vmem *M, void *old, size_t size);

/* Deallocate the given vmem. */
void vmem_deallocate(struct vmem *M);



/* ============================================================ *
 *                    PAGE TABLE MANAGEMET                      *
 * ============================================================ */

typedef void            *pgdir_t;   /* page directory/table */
typedef struct pageentry pgent_t;   /* page entry */

typedef uint64_t pgmeta_t; /* page metdata */

struct pageentry {
  void *ptr;
  _Atomic(pgmeta_t) meta;
};


#define val_PD4(vpn) (((vpn) >> 36) & 0x7FF)  /* top 11 bits */
#define val_PD3(vpn) (((vpn) >> 27) & 0x1FF)
#define val_PD2(vpn) (((vpn) >> 18) & 0x1FF)
#define val_PD1(vpn) (((vpn) >>  9) & 0x1FF)
#define val_PT0(vpn) (((vpn)      ) & 0x1FF)  /* low 9 bits */

#define pg_dir(d,i) (((pgdir_t*)(d)) + (i))  /* ptr to pgdir_t at index i */
#define pg_ent(d,i) (((pgent_t*)(d)) + (i))  /* ptr to pgent_t at index i */


/* Try get page given the vpn. Returns NULL if a directory. */
pgent_t *vmem_lookup_page_entry(struct vmem *M, uint64_t vpn);

/* Get a page entry. Sets up directories and table if necessary. */
pgent_t *vmem_create_page_entry(struct vmem *M, uint64_t vpn);



/* ============================================================ *
 *                     VM-FACING FUNCTIONS                      *
 * ============================================================ */


/* pageentry->meta layout:
 
   63     54 53            37 36                                 0
  |---------|----------------|------------------------------------|
   SSXW            end                       refnum
 */

#define META_REFNUM_MASK    UINT64_C(0x1FFFFFFFFF)

#define meta_state(m)       (((m) >> 62) & 3)
#define meta_end(m)         (((m) >> 37) & OFFSET_MASK)
#define meta_refnum(m)      ((m) & META_REFNUM_MASK)

#define w_meta_state(v)     (((uint64_t)(v) & 3          ) << 62)
#define w_meta_end(v)       (((uint64_t)(v) & OFFSET_MASK) << 37)
#define w_meta_refnum(v)    (meta_refnum(v))

#define meta_nostate(m)     ((m) & ~(UINT64_C(3) << 62))

#define META_X  (UINT64_C(1) << 61)   /* execute bit */
#define META_W  (UINT64_C(1) << 60)   /* write bit */

/* page states */
#define META_UNMAPPED   0   /* page is not mapped */
#define META_MAPPING    1   /* pending map */
#define META_MAPPED     2   /* page is mapped */
#define META_UNMAPPING  3   /* pending unmap */


/* vmem_map() flags */
#define VMAP_EXEC    0x0001   /* allow execution of instructions */
#define VMAP_WRITE   0x0002   /* make the page writable */

/* Maps a single page. */
pgent_t *vmem_pmap(struct vmem *M, uint64_t vpn, uint64_t size, int flags);

/* Unmaps a single page. */
void vmem_punmap(struct vmem *M, uint64_t vpn);

/* Fetches a page, prevents immediate freeing of ptr. */
pgent_t *pg_fetch(struct vmem *M, uint64_t vpn, pgmeta_t *meta_v);

/* Releases a fetch. */
void pg_release(struct vmem *M, pgent_t *ent);

#endif /* VYT_MEM_ */
