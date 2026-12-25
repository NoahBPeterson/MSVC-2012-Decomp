// build: ltcg /Oi
// Constant folding of byte swaps and of the length of a wide string.
#include <stdlib.h>

class Tuple;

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

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

enum { KIND_INTCONST = 7 };

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // +04
    int opcode;                             // +08
    unsigned char kind;                     // +0c
    unsigned char field_d[3];
    TupleType type;                         // +10
    int field_14;
    Tuple *prev;                            // +18
    int field_1c;
    int field_20;
    tagSYM *sym;                            // +24
    union { __int64 value; int value32; unsigned short value16; };  // +28
    Tuple *src;                             // +30
    Tuple *dst;                             // +34
    char field_38[0x10];
    unsigned short intrinsic;               // +48

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *UnlinkDst(Tuple *t, Tuple *dst);
    static void InsertAfter(Tuple *where, Tuple *t);
};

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

// @ 0x101c3410 forced prio t273 last; prio t277 first
Tuple *GoptFoldByteSwap(Tuple *t)
{
    Tuple *arg = t->src->sym->def->src;
    if (arg->kind == KIND_INTCONST) {
        Tuple *folded = Tuple::MakeIntConst(arg->type, 0);
        switch (t->intrinsic) {
        case 0x347: {
            unsigned short value = arg->value16;
            folded->value16 = _byteswap_ushort(value);
            break;
        }
        case 0x348:
            folded->value32 = _byteswap_ulong((unsigned long)arg->value);
            break;
        default:
            folded->value = _byteswap_uint64(arg->value);
            break;
        }
        Tuple *dst = t->dst;
        Tuple::UnlinkDst(t, dst);
        Tuple *move = Tuple::MakeUnary(0x510, t->type, dst, folded, Tuple::InsertAfter, t);
        SetDefinition(dst, move);
        return move;
    }
    return 0;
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

// A symbol's offset in the one it is part of, read through a reference whose address is asserted. The assertion is always
// true and makes no code, but it keeps each read a value of its own: the original loads the offset at every use.
static __forceinline long OffsetOf(tagSYM *sym)
{
    auto &offset = sym->offset;
    __assume(&offset != 0);
    return offset;
}

// @ 0x101c34e0 exact
Tuple *GoptFoldConstantWcslen(Tuple *t)
{
    tagSYM *sym = t->src->sym->def->src->sym;
    tagSYMBOL *symbol = sym->root->symbol;
    if (!(symbol->flags & 0x480) || !SsrIsInConst(symbol))
        return t;
    initil *init = symbol->initializer->subrecord;
    if (init->kind != 1 || init->count != 1 || init->subrecord)
        return t;
    unsigned length = init->length;
    wchar_t *text = (wchar_t *)InitData(init);
    if (length <= OffsetOf(sym))
        return t;
    unsigned count = 0;
    text += OffsetOf(sym) / sizeof(wchar_t);
    length -= OffsetOf(sym);
    for (;;) {
        if (!*text) {
            Tuple *folded = Tuple::MakeIntConst(t->type, count);
            Tuple *dst = t->dst;
            Tuple::UnlinkDst(t, dst);
            Tuple *move = Tuple::MakeUnary(0x510, t->type, dst, folded, Tuple::InsertAfter, t);
            SetDefinition(dst, move);
            GoptUnlinkAndFreeArgs(t);
            GoptRemove(t);
            return move;
        }
        ++count;
        ++text;
        length -= sizeof(wchar_t);
        if (!length)
            return t;
    }
}
