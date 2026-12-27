// build: /Zc:wchar_t-
// Start with a private copy of the register set for the type's class and width.
#include "tuple.h"
#include "context.h"

struct tagSBV;
struct tagBV {
    union { tagBV *nextFree; tagSBV *head; };
    int pool : 8;
    unsigned bitCount : 24;
};

char *__fastcall getmem(unsigned, unsigned);

void __fastcall assert(const unsigned short *, int);
void __fastcall SbvCopy(tagBV *, tagBV *);

// @ 0x100693b0 forced 0,1,3,11,12,13,22,23,24,25,27,53,2,4,5,7,49,28,14,17,19,20,30,8,9,29,15,16,31,18,32,33,36,38,40,41,6,44,46,47,39,21,26,10,48~/50,51,52,34,35,42,43,37,45; speed off; reg t490 edi; reg base eax
tagBV *__fastcall NColMdGetInitialRegisters(TupleType type)
{
    tagBV *result = tlsContext.freeVectors[8];
    if (result) {
        tlsContext.freeVectors[8] = result->nextFree;
        result->head = 0;
    } else {
        result = (tagBV *)getmem(8, sizeof(tagBV));
    }
    result->pool = 8;
    tagBV *src;
    int base = (int)type.BaseType();
    if (base == 12) {
        unsigned width = type.bits & 0xfff;
        if (width == 4) src = tlsContext.tls_11990;
        else if (width == 8) src = tlsContext.tls_1198c;
        else if (width == 32) src = tlsContext.tls_11984;
        else if (width == 16) src = tlsContext.tls_11988;
        else {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x290);
            src = tlsContext.tls_11990;
        }
    } else if (base <= 12) {
        switch (base) {
        case 1:
        case 2:
        case 3:
        case 6:
            switch (type.bits & 0xfff) {
            case 1: src = tlsContext.registerSets[3]; break;
            case 2: src = tlsContext.registerSets[2]; break;
            case 4: src = tlsContext.registerSets[1]; break;
            case 8: src = (*(tagBV * *)tlsContext.registerSets); break;
            default:
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x276);
                src = tlsContext.tls_11990;
            }
            break;
        case 5: {
            unsigned width = type.bits & 0xfff;
            if (width == 4) src = tlsContext.tls_119ac;
            else if (width == 8) src = tlsContext.tls_119b0;
            else {
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x282);
                src = tlsContext.tls_11990;
            }
            break;
        }
        default:
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x2af);
            src = tlsContext.tls_11990;
        }
    } else switch (base) {
    case 13: {
        unsigned width = type.bits & 0xfff;
        if (width == 8) src = tlsContext.tls_119a4;
        else if (width == 16) src = tlsContext.tls_119a0;
        else if (width == 32) src = tlsContext.tls_11984;
        else {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x29d);
            src = tlsContext.tls_11990;
        }
        break;
    }
    case 14: {
        unsigned width = type.bits & 0xfff;
        if (width == 4) src = tlsContext.tls_1199c;
        else if (width == 8) src = tlsContext.tls_11998;
        else if (width == 16) src = tlsContext.tls_11994;
        else if (width == 32) src = tlsContext.tls_11984;
        else {
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x2ab);
            src = tlsContext.tls_11990;
        }
        break;
    }
    case 15:
        src = tlsContext.tls_11980;
        break;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\ncolormd.c", 0x2af);
        src = tlsContext.tls_11990;
    }
    SbvCopy(result, src);
    return result;
}
