// build: /Zc:wchar_t-
// Start with a private copy of the register set for the type's class and width.
#include "tuple.h"

struct tagSBV;
struct tagBV {
    union { tagBV *nextFree; tagSBV *head; };
    int pool : 8;
    unsigned bitCount : 24;
};

char *__fastcall getmem(unsigned, unsigned);

extern __declspec(thread) tagBV *tls_5e8;
extern __declspec(thread) tagBV *tls_11970;
extern __declspec(thread) tagBV *tls_11974;
extern __declspec(thread) tagBV *tls_11978;
extern __declspec(thread) tagBV *tls_1197c;
extern __declspec(thread) tagBV *tls_11980;
extern __declspec(thread) tagBV *tls_11984;
extern __declspec(thread) tagBV *tls_11988;
extern __declspec(thread) tagBV *tls_1198c;
extern __declspec(thread) tagBV *tls_11990;
extern __declspec(thread) tagBV *tls_11994;
extern __declspec(thread) tagBV *tls_11998;
extern __declspec(thread) tagBV *tls_1199c;
extern __declspec(thread) tagBV *tls_119a0;
extern __declspec(thread) tagBV *tls_119a4;
extern __declspec(thread) tagBV *tls_119ac;
extern __declspec(thread) tagBV *tls_119b0;
void __fastcall assert(const unsigned short *, int);
void __fastcall SbvCopy(tagBV *, tagBV *);

// @ 0x100693b0 forced 0,1,3,11,12,13,22,23,24,25,27,53,2,4,5,7,49,28,14,17,19,20,30,8,9,29,15,16,31,18,32,33,36,38,40,41,6,44,46,47,39,21,26,10,48~/50,51,52,34,35,42,43,37,45; speed off; reg t458 edi; reg base eax
tagBV *__fastcall NColMdGetInitialRegisters(TupleType type)
{
    tagBV *result = tls_5e8;
    if (result) {
        tls_5e8 = result->nextFree;
        result->head = 0;
    } else {
        result = (tagBV *)getmem(8, sizeof(tagBV));
    }
    result->pool = 8;
    tagBV *src;
    int base = (int)type.BaseType();
    if (base == 12) {
        unsigned width = type.bits & 0xfff;
        if (width == 4) src = tls_11990;
        else if (width == 8) src = tls_1198c;
        else if (width == 32) src = tls_11984;
        else if (width == 16) src = tls_11988;
        else {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x290);
            src = tls_11990;
        }
    } else if (base <= 12) {
        switch (base) {
        case 1:
        case 2:
        case 3:
        case 6:
            switch (type.bits & 0xfff) {
            case 1: src = tls_1197c; break;
            case 2: src = tls_11978; break;
            case 4: src = tls_11974; break;
            case 8: src = tls_11970; break;
            default:
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x276);
                src = tls_11990;
            }
            break;
        case 5: {
            unsigned width = type.bits & 0xfff;
            if (width == 4) src = tls_119ac;
            else if (width == 8) src = tls_119b0;
            else {
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x282);
                src = tls_11990;
            }
            break;
        }
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x2af);
            src = tls_11990;
        }
    } else switch (base) {
    case 13: {
        unsigned width = type.bits & 0xfff;
        if (width == 8) src = tls_119a4;
        else if (width == 16) src = tls_119a0;
        else if (width == 32) src = tls_11984;
        else {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x29d);
            src = tls_11990;
        }
        break;
    }
    case 14: {
        unsigned width = type.bits & 0xfff;
        if (width == 4) src = tls_1199c;
        else if (width == 8) src = tls_11998;
        else if (width == 16) src = tls_11994;
        else if (width == 32) src = tls_11984;
        else {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x2ab);
            src = tls_11990;
        }
        break;
    }
    case 15:
        src = tls_11980;
        break;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x2af);
        src = tls_11990;
    }
    SbvCopy(result, src);
    return result;
}
