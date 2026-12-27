#include "fleet/p2dpc_s016.h"


// @ 0x1022d470 forced 0,3,5,7,6,4,1,2,8; headmerge L4#1 off
void DPCCodeEmitter::GenBaseTypeReinterpreter(BASE_TYPE_ID_TYPE type)
{
    if (type == 0)
        text.Append("asuint");
    else if (type == 1)
        text.Append("asint");
    else {
        TextBuffer *out = &text;
        __assume(out != 0);
        if ((unsigned)type <= 4)
            out->Append("asfloat");
        else
            out->Append("asdouble");
    }
}
