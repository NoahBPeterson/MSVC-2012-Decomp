// build: ltcg
// Linear function test replacement of a loop's exit compare: the compare of the basic induction variable
// against its bound is rewritten to test each derived induction variable against a transformed bound.
//
// Four callees stand in this file under their own names because the link used what it knew of them: FindSrcSym leaves edx
// alone, LoptCalcDirectionAndStep and FindUse only store through the pointers they get, so the locals behind those pointers
// are read once and share stack slots with later values.
#include "context.h"
struct tagSYM;
struct tagLOOP;
struct tagFUNC;
struct tagBV;

enum tagMEMPOOL { MEMPOOL_0 = 0 };

class TupleType {
public:
    union {
        unsigned bits;
        struct {
            unsigned size : 12;
            unsigned base : 5;
        };
    };
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;
        struct {
            unsigned char field_24;
            unsigned char defState;                 // 0x25: LOPT_IV_STEP for the instructions of an induction variable
        };
    };
    union {
        struct {
            int low;
            int high;
        };
        __int64 value;                             // of an integer constant
    };
    Tuple *src;
    Tuple *dst;

    TupleType &get_tupleType();
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static void __fastcall Free(Tuple *t);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall FindSrcSym(Tuple *t, tagSYM *sym);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static void __fastcall ReverseCBranch(Tuple *t);
};

struct DefNode {
    DefNode *next;
    Tuple *instr;
};

struct tagSYM {
    TupleType type;
    char pad_4[8];
    void *base;                                     // 0xc
    char pad_10[0x14];
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char pad_2c[0x30];
    DefNode *defs;                                  // 0x5c
};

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

// The next instruction that reads the result of `t`, and the operand that does.
__declspec(noinline) Tuple *Tuple::FindUse(Tuple *t, Tuple **out)
{
    tagSYM *sym = t->dst->sym;
    for (t = t->next; t; t = t->next) {
        if (t->flags & 1) {
            Tuple *leaf;
            for (leaf = t->src; leaf; leaf = leaf->next)
                if (((1 << leaf->kind) & 6) && Overlaps(leaf->sym, sym))
                    break;
            if (leaf) {
                if (out)
                    *out = leaf;
                return t;
            }
        } else if (((1 << t->kind) & 6) && Overlaps(t->sym, sym)) {
            if (out)
                *out = t;
            return 0;
        }
    }
    return 0;
}

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *last;                                    // 0x20
};

struct tagLOOP {
    char pad_0[0x10];
    tagBLOCK *field_10;                             // 0x10
};

// A derived induction variable of the loop.
struct _induct {
    tagSYM *sym;
    Tuple *field_4;                                 // the other term of the linear function
    int field_8;                                    // its opcode
    int field_c;
    _induct *next;                                  // 0x10
};

void __fastcall LoptCalcClear();
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
void __fastcall LoptCalcDirectionAndStep(unsigned char *dir, unsigned char *step, Tuple **out,
                                         Tuple *a, Tuple *b, tagLOOP *loop);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
unsigned char __fastcall GoptInstrDominates(Tuple *instr, Tuple *t);
int __fastcall LoptOverflowIV(Tuple *cmp, Tuple *iv, Tuple *bound, tagLOOP *loop, unsigned char dir,
                              unsigned char step, Tuple *stepValue);
_induct *__fastcall LoptFindBestIV(tagSYM *sym, Tuple *t, tagLOOP *loop, TupleType type, int dir,
                                   int step);
Tuple *__fastcall LoptGetIVInitialValue(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptLftrMakeRC(TupleType type, unsigned long op, Tuple *a, Tuple *b, tagLOOP *loop);
unsigned char __fastcall GoptGetCondCode(Tuple *t);
Tuple *__fastcall LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);
int __fastcall ItfKilledInRange(Tuple *first, Tuple *last, Tuple *leaf);
unsigned char __fastcall GoptCopyPropagation(Tuple *t);
int __fastcall LoptHasDominateDef(Tuple *t, tagSYM *sym);
Tuple *__fastcall LoptRegenIV(Tuple *iv, TupleType type, Tuple *step, unsigned long op, tagSYM *sym,
                              int found, tagLOOP *loop, tagFUNC *func);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b, unsigned char c,
                                        unsigned char d);
void __declspec(noreturn) __fastcall assert(const unsigned short *file, int line);

// As in calcstep.cpp.
__declspec(noinline) void LoptCalcDirectionAndStep(unsigned char *dir, unsigned char *step, Tuple **out,
                                                   Tuple *a, Tuple *b, tagLOOP *loop)
{
    unsigned char direction = 1;
    unsigned char stepValue = 1;
    Tuple *result = 0;
    if (a && LoptIsRegionConstant(a)) {
        result = LoptCalcRegionConstantValue(a, loop);
        if (result->kind == 7) {
            __int64 value = result->value;
            if (b->opcode == 0x52d)
                value = -value;
            direction = value <= 0 ? 0 : 1;
            stepValue = value >= 0 ? 0 : 1;
        }
    }
    *dir = direction;
    *step = stepValue;
    *out = result;
}

// As in dominate.cpp.
__declspec(noinline) int LoptHasDominateDef(Tuple *t, tagSYM *sym)
{
    for (DefNode *p = sym->defs; p; p = p->next)
        if (GoptInstrDominates(p->instr, t))
            return 1;
    return 0;
}

enum {
    OP_ADD = 0x52c,
    OP_SUB = 0x52d,
    OP_MUL = 0x52e,
    OP_USER_VAR = 0x4fc,
    KIND_INT_CONST = 7,
    BASE_SIGNED = 1,
    BASE_UNSIGNED = 2,
    LOPT_IV_STEP = 4,
};

