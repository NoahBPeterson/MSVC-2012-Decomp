// A symbol of its own for each separate lifetime of a local variable.
#include "fleet/mdmiscw_wvm.h"
#include <string.h>
#include "context.h"

struct tagBV {
    int field_0;
    unsigned char pool;                              // +4
};
struct tagSBVNEXTPOS {
    int field_0, field_4, field_8;
};
// The symbol records, allocated in chunks.
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    char field_8[4];
    tagSYM syms[1];                                  // +0xc
};
struct tagBESYMTAB {
    char field_0[0x10];
    SymChunk *chunks;
};

tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned char SbvAnyCommon(tagBV *a, tagBV *b);
unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYMBOL *newname(unsigned type, long size, unsigned short, tagMEMPOOL pool, int, unsigned long flags);
tagCORSIG *ModGetCorSig(tagSYMBOL *sym, int);
tagSYM *SymMakeUserVar(tagSYMBOL *sym);
tagSYM *SymMakeTmpVar(TupleType type);
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);
#pragma intrinsic(strlen)

// The assertion keeps the mask before the push of the third argument, as in the original.
static __forceinline unsigned BaseTypeOf(tagSYMBOL *s) { unsigned v = s->baseType; __assume(s != 0); return v; }

// @ 0x101f6eb0 forced 0,2,1,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,30,31,32,29,33,34,35,36,37,38,39,40,41,42,43,44,45
tagSYM **WvmCreateLifetimeSyms(tagFUNC *func)
{
    Tuple *entry = func->graph->firstBlock->first;
    for (;;) {
        if (entry->kind == KIND_ENTRY)
            break;
        entry = entry->next;
    }
    tagBV *parameters = BvAllocPbv((tagMEMPOOL)8);
    parameters->pool = 8;
    for (Tuple *p = entry->parameters; p; p = p->next)
        if (p->sym->lifetimes)
            SbvSetBit(parameters, (unsigned)p->field_14 >> 2);

    tagSYM **syms = (tagSYM **)getmem(8, (((int &)tlsContext.lastDefinition) + 1) * sizeof(tagSYM *));
    for (SymChunk *chunk = tlsContext.symtab->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++) {
            if (sym->kind == 0x10)
                continue;
            SymLifetimes *first = sym->lifetimes;
            if (!first || !first->next)
                continue;
            // The first lifetime keeps the symbol; of a parameter, the one that begins at the function's entry.
            SymLifetimes *keep = first;
            if (sym->kind == 5) {
                for (; keep; keep = keep->next)
                    if (SbvAnyCommon(parameters, keep->defs))
                        break;
                if (!keep)
                    keep = first;
            }
            tagSYMBOL *local = sym->local;
            int number = 1;
            for (SymLifetimes *lifetime = first; lifetime; lifetime = lifetime->next) {
                if (lifetime == keep)
                    continue;
                tagSYMBOL *symbol;
                if (local) {
                    symbol = newname(BaseTypeOf(local), local->size, 1, MEMPOOL_DEFAULT, 4, local->flags);
                    if (local->name && !local->field_35) {
                        symbol->field_35 = 0;
                        unsigned size = strlen(local->name) + 11;
                        symbol->name = getmem(0, size);
                        sprintf_s(symbol->name, size, "%s$%d", local->name, number);
                        number++;
                    }
                    if (local->flags & SYMBOL_HAS_CORSIG)
                        symbol->corsig = ModGetCorSig(local, 0);
                } else
                    symbol = 0;
                tagSYM *fresh = symbol ? SymMakeUserVar(symbol) : SymMakeTmpVar(sym->type);
                tagSBVNEXTPOS pos;
                for (unsigned long def = SbvNextEx(lifetime->defs, &pos); def != -1; def = SbvNextEx(0, &pos))
                    syms[def] = fresh;
            }
        }
    }
    return syms;
}
