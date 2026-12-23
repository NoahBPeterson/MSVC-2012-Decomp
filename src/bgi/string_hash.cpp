// String hash table lookup and insertion.
#include "fleet/bgi_s029.h"

struct _tag_StringHashTable { unsigned buckets; void **table; };

// @ 0x101c8f90 exact
void __fastcall StringHashPut(struct _tag_StringHashTable *table, const char *name, void *value)
{
    unsigned h = ModHashName(name) % table->buckets;
    void *e = getmem(4, 12);
    *(const char **)e = name;
    *(void **)((char *)e + 4) = value;
    *(void **)((char *)e + 8) = 0;
    void **tablebase = table->table;
    void **slot = tablebase + h;
    void *first = *slot;
    if (!first) {
        *slot = e;
        return;
    }
    void *cur = first;
    while (*(void **)((char *)cur + 8))
        cur = *(void **)((char *)cur + 8);
    *(void **)((char *)cur + 8) = e;
}
