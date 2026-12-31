#include "symbol.h"
#include "tuple.h"

struct IntLeaf {
    char field_0[0x28];
    __int64 value;
};
struct SizeWord {
    unsigned short size : 12;
};

extern unsigned g_103e81fc; // single precision
Tuple *OptShiftRightByOffset(Tuple *, int);
Tuple *OptPeeps(Tuple *, Tuple *);
void OptRenameLeafTmpRegs(Tuple *);
void SymSetSyDef(tagSYM *, Tuple *);

// @ 0x101700b0 forced 0,1,2,3,5,6,10,11,4,8,9,7; speed off; reg expr ebx; reg shift edi
Tuple *OptExtractUnsigned(Tuple *expr, Tuple *parent)
{
    Tuple *src = expr->src;
    Tuple *mask = src->next;
    if (mask->kind != 7 || mask->type.BaseType() == 1)
        return 0;
    int width;
    if (((IntLeaf *)mask)->value == 0xff)
        width = 1;
    else if (((IntLeaf *)mask)->value == 0xffff)
        width = 2;
    else
        return 0;
    Tuple *shift = OptShiftRightByOffset(src, width);
    if (!shift)
        return 0;
    Tuple::RemoveSrc(expr, mask);
    OptPeeps(expr, parent);
    return shift;
}

// As in src/tuple/cmpinstrs.cpp: the mask kept in a local and returned by value makes the compiler emit the
// full-width `and eax, 6` instead of narrowing the test to `test al, 6`.
static __forceinline int TmpRegKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101aecf0 forced 0,1,2,4,5,10,6,8,9,11,7,3; frame align pad; spill _dst$1
void OptRenameTmpRegs(Tuple *expr)
{
    Tuple *dst = expr->dst;
    if (TmpRegKindMask(dst) && dst->sym->definition) {
        Tuple *tmp = Tuple::MakeTmpReg(dst->type);
        Tuple::ReplaceDst(expr, expr->dst, tmp);
        tagSYM *sym = tmp->sym;
        if (sym->equiv->nextEquiv)
            SymSetSyDef(sym, expr);
        else
            sym->definition = expr;
    }
    for (Tuple *src = expr->src; src; src = src->next) {
        if (src->flags & TUPLE_IS_INSTR)
            OptRenameTmpRegs(src);
        else
            OptRenameLeafTmpRegs(src);
    }
}

static __forceinline unsigned ByteSize(Tuple *expr)
{
    return ((SizeWord *)&expr->type)->size;
}

// The linked function specializes its long argument to LONG_MIN.
// @ 0x1016ff00 forced 0,1,2,3,4,5,7,8,6
__int64 OptAdjustLongVal(Tuple *expr, long)
{
    const long minimum = -2147483647L - 1;
    unsigned short size = ByteSize(expr);
    if (size == sizeof(long))
        return minimum;
    unsigned __int64 value;
    if (size > sizeof(long)) {
        value = minimum;
        for (unsigned i = ByteSize(expr) - sizeof(long); i; --i)
            value <<= 8;
    } else {
        value = minimum >> (8 * (sizeof(long) - ByteSize(expr)));
    }
    return value;
}
