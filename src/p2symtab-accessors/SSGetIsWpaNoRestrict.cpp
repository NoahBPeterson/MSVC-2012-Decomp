#include "symtab.h"

extern __declspec(thread) FESYMMAP tls_858;

// The map entry flag (bit 0 of the flags byte at 0x10) is not named in symtab.h yet.
// @ 0x1010e5e0 open 88% regalloc: the original loads the TLS base into edx before copying sym to edi and keeps the zero in ecx; the loop body sits after the ret
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *sym)
{
    tagTLS8 *tls = (tagTLS8 *)(tls_0 + 8);
    unsigned value = (sym->flags_40 >> 2) & 1;
    if (tls && tls->field_6e4) {
        unsigned result = 0;
        FESYMMAP::MapEntry *entry = tls_858.buckets[sym->hash & 0x3ff];
        if (entry) {
            do {
                if (entry->sym == sym)
                    break;
                entry = entry->next;
            } while (entry);
        }
        if (entry)
            result = entry->field_10_0;
        value |= result;
    }
    return value;
}
