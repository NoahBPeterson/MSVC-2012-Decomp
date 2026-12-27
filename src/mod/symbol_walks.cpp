// build: /Oi /Ob1
#include "mod.h"
#include <string.h>
#include "context.h"

enum tagMEMPOOL { NamePool = 4 };
char *pstrdup(const char *, tagMEMPOOL);
tagSYMBOL *ModGetReplacedSymbol(tagSYMBOL *);
int to_be_emitted(tagSYMBOL *);
tagSYMBOL *symlook(unsigned long, tagMOD *);
int SSMarkIsInstantiate(tagSYMBOL *);
void ModCheckReplacedSymtabReferences(tagSYMBOL *, unsigned short);
void ModMarkExtEntryReferenced(tagSYMBOL *, int);

struct tagL2SYMTAB {
    tagSYMBOL *buckets[0x4000];
};
extern tagL2SYMTAB L2Symtab;

// @ 0x101af0a0 forced 0,5/1,2,3,4; reg sym ecx; reg next edx
void ModProcessNotReadyList()
{
    tagSYMLIST *next;
    for (tagSYMLIST *p = g_103e81b0.value; p; p = next) {
        next = p->next;
        tagSYMBOL *sym = p->symbol;
        if (sym->kind == 1)
            sym->flags &= ~0x40;
        else {
            sym->flags36 &= ~1;
            sym->referenceFlags &= ~0x20;
        }
    }
    g_103e81b0.value = 0;
}

// @ 0x10117330 forced 0,1,2,3,4,5,6,7,8,9,11,12,14,15,13,10
void ModPatchSegmentName(tagSYMBOL *sym)
{
    if (!(sym->flags & 0x20))
        return;
    tagSYMBOL *segment = sym->segment;
    if (segment && segment->storageClass == 7) {
        if (!(sym->flags & 0x200) && !strcmp(segment->name, sym->name))
            segment->name = sym->name;
        else
            segment->name = pstrdup(segment->name, NamePool);
    }
}

// @ 0x101172c0 forced 0,1,2,6,7,8,3,4,5
void ModResetSsrList()
{
    for (tagSYMLIST *p = g_103e81a8.value; p; p = p->next) {
        tagSYMBOL *sym = p->symbol;
        if (sym) {
            char *name = sym->name;
            if (name && !ModGetReplacedSymbol(sym)) {
                p->symbol->name = pstrdup(name, NamePool);
                ModPatchSegmentName(p->symbol);
            }
        }
    }
    ModProcessNotReadyList();
    g_103e81a8.value = 0;
    g_103e81b4.value = tlsContext.module;
}

// @ 0x1005e920 exact
void ModWalkL2SymsWithContext(void *context, void (__fastcall *visit)(void *, tagSYMBOL *))
{
    tagMOD *saved = tlsContext.module;
    // The bucket limit is compared with a signed branch.
    for (tagSYMBOL **bucket = L2Symtab.buckets; (int)bucket < (int)(L2Symtab.buckets + 0x4000); ++bucket) {
        for (tagSYMBOL *sym = *bucket; sym; sym = sym->nextL2) {
            tlsContext.module = sym->module;
            visit(context, sym);
        }
    }
    tlsContext.module = saved;
}

// @ 0x101185c0 forced 0,2,5,6,7,8,1,12,9,11,10,3,4; copyprop L18#1 off
int ModRemoveFromToBeEmitted(tagSYMBOL *sym)
{
    tagMOD *module = sym->module;
    tagSYMLIST *prev = module->toBeEmitted;
    if (!prev)
        return 0;
    tagSYMLIST *next = prev->next;
    if (prev->symbol == sym) {
        module->toBeEmitted = next;
        if (!next)
            module->emitTail = 0;
    } else {
        if (!next)
            return 0;
        do {
            if (next->symbol == sym)
                break;
            prev = next;
            next = prev->next;
        } while (next);
        if (!prev->next)
            return 0;
        prev->next = prev->next->next;
        if (!prev->next)
            module->emitTail = prev;
    }
    return 1;
}

// @ 0x100f17a0 forced shrinkwrap off
void ModMarkWeakEntryReferenced(tagSYMBOL *weak, int follow)
{
    to_be_emitted(weak);
    tagSYMBOL *sym = symlook(weak->weakKey, weak->module);
    to_be_emitted(sym);
    SSMarkIsInstantiate(sym);
    if (follow) {
        if (sym->module != tlsContext.module)
            ModCheckReplacedSymtabReferences(sym, 1);
        else
            ModMarkExtEntryReferenced(sym, 0);
    }
}
