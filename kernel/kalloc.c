// Physical memory allocator, for user processes,
// kernel stacks, page-table pages,
// and pipe buffers. Allocates whole 4096-byte pages.

#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "riscv.h"
#include "defs.h"

#define PA2HASH(pa) (((uint64)pa-KERNBASE)>>PGSHIFT)

void freerange(void *pa_start, void *pa_end);

extern char end[]; // first address after kernel.
                   // defined by kernel.ld.

struct {
	struct spinlock lock;
  uint8 pagecnt[((PHYSTOP-KERNBASE)>>PGSHIFT)+10];
} pageref;

struct run {
  struct run *next;
};

struct {
  struct spinlock lock;
  struct run *freelist;
} kmem;

void
kinit()
{
  initlock(&kmem.lock, "kmem");
	initlock(&pageref.lock,"pageref");
  freerange(end, (void*)PHYSTOP);
}

void
freerange(void *pa_start, void *pa_end)
{
  char *p;
  p = (char*)PGROUNDUP((uint64)pa_start);
  for(; p + PGSIZE <= (char*)pa_end; p += PGSIZE){
		pageref.pagecnt[PA2HASH(p)] = 1;
    kfree(p);
	}
}

// Free the page of physical memory pointed at by pa,
// which normally should have been returned by a
// call to kalloc().  (The exception is when
// initializing the allocator; see kinit above.)
void
kfree(void *pa)
{

  if(((uint64)pa % PGSIZE) != 0 || (char*)pa < end || (uint64)pa >= PHYSTOP)
    panic("kfree");

	if(kdecref(pa) == -1)
		panic("kfree a freeed mem");
  
}

// Allocate one 4096-byte page of physical memory.
// Returns a pointer that the kernel can use.
// Returns 0 if the memory cannot be allocated.
void *
kalloc(void)
{
  struct run *r;

  acquire(&kmem.lock);
  r = kmem.freelist;
  if(r)
    kmem.freelist = r->next;
  release(&kmem.lock);

  if(r){
    memset((char*)r, 5, PGSIZE); // fill with junk
		acquire(&pageref.lock);
		pageref.pagecnt[PA2HASH(r)] = 1;
		release(&pageref.lock);
	}
  return (void*)r;
}

// Increment a page's ref
int
kincref(void *pa)
{
	uint64 idx = PA2HASH(PGROUNDDOWN((uint64)pa));
	int re = 0;
	acquire(&pageref.lock);
	if(pageref.pagecnt[idx] == 255){
		re = -1;
	}else{
		pageref.pagecnt[idx]++;
	}
	release(&pageref.lock);
	return re;
}
//Decrement a page's ref
int
kdecref(void *pa)
{
	uint64 idx = PA2HASH(PGROUNDDOWN((uint64)pa));
	int re = 0;
  struct run *r;
	acquire(&pageref.lock);
	if(pageref.pagecnt[idx] == 0){
		re = -1;
	} else if(pageref.pagecnt[idx] == 1){
		//TODO:maybe deadlock with kmem.lock?
	  // Fill with junk to catch dangling refs.
    memset(pa, 1, PGSIZE);

    r = (struct run*)pa;

    acquire(&kmem.lock);
    r->next = kmem.freelist;
    kmem.freelist = r;
    release(&kmem.lock);
	} else{
		pageref.pagecnt[idx]--;
	}
	release(&pageref.lock);
	return re;
}
