// PpSsaCanCreatePackedRegLeafChainTable (storecombine.obj): can the chain table's leaves be
// packed as register operands? Walks the store chain and checks every leaf's uses against the
// table's total size.
#include "tuple.h"

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
};
struct SsaDefUses {
    unsigned count;                 // 0x00
    unsigned capacity;              // 0x04
    void *list;                     // 0x08
};
struct Chaintbl {
    int chains;                     // 0x00
    int length;                     // 0x04
    Tuple *entries[4][10];          // 0x08
    int type;                       // 0xa8
    int total;                      // 0xac
    int elemSize;                   // 0xb0
    int field_b4;                   // 0xb4
    Tuple *stores[11];              // 0xb8
    Tuple *last;                    // 0xe4
    char field_e8[0x134 - 0xe8];
    Tuple *result;                  // 0x134
};

extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];

Tuple *__fastcall ItfUseOrDefInRange(Tuple *a, Tuple *b, Tuple *c);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

// The definition an SSA leaf refers to; none for a register that takes no part in SSA.
static __forceinline Tuple *SsaDef(Tuple *leaf)
{
    if (!((1 << leaf->kind) & 6) && !((1 << leaf->kind) & 0x60))
        return 0;
    if (leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->number] & 4))
        return 0;
    return leaf->ud_link;
}

static __forceinline int IsInTable(Chaintbl &table, Tuple *store)
{
    int row = 0;
    do {
        for (int col = 0; col < table.length; col++)
            if (table.entries[row][col] == store)
                return 1;
    } while (++row < table.chains);
    return 0;
}

// Does the store t get in the way of the packed register leaf?
static __forceinline int Interferes(Chaintbl &table, Tuple *t, Tuple *leaf)
{
    int hit;
    if (IsInTable(table, t)) {
        Tuple *src = t->src->next;
        if (!src)
            return 0;
        Tuple *def = SsaDef(src);
        if (!def || (int)tls_114cc[(unsigned)def->field_14 >> 2].count * table.elemSize < table.total)
            return 0;
        hit = ItfPartialInterf(src, leaf);
    } else {
        hit = (int)ItfUseOrDefInRange(t, t, leaf);
    }
    return hit;
}

// @ 0x101a3550 forced 0,3,4,5,7,8,9,10,11,12,13,17,19,20,24,25,26,27,21,22,23,14,18,6,2,15,16,1; counts entry=1000 bi@9.0=0:0:0 fill; speed off; reg _end$1 edi; order 18 10 < 9
int __fastcall PpSsaCanCreatePackedRegLeafChainTable(Chaintbl &table)
{
    Tuple *first = table.stores[table.length];
    Tuple *last = table.last;
    __assume(last != 0);
    int row = 0;
    if (table.chains > 0) {
        Tuple *end = last->next;
        for (; row < table.chains; row++) {
            Tuple *leaf = table.entries[row][0]->src;
            Tuple *t;
            for (t = first; t != end; t = t->next)
                if (Interferes(table, t, leaf))
                    break;
            if (t == end) {
                table.result = leaf;
                return 1;
            }
        }
    }
    return 0;
}
