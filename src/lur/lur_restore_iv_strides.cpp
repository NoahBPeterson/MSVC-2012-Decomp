// build: ltcg /Zc:wchar_t-
// The additions of the strides go back to the end of the loop, and each induction variable gets its sum from a move
// after them (lur.obj).
#include "block.h"
#include "loop.h"
#include "symbol.h"
#include "tuple.h"
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };



__declspec(noreturn) void assert(const unsigned short *file, int line);

#define ASSERT(c, line) if (!(c)) assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\lur.c", line)

// The body src/lur/small.cpp matches: it leaves ecx alone, which the caller below relies on.
__declspec(noinline) int LurCanRenameSecondaryIV(tagSEC *sec)
{
    if (sec->dominates || sec->postDominates)
        return 1;
    return 0;
}

static __forceinline unsigned long OpcodeOf(Tuple *t)
{
    __assume(t != 0);
    return t->opcode;
}

// The line number of t. The assumption makes c2 read it as an unsigned (movzx), as the original does.
static __forceinline unsigned LineOf(Tuple *t)
{
    unsigned line = t->line;
    __assume(line <= 0xffff);
    return line;
}

// @ 0x101739c0 forced 0,9,10,13,16,1,2,4,6,7,8,14,3,11/5,15,12; reg t383 eax; reg s464 esi
void LurRestoreIvStrides(tagLOOP *loop)
{
    Tuple *branch = loop->latch->last->prev;
    for (tagSEC *sec = loop->secondary; sec; sec = sec->next) {
        if (LurCanRenameSecondaryIV(sec)) {
            Tuple *iv = sec->iv;
            Tuple *stride = sec->stride_8;
            ASSERT(OpcodeOf(stride) == 0x52c || OpcodeOf(stride) == 0x52d, 0x2b45);
            Tuple *where = sec->dominates ? branch->src->sym->label : branch->prev->prev;
            Tuple::InsertAfter(where, stride);
            Tuple *dst = stride->dst;
            Tuple *move = Tuple::MakeUnary(0x510, stride->dst->type,
                                           Tuple::ChangeLeafType(Tuple::Copy(iv, MEMPOOL_DEFAULT), dst->type),
                                           Tuple::Copy(dst, MEMPOOL_DEFAULT), Tuple::InsertAfter, stride);
            move->line = LineOf(stride);
        }
    }
    Tuple *iv = loop->lur->iv;
    Tuple *stride = loop->lur->stride_4c;
    ASSERT(OpcodeOf(stride) == 0x52c || OpcodeOf(stride) == 0x52d, 0x2b60);
    Tuple::InsertAfter(branch->prev->prev, stride);
    Tuple *dst = stride->dst;
    Tuple::MakeUnary(0x510, stride->dst->type, Tuple::ChangeLeafType(Tuple::Copy(iv, MEMPOOL_DEFAULT), dst->type),
                     Tuple::Copy(dst, MEMPOOL_DEFAULT), Tuple::InsertAfter, stride);
}
