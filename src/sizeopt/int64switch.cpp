// A switch on a 64-bit value can be rewritten as one on 32 bits when every case value fits, and is worth it from four
// compares on.
#include "symbol.h"
#include "tuple.h"

struct casenode_st {
    casenode_st *next;
    int field_4;
    __int64 low;                                    // 0x8: the case's range
    __int64 high;                                   // 0x10
    int field_18[11];
    unsigned char flags;                            // 0x44
};

enum { SYM_AUTO = 3 };                              // tagSYM::kind of a variable or temporary


// The mask leaves the helper by value, which keeps the original's `and` (docs/codegen.md).
static __forceinline int IsSymbolOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101e4be0 forced headmerge L2#1 off; shrinkwrap off
int __fastcall SzoWantInt64Switch(casenode_st *node, Tuple *t)
{
    if (t->opcode != 0x510)
        return 0;
    Tuple *dst = t->dst;
    if (!IsSymbolOperand(dst))
        return 0;
    if (dst->sym->kind != SYM_AUTO)
        return 0;
    if ((unsigned short)(t->type.bits & 0xfff) != 8)
        return 0;

    unsigned count = 0;
    for (casenode_st *cur = node; cur; cur = cur->next) {
        if (!(cur->flags & 1)) {
            if (cur->low < cur->high)
                count++;
            count++;
        }
    }
    if (count < 4)
        return 0;

    int isSigned = (dst->type.bits & 0x1f000) == 0x1000;
    for (casenode_st *cur = node; cur; cur = cur->next) {
        if (isSigned) {
            if (cur->low != (__int64)(int)cur->low)
                return 0;
            if (cur->high != (__int64)(int)cur->high)
                return 0;
        } else {
            if (cur->low != (unsigned __int64)(unsigned)cur->low)
                return 0;
            if (cur->high != (unsigned __int64)(unsigned)cur->high)
                return 0;
        }
    }
    return 1;
}
