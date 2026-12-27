// build: /O2
// Register availability lists and their per-block starting cursors.
#include "context.h"
extern "C" void *__cdecl memset(void *, int, unsigned);
char *getmem(unsigned, unsigned);

struct pool {
    pool *next;
    unsigned size;
};
class MEMALLO {
public:
    static pool *GetPool();
};

struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next, *prev;
    unsigned start, end;
};
enum { registerCount = 364 };
typedef tagNCOLTUPRGN *AvailabilityRow[registerCount];

// A pool has an eight-byte header. Fresh space is cleared once, so a new
// range already has null links and zero endpoints when the caller takes it.
static __forceinline tagNCOLTUPRGN *newRange()
{
    const unsigned bytes = sizeof(tagNCOLTUPRGN);
    unsigned space = ((unsigned &)tlsContext.pools[0x2c]);
    if (space >= bytes) {
        char *p = ((char *&)tlsContext.pools[0x2b]);
        ((char *&)tlsContext.pools[0x2b]) += bytes;
        ((unsigned &)tlsContext.pools[0x2c]) = space - bytes;
        return (tagNCOLTUPRGN *)p;
    }
    space = ((unsigned &)tlsContext.pools[0x2a]);
    if (space >= bytes) {
        char *p = ((char *&)tlsContext.pools[0x29]);
        ((char *&)tlsContext.pools[0x29]) += bytes;
        ((unsigned &)tlsContext.pools[0x2a]) = space - bytes;
        return (tagNCOLTUPRGN *)p;
    }
    pool *page = MEMALLO::GetPool();
    char *p = (char *)(page + 1);
    if (((unsigned &)tlsContext.pools[0x2a]) > 4096 - sizeof(pool) - bytes) {
        page->next = ((pool *&)tlsContext.pools[0x28])->next;
        ((pool *&)tlsContext.pools[0x28])->next = page;
        ((unsigned &)tlsContext.pools[0x2c]) = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        ((char *&)tlsContext.pools[0x2b]) = p + bytes;
    } else {
        page->next = ((pool *&)tlsContext.pools[0x28]);
        char *cursor = ((char *&)tlsContext.pools[0x29]);
        unsigned remaining = ((unsigned &)tlsContext.pools[0x2a]);
        ((char *&)tlsContext.pools[0x2b]) = cursor;
        ((pool *&)tlsContext.pools[0x28]) = page;
        ((unsigned &)tlsContext.pools[0x2c]) = remaining;
        ((char *&)tlsContext.pools[0x29]) = p;
        ((unsigned &)tlsContext.pools[0x2a]) = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        ((char *&)tlsContext.pools[0x29]) += bytes;
    }
    return (tagNCOLTUPRGN *)p;
}

// @ 0x10108c80 forced 0,1,3,4,8,10,11,15,16,2,9,12,14,5,7/6,13; frame align on; reg _tail$1 ebx; reg _range$1 edi; reg t675 ebx; reg t650 eax; reg t665 eax; reg t649 eax; reg t664 eax; reg t655 ecx; reg t670 ecx
void NColInitializeAvailability(unsigned last)
{
    tlsContext.tls_f658 = (tagNCOLTUPRGN **)getmem(8, sizeof(AvailabilityRow));
    for (unsigned reg = 1; reg < registerCount; ++reg) {
        tagNCOLTUPRGN *tail = newRange();
        tail->start = last;
        tail->end = last;
        tagNCOLTUPRGN *range = newRange();
        range->next = tail;
        range->end = last;
        tail->prev = range;
        tlsContext.tls_f658[reg] = range;
    }
}

// @ 0x10108100 forced 0,1,12,16,3,4,9,10,11,5,6,7,8,2,13,17,15/14; frame align on; counts entry=1000 fill @5=1 @6=362 @15=1 @16=9 @17=1 @18=999 @19=1 @20=1 L31#1=9/1 L39#1=1/9; copyprop L12#3 off; reg space$1 edx; reg space$2 edx; reg reg$1#1 ecx; reg t583 ecx; reg t577 eax; reg t578 eax
void NColCreateAvailabilityBlockMaps(unsigned blocks)
{
    ((AvailabilityRow *&)tlsContext.avail) = (AvailabilityRow *)getmem(8, (blocks + 1) * sizeof(AvailabilityRow));
    for (unsigned reg = 1; reg < registerCount; ++reg) {
        tagNCOLTUPRGN *head = newRange();
        head->next = tlsContext.tls_f658[reg];
        tlsContext.tls_f658[reg]->prev = head;
        tlsContext.tls_f658[reg] = head;
        AvailabilityRow *rows = ((AvailabilityRow *&)tlsContext.avail);
        rows[0][reg] = head;

        // Each intervening block starts its search at the preceding range.
        tagNCOLTUPRGN *prev = rows[0][reg];
        for (tagNCOLTUPRGN *r = head->next; r; r = r->next) {
            unsigned last = tlsContext.blockOf[r->start];
            for (unsigned b = tlsContext.blockOf[prev->start] + 1; b <= last; ++b)
                ((AvailabilityRow *&)tlsContext.avail)[b][reg] = prev;
            prev = r;
        }
    }
}
