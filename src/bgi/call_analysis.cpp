// build: ltcg
// Analysing calls and instrumenting indirect calls (bgi.obj). In the whole-program link the call symbol stays in ecx, the
// register get_nonimport takes it in; a build of the file by itself keeps it in eax.
#include "fleet/bgi_s029.h"
#include "context.h"

struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned flags;                                 // 0x398
};

struct tagIMPORT {
    tagIMPORT *next;
    tagSYMBOL *importsym;
    tagSYMBOL *sym;
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagIMPORT *, ValidateNoWorkerWrite> g_103ea490;
extern AccessControlled<int, ValidateNoWorkerWrite> BGIEnabled;

// The two real bodies (p2symtab/init.cpp, 0x101e0910, and p2symtab/nonimport.cpp, 0x101e08c0).
__declspec(noinline) tagSYMBOL *get_nonimport_helper(tagSYMBOL *sym, int)
{
    for (tagIMPORT *p = g_103ea490.value; p; p = p->next)
        if (p->importsym == sym)
            return p->sym;
    return 0;
}

__declspec(noinline) tagSYMBOL *get_nonimport(tagSYMBOL *sym)
{
    tagGLOBALSTATE *state = *(tagGLOBALSTATE **)((char *)&tlsContext.module);
    if (state && (state->flags & 2) && sym->field_34 == 4)
        return sym;
    if (BGIEnabled.value && (sym->flags_3b & 0x800))
        return sym;
    return get_nonimport_helper(sym, 0);
}

// Send a direct call to a function that needs it through its wrapper, and check the target of an indirect one.
// @ 0x101c3b40 exact
void __fastcall AnalyzeCall(tagFUNC *fn, Tuple *t)
{
    tagSYMBOL *sym = Tuple::GetCallFeSym(t);
    if (sym) {
        if (sym->flags_3b & 0x400)
            sym = get_nonimport(sym);
        if (sym->flags_20 & 0x40000000)
            WrapFunctionCall(fn, t, t->src, sym->name);
    } else {
        InsertIndirectCallCheck(fn, t);
    }
}
