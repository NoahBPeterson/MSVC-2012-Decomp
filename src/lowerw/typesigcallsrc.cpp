// Finding the signature that describes a call instruction's source.
#include "fesymbol.h"
#include "tuple.h"

struct tagCORSIG;
#pragma pack(push, 1)
#pragma pack(pop)
struct CallSymTuple {
    char pad[0x41];
    unsigned char flags_41;
};

tagCORSIG *__fastcall WvmGetTypeSigOperand(Tuple *t);
tagCORSIG *__fastcall WvmGetRetTypeFromFnptrSig(tagCORSIG *sig);
tagCORSIG *__fastcall WvmGetNontrivialRetTypeFromSig(tagSYMBOL *sym);
enum CorElementType { ELEMENT_TYPE_FNPTR = 0x1b };
int __fastcall WvmSigIsET(tagCORSIG *sig, CorElementType et);

// @ 0x101b0e40 forced 0,5,6,7,8,11,10,9~/1,2,3,4; frame align on; reg t178 eax; reg sym ecx
tagCORSIG *__fastcall WvmGetTypeSigCallSrc(Tuple *t)
{
    if (t->src->kind != 4) {
        tagCORSIG *sig = WvmGetTypeSigOperand(t->src);
        if (sig && WvmSigIsET(sig, ELEMENT_TYPE_FNPTR))
            return WvmGetRetTypeFromFnptrSig(sig);
        return sig;
    }
    tagSYMBOL *sym = Tuple::GetCallFeSym(t);
    if (!sym || !(sym->flags_20 & 0x2000000))
        return 0;
    if ((sym->flags_3b & 0x1f) != 7)
        return WvmGetNontrivialRetTypeFromSig(sym);
    if (!(((CallSymTuple *)t)->flags_41 & 8))
        return 0;
    return WvmGetNontrivialRetTypeFromSig(sym);
}
