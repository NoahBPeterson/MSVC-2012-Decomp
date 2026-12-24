// Collects the unsafe symbols of a function again and copies its unsafe parameters (the second pass).
// build: ltcg /EHs-c-
#define TLS_START 0xf0
#define TLS_STATE tls_f0
#include "bgi_checks_b207.h"
class rwlock {
public:
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    AutoWriteLock(rwlock *, char *, int);
    ~AutoWriteLock() { if (held) lock->Release(); }
};
extern _tag_NSYMLIST g_103e7964;
tagSYMBOL *libname(char *, unsigned, long, int);
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));
void sub_1005efc0(void *, tagSYMBOL *);             // calls its first argument with the second
void CollectCatchObjects(tagSYMBOL *);
void GSVisitAllAppearancesFwd(tagFUNC *, Tuple *, Tuple *, void (*)(tagFUNC *, Tuple *, Tuple *));
void BGIMarkUnsafeSymbols(tagFUNC *, Tuple *, Tuple *);
void InsertSymbol(_tag_NSYMLIST *, tagSYMBOL *);
void BGIShadowUnsafeParams(tagFUNC *);
unsigned SSSetPASIndex(tagSYMBOL *, unsigned);

// The real body (bgi/lists.cpp, 0x101c6810): the list and the symbol survive its call.
__declspec(noinline) int Contains(_tag_NSYMLIST *list, tagSYMBOL *sym)
{
    for (tagSYMLIST *p = list->head; p; p = p->next) {
        if (p->sym == sym)
            return 1;
    }
    return 0;
}
int ListContainsSymbol(_tag_NSYMLIST *list, tagSYMBOL *sym) { return Contains(list, sym); }

static __forceinline int ChecksWrites()
{
    unsigned mode = Read_module(&TLS_STATE)->flags >> 27 & 0xf;
    if (mode < 1)
        return 0;
    if (mode > 3)
        return 0;
    return 1;
}

// @ 0x101c4be0 open 85% regalloc: with `conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3; frame align on; corder _fn$1 < _skip$1` one instruction is left: the original loads `fn` back into esi before `mov ecx, esi` for the last BGIShadowUnsafeParams, ours loads ecx directly. Tried: reg, prio, spill and recalc lines on `fn`, guessed counts, the lock part as an inline function, copies of `fn`, __assume accessors
void BGISecondPass(tagFUNC *fn)
{
    TLS_STATE.secondPass = 1;
    int skip = CheckMode() >= 0x8000000 && CheckMode() <= 0x18000000 ? 0 : 1;
    Tuple *entry = Tuple::FindNext(fn->blocks->first->first, 0x17);
    Tuple *next = entry->next;
    for (SymChunk *chunk = TLS_STATE.symbols->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *s = chunk->syms; s < chunk->end; ++s) {
            if (s->kind == 0x10)
                continue;
            s->unsafe = 0;
            s->field_38 = 0;
            if (!skip && s->symbol && s->symbol->storage == 1 && s->symbol->flags & 0x1000) {
                libname("_guard_tlsCallback", 2, 4, 1);
                skip = 1;
            }
        }
    }
    TLS_STATE.unsafe.Clear();
    TLS_STATE.field_b96c.Clear();
    if (ChecksWrites()) {
        walk_syms_with_context(1, CollectCatchObjects, sub_1005efc0);
        GSVisitAllAppearancesFwd(fn, entry, next, BGIMarkUnsafeSymbols);
    }
    if (!ChecksWrites()) {
        tagSYMBOL *sym = fn->symbol;
        AutoWriteLock guard(global_symtab_lock, 0, 0);
        if (sym->flags & 0x2000 && !Contains(&g_103e7964, sym) && !(sym->flags & 0x400000))
            InsertSymbol(&g_103e7964, sym);
    }
    BGIShadowUnsafeParams(fn);
    SSSetPASIndex(g_103e797c, 2);
    SSSetPASIndex(g_103e7980, 2);
}
