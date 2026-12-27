#include <stdio.h>
#include "context.h"
struct tagMOD {
    char field_0[0x398];
    unsigned char flags;
};
struct tagListFuncTable;
extern const tagListFuncTable LiMdWvmFuncTable, LiMdNativeFuncTable;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<const char *, ValidateNoWorkerWrite> TextName, DataName, ConstName, BssName;

// @ 0x100f8630 forced 0,1,3,4,2
void LiInit()
{
    if (tlsContext.module && (tlsContext.module->flags & 2)) {
        ((const tagListFuncTable *&)tlsContext.tls_98a4) = &LiMdWvmFuncTable;
        TextName.value = ".text";
        DataName.value = ".data";
        ConstName.value = ".rdata";
        BssName.value = ".bss";
    } else {
        ((const tagListFuncTable *&)tlsContext.tls_98a4) = &LiMdNativeFuncTable;
    }
}

struct ListingFile {
    char field_0[8];
    FILE *stream;
    char field_c[8];
    bool owned;
};

// @ 0x101ab3b0 forced 0,6,1/2,3,4,5
void LiThreadEnd()
{
    for (int i = 0; i < tlsContext.openCount; ++i) {
        ListingFile *file = ((ListingFile **)tlsContext.openSources)[i];
        if (file->owned)
            fclose(file->stream);
    }
}
