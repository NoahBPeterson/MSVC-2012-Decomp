// Operand equality (opeq.obj): when an instruction only stores what the instruction before it computed from the same
// place, the two become one read-modify-write operation, `x = x op y`.
#include "accessors.h"

enum tagMEMPOOL { MEMPOOL_DEFAULT };
enum FPMOperation { FPM_1 = 1, FPM_3 = 3 };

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
    int field_1c[2];
    tagSYM *sym;                                // 0x24
    tagSYM *reg;                                // 0x28
    int field_2c;
    Tuple *src;                                 // 0x30
    Tuple *dst;                                 // 0x34

    static Tuple *__fastcall MakeBinary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b,
                                        void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpReg(TupleType type);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall ChangeLeafType(Tuple *leaf, TupleType type);
    static Tuple *__fastcall Volatilize(Tuple *t, int how);
    static Tuple *__fastcall ReplaceSrcMemOpt(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall ReplaceDstMemOpt(Tuple *t, Tuple *old, Tuple *nw);
    static void __fastcall Replace(Tuple *t, Tuple *nw);
    static void __fastcall CopyDebugTags(Tuple *to, Tuple *from);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static int __fastcall ReadsVolatile(Tuple *t);
};

// What deep_opeq looks for below an instruction, and what it found.
struct deep_search_info {
    Tuple *store;                               // 0x00  the instruction that stores the result
    Tuple *dst;                                 // 0x04  where to, the operand to look for
    Tuple *found;                               // 0x08  the instruction that reads it
    Tuple *foundSrc;                            // 0x0c  its operand
    int added;                                  // 0x10  there is an addition on the way to it
    unsigned opcode;                            // 0x14  the operation that the instructions on the way may be
};

Tuple *__fastcall nop_const(Tuple *t);
Tuple *__fastcall opeq_optimize(Tuple *t);
int __fastcall opeq_tryToCreateOpeq(Tuple *t, Tuple *def);
void __fastcall opeq_xform(Tuple *t, Tuple *a, Tuple *b, Tuple *def);
unsigned long __fastcall MapOpcode(unsigned long opcode);
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation operation);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);

CHECKED_READ(kind)
CHECKED_READ(def)
CHECKED_READ(store)

