#include "tuple.h"

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *root;
    char field_10[0x10];
    unsigned number;
    char field_24[0x64 - 0x24];
};

struct FunctionState {
    char field_0[0x398];
    unsigned flags;
};
extern __declspec(thread) FunctionState *tls_850;
extern __declspec(thread) unsigned tls_1073c;
int PpSsaCanRewrite(Tuple *instr, Tuple *source, Tuple *destination);

static __forceinline bool IsRegister(Tuple *t)
{
    return t->kind == KIND_REG && t->reg && t->reg->kind == 1;
}

// @ 0x100793c0 open 87% layout: the function-flag check and second rewrite attempt stay in line
int PpSsaTryRewriteLea(Tuple *t, Tuple **out)
{
    if (tls_1073c == 1)
        return 0;
    Tuple *dst = t->dst;
    if (!IsRegister(dst))
        return 0;
    Tuple *src = t->src;
    if (!((1u << src->kind) & 0x60) || (src->operandFlags & 0xf))
        return 0;
    Tuple *index = src->dst;
    if ((index && src->field_38) || src->indirectSym)
        return 0;
    Tuple *base = src->src;
    if ((tls_850->flags & 0x78000000) && !base)
        return 0;
    if (!IsRegister(base))
        return 0;
    unsigned baseNo = base->reg->root->number;
    unsigned dstNo = dst->reg->root->number;
    if (baseNo == dstNo)
        return 0;
    if (index && IsRegister(index) &&
        (index->reg->root->number == baseNo || index->reg->root->number == dstNo))
        return 0;
    if (!PpSsaCanRewrite(t, base, dst)) {
        // The first attempt may change the operands.
        index = src->dst;
        if (!index || !IsRegister(index) || index->reg->root->number == dstNo)
            return 0;
        if (!PpSsaCanRewrite(t, index, t->dst))
            return 0;
    }
    *out = t;
    return 1;
}
