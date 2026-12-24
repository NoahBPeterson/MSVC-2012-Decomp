// Making, combining and counting with the loop optimiser's induction variables (globlopt.obj).
struct tagBV;
struct tagFUNC;
struct tagLOOP;
class Tuple;

enum tagMEMPOOL { MEMPOOL_0 = 0 };

class TupleType {
public:
    unsigned bits;                          // bits 12..16: the base type
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    char pad_0[0xb];
    unsigned char flags_b;                  // 0x0b
    char pad_c[0xc];
    void *field_18;                         // 0x18
    char pad_1c[4];
    unsigned long bit;                      // 0x20  its number in the loop's bit vectors
    char pad_24[0x10];
    tagSYM *nextMade;                       // 0x34  the next symbol LoptMakeIVorRC made, -1 at the end
    char pad_38[2];
    unsigned short flags;                   // 0x3a  1: induction variable, 2: region constant, 4: needs a register
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // 0x04
    unsigned long opcode;                   // 0x08
    unsigned char kind;                     // 0x0c
    unsigned char flags;
    char pad_e[2];
    TupleType type;                         // 0x10
    int field_14;
    Tuple *prev;                            // 0x18
    char pad_1c[8];
    tagSYM *sym;                            // 0x24
    char pad_28[8];
    Tuple *src;                             // 0x30
    Tuple *dst;                             // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Free(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeHshSym(unsigned long op, TupleType type, Tuple *a, Tuple *b);
    static Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
};

struct IVCombineData {
    Tuple *tuple;                           // 0x00
    tagSYM *sym;                            // 0x04
    Tuple *increment;                       // 0x08
    void *block;                            // 0x0c
    unsigned char field_10;
    unsigned char isLiveOut;                // 0x11
    int useCount;                           // 0x14
    unsigned char replaced;                 // 0x18
};

extern __declspec(thread) tagBV *tls_dd8c;
extern __declspec(thread) tagBV *tls_dd94;
extern __declspec(thread) tagBV *tls_dda4;
extern __declspec(thread) tagSYM *tls_ddd0;  // the first and the last symbol LoptMakeIVorRC made
extern __declspec(thread) tagSYM *tls_ddd4;
extern __declspec(thread) tagBV *tls_de14;
struct LoptState {
    char pad_0[0xdde0];
    Tuple *calcList;                        // 0xdde8 of the thread's block: the end of the calculator's list
};
extern __declspec(thread) LoptState tls_8;

unsigned long LoptTranslateOpcode(unsigned long op);
unsigned char LoptIsRegionConstant(Tuple *t);
unsigned char LoptRegionConstRequiresReg(Tuple *t);
unsigned char LoptCanWidenInductionVariable(Tuple *t);
void SbvSetBit(tagBV *bv, unsigned long bit);
void HshAddToKillList(tagSYM *sym, tagSYM *killed);
void LoptCalcClear();
Tuple *LoptCalcBinary(Tuple *a, Tuple *b, unsigned long op);
Tuple *LoptGetCommonBase(Tuple *sum, Tuple *a, Tuple *b, Tuple *step, unsigned long op, tagLOOP *loop,
                         tagFUNC *func);
void LoptReplaceInductionVariable(tagLOOP *loop, Tuple *iv, Tuple *base, Tuple *difference, int *count);
Tuple *LoptGetCandidate();
void LoptAddScratch(Tuple *t);
Tuple *SduReplicatePureTree(tagSYM *sym, Tuple **first, Tuple **last);
Tuple *OptInstrExpr(Tuple *t);

// @ 0x1015e210 forced 0,24,1,2,4,12,19,20,21,22,23,3,5,6,7,8,9,10,11,18,13,14,15,17,16~; frame align pad; reg _flags$1 ecx; reg _state$1 eax
Tuple *LoptMakeIVorRC(TupleType type, unsigned long op, Tuple *a, Tuple *b)
{
    op = LoptTranslateOpcode(op);
    Tuple *made = Tuple::MakeHshSym(op, type, a, b);
    tagSYM *sym = made->sym;
    unsigned state = sym->flags;
    __assume(state < 0x10000);
    if (!(state & 3)) {
        if (tls_ddd0 != (tagSYM *)-1)
            tls_ddd4->nextMade = sym;
        else
            tls_ddd0 = sym;
        tls_ddd4 = sym;
        sym->nextMade = (tagSYM *)-1;
        if (LoptIsRegionConstant(a) && (!b || LoptIsRegionConstant(b))) {
            sym->flags |= 2;
            unsigned needsReg = LoptRegionConstRequiresReg(a) || (b && LoptRegionConstRequiresReg(b));
            unsigned flags = sym->flags;
            sym->flags = (unsigned short)(((needsReg << 2 ^ flags) & 4) ^ flags);
            SbvSetBit(tls_dd94, sym->bit);
        } else {
            sym->flags |= 1;
            unsigned long bit = sym->bit;
            SbvSetBit(tls_dd8c, bit);
            SbvSetBit(tls_de14, bit);
            sym->flags_b |= 4;
            if (LoptCanWidenInductionVariable(a)
                && (!b || ((b->type.bits & 0x1f000) == 0x1000 && (a->type.bits & 0x1f000) == 0x1000) || b->kind == 7))
                SbvSetBit(tls_dda4, sym->bit);
        }
        if ((1 << a->kind) & 6)
            HshAddToKillList(a->sym, sym);
        if (b && ((1 << b->kind) & 6))
            HshAddToKillList(b->sym, sym);
    }
    return made;
}

