#include "symtab.h"
#include "context.h"
char *getmem(unsigned, unsigned);

// @ 0x100ceb40 forced 0,1,2,3,5,7,9,8,4/6; reg t229 cl; reg t227 al
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *sym, unsigned value)
{
    CContext *state = &tlsContext;
    if (state && state->tls_6ec) {
        unsigned bucket = sym->hash & 0x3ff;
        FESYMMAP::MapEntry *entry = (*(FESYMMAP *)tlsContext.symbolMap).buckets[bucket];
        if (entry) {
            do {
                if (entry->sym == sym)
                    break;
                entry = entry->next;
            } while (entry);
        }
        if (!entry) {
            entry = (FESYMMAP::MapEntry *)getmem(0, sizeof(*entry));
            entry->sym = sym;
            entry->next = (*(FESYMMAP *)tlsContext.symbolMap).buckets[bucket];
            (*(FESYMMAP *)tlsContext.symbolMap).buckets[bucket] = entry;
        }
        entry->field_10_0 = value;
    } else {
        sym->flags_40 ^= (sym->flags_40 ^ (value << 2)) & 4;
    }
    return value;
}
