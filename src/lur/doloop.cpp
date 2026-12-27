// build: ltcg /Ob1
#include "context.h"
enum TyBaseType { TyInteger = 2 };
enum TyFEAlign { TyDefaultAlign = 0 };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    union {
        unsigned bits;
        struct { unsigned width : 12; unsigned base : 5; };
    };
    TupleType(TyBaseType base, unsigned short width) { Init(base, width, TyDefaultAlign); }
    TupleType(TyBaseType, unsigned short, TyFEAlign);
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)width; }
};

TupleType::TupleType(TyBaseType base, unsigned short width, TyFEAlign align)
{
    Init(base, width, align);
}

void TupleType::Init(TyBaseType base, unsigned short width, TyFEAlign)
{
    bits = ((base & 31) << 12) | (width & 0xfff);
}

class Tuple;
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);
struct CondSetter {
    unsigned field_0;
    CondSetter *next;
    char field_8[8];
    Tuple *instr;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    char field_1c[8];
    tagSYMBOL *symbol;
    union {
        __int64 ival;
        struct { unsigned field_28; tagSYMBOL *labelSymbol; };
    };
    Tuple *src, *dst;
    int field_38;
    CondSetter *condSetters;

    Tuple *get_src1() const { return src; }
    Tuple *get_src2() const { return src->next; }
    unsigned char get_kind() const { return kind; }
    TupleType &get_tupleType() { return type; }
    void set_labelSymbol(tagSYMBOL *sym) { symbol = sym; }

    static Tuple *FindPrevInstrBB(Tuple *);
    static int CmpLeafs(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static void RemoveFromBranchList(Tuple *, Tuple *);
    static Tuple *AddToBranchList(Tuple *, Tuple *);
    static __int64 FixIval(__int64, TupleType);
};

struct LoopBlock {
    char field_0[0x1c];
    Tuple *first, *last;
};
struct PrimaryIV {
    char field_0[0x38];
    Tuple *initialValue;
    char field_3c[8];
    Tuple *stride, *variable;
};
struct tagSEC {
    Tuple *variable, *stride;
    char field_8[12];
    tagSEC *next;
};
struct tagLOOP {
    char field_0[0xc];
    LoopBlock *guard, *preheader, *header, *latch;
    char field_1c[0x24];
    PrimaryIV *primary;
    tagSEC *secondary;
    Tuple *bound;
};

int __fastcall ItfPartialInterf(Tuple *, Tuple *);
Tuple *__fastcall ItfDefInRange(Tuple *, Tuple *, Tuple *);
TupleType __fastcall type_aryth(TupleType, TupleType);
void __fastcall PogoHandleLateIntrinsicBranch(Tuple *, int);

static __forceinline unsigned integralType(const TupleType &type)
{
    unsigned mask = (1u << ((type.bits >> 12) & 31)) & 0x1e;
    if (!mask) return 0;
    return mask;
}

// @ 0x101d3580 forced reg src ecx; reg t998 esi; reg t1001 eax
int __fastcall LurTransformDoLoopWithOneIfIteration(tagLOOP *loop)
{
    Tuple *iv = loop->primary->variable;
    Tuple *bound = loop->bound;
    Tuple *guard = Tuple::FindPrevInstrBB(loop->guard->last);
    if (!guard || guard->kind != 0x11)
        return 0;

    int count = 0;
    for (CondSetter *s = guard->condSetters; s; s = s->next)
        ++count;
    if (count != 1)
        return 0;
    Tuple *test = guard->condSetters->instr;
    if (!test || test->opcode != 0x53d || !integralType(test->type))
        return 0;

    Tuple *def = test;
    while ((def = Tuple::FindPrevInstrBB(def)) != 0) {
        if (def->dst && !Tuple::CmpLeafs(iv, def->dst))
            break;
        for (Tuple *dst = def->dst; dst; dst = dst->next)
            if (ItfPartialInterf(iv, dst))
                return 0;
    }
    if (!def || def->opcode != 0x510)
        return 0;
    Tuple *start = def->src;
    if (ItfDefInRange(def->next, test->prev, start))
        return 0;

    unsigned char direction = loop->primary->stride->ival == 1 ? 3 : 4;
    unsigned char condition = guard->condition & 31;
    Tuple *backEdge = loop->latch->last->prev;
    Tuple *oldLabel = backEdge->src->symbol->label;
    Tuple *label = loop->latch->first->next;
    Tuple *loopTest = backEdge->condSetters->instr;
    Tuple *limit;
    if (!Tuple::CmpLeafs(iv, loopTest->src))
        limit = loopTest->src->next;
    else if (!Tuple::CmpLeafs(iv, loopTest->src->next))
        limit = loopTest->src;
    else
        return 0;

    Tuple *where = guard->next;
    Tuple *cmp = Tuple::MakeTmpCompare(0x53d, type_aryth(bound->type, start->type), bound, limit, Tuple::InsertBefore, where);
    Tuple *limitBranch = Tuple::MakeBranch(0x546, condition, label, cmp->dst, cmp, Tuple::InsertBefore, where);
    cmp = Tuple::MakeTmpCompare(0x53d, type_aryth(bound->type, start->type), bound, start, Tuple::InsertBefore, where);
    Tuple *startBranch = Tuple::MakeBranch(0x546, direction, label, cmp->dst, cmp, Tuple::InsertBefore, where);
    if (tlsContext.profileMode == 2) {
        PogoHandleLateIntrinsicBranch(limitBranch, 0);
        PogoHandleLateIntrinsicBranch(startBranch, 0);
    }

    Tuple::MakeUnary(0x510, iv->type, iv, bound, Tuple::InsertAfter, loop->preheader->first);
    TupleType diffType(TyInteger, iv->type.size());
    for (tagSEC *sec = loop->secondary; sec; sec = sec->next) {
        Tuple *delta;
        if (loop->primary->stride->ival == 1)
            delta = Tuple::MakeTmpBinary(0x52d, diffType, bound, loop->primary->initialValue, Tuple::InsertAfter, loop->preheader->first);
        else
            delta = Tuple::MakeTmpBinary(0x52d, diffType, loop->primary->initialValue, bound, Tuple::InsertAfter, loop->preheader->first);
        Tuple *src = delta->get_src1();
        if (src->kind == 7) {
            Tuple::FixIval(delta->get_src1()->ival, diffType);
            src = delta->get_src1();
        }
        if (src->next->get_kind() == 7)
            Tuple::FixIval(delta->get_src2()->ival, diffType);
        if (diffType.size() != sec->variable->get_tupleType().size())
            delta = Tuple::MakeTmpUnary(0x514, sec->variable->get_tupleType(), delta->dst, Tuple::InsertAfter, delta);
        Tuple *scaled = Tuple::MakeTmpBinary(0x52e, sec->variable->get_tupleType(), delta->dst, sec->stride, Tuple::InsertAfter, delta);
        Tuple *sum = Tuple::MakeTmpBinary(0x52c, sec->variable->get_tupleType(), scaled->dst, sec->variable, Tuple::InsertAfter, scaled);
        Tuple::MakeUnary(0x510, sec->variable->get_tupleType(), sec->variable, sum->dst, Tuple::InsertAfter, sum);
    }

    Tuple::RemoveFromBranchList(oldLabel, backEdge);
    tagSYMBOL *newTarget = label->labelSymbol;
    backEdge->get_src1()->set_labelSymbol(newTarget);
    Tuple::AddToBranchList(label, backEdge);
    if (tlsContext.profileMode == 2 && !oldLabel->src)
        oldLabel->field_38 = 0;
    return 1;
}
