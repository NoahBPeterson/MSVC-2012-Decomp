// Small helpers that keep the shader's per-thread record and the instruction list in step.
#include "tuple.h"
#include <string.h>

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    tagSYM *base;
    int field_10, field_14;
    Tuple *def;                          // 0x18
    char field_1c[0x34];
    unsigned char flags;                 // 0x50
};
struct ShaderState {
    char field_0[0x34];
    tagBV *written;                      // 0x34
    char field_38[0x18];
    tagBV *intrinsicsUsed;               // 0x50
    char field_54[0x34];
    unsigned *costs;                     // 0x88
};
ShaderState *sub_102342d0();
unsigned sub_10233e10(unsigned short intrinsic);
unsigned sub_10234380(Tuple *t, Tuple *src, Tuple **def);
void FbvSetBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SymSetSyDef(tagSYM *, Tuple *);
template<int Pool, class T> T *AllocateArray(unsigned);

static __forceinline bool HasSymbol(Tuple *t)
{
    return ((1u << t->kind) & 6) != 0;
}

// The mask is kept in a variable, which gives the original's `and` and its stack word.
static __forceinline unsigned SymbolMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    __assume(mask <= 6);
    return mask;
}

// Reads the symbol again at each use, as the original does.
static __forceinline tagSYM *SymOf(Tuple *t)
{
    return *(tagSYM *volatile *)&t->sym;
}

// Notes the constant byte offset that `t` writes to, and removes the instruction.
// @ 0x10236310 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg t edi; reg offset esi
void sub_10236310(Tuple *t)
{
    Tuple *def = 0;
    unsigned offset = sub_10234380(t, t->src, &def);
    if (def)
        Tuple::Remove(def, 0);
    FbvSetBit(sub_102342d0()->written, offset / 4);
    Tuple::Remove(t, 0);
}

// Adds the cost of an intrinsic to entry `index` of a table that is made on first use.
// @ 0x10236580 exact
void sub_10236580(unsigned short intrinsic, unsigned index, unsigned count)
{
    if (!sub_102342d0()->costs) {
        sub_102342d0()->costs = AllocateArray<0, unsigned>(count);
        memset(sub_102342d0()->costs, 0, count * sizeof(unsigned));
    }
    sub_102342d0()->costs[index] += sub_10233e10(intrinsic);
}

// Removes an instruction and everything that only computes its operands.
// @ 0x10236600 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align on
void sub_10236600(Tuple *t)
{
    for (Tuple *src = t->src; src; src = src->next)
        if (HasSymbol(src) && src->sym->def)
            sub_10236600(src->sym->def);
    Tuple::Remove(t, 0);
}

// Replaces an instruction by the assignment of the symbol's address to its result.
// @ 0x10236640 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad
void sub_10236640(tagSYM *sym, Tuple *t)
{
    Tuple *address = Tuple::MakeDataAddr(0x4fc, sym);
    Tuple *copy = Tuple::MakeUnary(0x510, t->dst->type, t->dst, address, Tuple::InsertAfter, t);
    Tuple *dst = t->dst;
    tagSYM *symbol;
    if (SymbolMask(dst) && (symbol = dst->sym)->def) {
        if (!symbol->base->field_10)
            SymOf(dst)->def = copy;
        else
            SymSetSyDef(SymOf(dst), copy);
    }
    Tuple::Remove(t, 0);
}

// @ 0x10236d30 exact
void sub_10236d30(unsigned short intrinsic)
{
    SbvSetBit(sub_102342d0()->intrinsicsUsed, intrinsic);
}

struct IntConst : Tuple {
    __int64 &Value() { return *(__int64 *)&field_28; }
};

// Turns a byte offset into a word offset. Returns 1 when the operand is a symbol whose definition is still to do.
// @ 0x102378b0 exact
int sub_102378b0(Tuple *t, Tuple *src)
{
    int result = 0;
    if (src->kind == 3)
        result = 1;
    else if (src->kind == 7) {
        __int64 value = ((IntConst *)src)->Value();
        if (value)
            Tuple::ReplaceSrc(t, src, Tuple::MakeIntConst(src->type, value / 4));
    } else if (HasSymbol(src) && !(src->operandFlags & 0x80) && !(src->sym->flags & 0x10)) {
        src->sym->flags |= 0x10;
        result = 1;
    }
    return result;
}
