#include "block.h"
#include "tuple.h"
struct StrideConstant {
    char field_0[0x28];
    __int64 value;
};
class DataDependence {
    static Tuple *DD_StrictSecondaryStrideFromPhi(Tuple *);
    static void DD_ConvertPointerToArray(Tuple *, Tuple *, Tuple *, Tuple *);
    static void DD_AddReferenceToLoopNest(Tuple *, Tuple *, tagBLOCK *);
    static void DD_PossiblyConvertPointerToArray(Tuple *, Tuple *, tagBLOCK *, Tuple *, tagBLOCK *);
};

// @ 0x101a0ff0 forced 0,1,2,11,3,4,10,5,6,7,8,13,12,14,15,9; reg mem edi; reg def ebx; reg header ecx; reg phi esi; prio stride last; reg t191 eax; speed off
void DataDependence::DD_PossiblyConvertPointerToArray(Tuple *mem, Tuple *stmt,
    tagBLOCK *block, Tuple *loop, tagBLOCK *header)
{
    Tuple *def = mem->src->ud_link;
    if (!def || !def->prev)
        return;
    Tuple *phi = header->first->next;
    Tuple *end = header->last;
    for (; phi != end; phi = phi->next) {
        if (phi->opcode != 0x529 || phi->dst != def || !phi->field_14)
            continue;
        Tuple *stride = DD_StrictSecondaryStrideFromPhi(phi);
        if (stride && ((StrideConstant *)stride)->value == (int)((unsigned short)mem->type.bits & 0xfff)) {
            DD_ConvertPointerToArray(mem, stmt, loop, stride);
            DD_AddReferenceToLoopNest(mem->src, stmt, block);
            return;
        }
    }
}
