// Rewrites that fold the copies around an operation, so that it can become a read-modify-write one.
#include "accessors.h"
#include "real_constant.h"

class Tuple;

struct tagSYM {
    unsigned char field_0[8];
    unsigned char symKind;                      // 0x08  3: a temporary
    unsigned char field_9[0xf];
    Tuple *def;                                 // 0x18  the instruction that defines a temporary
};

class TupleType {
public:
    unsigned bits;                              // bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int __thiscall IsCompatibleWith(TupleType other) const;
};

#pragma pack(push, 4)
class Tuple {
public:
    void *vtable;                               // 0x00
    Tuple *next;                                // 0x04
    unsigned opcode;                            // 0x08
    unsigned char kind;                         // 0x0c
    unsigned char flags;                        // 0x0d  1: instruction
    unsigned short field_e;
    TupleType type;                             // 0x10
    int field_14;
    Tuple *prev;                                // 0x18
    unsigned operandFlags;                      // 0x1c  0x100: volatile
    int field_20;
    union {
        struct {
            tagSYM *sym;                        // 0x24
            tagSYM *reg;                        // 0x28
            int field_2c;
        };
        struct {
            int field_24;
            __int64 integer;                    // 0x28  of an integer constant
        };
        s_realt real;                           // 0x24  of a floating-point constant
    };
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34

    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall ReplaceDstMemOpt(Tuple *t, Tuple *old, Tuple *nw);
    static void __fastcall Remove(Tuple *t, int how);
};
#pragma pack(pop)

Tuple *__fastcall OptInstrExpr(Tuple *t);
Tuple *__fastcall SduTreeTop(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
Tuple *__fastcall OpeqSearchForAndOfOpr(Tuple *t, Tuple *b);

CHECKED_READ(kind)
CHECKED_READ(def)
CHECKED_READ(sym)
CHECKED_READ(dst)

static __forceinline int IsReg(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsMemRef(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Is the operand a register temporary with one definition?
static __forceinline bool HasOneDef(const Tuple *t)
{
    return t->kind == 1 && t->reg && t->sym->symKind == 3 && Read_def(t->sym);
}

// When the operation `op` reads a copy of the place that t stores to, let it read that place itself.
// @ 0x1019b5d0 open 96% regalloc: with conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1 one copy differs: the original loads the second operand into ecx and moves it to esi after its test, here c2 coalesces the two. No copyprop site keeps them apart, nor did 25 spellings; the volatile test is a cold piece. 45 more spellings since (helpers that return the operand or 0, macros, barriers, a profile): always esi. A helper that returns the operand after a failed HasOneDef test gives the direct jump to return 0, but loses the second test
int __fastcall opeq_tryToCreateOpeq(Tuple *t, Tuple *op)
{
    Tuple *value = op->src;
    if (!HasOneDef(value)) {
        if (!HasOneDef(value->next))
            return 0;
        value = value->next;
    }
    if (!value)
        return 0;
    Tuple *copy = value->sym->def;
    if (op->prev != copy)
        return 0;
    if (copy->opcode != 0x511 && copy->opcode != 0x510)
        return 0;
    Tuple *from = copy->src;
    if (IsReg(from) && from->sym->symKind == 3)
        return 0;
    if (Tuple::CmpLeafs(t->dst, from))
        return 0;
    if (IsMemRef(from) && (from->operandFlags & 0x100) && (op->prev != copy || t->prev != op))
        return 0;
    Tuple::ReplaceSrcMemOpt(op, value, copy->src);
    Tuple::Remove(copy, 0);
    return 1;
}

static __forceinline int IsRegister(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    return mask ? mask : 0;
}

// In `x = (x & mask) | bits` let the "and" work on x in place, unless something between them touches x.
// @ 0x101a45b0 forced 0,2,3,4,5,10,11,6,1,7,8,16,17,18,19,26,27,31,13,14,20,21,22,28,29,30,32,33,23,24,15,25,9,12~; counts entry=1000 fill; speed off; reg _def$1#1 eax; spill _def$1#2; prio _leaf$1 first; reg _leaf$1 ebx; frame align pad
void __fastcall OpeqTryBitAssignRewrite(Tuple *t, Tuple *def)
{
    Tuple *temp = def->dst;
    if (!IsRegister(temp) || temp->sym->symKind != 3 || Tuple::CmpLeafs(temp, t->src))
        return;
    Tuple *place = t->dst;
    if (place->opcode != 0x4fe)
        return;
    Tuple *address = place->src;
    if (IsRegister(address) && Read_def(address->sym))
        return;
    if (!OpeqSearchForAndOfOpr(def, place))
        return;

    Tuple *store, *merge;
    if (IsRegister(Read_dst(def)) && (_ReadWriteBarrier(), Read_def(def->dst->sym))) {
        store = OptInstrExpr(t);
        if (store->opcode != 0x510)
            return;
        if (!IsRegister(store->src) || !Read_def(store->src->sym))
            return;
        merge = Read_def(store->src->sym);
        if (merge->opcode != 0x532)
            return;
        place = store->dst;
    } else {
        store = t;
        merge = OptInstrExpr(def);
        if (merge->opcode != 0x532)
            return;
    }
    Tuple *found = OpeqSearchForAndOfOpr(merge, place);
    if (!found)
        return;
    for (Tuple *i = SduTreeTop(merge); i != store; i = i->next) {
        if (i != found && (i->flags & 1)) {
            for (Tuple *leaf = i->src; leaf; leaf = leaf->next)
                if (ItfPartialInterf(leaf, place))
                    return;
        }
    }
    {
        Tuple *old;
        Tuple *use = Tuple::FindUse(found, &old);
        Tuple::ReplaceSrcMemOpt(use, old, place);
        Tuple::ReplaceDstMemOpt(found, found->dst, place);
    }
}
