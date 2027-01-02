// build: ltcg
// HLSL size queries of the DPC code emitter.
#include "symbol.h"

class DPCCodeEmitter {
protected:
    static __declspec(noinline) unsigned int __fastcall GetSymHLSLArraySize(tagSYM *sym);
    static unsigned int __fastcall GetSymHLSLSize(tagSYM *sym);
    static unsigned int __fastcall GetTupHLSLSize(Tuple *t);
    static int __fastcall UseArray(tagSYM *sym);
    static int __fastcall UseDwordType(Tuple *t);
};

// @ 0x10234330 forced counts entry=1 fill; speed off
unsigned int __fastcall DPCCodeEmitter::GetSymHLSLArraySize(tagSYM *sym)
{
    return (sym->size + 3) / 4;
}

// @ 0x10234340 exact
unsigned int __fastcall DPCCodeEmitter::GetSymHLSLSize(tagSYM *sym)
{
    return (UseArray(sym) ? GetSymHLSLArraySize(sym) : 1) * 4;
}

// @ 0x10234360 exact
unsigned int __fastcall DPCCodeEmitter::GetTupHLSLSize(Tuple *t)
{
    if (UseDwordType(t))
        return 4;
    return *(unsigned short *)((char *)t + 0x10) & 0xfff;
}
