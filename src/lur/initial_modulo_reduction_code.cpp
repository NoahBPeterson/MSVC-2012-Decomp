// The code before the modulo part of an unrolled reduction loop (lur.obj): every partial result starts as zero.
#include "tuple.h"
#include "context.h"
struct s_realt { int words[3]; };
extern s_realt Flzero;
struct tagBLOCK;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };



// A reduction of the loop.
struct Reduction {
    unsigned char field_0[4];
    Tuple *instr;                   // 0x04
    unsigned char field_8[4];
    Reduction *next;                // 0x0c
};

struct tagLUR {
    unsigned char field_0[0x58];
    Reduction *reductions;          // 0x58
};

struct tagLOOP {
    unsigned char field_0[0x40];
    tagLUR *lur;                    // 0x40
};

struct tagBLOCK {
    unsigned char field_0[0x1c];
    Tuple *first;                   // 0x1c
};

// A partial result of a reduction, one for each copy of the loop's body.
struct PartialResult {
    Tuple *tuple;                   // 0x00
    char field_4[4];                // 0x04
    PartialResult *next;            // 0x08
};

// The assumption makes c2 read the type again for the constant.
static __forceinline unsigned TypeBits(Tuple *t)
{
    __assume(t != 0);
    return t->type.bits;
}

// @ 0x101b1030 forced 0,1,2,3,4,5,6,8,9,10,11,12/7; frame align pad; reg where#1 eax
void __fastcall LurInitialModuloReductionCode(tagLOOP *loop, tagBLOCK *block)
{
    // The last label of the block: the code goes after it.
    Tuple *where = block->first;
    while (Tuple *label = Tuple::FindNextBB(where, 0x1a))
        where = label;

    int i = 0;
    for (Reduction *r = loop->lur->reductions; r; i++, r = r->next) {
        CContext *state = &tlsContext;
        Tuple *instr = r->instr;
        for (PartialResult *p = ((PartialResult **)state->tls_f05c)[i]; p; p = p->next) {
            Tuple *dst = instr->dst;
            Tuple *zero = (TypeBits(instr->dst) & 0x1f000) == 0x5000 ? Tuple::MakeFloatConst(dst->type, &Flzero)
                                                                     : Tuple::MakeIntConst(dst->type, 0);
            dst = instr->dst;
            Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(p->tuple, MEMPOOL_DEFAULT), zero,
                             Tuple::InsertAfter, where);
        }
    }
}
