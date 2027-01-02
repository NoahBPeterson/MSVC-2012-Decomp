// Collects the unsafe symbols of a function again and copies its unsafe parameters (the second pass).
// build: ltcg /EHs-c-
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
        if (p->symbol == sym)
            return 1;
    }
    return 0;
}
int ListContainsSymbol(_tag_NSYMLIST *list, tagSYMBOL *sym) { return Contains(list, sym); }

static __forceinline int ChecksWrites()
{
    unsigned mode = Read_module(&tlsContext)->flags_398 >> 27 & 0xf;
    if (mode < 1)
        return 0;
    if (mode > 3)
        return 0;
    return 1;
}

// @ 0x101c4be0 forced frame align on; conv ??0AutoWriteLock@@QAE@PAVrwlock@@PADH@Z dead=2,3
void BGISecondPass(tagFUNC *fn)
{
    tlsContext.tls_b954[0] = 1;
    int skip = CheckMode() >= 0x8000000 && CheckMode() <= 0x18000000 ? 0 : 1;
    Tuple *entry = Tuple::FindNext(fn->blocks->first->first, 0x17);
    Tuple *next = entry->next;
    for (SymChunk *chunk = ((SymPool *)tlsContext.symtab)->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *s = chunk->syms; s < chunk->end; ++s) {
            if (s->kind == 0x10)
                continue;
            s->vulnerable = 0;
            s->field_38 = 0;
            if (!skip && s->symbol && s->symbol->storage == 1 && s->symbol->flags & 0x1000) {
                libname("_guard_tlsCallback", 2, 4, 1);
                skip = 1;
            }
        }
    }
    ((_tag_NSYMLIST &)tlsContext.unsafeLocals).Clear();
    ((_tag_NSYMLIST &)tlsContext.tls_b96c).Clear();
    if (ChecksWrites())
        walk_syms_with_context(1, CollectCatchObjects, sub_1005efc0);
    GSVisitAllAppearancesFwd(fn, entry, next, BGIMarkUnsafeSymbols);
    if (!ChecksWrites()) {
        tagSYMBOL *sym = fn->symbol;
        AutoWriteLock guard(global_symtab_lock, 0, 0);
        if (sym->flags & 0x2000 && !Contains(&g_103e7964, sym) && !(sym->flags & 0x400000))
            InsertSymbol(&g_103e7964, sym);
    }
    BGIShadowUnsafeParams(fn);
    SSSetPASIndex(g_103e797c.value, 2);
    SSSetPASIndex(g_103e7980.value, 2);
}
