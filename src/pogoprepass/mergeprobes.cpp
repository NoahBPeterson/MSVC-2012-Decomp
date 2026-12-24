// Merge the value records of two sets of value probes, run by run, into a newly allocated block.
// tagPGDVALUECOUNTRECORD is a union in the original (mangling uses T, not U).
#pragma pack(push, 1)

union tagPGDVALUECOUNTRECORD {
    unsigned __int64 count;
    struct {
        unsigned packed;                // +0x00, twice the number of values; odd: a pointer to them
        unsigned offset;                // +0x04, index of the first value in the value data
    };
};

struct tagPGDVALUEDATARECORD {
    unsigned __int64 value;             // +0x00
    unsigned __int64 count;             // +0x08
};

// A block read from the database or made here: the number of values, then the values.
struct tagPGDVALUEBLOCK {
    unsigned count;                     // +0x00
    unsigned field_4;
    tagPGDVALUEDATARECORD values[1];    // +0x08
};

#pragma pack(pop)

extern "C" __declspec(dllimport) void __cdecl free(void *);
void *p2malloc(unsigned);
tagPGDVALUEDATARECORD *PogoPrepReadValueCountAux(tagPGDVALUECOUNTRECORD *, unsigned *);
extern tagPGDVALUEDATARECORD *g_103fa25c; // the value data of the database

// Copy one value record to the merged block and move past it; the count only when counts are merged.
#define COPY_VALUE(out, in, addCounts) \
    ((out)->value = (in)->value, ((out)++)->count = (addCounts) ? (in)->count : 0)

// Which of the two sorted lists gives the next record: below 0 the first, above 0 the second, 0 for the same value in
// both.
static __forceinline int CompareNext(const tagPGDVALUEDATARECORD *a, unsigned left, const tagPGDVALUEDATARECORD *b,
                                     unsigned otherLeft)
{
    return otherLeft == 0 ? -1 : left == 0 ? 1 : a->value < b->value ? -1 : a->value > b->value;
}

// @ 0x10219290 forced shrinkwrap off
void PogoPrepMergeValueProbes(unsigned short runs, tagPGDVALUECOUNTRECORD *into,
                              tagPGDVALUECOUNTRECORD *from, int addCounts)
{
    tagPGDVALUEDATARECORD *const data = g_103fa25c;
    while (runs != 0) {
        --runs;
        unsigned fromCount, intoCount;
        tagPGDVALUEDATARECORD *src, *dst;
        if (!(from->packed & 1)) {
            src = data + from->offset;
            fromCount = from->packed >> 1;
        } else {
            src = PogoPrepReadValueCountAux(from, &fromCount);
        }
        unsigned nFrom = fromCount;
        if (!(into->packed & 1)) {
            dst = data + into->offset;
            intoCount = into->packed >> 1;
        } else {
            dst = PogoPrepReadValueCountAux(into, &intoCount);
        }
        unsigned nInto = intoCount;
        tagPGDVALUEBLOCK *block = (tagPGDVALUEBLOCK *)p2malloc((nInto + nFrom) * sizeof(tagPGDVALUEDATARECORD) + 8);
        tagPGDVALUEDATARECORD *out = block->values;
        unsigned n = 0;
        while (nFrom != 0 || nInto != 0) {
            int order = CompareNext(dst, nInto, src, nFrom);
            if (order > 0) {
                COPY_VALUE(out, src, addCounts);
                ++src;
                fromCount = --nFrom;
                ++n;
            } else {
                if (order == 0) {
                    // One record with both counts.
                    if (addCounts)
                        dst->count += src->count;
                    ++src;
                    fromCount = --nFrom;
                }
                COPY_VALUE(out, dst, addCounts);
                ++dst;
                intoCount = --nInto;
                ++n;
            }
        }
        block->count = n;
        if (into->packed & 1) {
            into->packed &= ~1;
            free((void *)into->packed);
        }
        into->packed = (unsigned)block | 1;
        ++into;
        ++from;
    }
}