// Checked reads: the assertion keeps each read a value of its own (docs/codegen.md, *Reading fields*).
static __forceinline unsigned long Opcode(Tuple *t)
{
    __assume(t != 0);
    return t->opcode;
}
static __forceinline Tuple *Src(Tuple *t)
{
    __assume(t != 0);
    return t->src;
}
static __forceinline Tuple *Dst(Tuple *t)
{
    __assume(t != 0);
    return t->dst;
}
static __forceinline Tuple *Next(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}

// @ 0x10159ab0 forced 0,1,2,3,4,5,6,7,8,9,10,11,13,15,16,17,18,19,25,20,21,24,26,27,22,23,12~,14; frame align pad; prio _func$1 first; reg _func$1 ebx; reg _second$1 edi; reg _sum$1 edi; reg _op$1 esi; reg _bTuple$1 eax; reg _a$1#1 esi; reg _b$1#1 ebx; reg s434 ecx; reg s432 edx; reg s430 ecx; reg s431 ecx; reg _b$1#2 eax; counts entry=1000 bi@113.0=0:0:0 fill; speed off
bool LoptCombineInductionVariablesCommonBase(tagLOOP *loop, tagFUNC *func, IVCombineData &a, IVCombineData &b,
                                             bool swapped)
{
    Tuple *sum = LoptCalcBinary(Src(b.tuple), Src(a.tuple), 0x52d);
    unsigned long op = Opcode(b.increment);
    Tuple *bTuple = b.tuple;
    __assume(bTuple != 0);
    Tuple *base = LoptGetCommonBase(sum, bTuple->dst, Dst(a.tuple), Next(Src(b.increment)), op, loop, func);
    if (!base)
        return false;
    if (a.isLiveOut || b.isLiveOut || a.field_10 || b.field_10)
        return false;
    Tuple *first = swapped ? b.tuple : a.tuple;
    Tuple *second = swapped ? a.tuple : b.tuple;
    Tuple *diff1 = Tuple::Copy(LoptCalcBinary(first->src, base->src, 0x52d), MEMPOOL_0);
    Tuple *diff2 = Tuple::Copy(LoptCalcBinary(second->src, base->src, 0x52d), MEMPOOL_0);
    if ((diff1->opcode == 0x510 || diff1->opcode == 0x516) && (diff2->opcode == 0x510 || diff2->opcode == 0x516)) {
        if (diff1->opcode == 0x510) {
            int count = 0;
            LoptReplaceInductionVariable(loop, first, base, diff1->src, &count);
            a.replaced = 1;
        }
        if (diff2->opcode == 0x510) {
            int count = 0;
            LoptReplaceInductionVariable(loop, second, base, diff2->src, &count);
            b.replaced = 1;
        }
        for (;;) {
            Tuple *t = LoptGetCandidate();
            if (!t)
                break;
            LoptAddScratch(t);
        }
    }
    Tuple::Free(diff1);
    Tuple::Free(diff2);
    if (!a.replaced && !b.replaced)
        LoptAddScratch(second);
    return true;
}

// @ 0x101abb40 forced 0,2,5,6,7,1/3,4; frame align pad; reg s349 esi; reg t457 eax; reg t456 ecx
Tuple *LoptCountLimitCalculator(Tuple *a, Tuple *b, Tuple *c, TupleType type, unsigned char adjust,
                                unsigned char keep, unsigned char keepToo, unsigned char down)
{
    LoptCalcClear();
    LoptState *state = &tls_8;
    __assume(state != 0);
    Tuple *list = state->calcList;
    Tuple::ChangeLeafType(c, type);
    Tuple *t = Tuple::MakeTmpBinary(0x52d, type, c, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, list);
    t = Tuple::MakeTmpBinary(0x52e, type, t->dst, b, Tuple::InsertBefore, list);
    t = Tuple::MakeTmpBinary(0x52c, type, t->dst, a, Tuple::InsertBefore, list);
    t = Tuple::MakeTmpBinary(0x52d, type, t->dst, b, Tuple::InsertBefore, list);
    if (adjust) {
        unsigned long isDown = down != 0;
        t = Tuple::MakeTmpBinary(0x52c + isDown, type, t->dst, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore,
                                 list);
    }
    if (!keepToo && !keep)
        t = Tuple::MakeTmpBinary(0x52c, type, t->dst, b, Tuple::InsertBefore, list);
    {
        Tuple *first;
        Tuple *last;
        SduReplicatePureTree(t->dst->sym, &first, &last);
        LoptCalcClear();
        for (Tuple *u = first, *next; u; u = next) {
            next = u->next;
            Tuple::InsertBefore(list, u);
        }
    }
    t = list->prev;
    Tuple *leaf = Tuple::MakeSym(0x4fc, t->dst->type, t->dst->sym);
    leaf->sym->field_18 = 0;
    Tuple::ReplaceDst(t, t->dst, leaf);
    OptInstrExpr(t);
    return list->prev;
}
