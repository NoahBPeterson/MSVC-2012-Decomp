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

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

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
    int mask = (1 << KindOf(t)) & 6;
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
    Tuple *tail;
    if (!list || IsAuxiliary(list)) {
        tail = 0;
    } else {
        tail = list;
        while (tail) {
            Tuple *following = tail->next;
            if (!following || IsAuxiliary(following))
                break;
            tail = tail->next;
        }
    }
    return tail;
}

// The original loads t->src a second time for the symbol.
static __forceinline Tuple *SrcAgain(const Tuple *t)
{
    return *(Tuple *const volatile *)&t->src;
}

// @ 0x100bfc70 open 89% layout: whole. With ftail off for the join of the two returns, guessed counts, registers and block order forced, every instruction, register and place is the original's but the last return: c2force gives the inner tests of the opcode switch a zero count, c2 then splits the hot part in two sections there and does not copy the epilogue over the jump to it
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
    } else if (t->kind == 0xe && KindOf(leaf) == 1 && leaf->reg && leaf->reg->kind == KindOf(leaf)) {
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
    // GCSetPtrRefTuple (src/gc/ptr_ref.cpp), with its range check.
    unsigned opcode = t->opcode;
    if (opcode >= 0x32 && opcode <= 0x553) {
        switch (opcode) {
        case 0x32:
        case 0x53d:
            if (SymKindMask(Read_src(t)) && (Read_src(t)->sym->flags & 0x40))
                t->set_isGcPtrRef(1);
            break;
        case 0x510:
        case 0x512:
            if (SymKindMask(Read_src(t)) && (SrcAgain(t)->sym->flags & 0x40))
                t->set_isGcPtrRef(1);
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
    if (rest) {
        Tuple *next;
        while ((next = leaf->next) != 0)
            leaf = next;
        leaf->next = rest;
        return leaf;
    }
    return leaf;
}
