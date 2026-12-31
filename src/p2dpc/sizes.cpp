// HLSL size queries from p2dpc.obj.
#include "tuple.h"
#include "fleet/p2dpc_s018.h"

struct tagSYM { char field_0[0x24]; int field_24; };


// (also written as 0x10234360 in src/p2dpc/size.cpp, exact there; that one counts)
unsigned __fastcall DPCCodeEmitter::GetTupHLSLSize(Tuple *t)
{
    if (UseDwordType(t)) return 4;
    return t->type & 0xfff;
}

// (also written as 0x10234330 in src/p2dpc/size.cpp, open there; that one counts) other: the original uses push 4/pop ecx/idiv for the /4; /O1 strength-reduces to shifts
unsigned __fastcall DPCCodeEmitter::GetSymHLSLArraySize(tagSYM *s)
{
    return (unsigned)((s->field_24 + 3) / 4);
}

// (also written as 0x10234340 in src/p2dpc/size.cpp, open there; that one counts) schedule: the original tail-calls GetSymHLSLArraySize; ours goes through a join block
unsigned __fastcall DPCCodeEmitter::GetSymHLSLSize(tagSYM *s)
{
    if (UseArray(s)) return GetSymHLSLArraySize(s);
    return 4;
}
