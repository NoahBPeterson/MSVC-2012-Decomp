// build: ltcg
// Collecting the tuples (or induction variables) of a loop that one of the loop optimisations may work on.
// The kind selects the optimisation; the result is the candidate list.
#include "accessors.h"

CHECKED_READ(field_dd8c)
CHECKED_READ(field_de1c)
CHECKED_READ(kind)
CHECKED_READ(type)
CHECKED_READ(src)
CHECKED_READ(bits)
CHECKED_READ(sym)
CHECKED_READ(value)
CHECKED_READ(intrinNum)
CHECKED_READ(next)
CHECKED_READ(cseState)

struct tagSYM;
struct tagBV;
struct tagLOOP;
struct tagBLOCK;
struct tagSBVNEXTPOS { int field_0[4]; };

class Tuple;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
    int IsCompatibleWith(TupleType other) const;
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    unsigned operandFlags;      // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    union {
        tagSYM *sym;            // 0x24
        struct {
            unsigned char field_24;
            unsigned char cseState; // 0x25
        };
    };
    union {
        struct {
            unsigned field_28;  // 0x28
            unsigned field_2c;  // 0x2c
        };
        __int64 value;          // 0x28  (integer constant)
    };
    Tuple *src;                 // 0x30  (memory operand: base register)
    Tuple *dst;                 // 0x34
    char field_38[0x10];
    unsigned short intrinNum;   // 0x48

    static void __fastcall Free(Tuple *t);
    static void __fastcall SwapSrcs(Tuple *t);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char a);
    static Tuple *__fastcall FindSrcSym(Tuple *t, tagSYM *sym);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

__forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind <= 0x1f);
    return kind;
}

__forceinline unsigned char StateOf(Tuple *t)
{
    unsigned char state = t->cseState;
    __assume(state <= 0x1f);
    return state;
}

__forceinline bool IsIntrin(Tuple *t, unsigned short number)
{
    unsigned short intrin = t->intrinNum;
    __assume(intrin < 0x1000);
    return intrin == number;
}

// Kinds 1 and 2: a leaf with a symbol.
__forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    return mask ? mask : 0;
}

