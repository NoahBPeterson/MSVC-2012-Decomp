// build: /O2
// Register availability lists and their per-block starting cursors.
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

struct AllocatorTls {
    char pad_0[0xa8];
    pool *pools;
    char *cursor;
    unsigned remaining;
    char *spare;
    unsigned spareRemaining;
    char pad_bc[0xf650 - 0xbc];
    unsigned *blockOf;
    char pad_f654[4];
    tagNCOLTUPRGN **available;
    AvailabilityRow *byBlock;
};
__declspec(thread) AllocatorTls tls_0;

// A pool has an eight-byte header. Fresh space is cleared once, so a new
// range already has null links and zero endpoints when the caller takes it.
static __forceinline tagNCOLTUPRGN *newRange()
{
    const unsigned bytes = sizeof(tagNCOLTUPRGN);
    unsigned space = tls_0.spareRemaining;
    if (space >= bytes) {
        char *p = tls_0.spare;
        tls_0.spare += bytes;
        tls_0.spareRemaining = space - bytes;
        return (tagNCOLTUPRGN *)p;
    }
    space = tls_0.remaining;
    if (space >= bytes) {
        char *p = tls_0.cursor;
        tls_0.cursor += bytes;
        tls_0.remaining = space - bytes;
        return (tagNCOLTUPRGN *)p;
    }
    pool *page = MEMALLO::GetPool();
    char *p = (char *)(page + 1);
    if (tls_0.remaining > 4096 - sizeof(pool) - bytes) {
        page->next = tls_0.pools->next;
        tls_0.pools->next = page;
        tls_0.spareRemaining = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        tls_0.spare = p + bytes;
    } else {
        page->next = tls_0.pools;
        char *cursor = tls_0.cursor;
        unsigned remaining = tls_0.remaining;
        tls_0.spare = cursor;
        tls_0.pools = page;
        tls_0.spareRemaining = remaining;
        tls_0.cursor = p;
        tls_0.remaining = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        tls_0.cursor += bytes;
    }
    return (tagNCOLTUPRGN *)p;
}

// @ 0x10108c80 forced 0,1,3,4,8,10,11,15,16,2,9,12,14,5,7/6,13; frame align on; reg _tail$1 ebx; reg _range$1 edi; reg t579 ebx; reg t554 eax; reg t569 eax; reg t553 eax; reg t568 eax; reg t559 ecx; reg t574 ecx
void NColInitializeAvailability(unsigned last)
{
    tls_0.available = (tagNCOLTUPRGN **)getmem(8, sizeof(AvailabilityRow));
    for (unsigned reg = 1; reg < registerCount; ++reg) {
        tagNCOLTUPRGN *tail = newRange();
        tail->start = last;
        tail->end = last;
        tagNCOLTUPRGN *range = newRange();
        range->next = tail;
        range->end = last;
        tail->prev = range;
        tls_0.available[reg] = range;
    }
}

// @ 0x10108100 forced 0,1,12,16,3,4,9,10,11,5,6,7,8,2,13,17,15/14; frame align on; counts entry=1000 fill @5=1 @6=362 @15=1 @16=9 @17=1 @18=999 @19=1 @20=1 L31#1=9/1 L39#1=1/9; copyprop L12#3 off; reg space$1 edx; reg space$2 edx; reg reg$1#1 ecx; reg t551 ecx; reg t545 eax; reg t546 eax
void NColCreateAvailabilityBlockMaps(unsigned blocks)
{
    tls_0.byBlock = (AvailabilityRow *)getmem(8, (blocks + 1) * sizeof(AvailabilityRow));
    for (unsigned reg = 1; reg < registerCount; ++reg) {
        tagNCOLTUPRGN *head = newRange();
        head->next = tls_0.available[reg];
        tls_0.available[reg]->prev = head;
        tls_0.available[reg] = head;
        AvailabilityRow *rows = tls_0.byBlock;
        rows[0][reg] = head;

        // Each intervening block starts its search at the preceding range.
        tagNCOLTUPRGN *prev = rows[0][reg];
        for (tagNCOLTUPRGN *r = head->next; r; r = r->next) {
            unsigned last = tls_0.blockOf[r->start];
            for (unsigned b = tls_0.blockOf[prev->start] + 1; b <= last; ++b)
                tls_0.byBlock[b][reg] = prev;
            prev = r;
        }
    }
}
