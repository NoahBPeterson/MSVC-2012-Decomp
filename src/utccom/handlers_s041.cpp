// COM handlers that forward into the LTCG object model.
#include "utccom.h"
extern int g_103e78bc;              // FDoingCodeGen
void __fastcall LtcgInitCodegen();
void __fastcall LtcgMarkImportedSyms(unsigned long long *, int);

// @ 0x102242f0 exact
long __stdcall CC2::XObjHandler6::CodeGen2(int a, unsigned short **b, ILinkDataRO *c, ILinkDataRO *d, ILinkDataRO **e)
{
    g_103e78bc = 1;
    LtcgInitCodegen();
    unsigned long long *out;
    unsigned int n;
    long rc = d->GetDataPointer((unsigned char **)&out, (int *)&n);
    if (rc < 0)
        return 0x80004005;
    n >>= 3;
    LtcgMarkImportedSyms(out, n);
    return CodeGenCore(a, b, c, e, 0);
}
