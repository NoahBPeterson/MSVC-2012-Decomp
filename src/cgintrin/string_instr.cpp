#include "tuple.h"
enum TyBaseType { IntegerType = 1 };
enum TyFEAlign { DefaultAlign = 0 };
extern TupleType g_103fa5e8;
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *);
unsigned MscGetSrcPasIndex(Tuple *);
unsigned MscGetDstPasIndex(Tuple *);

// @ 0x101555c0 forced 0,1,3,2; conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
Tuple *CgiEmitStringInstrForBlockIntrin(Tuple *instr, unsigned char fill, Tuple **const args)
{
    // Keep the unsigned load separate from the signed extension.
    unsigned raw = instr->elementSize;
    __assume(raw <= 0xffff);
    int size = (short)raw;
    Tuple *count = LoForceOprToType(args[2], g_103fa5e8, instr);
    TupleType type(IntegerType, size);
    Tuple *result;
    if (fill) {
        result = Tuple::MakeMultiSrc(0x20f, type, args[0],
            LoForceOprToType(args[1], g_103fa5e8, instr), count, 0, 0, 0, instr);
    } else {
        result = Tuple::MakeMultiSrc(0x20c, type, args[0], args[1], count, 0, 0, 0, instr);
        Tuple::AppendSrc(result, Tuple::MakeSymSet(MscGetSrcPasIndex(instr)));
    }
    Tuple::AppendDst(result, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
    return result;
}
