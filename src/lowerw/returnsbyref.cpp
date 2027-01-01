// Testing whether a method's signature says it returns by reference.
#include "context.h"
#include "fesymbol.h"
struct tagCILMETASCOPE { char pad[1]; };
struct SigInfo {
    char pad_0[8];
    unsigned char *sig;
    unsigned pad_c;
    unsigned token;
};

unsigned long __fastcall IMetaSkipSigModifier(const unsigned char *p, unsigned long len);
int __fastcall IMetaIsConstructor(tagCILMETASCOPE *scope, unsigned token);

// @ 0x10181a50 forced 0,3,1,2,4; counts entry=1000 fill; speed off
int __fastcall WvmFuncReturnsByRef(tagSYMBOL *sym)
{
    unsigned char *sig = ((SigInfo *)sym->field_54)->sig;
    unsigned skipped = IMetaSkipSigModifier(sig + 4, *(unsigned *)sig);
    unsigned token = ((SigInfo *)sym->field_54)->token;
    if (IMetaIsConstructor((tagCILMETASCOPE *)(((char *&)tlsContext.module) + 0x2f4), token) || sig[4 + skipped] != 0x10)
        return 0;
    return 1;
}
