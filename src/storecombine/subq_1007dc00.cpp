// Adds a store to the table of store chains that storecombine.obj may merge into one.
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
// A table of store chains: rows of stores to combine, one column per element.
struct Chaintbl {
    int rows;                       // 0
    int cols;                       // 4
    Tuple *chain[4][10];            // 0x08
    TupleType type;                 // 0xa8: the type of the combined value
    int total;                      // 0xac: its size in bytes
    int elemSize;                   // 0xb0
    int row;                        // 0xb4: the row with the lowest address
    int highRow;                    // 0xb8: the row with the highest address
    Tuple *first;                   // 0xbc: the store that comes first in the code
    Tuple *field_c0[9];
    Tuple *last;                    // 0xe4
    char field_e8[0x134 - 0xe8];
    Tuple *result;                  // 0x134
};
struct SsaDefUses {
    int count;
    int capacity;
    void *list;
};
struct ThreadState {
    char field_0[0x114cc];
    SsaDefUses *uses;               // 0x114cc
};
extern __declspec(thread) ThreadState tls_0;

int PpSsaIsIntConst(Tuple *, __int64 *);
int PpSsaIsMemLeaf(Tuple *, long *);
int PpSsaTup1Dominates2(Tuple *, Tuple *);
int PpSsaCanBroadcast(Tuple *, Chaintbl &);


// Reading a link through an assertion keeps the original's repeated loads (docs/codegen.md).
static __forceinline Tuple *LinkOf(Tuple *leaf)
{
    Tuple *link = leaf->ud_link;
    __assume(leaf != 0);
    return link;
}

static __forceinline Tuple *DstOf(Tuple *store)
{
    __assume(store != 0);
    return store->dst;
}

static __forceinline Tuple *DefOf(Tuple *store)
{
    __assume(store != 0);
    Tuple *src = store->src;
    __assume(src != 0);
    return src->ud_link;
}

static __forceinline int UseCountOf(Tuple *store)
{
    ThreadState *state = &tls_0;
    unsigned number = (unsigned)store->src->ud_link->field_14 >> 2;
    __assume(state != 0);
    return state->uses[number].count;
}

static __forceinline long OffsetOf(Tuple *store)
{
    long offset;
    PpSsaIsMemLeaf(store->dst, &offset);
    return offset;
}

// @ 0x1007dc00 forced 0,1,12,13,34,14,16,17,19,20,21,22,23,24,25,26,27,28,30,31,32,2,5,6,7,8,9,10,3,4,11,33,18,15/29
int __fastcall PpSsaAddStoreToChaintbl(Chaintbl &table, Tuple *store, int index)
{
    if (index >= 4)
        return 0;
    if (!PpSsaIsIntConst(store->src, 0)) {
        int uses = UseCountOf(store);
        Tuple *head;
        if (index != 0) {
            head = table.chain[0][0];
            if (uses != UseCountOf(head))
                return 0;
        }
        if (uses != 1) {
            if (table.elemSize * uses < table.total)
                return 0;
            if (index == 0) {
                if (!PpSsaCanBroadcast(LinkOf(LinkOf(store->src)), table))
                    return 0;
            } else if (DefOf(store) != DefOf(head)) {
                return 0;
            }
        }
    }
    if (index == 0) {
        table.chain[0][0] = store;
        table.cols = 1;
        table.rows = 1;
        table.row = 0;
        table.highRow = 0;
        table.first = store;
        table.last = store;
        return 1;
    }

    long offset = OffsetOf(store);
    long low = OffsetOf(table.chain[table.row][0]);
    if (offset < low) {
        table.row = index;
        low = offset;
    }
    long high = OffsetOf(table.chain[table.highRow][0]);
    if (offset > high) {
        table.highRow = index;
        high = offset;
    }
    if (high - low <= 0 || high - low >= table.total)
        return 0;
    if ((offset - low) % table.elemSize != 0)
        return 0;
    if ((high - offset) % table.elemSize != 0)
        return 0;
    for (int i = 0; i < table.rows; i++) {
        long other;
        if (!PpSsaIsMemLeaf(DstOf(table.chain[i][0]), &other) || offset == other)
            return 0;
    }
    if (PpSsaTup1Dominates2(store, table.first))
        table.first = store;
    if (PpSsaTup1Dominates2(table.last, store))
        table.last = store;
    table.chain[table.rows][0] = store;
    table.rows++;
    return 1;
}
