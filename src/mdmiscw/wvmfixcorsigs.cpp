// build: ltcg
// Type signatures of the symbols that code inlined from another module brings along.
#include "fleet/mdmiscw_wvm.h"

tagCORSIG *IMetaCopyCorSigToScope(tagCILMETASCOPE *from, tagCILMETASCOPE *to, tagCORSIG *sig, int);

static __forceinline unsigned KindOf(tagSYMBOL *s) { unsigned v = s->kind; __assume(s != 0); return v; }
static __forceinline unsigned ClassOf(tagSYMBOL *s) { unsigned v = s->field_3f_1_3; __assume(s != 0); return v; }

static __forceinline tagCILMETASCOPE *ScopeOf(tagMOD *module)
{
    __assume(module != 0);
    return &module->scope;
}
static __forceinline unsigned HasNativeOf(tagSYMBOL *s) { unsigned v = s->hasField68; __assume(s != 0); return v; }

// The body of src/tuple/kind_queries.cpp: the walk below relies on this callee leaving edx alone.
__declspec(noinline) tagSYMBOL *Tuple::GetFeSym(Tuple *t)
{
    int kind = t->kind;
    if (kind == KIND_CALL)
        return GetFeSym(t->src);
    if (kind > KIND_CALL) {
        if (kind == 0x11)
            return GetFeSym(t->src);
        if (kind == KIND_ENTRY)
            return *(tagSYMBOL **)t->callee;
        if (kind == 0x1a)
            return t->label;
        return 0;
    }
    if (kind <= 0)
        return 0;
    if (kind <= 3)
        return t->sym->owner_sym->local;
    if (kind == 4)
        return t->symbol;
    if ((unsigned)(kind - 5) <= 1 && t->addressSym)
        return t->addressSym->owner_sym->local;
    return 0;
}

// @ 0x101f7310 forced frame align pad
void WvmFixLocalCorSigsTups(tagFUNC *func, tagFUNC *inlinee, Tuple *list)
{
    tagMOD *module = func->symbol->module;
    for (Tuple *t = list; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            Tuple *leaf = t->src;
            int pass = 0;
            for (;; leaf = leaf->next) {
                if (!leaf) {
                    if (pass++)
                        break;
                    leaf = t->dst;
                    if (!leaf)
                        break;
                }
                tagSYMBOL *sym = Tuple::GetFeSym(leaf);
                if (sym && (sym->flags & SYMBOL_HAS_CORSIG) && sym->module != module) {
                    if ((KindOf(sym) == 1 && ClassOf(sym) == 1) || (KindOf(sym) == 1 && ClassOf(sym) == 3)) {
                        tagCORSIG *native = 0;
                        tagCORSIG *sig;
                        if (KindOf(sym) == 1) {
                            sig = sym->corsig;
                            if (HasNativeOf(sym))
                                native = IMetaCopyCorSigToScope(ScopeOf(sym->module), ScopeOf(module), sym->nativeCorsig, 0);
                        } else
                            sig = ((SymbolScope *)sym->field_54_symbol)->corsig;
                        sym->corsig = IMetaCopyCorSigToScope(ScopeOf(sym->module), ScopeOf(module), sig, 0);
                        if (sym->hasField68)
                            sym->nativeCorsig = native;
                        sym->module = module;
                    }
                }
            }
        }
        if (t->opcode == OP_OMP_REGION && *(Tuple **)t->list)
            WvmFixLocalCorSigsTups(func, inlinee, *(Tuple **)t->list);
    }
}
