// build: ltcg
// InterProceduralCrossPointer::MarkArguments (ip-crosspointer.obj).
// The whole-program link knows that Tuple::FindNext leaves dh untouched, so the result
// bool stays in dh across the FindNext call and the loop latch. The stand-in below has
// the same register clobber set as Tuple::FindNext (0x100646e0), and KeepFindNextArg
// keeps its second parameter non-constant under /LTCG.
#include "func.h"
#include "fleet/tuple_s083.h"

struct tagBV;
struct tagSYMBOL;
struct _WPAANALYSIS;

void __fastcall SbvSetBit(tagBV *, unsigned long);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
_WPAANALYSIS *__fastcall SSGetWpaAnalysis(tagSYMBOL *);
_WPAANALYSIS *__fastcall CreateWpaAnalysis();
_WPAANALYSIS *__fastcall SSSetWpaAnalysis(tagSYMBOL *, _WPAANALYSIS *);

struct _WPAANALYSIS {
    tagBV *gen;                 // 0x00
};

struct IPNode {
    IPNode *field_0;            // 0x00
    IPNode *field_4;            // 0x04
    IPNode *field_8;            // 0x08
    IPNode *field_c;            // 0x0c
    IPNode *field_10;           // 0x10
    char pad_14[0x08];          // 0x14
    Tuple *field_1c;            // 0x1c
    Tuple *field_20;            // 0x20
    int field_24;               // 0x24
    int field_28;               // 0x28
    int field_2c;               // 0x2c
    tagBV *field_30;            // 0x30
    int field_34;               // 0x34
    int field_38;               // 0x38
};

struct IPOuter {
    IPNode *field_0;            // 0x00
    IPNode *field_4;            // 0x04
};


__declspec(noinline) Tuple *__fastcall Tuple::FindNext(Tuple *t, unsigned char op)
{
    for (Tuple *p = *(Tuple **)((char *)t + 4); p; p = *(Tuple **)((char *)p + 4))
        if (*((unsigned char *)p + 0xc) == op)
            return p;
    return 0;
}

Tuple *__fastcall KeepFindNextArg(Tuple *t, unsigned char op)
{
    return Tuple::FindNext(t, op);
}

namespace InterProceduralCrossPointer {
bool __fastcall MarkArguments(tagFUNC *, tagBV *);
}

// @ 0x101cd0f0 forced frame align pad
bool InterProceduralCrossPointer::MarkArguments(tagFUNC *func, tagBV *bv)
{
    unsigned index = 1;
    bool result = false;
    Tuple *t = Tuple::FindNext((Tuple *)((IPOuter *)func->graph)->field_0->field_1c, 0x17);
    if (!t)
        return false;
    for (IPNode *n = (IPNode *)t->field_2c; n; n = n->field_4, ++index) {
        unsigned bit = ((IPNode *)((IPNode *)n->field_24)->field_c)->field_38;
        if (bit && SbvTestBit(bv, bit)) {
            _WPAANALYSIS *wpa = SSGetWpaAnalysis((tagSYMBOL *)func->symbol);
            if (!wpa) {
                wpa = CreateWpaAnalysis();
                SSSetWpaAnalysis((tagSYMBOL *)func->symbol, wpa);
            }
            SbvSetBit(wpa->gen, index);
            result = true;
        }
    }
    return result;
}
