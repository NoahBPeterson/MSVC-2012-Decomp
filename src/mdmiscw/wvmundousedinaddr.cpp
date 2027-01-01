// Notes how an address computation uses a variable, and whether its result is used in yet another address.
struct tagBLOCK;
struct tagPROBEINFO;
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
#include "symbol.h"
#include "accessors.h"
CHECKED_READ(next)
static __forceinline bool IsKind(Tuple *t, unsigned char kind)
{
    unsigned char copy = t->kind;
    __assume(copy <= 0x7f);
    return copy == kind;
}
// The assertion after the read is invented: with it, the constant 0x114 gets the original's register.
static __forceinline Tuple *DefOf(tagSYM *sym)
{
    Tuple *def = sym->def;
    __assume(sym != 0);
    return def;
}
struct tagWVMUNDOINFO {
    char field_0[0x2c];
    unsigned flags;
};
// @ 0x101f9640 exact
int WvmUndoUsedInAddr(Tuple *t, Tuple *leaf, tagWVMUNDOINFO *info)
{
    Tuple *use = 0;
    switch (t->opcode) {
    case 0x52d:
        if (leaf != t->src || !IsKind(t->src->next, 7))
            return 0;
        break;
    case 0x52c:
        if (leaf == t->src) {
            if (!IsKind(Read_next(t->src), 7) && !IsKind(Read_next(t->src), 3))
                info->flags |= 2;
        } else if (!IsKind(t->src, 7) && !IsKind(t->src, 3))
            info->flags |= 2;
        break;
    case 0x114: {
        Tuple *address = t->src;
        if (leaf == address->src) {
            if (address->dst)
                info->flags |= 2;
        } else if (address->src)
            info->flags |= 2;
        if (address->useFlags & 0xf)
            info->flags |= 4;
        break;
    }
    default:
        return 0;
    }
    Tuple *dst = t->dst;
    if (!dst || !In(dst->kind, 6) || !DefOf(dst->sym))
        return 0;
    Tuple *user = Tuple::FindUse(t, &use);
    if (!(use->useFlags & 0x80) || user->opcode == 0x114)
        return 0;
    return 1;
}