static __forceinline int IsReg(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsOperand(const Tuple *t) { return ((1 << t->kind) & 0xffe) != 0; }

static __forceinline bool IsFloat(const TupleType &type) { return (type.bits & 0x1f000) == 0x5000; }

// Is the operand a register temporary with one definition?
static __forceinline bool HasOneDef(const Tuple *t)
{
    return t->kind == 1 && t->reg && t->sym->symKind == 3 && Read_def(t->sym);
}

// Look for the place that the instruction stores to among the operands of t and of the instructions that compute them, as
// long as these do the same operation; in a sum, additions and subtractions may be mixed.
// @ 0x1004e1d0 forced 0,7,8,9,12,13,14,15,19,20,21,17,18,22,24,25,26,27,28,29,1,2,3,4,5,6~,10,11~,23,16
int __fastcall deep_opeq(Tuple *t, int added, deep_search_info *info)
{
    if (IsOperand(t)) {
        if (t->kind != 1 || !t->reg || t->sym->symKind != 3)
            return 0;
        t = t->sym->def;
        if (!t || !t->src || !t->src->next)
            return 0;
    }
    if (t->opcode == 0x52c)
        added = 1;
    if (info->opcode != t->opcode && (t->opcode != 0x52d || info->opcode != 0x52c))
        return 0;

    if (t->opcode != 0x52d && t->opcode != 0x534) {
        if (info->store->type.IsCompatibleWith(t->src->next->type) && !Tuple::CmpLeafs(info->dst, t->src->next)) {
            info->foundSrc = t->src->next;
            info->found = t;
            info->added = added;
            return 1;
        }
    }
    if (Read_store(info)->type.IsCompatibleWith(t->src->type) && !Tuple::CmpLeafs(info->dst, t->src)) {
        info->foundSrc = t->src;
        info->found = t;
        info->added = added;
        return 1;
    }

    if (IsFloat(t->type) && !FPMOperationIsAllowed(FPM_1))
        return 0;
    if (deep_opeq(t->src, added, info))
        return 1;
    if (t->opcode != 0x52d && t->opcode != 0x534 && deep_opeq(t->src->next, added, info))
        return 1;
    return 0;
}

// @ 0x1004de80 forced 0,1,3,8,46,4,5,6,7,13,14,15,17,27,28,29,30,32,34,35,36,38,42,9,10,11,12,19,20,21,22,23,18,25,26,2~,16,39,40,41,37,31,24,44,45,43,33; frame align pad; reg _value$1#1 ecx; reg t736 ecx
void __fastcall opeq_tuple(Tuple *t, deep_search_info *info)
{
    for (;;) {
        if (IsFloat(t->type) && Read_kind(t->dst) != 1)
            return;

        // the instruction that computes what t stores
        Tuple *src = t->src;
        Tuple *def;
        if (HasOneDef(src)) {
            def = src->sym->def;
        } else {
            def = t->prev;
            if (!IsReg(src) || !(def->flags & 1) || !def->dst || !IsReg(def->dst) || def->dst->sym != src->sym)
                return;
        }

        unsigned opcode = def->opcode;
        info->store = t;
        switch (opcode) {
        case 0x52c:
        case 0x52e:
        case 0x531:
        case 0x532:
            info->opcode = opcode;
            break;
        case 0x52d:                             // a difference counts as a sum: see deep_opeq
            info->opcode = 0x52c;
            break;
        case 0x533:
            if (t->type.IsCompatibleWith(def->src->next->type) && !Tuple::CmpLeafs(t->dst, def->src->next)) {
                opeq_xform(t, def->src->next, def->src, def);
                return;
            }
        case 0x530:
        case 0x537:
            if (t->type.IsCompatibleWith(def->src->type) &&
                (def->opcode != 0x537 || t->type.bits == def->src->type.bits) &&
                !Tuple::CmpLeafs(t->dst, def->src)) {
                opeq_xform(t, def->src, def->src->next, def);
                return;
            }
            if (!opeq_tryToCreateOpeq(t, def))
                return;
            continue;
        default:
            return;
        }
        info->dst = t->dst;
        info->added = 0;
        if (deep_opeq(def, 0, info)) {
            Tuple *value = t->src;
            if (!HasOneDef(value)) {
                value = Tuple::MakeTmpReg(def->dst->type);
                Tuple *copy = Tuple::MakeUnary(0x510, def->type, def->dst,
                                               Tuple::ChangeLeafType(Tuple::Copy(t->dst, MEMPOOL_DEFAULT), def->type),
                                               Tuple::InsertAfter, t);
                Tuple::ReplaceDstMemOpt(def, def->dst, value);
                Tuple::Volatilize(copy, 0);
                SymSetSyDef(value->sym, def);
            }
            Tuple *opeq = Tuple::MakeBinary(def->opcode, t->type, t->dst, t->dst, value, 0, 0);
            if (Tuple::ReadsVolatile(t->dst))
                Tuple::Volatilize(opeq, 0);
            Tuple::CopyDebugTags(opeq, t);
            Tuple::Replace(t, opeq);
            if (def->opcode == 0x52d || info->added)
                opeq->opcode = MapOpcode(0x52c);
            if (IsFloat(info->found->type) && info->found->opcode == 0x52c &&
                !FPMOperationIsAllowed(FPM_3))
                info->found->opcode = MapOpcode(0x52e);
            Tuple::ReplaceSrcMemOpt(info->found, info->foundSrc, nop_const(info->found));
            opeq_optimize(opeq);
            return;
        }
        if (!opeq_tryToCreateOpeq(t, def))
            return;
    }
}
