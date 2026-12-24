// Formatting a symbol's type information for diagnostics.
#include <stddef.h>

// The packed part of a symbol that says what its type is.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x1c];
    unsigned type;                      // 0x1c: the size in bytes
    char field_20[0x1b];
    unsigned typeKind : 5;              // 0x3b
    unsigned : 27;
    unsigned char isRestrict : 1;       // 0x3f
    unsigned char : 4;
    unsigned char isArray : 1;
    unsigned char isUnion : 1;
    unsigned char : 1;
    char field_40[2];
    unsigned char : 1;                  // 0x42
    unsigned char alignLog2 : 4;
    unsigned char isAligned : 1;
    unsigned char : 2;
};
#pragma pack(pop)

extern "C" __declspec(dllimport) int __cdecl swprintf_s(unsigned short *, size_t, const unsigned short *, ...);

#define BIT_READ(field) \
    static __forceinline unsigned Read_##field(tagSYMBOL *s) { unsigned v = s->field; __assume(s != 0); return v; }
BIT_READ(isRestrict)
BIT_READ(isArray)
BIT_READ(isUnion)
BIT_READ(isAligned)

#define W(s) (const unsigned short *)L##s

// The 128- and 256-bit vector types.
static __forceinline bool IsVectorKind(unsigned kind)
{
    switch (kind) { case 0x11: case 0x12: return true; case 0x13: return true; case 0x14: case 0x15: case 0x16: return true; } return false;
}

// @ 0x101d73f0 exact
void ModFormatSsrTypeInfo(unsigned short *out, unsigned, tagSYMBOL *sym)
{
    unsigned type = sym->type;
    int n = 0;
    int left = 0x40;

    if (Read_isAligned(sym) && !IsVectorKind(sym->typeKind)) {
        n = swprintf_s(out, left, W("__declspec(align(%u)) "), (unsigned)(1i64 << sym->alignLog2));
        out += n;
        left -= n;
    }
    if (Read_isRestrict(sym)) {
        n += swprintf_s(out, left, W("__restrict "));
        out += n;
        left -= n;
    }
    if (Read_isUnion(sym)) {
        swprintf_s(out, left, W("union (%u bytes)"), type);
    } else if (Read_isArray(sym)) {
        if (type == 0)
            swprintf_s(out, left, W("array"));
        else
            swprintf_s(out, left, W("array (%u bytes)"), type);
    } else {
        switch (sym->typeKind) {
        case 0:
            swprintf_s(out, left, W("undefined (%u bytes)"), type);
            break;
        case 1:
            switch (type) {
            case 1: swprintf_s(out, left, W("signed char")); break;
            case 2: swprintf_s(out, left, W("short")); break;
            case 4: swprintf_s(out, left, W("int")); break;
            case 8: swprintf_s(out, left, W("__int64")); break;
            default: swprintf_s(out, left, W("signed integer (%u bytes)"), type); break;
            }
            break;
        case 2:
            switch (type) {
            case 1: swprintf_s(out, left, W("unsigned char")); break;
            case 2: swprintf_s(out, left, W("unsigned short")); break;
            case 4: swprintf_s(out, left, W("unsigned int")); break;
            case 8: swprintf_s(out, left, W("unsigned __int64")); break;
            default: swprintf_s(out, left, W("unsigned integer (%u bytes)"), type); break;
            }
            break;
        case 4:
            n = swprintf_s(out, left, W("unsigned "));
            out += n;
            left -= n;
            // fall through
        case 3:
        case 11:
        case 12:
            n = swprintf_s(out, left, W("pointer"));
            if (type != 8)
                swprintf_s(out + n, left - n, W(" (%u bytes)"), type);
            break;
        case 5:
            switch (type) {
            case 4: swprintf_s(out, left, W("float")); break;
            case 8: swprintf_s(out, left, W("double")); break;
            default: swprintf_s(out, left, W("real (%u bytes)"), type); break;
            }
            break;
        case 6:
            swprintf_s(out, left, W("struct (%u bytes)"), type);
            break;
        case 7:
            n = swprintf_s(out, left, W("void"));
            if (type != 0)
                swprintf_s(out + n, left - n, W(" (%u bytes)"), type);
            break;
        case 8:
            swprintf_s(out, left, W("complex (%u bytes)"), type);
            break;
        case 9:
            if (type == 1)
                swprintf_s(out, left, W("bool"));
            else
                swprintf_s(out, left, W("logical (%u bytes)"), type);
            break;
        case 10:
            swprintf_s(out, left, W("real (%u bytes)"), type);
            break;
        case 14:
            swprintf_s(out, left, W("generic"));
            break;
        case 13:
            swprintf_s(out, left, W("packed (%u bytes)"), type);
            break;
        case 19:
            swprintf_s(out, left, W("__m128"));
            break;
        case 18:
            swprintf_s(out, left, W("__m128d"));
            break;
        case 17:
            swprintf_s(out, left, W("__m128i"));
            break;
        case 20:
            swprintf_s(out, left, W("__m256"));
            break;
        case 21:
            swprintf_s(out, left, W("__m256d"));
            break;
        case 22:
            swprintf_s(out, left, W("__m256i"));
            break;
        default:
            __assume(0);
        }
    }
}
