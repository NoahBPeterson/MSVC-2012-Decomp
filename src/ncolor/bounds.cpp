// Find the first block whose references extend beyond its candidate interval.
struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;
};
struct tagNCOLREGION {
    char pad_0[0x14];
    tagNCOLTUPNUMLIST *defs, *uses;
};
struct BlockData {
    char pad_0[0x24];
    unsigned start;
    char pad_28[0xc];
};
struct tagNCOLRANGE {
    unsigned begin, end;
    unsigned firstAppear, lastAppear, weight;
    int stopsInside;
};
struct AllocatorTls {
    char pad_0[0xf648];
    BlockData *data;
    char pad_f64c[4];
    unsigned *blockOf;
    char pad_f654[0x14];
    tagNCOLRANGE *intervals;
};
__declspec(thread) AllocatorTls tls_0;

// The original loads the table pointer again for every read inside the loops.
static __forceinline unsigned BlockOf(unsigned position)
{
    return (*(unsigned *volatile *)&tls_0.blockOf)[position];
}

// @ 0x10190e50 forced 0,1,2,3,4,6,7,8,32,33,35,36,37,5,9,10,15,11,16,17,25,18,24,19,26,30,31,12,13,14,27,28,29,20,22,23,21,34; reg _start$1 edx; spill _savedHi$1; spill _i$1; reg t459 edi; reg t457 ecx; reg _savedLo$1#2 edx; slot _interval$1$2706 -12; slot _count$1$2707 -8; order 0 19 < 9; order 0 17 < 11
int NColEstablishBounds(tagNCOLREGION *region, int count, unsigned first, unsigned last,
                        unsigned *outFirst, unsigned *outLast)
{
    tagNCOLRANGE *interval = tls_0.intervals;
    unsigned b = tls_0.blockOf[first];
    unsigned lastBlock = tls_0.blockOf[last];
    unsigned savedLo = 0, savedHi = 0;
    int i = 0;
    for (; b <= lastBlock; ++b) {
        unsigned start = tls_0.data[b].start;
        unsigned end = tls_0.data[b + 1].start - 1;
        while (i < count && interval->end < start) {
            ++i;
            ++interval;
        }
        if (i == count)
            break;
        unsigned begin = interval->begin;
        if (begin > end)
            continue;

        unsigned lo = ~0u;
        unsigned hi = 0;
        for (tagNCOLTUPNUMLIST *u = region->uses; u; u = u->next) {
            unsigned pos = u->position;
            if (BlockOf(pos) < b)
                continue;
            if (BlockOf(pos) > b)
                break;
            if (pos < lo)
                lo = pos;
            hi = pos;
        }
        for (tagNCOLTUPNUMLIST *d = region->defs; d; d = d->next) {
            unsigned pos = d->position;
            if (BlockOf(pos) < b)
                continue;
            if (BlockOf(pos) > b)
                break;
            if (pos < lo)
                lo = pos;
            if (pos > hi)
                hi = pos;
        }
        if (hi) {
            if (begin > lo || interval->end < hi) {
                *outFirst = lo;
                *outLast = hi;
                return 1;
            }
            savedLo = lo;
            savedHi = hi;
        }
    }
    *outFirst = savedLo;
    *outLast = savedHi;
    return 0;
}
