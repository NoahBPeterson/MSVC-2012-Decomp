// Which intrinsic calls may be hoisted.
#include "context.h"

// @ 0x1018f410 forced 0,8,9,10,11,12,17,18,1,2,3,4,5,6,7,15,16/13,14
int MdmHoistIntrinsicCalls(unsigned short intrinsic)
{
    switch (intrinsic) {
    case 0xa3: case 0xa4:
    case 0x34b: case 0x34c:
    case 0x737: case 0x738:
    case 0x73e: case 0x73f:
    case 0x741:
        return 1;
    case 0xa5: case 0xa6: case 0xa7: case 0xaa:
    case 0x34d: case 0x34e: case 0x34f:
        return tlsContext.managed;
    case 0xde:
        return tlsContext.managed == 0;
    }
    return 0;
}
