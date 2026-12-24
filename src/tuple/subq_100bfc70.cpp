// build: /O2
// Tuple::AppendDst: append an operand to a tuple's destination list (tuple.obj).
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9;
    unsigned char flags;            // 0x40: holds a reference the garbage collector follows
};

// The names of tuple.h; three of the callees are not declared there.
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[2];
    unsigned type;
    char field_14[4];
    Tuple *prev;
    unsigned operandFlags;
    char field_20[4];
    tagSYM *sym;
    tagSYM *reg;
    char field_2c[4];
    Tuple *src;
    Tuple *dst;

    static Tuple *UseLeaf(Tuple *t);
    static Tuple *GetListTail(Tuple *t);
    static Tuple *GetListTailBeforeVolatilePas(Tuple *t);
    static void AppendSrcMemRefRegs(Tuple *t, Tuple *memref);
    void set_isGcPtrRef(unsigned char value);
    static Tuple *__fastcall AppendDst(Tuple *t, Tuple *dst);
};

#include "accessors.h"

CHECKED_READ(src)
CHECKED_READ(dst)

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int LeafKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int SymKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int MemRefKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsAuxiliary(Tuple *t)
{
    return (LeafKindMask(t) && (t->operandFlags & 0x80)) || t->kind == 0xb || t->kind == 0xa;
}

// Tuple::GetListTailBeforeAuxiliaries (operand_walks.cpp), in line here.
static __forceinline Tuple *TailBeforeAuxiliaries(Tuple *list)
{
    if (!list || IsAuxiliary(list))
        list = 0;
    while (list) {
        Tuple *following = list->next;
        if (!following || IsAuxiliary(following))
            break;
        list = list->next;
    }
    return list;
}

static __forceinline void CopyPtrRef(Tuple *t)
{
    if (SymKindMask(Read_src(t)) && (Read_src(t)->sym->flags & 0x40))
        t->set_isGcPtrRef(1);
}

// GCSetPtrRefTuple (src/gc/ptr_ref.cpp), in line here.
static __forceinline void SetPtrRef(Tuple *t)
{
    unsigned opcode = t->opcode;
    if (opcode < 0x32 || opcode > 0x553)
        return;
    switch (opcode) {
    case 0x32:
    case 0x53d: {
        Tuple *src = t->src;
        if (SymKindMask(src) && (src->sym->flags & 0x40))
            t->set_isGcPtrRef(1);
        break;
    }
    case 0x510:
    case 0x512:
        CopyPtrRef(t);
        if (Read_src(t)->flags & 0x80)
            t->set_isGcPtrRef(1);
        // Fall through to propagate the reference to the destination.
    case 0x545:
    case 0x553:
        if (SymKindMask(Read_dst(t))) {
            if (t->flags & 0x80)
                Read_dst(t)->sym->flags |= 0x40;
            if (Read_dst(t)->sym->flags & 0x40)
                t->set_isGcPtrRef(1);
        }
    }
}

// @ 0x100bfc70 open 88% other: x
Tuple *Tuple::AppendDst(Tuple *t, Tuple *dst)
{
    Tuple *leaf = UseLeaf(dst);
    Tuple *rest = t->dst;
    Tuple *after;
    if ((LeafKindMask(leaf) && (leaf->operandFlags & 0x80)) || leaf->kind == 0xa || leaf->kind == 0xb) {
        if (t->kind == 0xe && (leaf->kind != 0xb || !(leaf->operandFlags & 0x100)))
            after = GetListTailBeforeVolatilePas(rest);
        else
            after = GetListTail(rest);
    } else if (t->kind == 0xe && leaf->kind == 1 && leaf->reg && leaf->reg->kind == leaf->kind) {
        after = GetListTailBeforeVolatilePas(rest);
    } else {
        after = TailBeforeAuxiliaries(rest);
    }
    if (after) {
        rest = after->next;
        after->next = leaf;
    } else {
        t->dst = leaf;
    }
    if (MemRefKindMask(leaf) && !(leaf->operandFlags & 0x8000))
        AppendSrcMemRefRegs(t, leaf);
    SetPtrRef(t);
    if (rest) {
        Tuple *tail = leaf;
        Tuple *next;
        while ((next = tail->next) != 0)
            tail = next;
        tail->next = rest;
    }
    return leaf;
}
