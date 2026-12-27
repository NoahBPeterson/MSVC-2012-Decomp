// Finishes the loop-count computation for an induction variable: the IV must have one def, in this loop,
// executed every iteration, of the form iv = iv +/- step. From globlopt.obj (2005: LoptFinishLoopCount).
// build: ltcg /Zc:wchar_t-
// Tuple::Copy's second parameter is a memory pool.
enum tagMEMPOOL { MEMPOOL_DEFAULT };
#define Copy(tupleArg, poolArg) Copy(tupleArg, tagMEMPOOL pool)
#include "tuple.h"
#undef Copy

struct tagBV;
struct tagBLOCK;
struct tagLOOP;
struct GoptList {
    GoptList *next;
    void *data;
};
struct tagSYM {
    char field_0[0x5c];
    GoptList *defs;                                 // 0x5c
};

struct tagLOOP {
    char field_0[0x18];
    tagBLOCK *tail;                                 // 0x18
};

struct tagBLOCK {
    char field_0[0x9c];
    tagBV *dom;                                     // 0x9c
    char field_a0[0xc];
    tagLOOP *loop;                                  // 0xac
    char field_b0[8];
    unsigned long number;                           // 0xb8
};

struct IntConst {
    char pad_0[0x28];
    __int64 value;
};

unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
unsigned char __fastcall GoptInstrDominates(Tuple *a, Tuple *b);
void __fastcall LoptCalcDirectionAndStep(unsigned char *dir, unsigned char *step, Tuple **out,
                                         Tuple *a, Tuple *b, tagLOOP *loop);
int __fastcall LoptOverflowIV(Tuple *cmp, Tuple *iv, Tuple *bound, tagLOOP *loop, unsigned char dir,
                              unsigned char step, Tuple *stepValue);
Tuple *__fastcall LoptGetInitValue(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptCalcLoopLength(tagLOOP *loop, Tuple *init, Tuple *limit, Tuple *step,
                                     unsigned char dom, Tuple *branch);
__declspec(noreturn) void assert(const unsigned short *file, int line);

static __forceinline unsigned short width(const TupleType &type)
{
    return (unsigned short)type.bits & 0xfff;
}

__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == 0x19)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

static __forceinline unsigned char MayWrap(tagLOOP *loop, Tuple *iv, Tuple *cmp, Tuple *limit, Tuple *incr, Tuple *&step)
{
    unsigned char dir;
    unsigned char stepByte;
    LoptCalcDirectionAndStep(&dir, &stepByte, &step, step, incr, loop);
    return (unsigned char)LoptOverflowIV(cmp, iv, limit, loop, dir, stepByte, step);
}

// @ 0x10159870 forced 0,1,2,4,5,7,8,13,14,15,16,18,19,20,21,22,23,24,26,6,25,17,9,10,11,12/3; frame align pad; reg _s$1 ebx; corder _stepValue < _iv$1; corder _iv$1 < _stepByte; conv ?LoptCalcLoopLength@@YIPAVTuple@@PAUtagLOOP@@PAV1@11E1@Z dead=0; reg t327 ecx; reg t326 edx
Tuple *__fastcall LoptFinishLoopCount(tagLOOP *loop, Tuple *iv, Tuple *cmp, Tuple *limit, Tuple *branch,
                                      unsigned char *mayWrap)
{
    GoptList *defs = iv->sym->defs;
    Tuple *def;
    Tuple *incr;
    Tuple *s;
    Tuple *t;
    Tuple *step;
    Tuple *stepValue;
    Tuple *init;
    tagBLOCK *block;
    unsigned char dom;

    if (!defs || defs->next)
        return 0;
    def = (Tuple *)defs->data;
    block = Tuple::FindBlock(def);
    if (block->loop != loop)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globlopt.c", 0x1a09);
    if (!FbvTestBit(loop->tail->dom, block->number))
        return 0;
    incr = def->prev;
    if (incr->opcode != 0x52c && incr->opcode != 0x52d)
        return 0;
    s = incr->src;
    if (!LoptIsInductionVariable(s) || !LoptIsRegionConstant(s->next)) {
        if (incr->opcode != 0x52c)
            return 0;
        if (!LoptIsRegionConstant(s) || !LoptIsInductionVariable(s->next))
            return 0;
        Tuple::SwapSrcs(incr);
    }
    dom = GoptInstrDominates(cmp, incr);
    if (Tuple::CmpLeafs(incr->dst, def->src) || Tuple::CmpLeafs(def->dst, incr->src))
        return 0;
    step = Tuple::Copy(incr->src->next, MEMPOOL_DEFAULT);
    if (step->kind != 7)
        return 0;
    Tuple *copy = Tuple::Copy(step, MEMPOOL_DEFAULT);
    // Both branches start with the store: c2 moves it in front of the jump, after the comparison.
    if (incr->opcode == 0x52d) {
        stepValue = copy;
        ((IntConst *)step)->value = -((IntConst *)step)->value;
    } else {
        stepValue = copy;
    }
    init = LoptGetInitValue(iv, loop);
    if (!init)
        return 0;
    if (!((1 << ((init->type.bits >> 12) & 0x1f)) & 0x1e) || !init->type.IsCompatibleWith(limit->type) ||
        width(init->type) > 8 || width(limit->type) > 8 || width(step->type) > 8)
        return 0;
    *mayWrap = MayWrap(loop, iv, cmp, limit, incr, stepValue);
    return LoptCalcLoopLength(loop, init, limit, step, dom, branch);
}

