// build: ltcg
// The walk over the outlined function that makes it use its own symbols.
#include "symbol.h"
#include "tuple.h"
#include "context.h"

// Tuple::kind of a leaf that is the address of a symbol
enum { KIND_ADDRESS = 3 };


// tagSYM::kind
enum {
    SYM_REGISTER = 1,
    SYM_LOCAL_3 = 3,
    SYM_LOCAL_4 = 4,                    // has a block nesting depth
    SYM_LOCAL_5 = 5,
    SYM_LOCAL_6 = 6,
    SYM_FREE = 0x10,                    // an unused entry of the table
};

// One entry of the per-thread symbol table.
struct tagSYMWALKDATA {
    tagSYM **link;                      // where the instruction refers to the symbol
    Tuple *leaf;
    Tuple *instr;
    int isDst;
};

tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long size, long offset);

// The original's caller relies on this leaving ecx alone.
__declspec(noinline) void Tuple::set_isGcPtrRef(unsigned char value)
{
    isGcPtrRef = value;
}

// The assumptions keep every read of the leaf a read of its own.
static __forceinline unsigned short SizeOf(Tuple *leaf) { __assume(leaf != 0); return leaf->type.Size(); }

static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}

// The index of the memory set (PAS) for a read through the by-address parameter.
static __forceinline unsigned PointeePas(Tuple *leaf, TupleType type)
{
    if (tlsContext.hasPas)
        return 4;
    if (leaf->isGcPtrRef || type.BaseType() == 3 || type.BaseType() == 4)
        return 1;
    if (type.BaseType() == 5)
        return 2;
    return 0;
}

// Makes one operand of the outlined code refer to the outlined function's copy of its symbol. A symbol that is passed
// by address is read through its parameter.
// @ 0x101e0300 exact
void OtlSplitSymtabCallbackRewrite(tagSYMWALKDATA *data)
{
    tagSYM *sym = *data->link;
    if (sym->kind == SYM_REGISTER) {
        *data->link = sym->copy;
        return;
    }
    tagSYM *copy = sym->copy;
    if (!copy)
        return;
    if (!sym->field_3d && sym->usedOutside
        && (sym->kind == SYM_LOCAL_3 || sym->kind == SYM_LOCAL_4 || sym->kind == SYM_LOCAL_5 || sym->kind == SYM_LOCAL_6)
        && sym->byAddress) {
        TupleType type = data->leaf->type;
        Tuple *leaf;
        if (data->leaf->kind == KIND_ADDRESS) {
            if (SizeOf(data->leaf) != copy->size_u)
                copy = SymMakeEquiv(copy, type, SizeOf(data->leaf), 0);
            leaf = Tuple::MakeSym(0x4fc, type, copy);
        } else
            leaf = Tuple::MakeSymSimple(copy);
        if (sym->offset) {
            Tuple *offset = Tuple::MakeIntConst(leaf->type, sym->offset);
            leaf = Tuple::MakeTmpBinary(0x52c, leaf->type, leaf, offset, Tuple::InsertBefore, data->instr)->dst;
        }
        if (KindOf(data->leaf) != KIND_ADDRESS) {
            unsigned pas = PointeePas(data->leaf, type);
            leaf = Tuple::MakeIndir(0x4fe, type, 0, 0, leaf, 0, pas, sym->restrictIndex);
            if (tlsContext.managed)
                leaf->set_isGcPtrRef(data->leaf->isGcPtrRef);
            if (data->leaf->operandFlags & 0x80)
                leaf = Tuple::MakeTmpUnary(0x510, type, leaf, Tuple::InsertBefore, data->instr)->dst;
        }
        if (data->leaf->operandFlags & 0x100)
            leaf->operandFlags |= 0x100;
        (data->isDst ? Tuple::ReplaceDst : Tuple::ReplaceSrc)(data->instr, data->leaf, leaf);
        Tuple::SetSymbolTag(data->instr, copy);
    } else
        *data->link = copy;
}
