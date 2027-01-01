#include "fesymbol.h"
#include "type_builder.h"
struct tagSYMTAB { tagSYMBOL *buckets[1024]; };
struct NameEntry {
    tagSYMBOL *symbol;
    unsigned long hash;
    NameEntry *next;
};
unsigned long ModHashName(const char *);
char *getmem(unsigned, unsigned);

// @ 0x101186f0 forced 0,2,1
void TypeSystem::Builder::MemoizeSymbolInHashTables(tagSYMBOL *symbol)
{
    if (!symbols) {
        symbols = (tagSYMTAB *)getmem(34, sizeof(tagSYMTAB));
        field_14 = (int)getmem(34, 5413 * sizeof(NameEntry *));
    }
    unsigned bucket = symbol->key & 1023;
    symbol->next = symbols->buckets[bucket];
    symbols->buckets[bucket] = symbol;
    unsigned long hash = ModHashName(symbol->name);
    NameEntry **head = (NameEntry **)field_14 + ((hash >> 16) ^ hash) % 5413;
    NameEntry *entry = (NameEntry *)getmem(34, sizeof(NameEntry));
    entry->hash = hash;
    entry->symbol = symbol;
    entry->next = *head;
    *head = entry;
}
