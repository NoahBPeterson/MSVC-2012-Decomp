// The token hash table in mdmiscw.obj.
#include "fleet/mdmiscw_s046.h"
#include "context.h"

struct HashEntry {
    HashEntry *next;
    tagSYMBOL *sym;
    unsigned long token;
};

struct HashTable {
    char field_0[0x33c];
    HashEntry **buckets;                             // +0x33c
};


// The module, read again at each use, as in the original.
static __forceinline HashTable *volatile &CurrentTable() { return (HashTable *volatile &)tlsContext.module; }

// @ 0x101f7810 exact
tagSYMBOL *WvmHashLookupToken(unsigned long token)
{
    HashEntry **buckets = CurrentTable()->buckets;
    if (!buckets)
        return 0;
    HashEntry *e = buckets[token & 0x3ff];
    while (e) {
        if (e->token == token)
            return e->sym;
        e = e->next;
    }
    return 0;
}

// @ 0x101f7850 exact
void WvmHashStoreToken(unsigned long token, tagSYMBOL *sym)
{
    // The volatile hash pointer is reloaded after each getmem call, as in
    // the original; getmem takes (pool, size).
    if (!CurrentTable()->buckets)
        CurrentTable()->buckets = (HashEntry **)getmem(4, 0x1000);
    unsigned idx = token & 0x3ff;
    HashEntry *e = (HashEntry *)getmem(4, 0xc);
    e->next = CurrentTable()->buckets[idx];
    CurrentTable()->buckets[idx] = e;
    e->token = token;
    e->sym = sym;
}