// Base types 1 to 4.
__forceinline int IsValueType(const TupleType &type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

struct tagGOPTLIST {
    tagGOPTLIST *next;
    void *item;
};

struct SparseWord {
    unsigned long firstBit;     // 0x00
    unsigned long bits[2];      // 0x04
    SparseWord *next;           // 0x0c
};

struct tagBV { SparseWord *first; };

// The hash entry that describes how an induction variable is computed.
struct IVDef {
    void *field_0;
    unsigned long opcode;       // 0x04
    TupleType type;             // 0x08
    Tuple *operand;             // 0x0c
};

struct tagSYM {
    TupleType type;             // 0x00
    char field_4[4];
    unsigned char kind;         // 0x08
    char field_9[3];
    tagSYM *base;               // 0x0c
    char field_10[8];
    Tuple *def;                 // 0x18
    IVDef *ivDef;               // 0x1c
    unsigned long number;       // 0x20
    int size;                   // 0x24
    int offset;                 // 0x28
    char field_2c[0xe];
    unsigned char flags3a;      // 0x3a
    char field_3b[9];
    tagGOPTLIST *derived;       // 0x44  (of tagSYM)
    char field_48[0x14];
    tagGOPTLIST *defs;          // 0x5c  (of Tuple)
    tagGOPTLIST *uses;          // 0x60
};

struct tagEDGE {
    tagEDGE *next;
    void *field_4;
    void *field_8;
    tagBLOCK *block;            // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    char field_4[8];
    tagEDGE *successors;        // 0x0c
    char field_10[0xc];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
    char field_24[8];
    tagBV *field_2c;            // 0x2c
    tagBV *field_30;            // 0x30
    char field_34[0x20];
    tagBV *field_54;            // 0x54
    char field_58[0x54];
    tagLOOP *loop;              // 0xac
};

struct tagLOOP {
    char field_0[0x10];
    tagBLOCK *preheader;        // 0x10
    tagBLOCK *head;             // 0x14
    tagBLOCK *tail;             // 0x18
    char field_1c[0x10];
    Tuple *field_2c;            // 0x2c
};

struct ThreadState {
    char field_0[0xdd8c];
    tagBV *field_dd8c;
    char field_dd90[0xdda4 - 0xdd90];
    tagBV *field_dda4;
    char field_dda8[0xddc0 - 0xdda8];
    tagGOPTLIST *candidates;    // 0xddc0
    char field_ddc4[0xde14 - 0xddc4];
    tagBV *field_de14;
    tagBV *field_de18;
    tagBV *field_de1c;
    char field_de20[8];
    tagBV *field_de28;
    char field_de2c[0x123f4 - 0xde2c];
    int field_123f4;
};
__declspec(thread) ThreadState tls_0;                // the thread's block
extern TupleType g_103e78fc;

unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
void __fastcall LoptAddCandidate(Tuple *t);
Tuple *__fastcall LoptGetCandidate();
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
unsigned char __fastcall LoptIsInductionVariableSafe(Tuple *t);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
unsigned char __fastcall LoptIsLengthened(Tuple *t);
unsigned char __fastcall LoptIsLoopLiveIn(Tuple *t);
unsigned char __fastcall LoptIsLoopLiveOut(Tuple *t);
unsigned char __fastcall LoptHasNonBasicIncrement(Tuple *t);
unsigned char __fastcall LoptCanWidenInductionVariable(Tuple *t);
unsigned char __fastcall GCAddIsInteriorPointer(Tuple *t);
unsigned char __fastcall GoptInstrDominates(Tuple *a, Tuple *b);
int __fastcall LoptSymIsBadSRCandidateMul(tagSYM *sym);
int __fastcall LoptSrcIsBadSRCandidateMul(Tuple *t);
Tuple *__fastcall LoptGetInitValue(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptGetSubsumeInfo(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptGetArg(int n, Tuple *call);
Tuple *__fastcall LoptFindSymSet(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);

extern const unsigned long BIT_masks[64][2];

// The bodies of what LoptFindCandidates calls: the link sees which registers each leaves alone, and that it only reads.

// As in subsumption.cpp.
__declspec(noinline) unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit)
{
    SparseWord *n = bv->first;
    while (n && n->firstBit < (bit & ~63))
        n = n->next;
    if (!n || n->firstBit != (bit & ~63))
        return 0;
    return ((n->bits[0] & BIT_masks[bit & 63][0]) | (n->bits[1] & BIT_masks[bit & 63][1])) != 0;
}

static __forceinline bool Overlaps(const tagSYM *a, const tagSYM *b)
{
    return a == b || (a->base == b->base && a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// As in findsrcsym.cpp.
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (Overlaps(s, sym))
                break;
        }
    return leaf;
}

// As in equivtype.cpp.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

// As in livein.cpp.
__declspec(noinline) unsigned char __fastcall LoptCanWidenInductionVariable(Tuple *t)
{
    tagSYM *sym = t->sym;
    if ((*(unsigned short *)&t->type & 0xfff) >= sym->size)
        return SbvTestBit(tls_0.field_dda4, sym->number) != 0;
    return 0;
}

__forceinline unsigned char TestBit(tagBV *bv, unsigned long bit)
{
    SparseWord *n = bv->first;
    while (n && n->firstBit < (bit & ~63))
        n = n->next;
    if (!n || n->firstBit != (bit & ~63))
        return 0;
    return ((n->bits[0] & BIT_masks[bit & 63][0]) | (n->bits[1] & BIT_masks[bit & 63][1])) != 0;
}

__declspec(noinline) unsigned char __fastcall LoptIsRegionConstant(Tuple *t)
{
    unsigned long kindBit = 1UL << t->kind;
    if ((kindBit & 0x180) || (kindBit & 0x18))
        return 1;
    if (t->kind != 2)
        return 0;
    tagSYM *sym = t->sym;
    if (!(sym->flags3a & 2)) {
        if (sym->def || TestBit(tls_0.field_de14, sym->number))
            return 0;
        if (sym->kind == 3 && !SbvTestBit(tls_0.field_de28, sym->number))
            return 0;
    }
    return 1;
}

__declspec(noinline) unsigned char __fastcall LoptIsInductionVariableSafe(Tuple *t)
{
    if (IsSymLeaf(t)) {
        tagSYM *sym = t->sym;
        if (TestBit(tls_0.field_dd8c, sym->number) && (sym->ivDef || SbvTestBit(tls_0.field_de18, sym->number)))
            return 1;
    }
    return 0;
}

// A second caller, so that the link does not write the constant into EquivType.
bool SameType(Tuple *a, Tuple *b)
{
    return TupleType::EquivType(a->type, b->type);
}

// @ 0x1010e7f0 forced speed off; counts entry=1000000000 fill L225#1=9/1 L2#1=99/1 L273#1=1/999 L274#1=1/9 L280#2=8/500 L247#1=1/9 L248#1=7/9999 L11#1=5/999 L50#1=9/8 L51#1=1/0 L13#1=1/50 L201#1=1/200 L200#1=2/1 L202#1=8/5 L204#1=5/99 L223#1=99999/1 L204#3=1/999 L206#1=1/99 L211#1=7/3 L211#2=1/9 L211#5=1/99 L182#1=2/50 L183#1=7/2 L186#1=99/1 L186#2=3/2 L186#3=1/99 L186#4=2/3 L188#1=99/3 L189#1=1/7 L65#1=1/6 L67#1=4/1 L85#1=2/999 L86#1=1/30 L94#1=8/3 L16#1=1/999 L19#1=9/8 L21#2=3/2 L128#1=999/2 L136#2=7/3 L100#1=9999/1 L102#1=9999/3 L111#2=7/3 L215#2=99/1 L21#1=999/4 L29#1=688/1 L36#1=2/3 L38#1=6/5 L43#2=1/99 L43#3=9999/2 L43#4=3/2 L72#1=5/7 L74#1=8/9 L79#3=999/4 L79#6=3/7 L183#2=3/2 L295#3=1/8 bi@985.0=0:0:0 v@1=2:297000000,4:4410000,6:1750000,8:680000000,10:82400,11:6790000 v@2=1:250000000000,2:8240000000,4:8240000000,5:17700000000,6:133000000 v@3=1:23100000000,2:314000000,4:3720000000,6:46600000000,8:466000000,9:23100000000 v@4=1:1,2:6240000,4:1280,6:674000,7:17800; reg t2127 eax; reg t2159 eax; reg t2136 eax; reg _factorSym$1 eax; reg _cmp$1 edi; prio _derived$1 80; reg _derived$1 edi; reg t2171 eax; reg t2219#2 eax
tagGOPTLIST *__fastcall LoptFindCandidates(tagLOOP *loop, int kind)
{
    if (!Read_field_dd8c(&tls_0)->first)
        return 0;

    tagSBVNEXTPOS pos;
    switch (kind) {
    case 4: {
        // induction variables: give each one that needs it a copy in the preheader
        tagBLOCK *preheader = loop->preheader;
        Tuple *where = preheader->first->next;
        for (unsigned long key = SbvNextEx(Read_field_dd8c(&tls_0), &pos); key != -1; key = SbvNextEx(0, &pos)) {
            tagSYM *basic = SymKeyToSym(key);
            if (!SbvTestBit(preheader->field_2c, key))
                continue;
            tagGOPTLIST *derived;
            for (derived = basic->derived; derived; derived = derived->next) {
                tagSYM *other = (tagSYM *)derived->item;
                IVDef *def = other->ivDef;
                if (SbvTestBit(preheader->field_54, other->number)) {
                    Tuple *a = def->operand->next;
                    if (IsSymLeaf(a) && a->sym->def)
                        continue;
                    Tuple *copy = Tuple::MakeUnary(0x510, def->type, def->operand, def->operand->next,
                                                   Tuple::InsertBefore, where);
                    copy->cseState = 9;
                    break;
                }
            }
            if (!derived && SbvTestBit(preheader->field_30, key)) {
                Tuple *t = Tuple::MakeSym(0x4fc, basic->type, basic);
                Tuple *copy = Tuple::MakeUnary(0x510, t->type, t, t, Tuple::InsertBefore, where);
                copy->cseState = 0x10;
            }
        }
        // an add or subtract followed by the copy back into its own operand: the pair needs no work
        for (unsigned long key = SbvNextEx(Read_field_dd8c(&tls_0), &pos); key != -1; key = SbvNextEx(0, &pos)) {
            tagSYM *sym = SymKeyToSym(key);
            for (tagGOPTLIST *node = sym->defs; node; node = node->next) {
                Tuple *copy = (Tuple *)node->item;
                if (copy->opcode == 0x510 && copy->cseState != 0xe
                    && (copy->prev->opcode == 0x52c || copy->prev->opcode == 0x52d)
                    && !Tuple::CmpLeafs(copy->src, copy->prev->dst)
                    && !Tuple::CmpLeafs(copy->dst, copy->prev->src)) {
                    copy->cseState = 4;
                    copy->prev->cseState = 4;
                }
            }
        }
        for (Tuple *t = preheader->first->next; t != preheader->last; t = t->next) {
            if (t->opcode == 0x510 && t->cseState != 1) {
                if (tls_0.field_123f4 && Read_kind(t->src) == 3)
                    break;
                if (LoptIsInductionVariable(t->dst)) {
                    tagGOPTLIST *defs = t->dst->sym->defs;
                    if (defs && !defs->next && ((Tuple *)defs->item)->opcode == 0x510
                        && StateOf((Tuple *)defs->item) == 4)
                        LoptAddCandidate(t);
                }
            }
        }
        break;
    }
    case 1: {
        // strength reduction: additions and multiplications of an induction variable
        for (tagBLOCK *block = loop->head; block != loop->tail->next; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (Read_cseState(t) == 4)
                    t->cseState = 0;
            }
        }
        // an add or subtract followed by the copy back into its own operand: the pair needs no work
        for (unsigned long key = SbvNextEx(Read_field_dd8c(&tls_0), &pos); key != -1; key = SbvNextEx(0, &pos)) {
            tagSYM *sym = SymKeyToSym(key);
            for (tagGOPTLIST *node = sym->defs; node; node = node->next) {
                Tuple *copy = (Tuple *)node->item;
                if (copy->opcode == 0x510 && copy->cseState != 0xe
                    && (copy->prev->opcode == 0x52c || copy->prev->opcode == 0x52d)
                    && !Tuple::CmpLeafs(copy->src, copy->prev->dst)
                    && !Tuple::CmpLeafs(copy->dst, copy->prev->src)) {
                    copy->cseState = 4;
                    copy->prev->cseState = 4;
                }
            }
        }
        for (tagBLOCK *block = loop->head; block != loop->tail->next; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                switch (t->cseState) {
                case 1:
                case 2:
                case 0x12:
                    continue;
                }
                unsigned char flags = t->flags;
                if (flags & 0x40)
                    break;
                if (!IsValueType(t->type))
                    continue;
                switch (t->opcode) {
                case 0x52d:
                    if (t->type.BaseType() == 2 && LoptIsLengthened(t->dst)) {
                        Tuple *init = LoptGetInitValue(t->src, loop);
                        if (init->kind != 7 || Read_kind(Read_next(t->src)) != 7 || Read_value(init) < Read_value(Read_next(t->src))) {
                            Tuple::Free(init);
                            continue;
                        }
                        Tuple::Free(init);
                    }
                    // fall through
                case 0x52c: {
                    Tuple *sum = t->src;
                    if (!(LoptIsInductionVariableSafe(sum) && LoptIsRegionConstant(sum->next))) {
                        if (t->opcode != 0x52c || !LoptIsRegionConstant(sum)
                            || !LoptIsInductionVariableSafe(sum->next))
                            continue;
                        Tuple::SwapSrcs(t);
                    }
                    if (GCAddIsInteriorPointer(t) || t->cseState == 4)
                        continue;
                    sum = t->src;
                    if (LoptHasNonBasicIncrement(sum) || !LoptIsLoopLiveIn(sum))
                        continue;
                    if (!Read_sym(t->src)->type.IsCompatibleWith(sum->type))
                        continue;
                    break;
                }
                case 0x52e: {
                    Tuple *factor = t->src;
                    if (LoptIsInductionVariableSafe(factor) && LoptIsRegionConstant(factor->next)) {
                        if (LoptSymIsBadSRCandidateMul(factor->sym))
                            continue;
                        factor = t->src;
                        if (LoptSrcIsBadSRCandidateMul(factor))
                            continue;
                        tagSYM *factorSym = factor->sym;
                        tagBV *bv = Read_field_de1c(&tls_0);
                        if (SbvTestBit(bv, factorSym->number) || SbvTestBit(bv, t->dst->sym->number))
                            continue;
                    } else if (LoptIsRegionConstant(factor) && LoptIsInductionVariableSafe(factor->next)) {
                        if (LoptSymIsBadSRCandidateMul(t->src->next->sym))
                            continue;
                        factor = t->src;
                        if (LoptSrcIsBadSRCandidateMul(factor->next))
                            continue;
                        tagSYM *factorSym = factor->next->sym;
                        tagBV *bv = Read_field_de1c(&tls_0);
                        if (SbvTestBit(bv, factorSym->number) || SbvTestBit(bv, t->dst->sym->number))
                            continue;
                        Tuple::SwapSrcs(t);
                    } else {
                        continue;
                    }
                    break;
                }
                case 0x514: {
                    if ((unsigned short)(t->type.bits & 0xfff) != 8)
                        continue;
                    Tuple *narrow = t->src;
                    if (!LoptIsInductionVariableSafe(narrow) || !LoptCanWidenInductionVariable(narrow))
                        continue;
                    if (TupleType::EquivType(t->type, g_103e78fc)) {
                        tagSYM *narrowSym = narrow->sym;
                        if (((Read_bits(&Read_src(t)->type) & 0x1f000) == 0x2000 && !(flags & 4))
                            || ((Read_bits(&Read_src(t)->type) & 0x1f000) == 0x1000 && (narrowSym->type.bits & 0x1f000) == 0x2000)) {
                            SbvClrBit(tls_0.field_dda4, narrowSym->number);
                            continue;
                        }
                    }
                    break;
                }
                default:
                    continue;
                }
                LoptAddCandidate(t);
                t->flags |= 0x40;
            }
        }
        break;
    }
    case 2: {
        // linear function test replacement: comparisons of an induction variable that leave the loop
        for (tagBLOCK *from = loop->head; from != loop->tail->next; from = from->next) {
            for (Tuple *cmp = from->first->next; cmp != from->last; cmp = cmp->next) {
                if (cmp->opcode != 0x53d || !IsValueType(cmp->type))
                    continue;
                if (!(LoptIsInductionVariable(cmp->src) && LoptIsRegionConstant(cmp->src->next))
                    && !(LoptIsRegionConstant(cmp->src) && LoptIsInductionVariable(cmp->src->next)))
                    continue;
                for (tagEDGE *edge = from->successors; edge; edge = edge->next) {
                    if (edge->block->loop != loop) {
                        LoptAddCandidate(cmp);
                        break;
                    }
                }
            }
        }
        break;
    }
    case 3: {
        // loads and stores through an induction variable, including body copies and fills
        for (tagBLOCK *body = loop->head; body != loop->tail->next; body = body->next) {
            for (Tuple *access = body->first->next; access != body->last; access = access->next) {
                if (access->opcode == 0x510) {
                    if (access->dst->kind != 6 || !LoptIsInductionVariable(access->dst->src)
                        || Tuple::QuerySideEffectHelper(access, 1))
                        continue;
                    if (!LoptIsRegionConstant(access->src)) {
                        Tuple *load;
                        if (access->prev->opcode == 0x512 && KindOf(access->prev->src) == 6
                            && !Tuple::CmpLeafs(access->prev->dst, access->src)
                            && LoptIsInductionVariable(access->prev->src->src)
                            && !Tuple::QuerySideEffectHelper(access->prev, 1))
                            load = access->prev->src;
                        else if ((access->type.BaseType() == 6 || access->type.BaseType() == 7) && access->src->kind == 6
                                 && LoptIsInductionVariable(access->src->src)
                                 && !Tuple::QuerySideEffectHelper(access->src, 1))
                            load = access->src;
                        else
                            continue;
                        if (ItfPartialInterf(access->dst, load))
                            continue;
                    }
                    LoptAddCandidate(access);
                } else if (access->kind == 0x12) {
                    // body copies and fills
                    if (IsIntrin(access, 0xad)) {
                        if (LoptIsInductionVariable(LoptGetArg(1, access))
                            && LoptIsRegionConstant(LoptGetArg(2, access))
                            && LoptIsRegionConstant(LoptGetArg(3, access)))
                            LoptAddCandidate(access);
                    } else if (IsIntrin(access, 0xac)) {
                        if (LoptIsInductionVariable(LoptGetArg(1, access))
                            && LoptIsInductionVariable(LoptGetArg(2, access))
                            && LoptIsRegionConstant(LoptGetArg(3, access))) {
                            Tuple *to = LoptFindSymSet(access->src);
                            if (!ItfPartialInterf(to, LoptFindSymSet(access->dst)))
                                LoptAddCandidate(access);
                        }
                    }
                }
            }
        }
        break;
    }
    case 5: {
        // copies in the entry that a later statement subsumes
        tagBLOCK *entry = loop->preheader;
        for (Tuple *copy = entry->first->next; copy != entry->last; copy = copy->next) {
            if (copy->opcode != 0x510)
                continue;
            Tuple *src = copy->src;
            if (!LoptIsInductionVariable(src) || !LoptGetSubsumeInfo(copy->dst, loop))
                continue;
            tagSYM *ivSym = src->sym;
            tagGOPTLIST *defs = ivSym->defs;
            if (!defs || defs->next || ((Tuple *)defs->item)->cseState != 4
                || !GoptInstrDominates(copy, (Tuple *)defs->item))
                continue;
            LoptAddCandidate(copy);
            // used again before the loop: take it back
            Tuple *end = loop->field_2c->next;
            for (Tuple *use = copy->next; use != end; use = use->next) {
                if ((use->flags & 1) && Tuple::FindSrcSym(use, ivSym)) {
                    LoptGetCandidate();
                    break;
                }
            }
        }
        break;
    }
    default: {
        // copies in the preheader into induction variables that stay inside the loop
        tagBLOCK *before = loop->preheader;
        for (Tuple *t = before->first->next; t != before->last; t = t->next) {
            if (t->opcode != 0x510)
                continue;
            Tuple *dst = t->dst;
            if (!LoptIsInductionVariable(dst) || LoptIsLoopLiveOut(dst))
                continue;
            tagSYM *sym = dst->sym;
            if (!(sym->flags3a & 1) || !sym->uses)
                continue;
            IVDef *def = sym->ivDef;
            if (!def)
                continue;
            Tuple *step = def->operand->next;
            switch (def->opcode) {
            case 0x539:
                LoptAddCandidate(t);
                break;
            case 0x53a:
                if (step->kind == 7)
                    LoptAddCandidate(t);
                break;
            case 0x53b:
                if (step->kind == 7 && step->value > 0 && !(step->value & (step->value - 1)))
                    LoptAddCandidate(t);
                break;
            }
        }
        break;
    }
    }
    return tls_0.candidates;
}
