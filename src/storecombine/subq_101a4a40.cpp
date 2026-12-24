// @ 0x101a4a40 forced 0~,21,23,24,1,2,3,4,5,6,7,13,14,15,16,8,18,19,20~/9,10,11,17,12,22; lines docs/forced/101a4a40.txt
// Store forwarding: for every column of the chain table, walk back from the column's end store
// and check the memory leaf of the packed tuple against the memory written by the earlier stores.
// Returns 0 when two of those leaves overlap only partially.
#include "tuple.h"

// The chain table of this object (see chain_table.h for the part the other functions use).
struct Chaintbl {
    int rows;
    int cols;                                      // 0x04
    char field_8[0xbc - 8];
    Tuple *end[20];                                // 0xbc: end[10], last and a spare row
    Tuple *packed[10];                             // 0x10c
};

int __fastcall PpSsaIsMemLeaf(Tuple *leaf, long *offset);
int __fastcall PpSsaAreMemsCompatible(Tuple *a, Tuple *b, long distance);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// One column. `last` is a reference so that the slot is read after the call to PpSsaIsMemLeaf.
static __forceinline int CheckColumn(Tuple *mem, Tuple *&last)
{
    long off1;
    PpSsaIsMemLeaf(mem, &off1);
    Tuple *x = last;
    for (Tuple *y = x->prev; y; y = y->prev) {
        if (!(y->flags & 1))
            continue;
        if (y->parameters != x->parameters)
            break;
        for (Tuple *s = y->dst; s; s = s->next) {
            if (!ItfPartialInterf(s, mem))
                continue;
            if (!PpSsaAreMemsCompatible(s, mem, 0))
                return 1;
            long off2;
            PpSsaIsMemLeaf(s, &off2);
            if (off2 <= off1) {
                if (off2 + ((unsigned short)s->type.bits & 0xfff) <= off1)
                    continue;
                if (off2 + ((unsigned short)s->type.bits & 0xfff) <
                    off1 + ((unsigned short)mem->type.bits & 0xfff))
                    return 0;
                return 1;
            }
            if (off1 + ((unsigned short)mem->type.bits & 0xfff) <= off2)
                continue;
            return 0;
        }
    }
    return 1;
}

int __fastcall PpSsaStoreForwardingCheckChainTable(Chaintbl &table)
{
    int i = 1;
    if (i < table.cols) {
        Tuple **p = &table.end[1];
        do {
            Tuple *mem = p[20];                    // table.packed[i]
            if (mem && !CheckColumn(mem, *p))
                return 0;
            ++i;
            ++p;
        } while (i < table.cols);
    }
    return 1;
}
