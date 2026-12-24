// Attach an access to its outer loop's reference table.
#include "tuple.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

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
    __assume(loop != 0);
    return (LoopInfo *)loop->field_3c;
}

// The original loads the kind into a register before it compares.
static __forceinline unsigned char kindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    _ReadWriteBarrier();
    return kind;
}

// @ 0x10160880 open 91% regalloc: with frame align pad and block ebx, inner ebx, slots edi, outer edi, slot esi, match eax, loop and stmt edi forced,
// what is left is where edges and depth live around the loop over the parents (the original clears the edge lists through edi and reloads depth after),
// the save of loop, and the block order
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
    int depth = 1;
    edges->incoming = 0;
    edges->outgoing = 0;

    loop = block->loop;
    Tuple *inner = Info(loop)->field_68 ? 0 : loop;
    for (;;) {
        _ReadWriteBarrier();
        if (!Info(loop)->parent)
            break;
        loop = Info(loop)->parent;
        ++depth;
    }
    ref->depth = depth;
    Subscript *sub = (Subscript *)stmt->field_14;
    LoopInfo *outer = Info(loop);
    if (!outer->slots)
        outer->slots = (ReferenceSlot *)getmem(0x21, 128 * sizeof(ReferenceSlot));
    _ReadWriteBarrier();
    ReferenceSlot *slots = Info(loop)->slots;
    int slot = 0;
    int unused = -1;
    int match = -1;
    if (slots[127].base)
        return;

    if (kindOf(stmt) == 0xe) {
        // The special reference starts slot 1 but links existing uses at slot 0.
        base = stmt->src;
        ref->base = base;
        if (slots[1].base)
            match = 0;
        else
            unused = 1;
    } else {
        ref->dimension = sub->dimensions - 1;
        for (slot = 2; slot < 128; ++slot) {
            if (!slots[slot].base) {
                unused = slot;
                match = -1;
            } else if (base->sym->number == slots[slot].base->sym->number &&
                     (!sub->qualified || (sub->low == slots[slot].low && sub->high == slots[slot].high)))
                match = slot;
            else
                continue;
            _ReadWriteBarrier();
            break;
        }
    }

    if (match == -1) {
        slot = unused;
        slots[slot].base = Tuple::UseLeaf(base);
        slots[slot].qualified = sub->qualified;
        slots[slot].low = sub->low;
        slots[slot].high = sub->high;
        slots[slot].head = ref;
    } else {
        tagDDReference *previous = slots[slot].head;
        slots[slot].head = ref;
        ref->next = previous;
    }
    if (stmt->opcode == 0x510) {
        slots[slot].written = 1;
        if (inner)
            DD_RecordInnerLoopUse(&slots[slot].writes, Info(inner)->number);
    } else if (inner) {
        DD_RecordInnerLoopUse(&slots[slot].reads, Info(inner)->number);
    }
}
