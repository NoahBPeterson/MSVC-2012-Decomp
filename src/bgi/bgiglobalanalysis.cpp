// Analyzes every global of the module list for buffer-overrun coloring.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagMOD { char field_0[0x398]; unsigned flags; };
struct TLSSTATE { tagMOD *module; };
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
void CreateBitmapReferences();
void AnalyzeGlobal(tagSYMBOL *);
void sub_1005efc0(void *, tagSYMBOL *);
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));
#include "accessors.h"
CHECKED_READ(module)
static __forceinline unsigned Level() { return Read_module(&((TLSSTATE &)tlsContext.module))->flags & 0x78000000; }
// @ 0x101c40e0 forced frame align pad
void BGIGlobalAnalysis()
{
    tagMOD *saved = ((TLSSTATE &)tlsContext.module).module;
    if (!saved) {
        ((TLSSTATE &)tlsContext.module).module = ModListHead.value;
    }
    CreateBitmapReferences();
    if (Level() >= 0x8000000 && Level() <= 0x18000000)
        walk_syms_with_context(0, (void *)AnalyzeGlobal, sub_1005efc0);
    ((TLSSTATE &)tlsContext.module).module = saved;
}
