// build: ltcg /Zc:wchar_t-
// The additions of the strides go back to the end of the loop, and each induction variable gets its sum from a move
// after them (lur.obj).
#include "tuple.h"
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };



#pragma pack(push, 1)
struct tagSYM {
    unsigned char field_0[0x37];
    Tuple *label;                   // 0x37: a code label's tuple
};
#pragma pack(pop)

struct tagLUR {
    unsigned char field_0[0x48];
    Tuple *iv;                      // 0x48
    Tuple *stride;                  // 0x4c: the addition that makes its next value
};

// A secondary induction variable of the loop.
struct tagSEC {
    Tuple *iv;                      // 0x00
    Tuple *step;                    // 0x04
    Tuple *stride;                  // 0x08
    int dominates;                  // 0x0c
    int postDominates;              // 0x10
    tagSEC *next;                   // 0x14
};

struct tagBLOCK {
    unsigned char field_0[0x20];
    Tuple *last;                    // 0x20
};

struct tagLOOP {
    unsigned char field_0[0x18];
    tagBLOCK *latch;                // 0x18
    unsigned char field_1c[0x40 - 0x1c];
    tagLUR *lur;                    // 0x40
    tagSEC *secondary;              // 0x44
};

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
            Tuple *stride = sec->stride;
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
    Tuple *stride = loop->lur->stride;
    ASSERT(OpcodeOf(stride) == 0x52c || OpcodeOf(stride) == 0x52d, 0x2b60);
    Tuple::InsertAfter(branch->prev->prev, stride);
    Tuple *dst = stride->dst;
    Tuple::MakeUnary(0x510, stride->dst->type, Tuple::ChangeLeafType(Tuple::Copy(iv, MEMPOOL_DEFAULT), dst->type),
                     Tuple::Copy(dst, MEMPOOL_DEFAULT), Tuple::InsertAfter, stride);
}
