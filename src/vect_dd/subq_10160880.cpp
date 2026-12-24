// Attach an access to its outer loop's reference table.
#include "tuple.h"

struct tagSYM {
    char pad_0[0x20];
    unsigned number;
};
struct tagBLOCK {
    char pad_0[0xac];
    Tuple *loop;
};
struct EdgeLists {
    struct tagDDEdge *incoming, *outgoing;
};
struct tagDDReference {
    tagDDReference *next;
    Tuple *base, *statement;
    tagBLOCK *block;
    EdgeLists *edges;
    int depth, dimension;
};
struct Subscript {
    char pad_0[0x18];
    int low, high;
    char pad_20[0xc];
    int dimensions;
    unsigned char qualified;
};
struct ReferenceSlot {
    tagDDReference *head;
    Tuple *base;
    tagBV *reads, *writes;
    int low, high;
    unsigned char written, qualified;
    char pad_1a[6];
};
struct LoopInfo {
    char pad_0[0x30];
    int number;
    char pad_34[0x34];
    void *field_68;
    int field_6c;
    Tuple *parent;
    char pad_74[0x30];
    ReferenceSlot *slots;
    char pad_a8[0xb];
    unsigned char bad;
};

char *getmem(unsigned, unsigned);

class DataDependence {
    static tagDDReference *DD_AllocateReference();
    static bool DD_SubscriptNotCanonical(Subscript *);
    static void DD_MarkNestWithBadDD(Tuple *);
    static void DD_RecordInnerLoopUse(tagBV **, int);
    static void DD_AddReferenceToLoopNest(Tuple *, Tuple *, tagBLOCK *);
};

static __forceinline LoopInfo *Info(Tuple *loop)
{
    return (LoopInfo *)loop->field_3c;
}

// @ 0x10160880 open 82% regalloc: loop-depth traversal and slot search use a 0x10 frame instead of 0x18
void DataDependence::DD_AddReferenceToLoopNest(Tuple *base, Tuple *stmt, tagBLOCK *block)
{
    tagDDReference *ref = DD_AllocateReference();
    EdgeLists *edges = (EdgeLists *)getmem(0x21, sizeof(EdgeLists));
    Tuple *loop = block->loop;
    if (!loop)
        return;
    if (Info(loop)->bad) {
        stmt->field_14 = 0;
        return;
    }
    if (!base || DD_SubscriptNotCanonical((Subscript *)stmt->field_14)) {
        DD_MarkNestWithBadDD(loop);
        stmt->field_14 = 0;
        return;
    }
    ref->base = base;
    ref->next = 0;
    ref->statement = stmt;
    ref->block = block;
    ref->edges = edges;
    if (stmt->opcode == 0x512)
        stmt->src->prev = (Tuple *)ref;
    else if (stmt->opcode == 0x510 && stmt->dst->kind == 6)
        stmt->dst->prev = (Tuple *)ref;
    edges->incoming = edges->outgoing = 0;

    loop = block->loop;
    Tuple *inner = Info(loop)->field_68 ? 0 : loop;
    int depth = 1;
    while (Info(loop)->parent) {
        loop = Info(loop)->parent;
        ++depth;
    }
    ref->depth = depth;
    Subscript *sub = (Subscript *)stmt->field_14;
    LoopInfo *outer = Info(loop);
    if (!outer->slots)
        outer->slots = (ReferenceSlot *)getmem(0x21, 128 * sizeof(ReferenceSlot));
    ReferenceSlot *slots = Info(loop)->slots;
    if (slots[127].base)
        return;

    int slot = -1;
    bool found = false;
    if (stmt->kind == 0xe) {
        // The special reference initializes slot 1 but links existing uses at slot 0.
        base = stmt->src;
        ref->base = base;
        found = slots[1].base != 0;
        slot = found ? 0 : 1;
    } else {
        ref->dimension = sub->dimensions - 1;
        for (slot = 2; slot < 128; ++slot) {
            ReferenceSlot &s = slots[slot];
            if (!s.base)
                break;
            if (base->sym->number == s.base->sym->number &&
                (!sub->qualified || (s.low == sub->low && s.high == sub->high))) {
                found = true;
                break;
            }
        }
    }

    ReferenceSlot &entry = slots[slot];
    if (!found) {
        entry.base = Tuple::UseLeaf(base);
        entry.qualified = sub->qualified;
        entry.low = sub->low;
        entry.high = sub->high;
        entry.head = ref;
    } else {
        tagDDReference *previous = entry.head;
        entry.head = ref;
        ref->next = previous;
    }
    if (stmt->opcode == 0x510) {
        entry.written = 1;
        if (inner)
            DD_RecordInnerLoopUse(&entry.writes, Info(inner)->number);
    } else if (inner) {
        DD_RecordInnerLoopUse(&entry.reads, Info(inner)->number);
    }
}
