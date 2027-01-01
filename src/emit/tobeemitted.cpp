#include "fesymbol.h"
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
char *getmem(unsigned pool, unsigned size);

// Puts a symbol on the list of those to write out, once.
// @ 0x101a4940 exact
void db_to_be_emitted(tagSYMLIST **list, tagSYMBOL *sym)
{
    if (!(sym->flags_36 & 8)) {
        sym->flags_36 |= 8;
        tagSYMLIST *entry = (tagSYMLIST *)getmem(0, sizeof(tagSYMLIST));
        entry->sym = sym;
        entry->next = *list;
        *list = entry;
    }
}
