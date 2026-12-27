// build: ltcg
// COFF token fixup check (coff.obj): linked with coff_tokenFixupType so LTCG sees dx is preserved.
#include "context.h"
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;
};

// Real coff_tokenFixupType body (src/coff/fixups.cpp): touches only eax/ecx, leaving edx free across the call.
__declspec(noinline) unsigned short coff_tokenFixupType()
{
    if (tlsContext.module->flags & 2)
        return 0xd;
    return 0xd;
}

// The __assume is invented: it keeps the result a value of its own, which leaves edx to `type`.
// @ 0x100c4060 exact
int coff_isTokenFixup(unsigned short type)
{
    int same = type == coff_tokenFixupType();
    __assume(same <= 1);
    return same;
}
