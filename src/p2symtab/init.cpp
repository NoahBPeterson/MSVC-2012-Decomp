// build: /Zc:wchar_t-
// p2symtab.obj: initializer symbols and the symbol map.
class rwlock;   // first: the tag kind here sets the mangled name of global_symtab_lock (module.h says struct)
#include "symtab.h"
#include "context.h"
#include "access.h"

class ValidateNoWorkerWrite;
extern AccessControlled<tagIMPORT *, ValidateNoWorkerWrite> g_103ea490;
class rwlock;
extern rwlock *global_symtab_lock;
extern LockedAccess<tagSYMBOL *, global_symtab_lock> g_103ea220[128];

// @ 0x101e07d0 forced frame align pad
void SsrRemoveInitializerSyms(tagSYMBOL *sym)
{
    SsrRemoveFromGAllocSymList(sym, (tagSYMLIST **)&((tagINITINFO *)sym->module)->initlist);
}

// @ 0x101e08a0 exact
tagSYMBOL *get_import_helper(tagSYMBOL *sym, int)
{
    tagIMPORT *p = g_103ea490.value;
    do {
        if (p->sym == sym)
            return p->importsym;
        p = p->next;
    } while (p);
    return 0;
}

// @ 0x101e0910 exact
tagSYMBOL *get_nonimport_helper(tagSYMBOL *sym, int)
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

// @ 0x101e0780 exact
int FESYMMAP::RemoveEntry(tagSYMBOL *sym)
{
    MapEntry *entry = GetEntry(sym, false, true);
    return entry != 0;
}

// @ 0x101e07a0 exact
void FESYMMAP::SetIsLocalWpaNoConst(tagSYMBOL *sym, int set)
{
    MapEntry *entry = GetEntry(sym, true, false);
    entry->isLocalWpaNoConst = set;
}

// @ 0x101e07e0 exact
int FESYMMAP::TransferEntry(tagSYMBOL *sym, unsigned long hash)
{
    unsigned from = sym->hash & 0x3ff;
    unsigned to = hash & 0x3ff;
    bool moves = from != to;
    // GetEntry unlinks the entry from its bucket when the last argument is true.
    MapEntry *entry = GetEntry(sym, false, moves);
    int found = 0;
    if (entry) {
        if (moves) {
            entry->next = buckets[to];
            buckets[to] = entry;
        }
        found = 1;
    }
    return found;
}

// @ 0x101e0830 exact
unsigned short *cxx_undnamew(char *name, int)
{
    char *und = cxx_undname_aux(name, 0, 1);
    MultiByteToWideChar(0xfde9, 0, und, -1, tlsContext.wideName, 0x1020);
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->wideName;
}

// @ 0x101e05f0 exact
void BinHeaderGetIl(tagILMAP *map, char *buf)
{
    struct EndSlot { unsigned int pad; unsigned int end; } slot;
    tagGLOBALSTATE *gs = (tagGLOBALSTATE *)tlsContext.module;
    tagILPDB *pdb = gs->pdb;
    char *p = GetMoreIL(pdb, buf, &slot.end);
    // the shared tagILMAP has cur at +0 and start at +4 (the other way round from the old one)
    map->cur = p;
    map->start = p;
    map->end = slot.end;
}

// @ 0x101e0ac0 exact
void symmove(tagSYMBOL *sym, tagSYMTAB *from, tagSYMTAB *to)
{
    unsigned h = sym->hash & 0x3ff;
    tagSYMBOL *prev = 0;
    tagSYMBOL *p = from->buckets[h];
    while (p && p != sym) {
        prev = p;
        p = p->next;
    }
    if (prev)
        prev->next = sym->next;
    else
        from->buckets[h] = sym->next;
    sym->next = to->buckets[h];
    to->buckets[h] = sym;
}

// @ 0x101e0a40 forced reg sym esi; reg tls eax; reg t171 edx; reg t172 ecx
void remove_libentry(tagSYMBOL *sym)
{
    TagSymbolPacked *p = (TagSymbolPacked *)sym;
    if (p->flags_3b & 0x400)
        sym = get_nonimport(sym);
    CContext *tls = &tlsContext;
    if (!tls || tls->tls_6ec == 0) {
        for (unsigned i = 0; i < 0x80; i++) {
            if (g_103ea220[i].value == sym) {
                g_103ea220[i].value = 0;
                return;
            }
        }
    }
}

// @ 0x101e0aa0 exact
void symcopy(tagSYMBOL *sym, tagSYMTAB *tab)
{
    unsigned h = sym->hash & 0x3ff;
    tagSYMBOL *copy = dupsym(sym, MEMPOOL_ZERO);
    copy->next = tab->buckets[h];
    tab->buckets[h] = copy;
}

// @ 0x101e0870 exact
initil *find_initil(unsigned long key, tagMOD *mod)
{
    for (initil *i = mod->initlist; i; i = i->next) {
        if (i->value == key)
            return i;
    }
    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x1a7d);
}