static __forceinline unsigned short width(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

static __forceinline void setWidth(TupleType &type, unsigned short size)
{
    __assume(size <= 0xfff);
    type.size = size;
}

static __forceinline __int64 constantValue(Tuple *c)
{
    return width(c->type) == 4 ? c->low : c->value;
}

// @ 0x1015ab80 forced 0,1,2,3,4,5,6,7,8,9,10,12,13,14,34,15,16,17,18,19,20,21,22,23,24,25,35,27,28,29,30,31,32,33,11,49,50,51,40,41,42,36,37,38,39,47,48,56,26,44,43/45,46,52,53,54,57,58,61,59,60,62,55; speed off; counts entry=1000 fill L6#1=1/99 L20#1=1/99 L22#1=1/99 L24#1=99/1 L27#1=99/1 L27#2=99/1 L29#1=1/99 L41#1=99/1 L48#1=9/1 L52#1=9/1 L58#1=1/9 L62#1=1/9 L62#2=9/1 L76#1=1/9 L77#1=1/9 L84#1=1/9 L84#2=1/9 L84#3=9/1 L91#1=9/1 L91#2=9/1 L99#1=7/3 L102#1=1/9 L102#2=1/9 L103#1=99/1 L113#1=9/1; prio _bound$1 35; reg _def$1 ecx; reg t659 ax; reg _term$1#1 edx; frame align pad
void __fastcall LoptLFTRCmp(Tuple *cmp, tagLOOP *loop, tagFUNC *func)
{
    LoptCalcClear();

    Tuple *bound = cmp->src;
    Tuple *iv;
    if (LoptIsInductionVariable(bound)) {
        Tuple *other = bound->next;
        iv = bound;
        bound = other;
    } else {
        iv = bound->next;
    }
    tagSYM *sym = iv->sym;

    // Every definition of the variable must add or subtract one and the same step.
    Tuple *step = 0;
    int stepOp = 0;
    unsigned char found = 0;
    Tuple *increment;
    for (DefNode *d = sym->defs; d; d = d->next) {
        Tuple *def = d->instr;
        if (def->defState == LOPT_IV_STEP) {
            increment = def->prev;
            if (increment->defState != LOPT_IV_STEP)
                return;
            int opcode = increment->opcode;
            if (opcode != OP_ADD && opcode != OP_SUB)
                return;
            if (!step) {
                step = increment->src->next;
                stepOp = opcode;
                found = 1;
            } else if (stepOp != opcode || Tuple::CmpLeafs(step, increment->src->next)) {
                return;
            }
        } else {
            found = 0;
            break;
        }
    }
    if (!found)
        return;

    unsigned char up;
    unsigned char down;
    Tuple *term;            // first the constant step, then each derived variable's other term
    LoptCalcDirectionAndStep(&up, &down, &term, step, increment, loop);
    if (LoptOverflowIV(cmp, iv, bound, loop, up, down, term))
        return;

    _induct *ind = LoptFindBestIV(sym, bound, loop, cmp->type, up, down);
    if (!ind)
        return;

    do {
        tagSYM *newSym = ind->sym;
        TupleType type = cmp->type;
        if (newSym->type.base == BASE_SIGNED) {
            Tuple *leaf = Tuple::MakeSym(OP_USER_VAR, newSym->type, newSym);
            leaf->operandFlags |= 0x40;
            Tuple *init = LoptGetIVInitialValue(leaf, loop);
            if (init->kind == KIND_INT_CONST && init->value < 0)
                type = newSym->type;
            Tuple::Free(leaf);
        }
        setWidth(type, width(newSym->type));

        Tuple *newIv = Tuple::MakeSym(OP_USER_VAR, type, newSym);
        term = ind->field_4;
        int op = ind->field_8;
        Tuple *newBound = LoptLftrMakeRC(type, op, bound, term, loop);
        iv = Tuple::ReplaceSrc(cmp, iv, newIv);
        bound = Tuple::ReplaceSrc(cmp, bound, newBound);

        Tuple *newStep;
        if (step) {
            if (op == OP_MUL)
                newStep = LoptLftrMakeRC(step->type, OP_MUL, step, term, loop);
            else
                newStep = Tuple::Copy(step, MEMPOOL_0);
        }

        // Multiplying by a negative constant turns the comparison round.
        if (op == OP_MUL && term->kind == KIND_INT_CONST && constantValue(term) < 0) {
            // The operand FindUse hands back is not used; the slot of `term` takes it.
            Tuple::ReverseCBranch(Tuple::FindUse(cmp, &term));
            type = newSym->type;
            if (cmp->get_tupleType().base == BASE_UNSIGNED && type.base == BASE_SIGNED
                && GoptGetCondCode(cmp) == 6) {
                Tuple *value = LoptCalcRegionConstantValue(bound, loop);
                if (value->kind == KIND_INT_CONST && constantValue(value) == 0) {
                    cmp->type = type;
                    cmp->src->type = type;
                    cmp->src->next->type = type;
                }
            }
        }

        if (!ItfKilledInRange(loop->field_10->first, loop->field_10->last, iv)) {
            tlsContext.available = tlsContext.tls_ddb4;
            GoptCopyPropagation(cmp);
            if (Tuple::FindSrcSym(cmp, newSym) && !LoptHasDominateDef(cmp, newSym)) {
                if (!newStep)
                    assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globlopt.c",
                           0x160a);
                LoptRegenIV(iv, type, newStep, stepOp, sym, 0, loop, func);
            }
        }
        GoptRehashLexicalHelper(cmp, 0, 0, 0, 0);

        step = newStep;
        ind = ind->next;
    } while (ind);

    LoptCalcClear();
}
