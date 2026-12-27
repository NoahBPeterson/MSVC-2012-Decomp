// Whether an instruction needs its leaf PAS index merged.
#include "internal.h"
#include "context.h"

struct tagINTR_INFO {
    unsigned flags;                         // 0x200000: leaf-PAS merge, 2: the other table
    char pad[0x14];
};
extern const tagINTR_INFO Intrin_attrs[];
extern const tagINTR_INFO g_102e767c[];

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
         ((Intrin_attrs[t->intrinNum].flags & 0x200000) | (g_102e767c[t->intrinNum].flags & 2))))
        result = 1;
    return result;
}
