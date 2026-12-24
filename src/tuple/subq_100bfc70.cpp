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

// Whether the kind is one of a set, as the mask itself: returned this way, c2 keeps the full-width `and` (docs/codegen.md).
static __forceinline int KindMask(unsigned kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsAuxiliary(Tuple *t)
{
    return (KindMask(t->kind, 0xffe) && (t->operandFlags & 0x80)) || t->kind == 0xb || t->kind == 0xa;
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

// @ 0x100bfc70 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,23,24,25,26,28,29,30,31,32,33,43,44,45~,27,40,41,42,36,37,38,39,53,46,47,48,49,54,55,34,35,21,22,51,52,50/59,60,61,62,56,57,58; counts entry=115744 bi@209.0=0:0:0 fill L5#2=0/115744 L5#3=4470/111274 L5#4=110077/1197 L6#1=1191/4476 L10#1=100077/10000 L10#2=2000/8000 L10#3=2000/6000 L21#2=2000/3744 L32#2=2500/0 L34#1=3000/0 L40#1=1738/0 L42#1=1738/0 L46#1=100000/15744 L48#1=15744/3000 v@1=1:49000,2:0,3:13000,4:1500,6:1500,7:744,8:0,10:738,12:738,13:48524; prio _after$1 first; reg _following$1 esi; prio _rest$1 17; reg t674#1 edx; order 8 1 < 2; lines docs/forced/100bfc70.txt
Tuple *Tuple::AppendDst(Tuple *t, Tuple *dst)
{
    Tuple *leaf = UseLeaf(dst);
    Tuple *rest = t->dst;
    Tuple *after;
    if ((KindMask(leaf->kind, 0xffe) && (leaf->operandFlags & 0x80)) || leaf->kind == 0xa || leaf->kind == 0xb) {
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
    if (KindMask(leaf->kind, 0x60) && !(leaf->operandFlags & 0x8000))
        AppendSrcMemRefRegs(t, leaf);
    // GCSetPtrRefTuple (src/gc/ptr_ref.cpp), in line here.
    switch (t->opcode) {
    case 0x32:
    case 0x53d:
        if (KindMask(KindOf(Read_src(t)), 6) && (Read_src(t)->sym->flags & 0x40))
            t->set_isGcPtrRef(1);
        break;
    case 0x510:
    case 0x512:
        if (KindMask(KindOf(Read_src(t)), 6) && (Read_src(t)->sym->flags & 0x40))
            t->set_isGcPtrRef(1);
        if (Read_src(t)->flags & 0x80)
            t->set_isGcPtrRef(1);
        // Fall through to propagate the reference to the destination.
    case 0x545:
    case 0x553:
        if (KindMask(KindOf(Read_dst(t)), 6)) {
            if (t->flags & 0x80)
                Read_dst(t)->sym->flags |= 0x40;
            if (Read_dst(t)->sym->flags & 0x40)
                t->set_isGcPtrRef(1);
        }
    }
    if (rest) {
        Tuple *next;
        while ((next = leaf->next) != 0)
            leaf = next;
        leaf->next = rest;
    }
    return leaf;
}
