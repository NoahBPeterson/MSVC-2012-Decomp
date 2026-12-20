// build: /Ob1
#include "type_builder.h"

struct tagSYMBOL {
    tagSYMBOL *next;
    char *name;
    char field_8[0x20];
    unsigned long key; // 0x28
};
struct tagSYMTAB { tagSYMBOL *buckets[0x400]; };

// One entry of the by-name hash table.
struct NameHashEntry {
    tagSYMBOL *symbol;
    unsigned long hash;
    NameHashEntry *next;
};

unsigned long __fastcall ModHashName(const char *name);
char *__fastcall getmem(unsigned pool, unsigned size);

namespace TypeSystem {
// Allocates the tables on first use; the second one is a bucket array, accessed as field_14.
// @ 0x101186f0 layout
void Builder::MemoizeSymbolInHashTables(tagSYMBOL *symbol)
{
    if (!symbols) {
        symbols = (tagSYMTAB *)getmem(0x22, 0x1000);
        field_14 = (int)getmem(0x22, 0x5494);
    }
    unsigned slot = symbol->key & 0x3ff;
    symbol->next = symbols->buckets[slot];
    symbols->buckets[slot] = symbol;

    unsigned long hash = ModHashName(symbol->name);
    NameHashEntry **head = &((NameHashEntry **)field_14)[(hash ^ (hash >> 16)) % 0x1525];
    NameHashEntry *entry = (NameHashEntry *)getmem(0x22, sizeof(NameHashEntry));
    entry->hash = hash;
    entry->symbol = symbol;
    entry->next = *head;
    *head = entry;
}
}
