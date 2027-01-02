// Byte-exact and block-layout matches in mdmisc.obj.
#include "fesymbol.h"
#include "func.h"
#include "sym.h"
#include "context.h"

template<class T, class V> class AccessControlled { public: T value; };

// @ 0x101988d0 forced 0,1,4,5,2,3
int __fastcall MdmRegArgInfoUpdate(tagFUNC *fn)
{
    unsigned flags = fn->flags;
    return (flags & 0x4a00000) || !(flags & 0x80000) ||
           (*(int *)((char *)fn->region + 4) == 7);
}

