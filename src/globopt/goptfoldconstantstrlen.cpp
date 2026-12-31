// build: ltcg /Oi
// Replaces the length call on a constant string by the count of characters before its terminator.
#include "tuple.h"

#pragma pack(push, 1)
// One piece of a symbol's initial value.
struct initil {
    int kind;                               // +00
    initil *subrecord;                      // +04
    int type;                               // +08
    unsigned short length;                  // +0c
    union { char c; short s; long l; void *data; };     // +0e
    char field_12[8];
    int count;                              // +1a
};

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                         // +20
    char field_24[0x13];
    initil *initializer;                    // +37
    char field_3b[4];
    unsigned char storageFlags;             // +3f
};
#pragma pack(pop)

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                      // +04
    int field_8;
    tagSYM *root;                           // +0c
    tagSYM *nextEquiv;                      // +10
    int field_14;
    Tuple *def;                             // +18
    char field_1c[8];
    long size;                              // +24
    long offset;                            // +28
};


enum { KIND_INTCONST = 7 };


// Its body stands in sym/setdef.cpp. It is here because the linked callers keep the tuple in edx over the call.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->def = def;
}

// Its body stands in p2symtab/lookup.cpp; here for the same reason.
__declspec(noinline) int SsrIsInConst(tagSYMBOL *symbol)
{
    return (symbol->storageFlags & 0xe) == 8;
}

void GoptUnlinkAndFreeArgs(Tuple *t);
void GoptRemove(Tuple *t);

// The mask in a local, returned by value, keeps the full-width `and` of the original (docs/codegen.md).
static __forceinline int RegKindMask(Tuple *operand)
{
    int mask = (1 << operand->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// When the operand is a symbol with one definition, `def` is it now.
static __forceinline void SetDefinition(Tuple *dst, Tuple *def)
{
    if (RegKindMask(dst) && dst->sym->def) {
        if (!dst->sym->root->nextEquiv)
            dst->sym->def = def;
        else
            SymSetSyDef(dst->sym, def);
    }
}

static __forceinline void *InitData(initil *init)
{
    if (init->type == 6)
        return init->data;
    switch (init->length) {
    case 1:
        return &init->c;
    case 2:
        return &init->s;
    case 4:
        return &init->l;
    default:
        return &init->data;
    }
}

// @ 0x10156070 forced 0,1,2,3,4,5,10,11,12,13,14,15,19,21,20,16,17,18/6,7,8,9
Tuple *GoptFoldConstantStrlen(Tuple *t)
{
    tagSYM *sym = t->src->sym->def->src->sym;
    tagSYMBOL *symbol = sym->root->symbol;
    if (!(symbol->flags & 0x480) || !SsrIsInConst(symbol))
        return t;
    initil *init = symbol->initializer->subrecord;
    if (init->kind != 1 || init->count != 1)
        return t;
    unsigned length = init->length;
    char *text = (char *)InitData(init);
    if (length <= sym->offset)
        return t;
    unsigned count = 0;
    text += sym->offset;
    length -= sym->offset;
    while (*text) {
        ++text;
        ++count;
        if (!--length)
            return t;
    }
    Tuple *folded = Tuple::MakeIntConst(t->type, count);
    Tuple *dst = t->dst;
    Tuple::UnlinkDst(t, dst);
    Tuple *move = Tuple::MakeUnary(0x510, t->type, dst, folded, Tuple::InsertAfter, t);
    SetDefinition(dst, move);
    GoptUnlinkAndFreeArgs(t);
    GoptRemove(t);
    return move;
}
