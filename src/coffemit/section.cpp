// Patching bytes in the current COFF section (coffemit.obj).
#include "coffemit.h"
#include "context.h"

void __fastcall CoffUpdateChecksum(const unsigned char* pb, unsigned cb);
void __fastcall IfilePatchNbytes(char* data, unsigned a, unsigned b);

// @ 0x101b6a10 forced conv ?IfilePatchNbytes@@YIXPADII@Z dead=1,2
void __fastcall SectionPatchNbytes(char* data, unsigned a, unsigned b)
{
    if (tlsContext.makesChecksums)
        CoffUpdateChecksum((const unsigned char*)data, 3);
    IfilePatchNbytes(data, 3, b);
}
