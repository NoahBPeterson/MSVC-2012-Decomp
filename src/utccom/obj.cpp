// COM object wrappers and the LTCG helpers behind them.
#include "utccom.h"
unsigned long long __fastcall LtcgObjtkFromSzSymbol(char *);

// @ 0x10224830 exact
long __stdcall CC2::XCOFFObj::ObjtkFromSzSymbol(ILinkDataRO *obj, unsigned long long *tok)
{
    void *local;
    long rc = obj->GetDataPointer((unsigned char **)&obj, (int *)&local);      // the name, in place of the parameter
    if (rc < 0)
        return 0x80004005;
    unsigned long long t = LtcgObjtkFromSzSymbol((char *)obj);
    *tok = t;
    if (t == ~0ULL)
        return 0x80004005;
    return 0;
}
