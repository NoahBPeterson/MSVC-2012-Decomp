// build: /Zc:wchar_t-
// Select the physical register order for the symbol's base type and width.
#include "tuple.h"

struct tagSYM { TupleType type; };

__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
unsigned long *__fastcall NColMdGetPrefRegOrder(tagSYM *);
extern const unsigned long g_10005ea0[];
extern const unsigned long g_10005ee8[];
extern const unsigned long g_10005f50[];
extern const unsigned long g_10005fb8[];
extern const unsigned long g_10006020[];
extern const unsigned long g_10006080[];
extern const unsigned long g_100060d0[];
extern const unsigned long g_10006150[];
extern const unsigned long g_1001d520[];
extern const unsigned long g_10021bc0[];
extern const unsigned long g_10021c08[];
extern const unsigned long g_10021c50[];

// @ 0x1009e410 forced 0,11,12,13,22,1,3,5,7,8,14,17,19,20,2,18,15,16,23,24,25,28,29,4,36,37,42,30,31,21,9,6,26,27/41,10,32,34,35,33,38,40,39
const unsigned long *__fastcall NColMdGetRegOrder(tagSYM *sym)
{
    int base = (int)sym->type.BaseType();
    if (base == 12) {
        unsigned width = (unsigned short)sym->type.bits & 0xfff;
        if (width == 16) return g_10006020;
        if (width == 8) return g_10006080;
        if (width == 4) return g_10021c50;
        if (width == 32) return g_10005ea0;
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x35c);
    } else if (base <= 12) {
        switch (base) {
        case 1:
        case 2:
        case 3:
        case 6:
            return NColMdGetPrefRegOrder(sym);
        case 5: {
            unsigned width = (unsigned short)sym->type.bits & 0xfff;
            if (width == 4) return g_10006150;
            if (width == 8) return g_100060d0;
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x34c);
        }
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x382);
        }
    } else switch (base) {
    case 13: {
        unsigned width = (unsigned short)sym->type.bits & 0xfff;
        if (width == 16) return g_10005fb8;
        if (width == 8) return g_10021c08;
        if (width == 32) return g_10005ea0;
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x36c);
    }
    case 14: {
        unsigned width = (unsigned short)sym->type.bits & 0xfff;
        if (width == 16) return g_10005f50;
        if (width == 8) return g_10005ee8;
        if (width == 4) return g_10021bc0;
        if (width == 32) return g_10005ea0;
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x37d);
    }
    case 15:
        return g_1001d520;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x382);
    }
}
