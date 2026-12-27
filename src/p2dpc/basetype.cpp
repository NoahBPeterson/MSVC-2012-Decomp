#include "fleet/p2dpc_s016.h"


// @ 0x1022d420 exact
void DPCCodeEmitter::GenBaseType(BASE_TYPE_ID_TYPE type)
{
    switch (type) {
    case 0:  text.Append("uint"); break;
    case 1:  text.Append("int"); break;
    case 2:  text.Append("float"); break;
    case 3:  text.Append("unorm float"); break;
    case 4:  text.Append("snorm float"); break;
    default: text.Append("double"); break;
    }
}
