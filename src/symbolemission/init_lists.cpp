#include "emission.h"
#include "context.h"
int MscSortSsr(tagSYMBOL *, int);
unsigned long ModGetL2KeyFromL1Key(unsigned long, tagMOD *);
int to_be_emitted(tagSYMBOL *, int);
tagSYMBOL *get_assocseg(tagSYMBOL *, tagSYMBOL *, tagFUNC *);

// The original reads the trailing byte of the packed reference even though only the pointer is used. Volatile keeps both byte loads.
static __forceinline tagSYMBOL *SegmentBase(tagSYMBOL *sym)
{
    (void)*(volatile unsigned char *)&sym->field_62;
    return sym->base;
}

// @ 0x10064930 forced 0,8,1,2,3,5,7,6,4,9; frame align pad
tagSYMLIST *SymbolEmission::AllocInitSymbols(tagSYMLIST *head)
{
    tagSYMLIST *entry = head;
    tagSYMLIST *prev = 0;           // declared after entry: that order decides where entry is spilled
    while (entry) {
        tagSYMLIST *next = entry->next;
        tagSYMBOL *sym = entry->symbol;
        int remove = MscSortSsr(sym, 0);
        datalloc(sym);
        if (remove) {
            if (prev)
                prev->next = entry->next;
            else
                head = head->next;
            entry->next = 0;
        } else {
            prev = entry;
        }
        entry = next;
    }
    return head;
}

// @ 0x10064700 forced 0,1,12,13,14,2,3,4,5,6,7,8,10,11,9; frame align pad; reg t290 edi; reg sym esi; speed off
tagSYMLIST *SymbolEmission::ProcessModuleLists()
{
    tagSYMLIST *head = 0;
    tagSYMLIST **tail = &head;
    tagMOD *saved = tlsContext.module;
    for (tlsContext.module = ModListHead.value; tlsContext.module; tlsContext.module = tlsContext.module->next) {
        ((unsigned &)tlsContext.moduleName) = tlsContext.module->id;
        for (tagSYMLIST *p = tlsContext.module->emitHead; p; p = p->next) {
            tagSYMBOL *sym = p->symbol;
            if (sym->kind == 1 && (sym->flags & 0x480) &&
                !(sym->initializer->flags & 1) && !MoveInitSymToBSS(sym)) {
                tagSYMLIST *entry = (tagSYMLIST *)getmem(8, sizeof(tagSYMLIST));
                entry->symbol = sym;
                entry->next = *tail;
                *tail = entry;
                tail = &entry->next;
            }
            if (!(sym->flags & 0x480))
                datalloc(sym);
        }
    }
    tlsContext.module = saved;
    return head;
}

// @ 0x100f4e00 forced 0,1,2,4,5,6,13,3,7,12,14,8,10,11,9; reg init edx; speed off
tagSYMBOL *SymbolEmission::FindInitializerSymbol(tagSYMBOL *sym, int remove)
{
    unsigned long key = sym->key;
    tagSYMLIST *prev = 0;
    for (tagSYMLIST *p = tlsContext.module->initializers_24; p; prev = p, p = p->next) {
        tagSYMBOL *init = p->symbol;
        unsigned long candidate = init->initializer->ref->key;
        if (Ltcg.value)
            candidate = ModGetL2KeyFromL1Key(candidate, tlsContext.module);
        if (candidate == key) {
            if (remove) {
                tagSYMLIST *next = p->next;
                if (prev)
                    prev->next = next;
                else
                    tlsContext.module->initializers_24 = next;
                p->next = tlsContext.freeSymLists;
                tlsContext.freeSymLists = p;
            }
            return init;
        }
    }
    return 0;
}

// @ 0x100f4110 forced 0,8,9,10,11,1,2,6,7,3,4,5; frame align on
void SymbolEmission::MarkInitializersForEmission()
{
    tagMOD *saved = tlsContext.module;
    for (tagSYMBOL *sym = Eentry_list.value; sym; sym = sym->nextEntry) {
        if ((sym->flags_5c & 2) && (sym->flags_8d & 8)) {
            tlsContext.module = sym->module;
            tagSYMBOL *init = FindInitializerSymbol(sym, 1);
            to_be_emitted(init, (init->flags_36 >> 5) & 1);
            if (DeferSymbolEmission.value)
                AppendToModuleEmitList(init, tlsContext.module);
            EmitSymbols();
        }
    }
    for (tagMOD *mod = ModListHead.value; mod; mod = mod->next) {
        ((unsigned &)tlsContext.moduleName) = mod->id;
        mod->initializers_24 = 0;
    }
    tlsContext.module = saved;
}

// @ 0x10116c60 exact
void SymbolEmission::AssociateInitSymbol(tagSYMBOL *sym)
{
    tagFUNC *func = tlsContext.tls_dcd0;
    tagSYMBOL *owner = func->symbol;
    if (owner->flags & 0x20) {
        tagSYMBOL *seg = sym->segment;
        unsigned char kind = *(volatile unsigned char *)&seg->field_4b;
        tagSYMBOL *base;
        if (kind != 7 || !(base = SegmentBase(seg)) ||
            (base->field_4c != 0x20 && base->field_4c != 0x1b))
            sym->segment = get_assocseg(owner, sym, func);
    }
    if (DeferSymbolEmission.value) {
        *(tagSYMBOL **)&sym->field_5f = owner;
        if (!sym->emissionId)
            sym->emissionId = ++tlsContext.tls_f70c;
    }
}
