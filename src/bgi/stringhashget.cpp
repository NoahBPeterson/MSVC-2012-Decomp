// Looks a name up in a string hash table and gives its value.
#include <string.h>
#pragma intrinsic(strcmp)
unsigned long ModHashName(const char *);
struct StringHashEntry {
    const char *name;
    void *value;
    StringHashEntry *next;
};
struct _tag_StringHashTable {
    unsigned size;
    StringHashEntry **buckets;
};
// @ 0x101c8f30 exact
void *StringHashGet(_tag_StringHashTable *table, const char *name)
{
    for (StringHashEntry *e = table->buckets[ModHashName(name) % table->size]; e; e = e->next)
        if (!strcmp(name, e->name))
            return e->value;
    return 0;
}
