// build: ltcg
#include "tuple.h"
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };


// The strides of an unrolled loop (lur.obj): the code that adds n steps at once.

struct tagLUR {
    unsigned char field_0[0x44];
    Tuple *step;                    // 0x44: the constant the induction variable grows by
    Tuple *iv;                      // 0x48
};

// A secondary induction variable of the loop.
struct tagSEC {
    Tuple *iv;                      // 0x00
    Tuple *step;                    // 0x04
    unsigned field_8;
    unsigned field_c;               // 0x0c
    unsigned field_10;              // 0x10
    tagSEC *next;                   // 0x14
};

struct tagLOOP {
    unsigned char field_0[0x40];
    tagLUR *lur;                    // 0x40
    tagSEC *secondary;              // 0x44
};

// The line number of t. The assumption makes c2 read it as an unsigned (movzx), as the original does.
static __forceinline unsigned LineOf(Tuple *t)
{
    unsigned line = t->line;
    __assume(line <= 0xffff);
    return line;
}

void LurRestoreIvStrides(tagLOOP *loop);

// The body src/lur/small.cpp matches: it leaves ecx alone, which the caller below relies on.
__declspec(noinline) int LurCanRenameSecondaryIV(tagSEC *sec)
{
    if (sec->field_c || sec->field_10)
        return 1;
    return 0;
}

// Adds n steps to the induction variable after `where`, and to every secondary one that may be renamed.
// @ 0x10173850 forced 0,4,5,1,2,3; swap 3; reg t320 ecx
Tuple *LurGenerateNewStrideCode(tagLOOP *loop, int n, Tuple *stride, Tuple *, Tuple *where)
{
    LurRestoreIvStrides(loop);
    Tuple *iv = loop->lur->iv;
    __int64 step = loop->lur->step->ival;
    Tuple *sum = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                      Tuple::MakeIntConst(iv->type, n * step), Tuple::InsertAfter, where);
    sum->line = LineOf(stride);
    Tuple *dst = sum->dst;
    Tuple *move = Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), dst, Tuple::InsertAfter, sum);
    move->line = LineOf(sum);
    for (tagSEC *sec = loop->secondary; sec; sec = sec->next) {
        if (LurCanRenameSecondaryIV(sec)) {
            iv = sec->iv;
            step = sec->step->ival;
            sum = Tuple::MakeTmpBinary(0x52c, iv->type, Tuple::Copy(iv, MEMPOOL_DEFAULT),
                                       Tuple::MakeIntConst(iv->type, n * step), Tuple::InsertBefore,
                                       move->prev);
            sum->line = LineOf(move);
            dst = sum->dst;
            Tuple::MakeUnary(0x510, dst->type, Tuple::Copy(iv, MEMPOOL_DEFAULT), dst, Tuple::InsertAfter, sum)->line =
                sum->line;
        }
    }
    return move;
}
