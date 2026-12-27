// p2symtab.obj: the non-import symbol filter. The original was linked whole-program, which let the call to
// get_nonimport_helper drop its unused argument.
// build: ltcg
#include "symtab.h"

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagIMPORT *, ValidateNoWorkerWrite> g_103ea490;

#pragma pack(push, 1)
struct UnalignedDword { unsigned long value; };
#pragma pack(pop)

__declspec(thread) struct AllTls {
    char pad[0x850];
    tagGLOBALSTATE *gs;
} my_tls;

// A copy of the helper, so the whole-program link can see that its second argument is unused.
__declspec(noinline) tagSYMBOL *get_nonimport_helper(tagSYMBOL *sym, int)
{
    tagIMPORT *p = g_103ea490.value;
    if (!p)
        return 0;
    do {
        if (p->importsym == sym)
            return p->sym;
        p = p->next;
    } while (p);
    return 0;
}

// @ 0x101e08c0 exact
tagSYMBOL *get_nonimport(tagSYMBOL *sym)
{
    tagGLOBALSTATE *gs = my_tls.gs;
    TagSymbolPacked *p = (TagSymbolPacked *)sym;
    if (gs && (gs->flags_398 & 2) && sym->field_34 == 4)
        return sym;
    if (g_103e794c && (p->flags_3b & 0x800))
        return sym;
    return get_nonimport_helper(sym, 0);
}
