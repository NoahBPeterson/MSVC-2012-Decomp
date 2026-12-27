// LtcgGetNextSym (ltcg.obj): walks the module's symbol table and hands out the symbols worth keeping.
#include "staticvalue.h"

struct tagSYMBOL;
struct tagMOD;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x14];
    int field_14;                    // 0x14
    char field_18[8];
    unsigned field_20;               // 0x20
    char field_24[0x10];
    unsigned char field_34;          // 0x34: the symbol's kind
    char field_35;
    unsigned char field_36;          // 0x36
    char field_37[4];
    unsigned long field_3b;          // 0x3b: flags
    char field_3f[0xd];
    unsigned char field_4c;          // 0x4c
    char field_4d[7];
    void *field_54;                  // 0x54
    char field_58[4];
    unsigned field_5c;               // 0x5c
};

struct tagMOD {
    char field_0[0x388];
    unsigned char field_388;         // 0x388
};

struct CorMethodInfo {
    char field_0[0x10];
    unsigned field_10;               // 0x10
    unsigned char field_14;          // 0x14
};
#pragma pack(pop)

class NoValidation;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindDtor;
extern AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindVecDtor;
extern AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindDelDtor;

namespace TypeSystem {
class Builder {
public:
    void StoreVirtualFuncSymbol(tagSYMBOL *, tagMOD *);
};
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
}

tagSYMBOL *ModForeachSsr(tagMOD *);
int SsrFree(tagSYMBOL *);


// Bits of the symbol, read through accessors: the original tests a copy of the byte.
static __forceinline unsigned flag(unsigned long flags, int bit)
{
    unsigned value = (flags >> bit) & 1;
    __assume(value <= 1);
    return value;
}

static __forceinline unsigned char isReferenced(tagSYMBOL *sym)
{
    unsigned char value = sym->field_36 & 1;
    __assume(sym != 0);
    return value;
}

static __forceinline void discard(tagSYMBOL *sym, const StaticValue<tagMOD *> &module)
{
    if (sym->field_4c & 1)
        TypeSystem::builder.value->StoreVirtualFuncSymbol(sym, module.value);
    SsrFree(sym);
}

// @ 0x10117830 forced 0,2,7,8,9,10,11,23,24,25,12,17,13,14,15,16,5,26,27,45,48,49,54~,18,19,40,21,6,31,32,33,37,38,39~,22,46,47,28,29,30,34,41,3,4,50,51,1/20~,35,36,42,43,44,52,53,55,56; counts entry=1000 bi@17.0=0:0:0 v@1=1:1,4:1 v@2=1:1 v@3=1:1,4:1 fill; speed off; recalc k0 off; reg k0 edi; reg t352 cl; reg t354 cl; reg ?g_103fa9c0@?1??LtcgGetNextSym@@YIPAUtagSYMBOL@@PAUtagMOD@@@Z@4V?$StaticValue@PAUtagMOD@@@@A$1 eax; reg ?g_103fa9c0@?1??LtcgGetNextSym@@YIPAUtagSYMBOL@@PAUtagMOD@@@Z@4V?$StaticValue@PAUtagMOD@@@@A$2 eax
tagSYMBOL *LtcgGetNextSym(tagMOD *mod)
{
    static StaticValue<tagMOD *> g_103fa9c0;                  // the module being walked
    if (mod) {
        ModForeachSsr(mod);
        g_103fa9c0.value = mod;
        return 0;
    }
    while (tagSYMBOL *sym = ModForeachSsr(0)) {
        unsigned long flags;
        unsigned kind;
        switch (sym->field_34) {
        case 1:
            flags = sym->field_3b;
            if (flag(flags, 11))
                continue;
            kind = (flags >> 5) & 0xf;
            switch (kind) {
            case 1:
            case 3:
                if ((sym->field_20 & 0x60) != 0x20) {
                    if ((sym->field_20 & 0x200000) && (sym->field_20 & 0x1000000))
                        continue;
                    sym->field_14 = 0;
                    return sym;
                }
                // fall through
            case 2:
                if (g_103fa9c0.value->field_388 & 4)
                    continue;
                if (isReferenced(sym)) {
                    sym->field_14 = 0;
                    if (kind != 4)
                        return sym;
                    continue;
                }
                if ((sym->field_20 & 0x1000000) && (sym->field_20 & 0x200000))
                    continue;
                SsrFree(sym);
            }
            continue;

        case 4:
            flags = sym->field_3b;
            kind = (flags >> 5) & 0xf;
            switch (kind) {
            case 2:
            case 4:
                if (flag(flags, 11))
                    continue;
                if (g_103fa9c0.value->field_388 & 4)
                    continue;
                if (isReferenced(sym)) {
                    if (sym->field_20 & 0x200000) {
                        CorMethodInfo *method = (CorMethodInfo *)sym->field_54;
                        if (!method || method->field_14 != 6 ||
                            (method->field_10 & 0xff000000) == 0x2b000000)
                            continue;
                    }
                    sym->field_14 = 0;
                    if (kind == 4)
                        return sym;
                    continue;
                }
                if (sym != WvmSsrCallUnwindDtor.value && sym != WvmSsrCallUnwindVecDtor.value &&
                    sym != WvmSsrCallUnwindDelDtor.value)
                    discard(sym, g_103fa9c0);
                continue;

            case 3:
            case 5:
                if ((flag(flags, 15) && !(sym->field_5c & 0x20) && !(g_103fa9c0.value->field_388 & 4)) ||
                    (flag(flags, 16) && !isReferenced(sym))) {
                    discard(sym, g_103fa9c0);
                    continue;
                }
                sym->field_14 = 0;
                if (kind == 5)
                    return sym;
            }
        }
    }
    return 0;
}
