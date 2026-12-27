// Function-descriptor helpers in lowerw.obj.
#include "fleet/lowerw_s007.h"
#include "context.h"

// @ 0x101b1e40 exact
unsigned short __fastcall WvmFuncDescrType()
{
    return tlsContext.managed ? 0 : 5;
}
