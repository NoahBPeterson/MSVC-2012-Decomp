// Whether an instruction needs its leaf PAS index merged.
#include "internal.h"
#include "context.h"

#include "intrinfo.h"

static __forceinline int needLeafPasMergeFlag()
{
    CContext *context = &tlsContext;
    __assume(context != 0);                 // keeps the original's `add eax, 8` (docs/codegen.md, Thread-local state)
    return context->leafPasMerge;
}

// @ 0x100deac0 exact
int __fastcall ItfInstrNeedLeafPasIndexMerging(Tuple *t)
{
    unsigned char kind = t->kind;
    int result = 0;
    if ((kind == 0xe && needLeafPasMergeFlag()) ||
        (kind == 0x12 &&
         (Intrin_attrs[t->intrinNum].flags & 0x200200000)))
        result = 1;
    return result;
}
