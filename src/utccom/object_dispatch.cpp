#include <stddef.h>
#include "utccom.h"

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FDoingCodeGen;
void LtcgInitCodegen();
void LtcgMarkImportedSyms(unsigned __int64 *, int);

struct tagMOD {
    char field_0[0x394];
    union {
        unsigned flags;
        struct { unsigned short lowFlags; unsigned char highFlags, field_397; };
    };
    unsigned options;
};
// @ 0x101a7510 forced 0,2,3,1
long __stdcall CC2::XObjHandler6::CodeGen3(int count, unsigned short **names,
    ILinkDataRO *input, ILinkDataRO *imports, ILinkDataRO **output, ILinkDataRO **extra)
{
    FDoingCodeGen.value = 1;
    LtcgInitCodegen();
    unsigned __int64 *symbols;
    unsigned long size;
    if (imports->GetDataPointer((unsigned char **)&symbols, (int *)&size) < 0)
        return 0x80004005;
    size /= sizeof(*symbols);
    LtcgMarkImportedSyms(symbols, size);
    return CodeGenCore(count, names, input, output, extra);
}

// @ 0x100f7c00 forced 0,1,3,4,5,7,9,10,11,2,6,8
long __stdcall CC2::XObjHandler6::IObjFileForFile2(unsigned short *name, unsigned short mode,
    unsigned long a, unsigned long b, unsigned __int64 token, FileKind kind, IObjFile2 **file,
    unsigned long *flags)
{
    long result = IObjFileForFile(name, mode, a, b, token, kind, file);
    if (result)
        return result;
    CC2 *owner = OWNER(CC2, handler);
    if (owner->module->options & 0x4000)
        *flags |= 1;
    else
        *flags &= ~1;
    if (owner->module->highFlags & 1)
        *flags |= 2;
    else
        *flags &= ~2;
    if (owner->module->flags & 0x20000)
        *flags |= 4;
    else
        *flags &= ~4;
    return 0;
}
