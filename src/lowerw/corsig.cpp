// CORSIG (CLR signature) helpers in lowerw.obj.
#include "symbol.h"
#include "tuple.h"
#include <string.h>
#include "accessors.h"

CHECKED_READ(definition)

// A signature blob: a 4-byte length followed by that many bytes.
struct tagCORSIG {
    int length;
    unsigned char data[1];
};

enum CorElementType {
    ELEMENT_TYPE_PTR = 0xf,
    ELEMENT_TYPE_BYREF = 0x10,
    ELEMENT_TYPE_FNPTR = 0x1b,
    ELEMENT_TYPE_CMOD_REQD = 0x1f,
    ELEMENT_TYPE_CMOD_OPT = 0x20,
};

struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[8];
    tagMOD *module;                                     // +8
    char pad_c[0x14];
    unsigned flags;                                     // +0x20
    char pad_24[0x10];
    unsigned char storage;                              // +0x34
    char pad_35[0x18];
    unsigned token;                                     // +0x4d, unaligned in the original
};
#pragma pack(pop)


char *getmem(unsigned pool, unsigned size);
tagCORSIG *ModGetCorSig(tagSYMBOL *, int);
tagCORSIG *IMetaGetTypeSigFromToken(tagMOD *, unsigned token, int, CorElementType);
unsigned char *WvmCorsigSkipCMod(tagCORSIG *);
unsigned char *WvmCorsigGetNextElement(unsigned char *);
int WvmCorsigCompressedDataSize(unsigned char *);
int WvmWriteCEEType(unsigned char *out, int, TupleType type);
tagCORSIG *WvmGetAddrOfSig(tagCORSIG *sig, int);

// @ 0x101f3070 exact
tagCORSIG *__fastcall WvmGetCorsigFromSymbol(tagSYM *sym, unsigned char flag)
{
    tagSYMBOL *symbol = sym->symbol;
    tagCORSIG *sig = 0;
    if (symbol) {
        if (symbol->flags & 0x2000000) {
            sig = ModGetCorSig(symbol, 0);
            if (flag) {
                int byRef = 0;
                if ((sym->field_a & 0x40) || (symbol->flags & 0x1000000))
                    byRef = 1;
                sig = WvmGetAddrOfSig(sig, byRef);
            }
        } else if (symbol->storage == 1 && (symbol->flags & 0x200000)) {
            CorElementType type;
            if (!(sym->field_a & 0x40) && !(symbol->flags & 0x1000000))
                type = ELEMENT_TYPE_PTR;
            else
                type = ELEMENT_TYPE_BYREF;
            sig = IMetaGetTypeSigFromToken(symbol->module, symbol->token, flag, type);
        }
    }
    return sig;
}

static __forceinline tagCORSIG *CopySig(unsigned char *data, int length)
{
    tagCORSIG *copy = (tagCORSIG *)getmem(0, length + 5);
    copy->length = length;
    memcpy(copy->data, data, length);
    return copy;
}

// The return type of a function pointer's signature; for a pointer to a function pointer, that one's.
// @ 0x101f3130 forced 0,1,2,9,10,3,4,5,6,7,8,12,11,13,14; frame align on; counts entry=0 bi@5.0=0:0:0 fill; speed off
tagCORSIG *WvmGetRetTypeFromFnptrSig(tagCORSIG *sig)
{
    unsigned char *p, *end;
    while (end = (unsigned char *)sig + sig->length + 4, p = WvmCorsigSkipCMod(sig), *p == ELEMENT_TYPE_FNPTR) {
        p = WvmCorsigGetNextElement(p) + 1;
        p += WvmCorsigCompressedDataSize(p);
        unsigned char *start = p;
        int nested = 0;
        while (p < end) {
            int done = 1;
            switch (*p) {
            case ELEMENT_TYPE_FNPTR:
                nested = 1;
                break;
            case ELEMENT_TYPE_PTR:
            case ELEMENT_TYPE_BYREF:
            case ELEMENT_TYPE_CMOD_REQD:
            case ELEMENT_TYPE_CMOD_OPT:
                done = 0;
                break;
            }
            if (nested)
                break;
            p = WvmCorsigGetNextElement(p);
            if (done)
                break;
        }
        if (!nested)
            return CopySig(start, p - start);
        sig = CopySig(p, end - p);
    }
    return 0;
}

static __forceinline int LeafKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int ConstKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}
