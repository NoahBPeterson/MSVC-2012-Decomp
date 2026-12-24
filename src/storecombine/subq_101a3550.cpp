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

int __fastcall ItfUseOrDefInRange(Tuple *a, Tuple *b, Tuple *c);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

static __forceinline int IsInTable(Chaintbl &table, Tuple *store)
{
    for (int row = 0; row < table.chains; row++)
        for (int col = 0; col < table.length; col++)
            if (table.entries[row][col] == store)
                return 1;
    return 0;
}

// The definition an SSA leaf refers to; none for a register that takes no part in SSA.
static __forceinline Tuple *SsaDef(Tuple *leaf)
{
    if (!((1 << leaf->kind) & 6) && !((1 << leaf->kind) & 0x60))
        return 0;
    if (leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->number] & 4))
        return 0;
    return leaf->ud_link;
}

// Does the store t get in the way of the packed register leaf?
static __forceinline int Interferes(Chaintbl &table, Tuple *t, Tuple *leaf)
{
    if (!IsInTable(table, t))
        return ItfUseOrDefInRange(t, t, leaf);
    Tuple *src = t->src->next;
    if (!src)
        return 0;
    Tuple *def = SsaDef(src);
    if (!def)
        return 0;
    if ((int)tls_114cc[(unsigned)def->field_14 >> 2].count * table.elemSize < table.total)
        return 0;
    return ItfPartialInterf(src, leaf);
}

static __forceinline int IsFreeInRange(Chaintbl &table, Tuple *first, Tuple *end, Tuple *leaf)
{
    for (Tuple *t = first; t != end; t = t->next)
        if (Interferes(table, t, leaf))
            return 0;
    return 1;
}

// @ 0x101a3550 open 78% regalloc: x
int __fastcall PpSsaCanCreatePackedRegLeafChainTable(Chaintbl &table)
{
    Tuple *first = table.stores[table.length];
    Tuple *end = table.last->next;
    for (int row = 0; row < table.chains; row++) {
        Tuple *leaf = table.entries[row][0]->src;
        if (IsFreeInRange(table, first, end, leaf)) {
            table.result = leaf;
            return 1;
        }
    }
    return 0;
}
