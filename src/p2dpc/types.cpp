#include "fleet/p2dpc_s016.h"


// @ 0x10232760 forced frame align pad
void DPCCodeEmitter::GenShortVectorType(BASE_TYPE_ID_TYPE type, unsigned count)
{
    DPCCodeEmitter *saved = this;
    GenBaseType(type);
    if (count > 1)
        saved->text.Format("%d", count);
}
