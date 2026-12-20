// The positions of [first, last] in which a physical register is free, as a bit vector with bit 0 at `first`.
typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];

struct tagBV {
    BitWord *words;
};
struct tagSYM {
    char pad_0[0x20];
    unsigned index;                                 // 0x20
};
struct tagNCOLTUPRGN {
    tagNCOLTUPRGN *next;
    tagNCOLTUPRGN *prev;                            // 0x4
    unsigned start;                                 // 0x8
    unsigned end;                                   // 0xc
};

extern "C" void *memset(void *, int, unsigned);
void FbvZeroAll(tagBV *);
tagNCOLTUPRGN *NColFindFirstOverlappingAvailRegion(tagSYM *, unsigned, unsigned);

static __forceinline void SetRange(tagBV *bv, unsigned lo, unsigned hi, unsigned base)
{
    unsigned from = lo - base;
    unsigned to = hi - base;
    BitWord *word = bv->words + (from >> 6);
    unsigned count = to - from + 1;
    if ((from >> 6) == (to >> 6)) {
        BitWord below = BIT_masks[to & 63];
        BitWord above = BIT_masks[from & 63];
        *word |= ~(above - 1) & (below | (below - 1));
    } else {
        *word |= ~(BIT_masks[from & 63] - 1);
        ++word;
        unsigned rest = count - 64 + (from & 63);
        unsigned bytes = (rest >> 6) << 3;
        memset(word, 0xff, bytes);
        word = (BitWord *)((char *)word + bytes);
        if (rest & 63) {
            BitWord below = BIT_masks[to & 63];
            *word |= below | (below - 1);
        }
    }
}

// @ 0x100c8ef0 open 72% regalloc: bit-vector and range loop are right, but the original spills the bit vector and keeps first/last in ebx/eax (reloaded at the loop end); this compiler keeps the bit vector in ebx and reads first/last from the stack
void NColGetPhysregAvail(tagBV *avail, tagSYM *reg, unsigned first, unsigned last)
{
    FbvZeroAll(avail);
    tagNCOLTUPRGN *range = NColFindFirstOverlappingAvailRegion(reg, first, last);
    for (; range; range = range->next) {
        unsigned start = range->start;
        if (start > last)
            break;
        unsigned end = range->end;
        if (end >= first) {
            if (first > start)
                start = first;
            if (last < end)
                end = last;
            SetRange(avail, start, end, first);
        }
    }
}
