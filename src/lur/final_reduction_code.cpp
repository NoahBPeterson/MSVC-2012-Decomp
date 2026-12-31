// The code after a loop whose reductions were split over its unrolled copies (lur.obj): the partial results are added up,
// and the sum is moved into the reduction's own destination.
#include "tuple.h"
#include "context.h"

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

// A partial result of a reduction, one for each copy of the loop's body.
struct PartialResult {
    Tuple *tuple;                   // 0x00
    char field_4[4];                // 0x04
    PartialResult *next;            // 0x08
};

// @ 0x101b1120 forced frame align pad
void __fastcall LurFinalReductionCode(tagLOOP *loop, Tuple *where)
{
    int i = 0;
    for (Reduction *r = loop->lur->reductions; r; i++, r = r->next) {
        CContext *state = &tlsContext;
        Tuple *dst = r->instr->dst;
        PartialResult *p = ((PartialResult **)state->tls_f05c)[i];
        Tuple *sum = Tuple::MakeTmpBinary(0x52c, dst->type, Tuple::Copy(dst, MEMPOOL_DEFAULT),
                                          Tuple::Copy(p->tuple, MEMPOOL_DEFAULT), Tuple::InsertAfter, where);
        for (p = p->next; p; p = p->next) {
            Tuple *partialSum = sum->dst;
            sum = Tuple::MakeTmpBinary(0x52c, dst->type, Tuple::Copy(partialSum, MEMPOOL_DEFAULT),
                                       Tuple::Copy(p->tuple, MEMPOOL_DEFAULT), Tuple::InsertAfter, sum);
        }
        Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(dst, MEMPOOL_DEFAULT),
                         Tuple::Copy(sum->dst, MEMPOOL_DEFAULT), Tuple::InsertAfter, sum);
    }
}
