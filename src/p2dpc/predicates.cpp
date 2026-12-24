// build: ltcg
// Small questions the points-to analysis and the emitters ask about intrinsics, symbols and types.
#include "tuple.h"
#include <string.h>

struct tagINTR_INFO {
    unsigned __int64 flags;                         // bits 0..3: the class
    char field_8[0x10];
};
extern const tagINTR_INFO Intrin_attrs[];

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x35];
    unsigned char field_35;
    char field_36[5];
    unsigned storage : 5;                           // 0x3b
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;
    tagSYMBOL *info;                                // 0x4
    unsigned char kind;
    tagSYM *base;                                   // 0xc
};

char *und_name_aux(tagSYMBOL *, int, int);

// @ 0x102348f0 exact
extern "C" __declspec(noinline) int sub_102348f0(unsigned short op)
{
    return (Intrin_attrs[op].flags & 0xf) == 0xa || (Intrin_attrs[op].flags & 0xf) == 0xb;
}

// @ 0x10234970 exact
extern "C" __declspec(noinline) int sub_10234970(unsigned short op)
{
    return op == 0xa18 || op == 0xa00 || op == 0xa08;
}

// Whether the symbol is a function call operator, such as a lambda's.
// @ 0x102349a0 exact
extern "C" int sub_102349a0(tagSYMBOL *symbol)
{
    return strstr(und_name_aux(symbol, 0, 1), "::operator()") != 0;
}

// @ 0x102349c0 exact
extern "C" __declspec(noinline) int sub_102349c0(unsigned short op)
{
    return op == 0x97b || (Intrin_attrs[op].flags & 0xf) == 0xb;
}

// @ 0x102349f0 exact
extern "C" __declspec(noinline) int sub_102349f0(tagSYM *sym)
{
    tagSYMBOL *info = sym->info;
    return info && !info->field_35 && info->storage != 6 && info->storage != 3;
}

// Also written as 0x102348a0 in src/p2dpc/analyze.cpp, exact there; that one counts.
extern "C" __declspec(noinline) int sub_102348a0(tagSYM *sym)
{
    struct SymbolFlags { char field_0[0x20]; unsigned flags; };
    SymbolFlags *info = (SymbolFlags *)sym->base->info;
    if (info)
        return info->flags & 0x10000000;
    return 0;
}

// Whether a value of the type can hold an address: 8 bytes, and an integer, a pointer or a block of memory.
// @ 0x10234a80 exact
extern "C" __declspec(noinline) int sub_10234a80(TupleType type)
{
    return (unsigned short)(type.bits & 0xfff) == 8 &&
        (((1 << type.BaseType()) & 0x1e) || type.BaseType() == 6 || type.BaseType() == 7);
}

// @ 0x10234a20 exact
extern "C" __declspec(noinline) int sub_10234a20(tagSYM *sym)
{
    return !sub_102349f0(sym) && !sub_102348a0(sym->base) && sub_10234a80(sym->type);
}

// @ 0x10234a50 exact
extern "C" int sub_10234a50(Tuple *t)
{
    if ((1 << t->kind) & 6)
        return sub_10234a20(t->sym);
    return sub_10234a80(t->type);
}
