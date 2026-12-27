// build: ltcg /Ob1 /Zc:wchar_t-
#include "tuple.h"
#include "context.h"

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    int attributes;
    char field_24[0x17];
    unsigned returnType;
    char field_3f[5];
    unsigned long returnSize;
    char field_48[0x1a];
    short formalCount;
};
#pragma pack(pop)

int MscHasStructParam(int, TupleType, unsigned long);
TupleType ParsePackLength(unsigned long, unsigned short, unsigned short);
__declspec(noreturn) void assert(const unsigned short *, int);
extern const TupleType g_103e7378, g_103e737c, g_103e7380, g_103e7384, g_103e7388;
extern const TupleType g_103e738c, g_103e7390, g_103e7394, g_103e7398;

// Keep the type conversion visible so LTCG sees the two unused trailing arguments.
TupleType p2type(unsigned kind, unsigned long size, unsigned short, unsigned short)
{
    TupleType type = g_103e7378;
    switch (kind) {
    case 0: break;
    case 1: type.bits = 0x1000 | (size & 0xfff); break;
    case 2: type.bits = 0x2000 | (size & 0xfff); break;
    case 3: case 11: case 12:
        type.bits = (tlsContext.pointerType & 0x1f000) | (size & 0xfff);
        break;
    case 4: type.bits = (tlsContext.referenceType & 0x1f000) | (size & 0xfff); break;
    case 5: case 10: type.bits = 0x5000 | (size & 0xfff); break;
    case 6: type.bits = 0x6000 | (size < 0x1000 ? size : 0); break;
    case 7:
        if (size)
            type.bits = 0x6000 | (size & 0xfff);
        else
            type = g_103e7394;
        break;
    case 13: type = ParsePackLength(size, 0, 0); break;
    case 14: type = g_103e7398; break;
    case 17: type = g_103e7384; break;
    case 18: type = g_103e7380; break;
    case 19: type = g_103e737c; break;
    case 20: type = g_103e7388; break;
    case 21: type = g_103e7390; break;
    case 22: type = g_103e738c; break;
    default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\getattr.c", 0x3e4);
    }
    return type;
}

// @ 0x100be3e0 forced 0,2,1
int MscNumFormalParameters(tagSYMBOL *function)
{
    TupleType type = p2type(function->returnType & 31, function->returnSize, 0, 0);
    if (MscHasStructParam(function->attributes, type, function->returnSize))
        return function->formalCount + 1;
    return function->formalCount;
}
