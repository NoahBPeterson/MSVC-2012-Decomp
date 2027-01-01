// Finding the nontrivial return type in a method signature.
#include "fesymbol.h"
struct tagCORSIG;
#pragma pack(1)
#pragma pack()

tagCORSIG * __fastcall ModGetCorSig(tagSYMBOL *, int);
unsigned char * __fastcall WvmCorsigSkipCMod(tagCORSIG *);

// @ 0x101b0e90 forced 0,1,2,3,4,8,5,7,6~; frame align pad
tagCORSIG * __fastcall WvmGetNontrivialRetTypeFromSig(tagSYMBOL *sym)
{
    tagCORSIG *sig = ModGetCorSig(sym, 0);
    if ((sym->flags_3b & 0x1f) == 6)
        return sig;
    if (sig) {
        unsigned char c = *WvmCorsigSkipCMod(sig);
        if (!c)
            return sig;
        if (c <= 0xd)
            return 0;
        if (c <= 0x17)
            return sig;
        if (c <= 0x19)
            return 0;
    }
    return sig;
}
