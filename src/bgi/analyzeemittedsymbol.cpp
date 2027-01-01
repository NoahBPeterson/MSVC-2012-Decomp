// Adds an emitted global to the list of unsafe symbols when the module checks buffer overruns.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct _tag_NSYMLIST;
struct tagMOD { char field_0[0x398]; unsigned flags; };
struct TLSSTATE { tagMOD *module; };
int GlobalIsUnsafeCandidate(tagSYMBOL *);
int ShouldColorGlobal(tagSYMBOL *);
void InsertSymbol(_tag_NSYMLIST *, tagSYMBOL *);
void AnalyzeInit(tagSYMBOL *);
#include "accessors.h"
CHECKED_READ(module)
static __forceinline unsigned Level() { return Read_module(&((TLSSTATE &)tlsContext.module))->flags & 0x78000000; }
// @ 0x101c3b90 forced frame align pad
void AnalyzeEmittedSymbol(tagSYMBOL *sym, _tag_NSYMLIST *list)
{
    if (sym->storage == 1) {
        if (GlobalIsUnsafeCandidate(sym) && ShouldColorGlobal(sym)
            && Level() >= 0x8000000 && Level() <= 0x18000000)
            InsertSymbol(list, sym);
        AnalyzeInit(sym);
    }
}
