// build: /GS
// cgintrin.obj: __cpuid and __cpuidex. The array of alias sets gives the function its stack cookie.
#include "expand_other.h"
#include "context.h"

unsigned ItfNewPAS(unsigned base, long offset, unsigned size);

// @ 0x10249770 forced frame align on
Tuple *CgiCpuID(Tuple *instr, Tuple **args, int count)
{
    unsigned pas[4] = { 0, 0, 0, 0 };
    if (tlsContext.optimizing && !FWvmSafe.value) {
        unsigned base = MscGetDstPasIndex(instr);
        for (int i = 0; i < 4; ++i)
            pas[i] = ItfNewPAS(base, i * 4, 4);
    }
    Tuple *leaf = LoForceOprToType(args[1], g_103fa5e4, instr);
    Tuple *function = LoMakeTmpVarReg(g_103fa5e4);
    function = Tuple::MakeUnary(0x13b, g_103fa5e4, function, leaf, Tuple::InsertBefore, instr);
    Read_dst(function)->reg = tlsContext.registers + 17;
    Tuple *results[4];
    for (int i = 0; i < 4; ++i)
        results[i] = LoMakeTmpVarReg(g_103fa5e4);
    Tuple *subleaf = count > 2 ? LoForceOprToType(args[2], g_103fa5e4, instr) : Tuple::MakeIntConst(g_103fa5e4, 0);
    Tuple *subfunction = LoMakeTmpVarReg(g_103fa5c4);
    subfunction = Tuple::MakeUnary(0x13b, g_103fa5c4, subfunction, subleaf, Tuple::InsertBefore, instr);
    Read_dst(subfunction)->reg = tlsContext.registers + 18;
    Tuple *t = Tuple::MakeUnary(0x59, g_103fa5e4, results[0], function->dst, Tuple::InsertBefore, instr);
    Tuple::AppendSrc(t, subfunction->dst);
    Tuple::AppendDst(t, results[1]);
    Tuple::AppendDst(t, results[2]);
    Tuple::AppendDst(t, results[3]);
    Tuple *address = LoForceOprToType(args[0], g_103fa5e8, instr);
    Tuple *pointer = LoMakeTmpVarReg(g_103fa5e8);
    Tuple::MakeUnary(LoMOVorLEA(address), g_103fa5e8, pointer, address, Tuple::InsertBefore, instr);
    for (int i = 0; i < 4; ++i) {
        Tuple *element = Tuple::MakeIndir(0x4fe, g_103fa5e4, 0, i * 4, pointer, 0, pas[i], 0xff);
        Tuple::MakeUnary(0x13b, g_103fa5e4, element, results[i], Tuple::InsertBefore, instr);
    }
    return t;
}
