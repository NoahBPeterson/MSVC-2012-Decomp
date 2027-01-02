// Giving a symbol its number, and the list that remembers it.
#include "internal.h"
#include "context.h"

char *getmem(unsigned pool, unsigned size);

struct SymNumber {
    SymNumber *next;
    unsigned sym;
    unsigned number;
};

// @ 0x100714a0 forced 0,3,4,1,2,6,7,5
void ItfSetSymNum(tagSYM *sym, unsigned number)
{
    sym->field_3c_p = (tagSYM *)number;
    SymNumber *n = (SymNumber *)((void *&)tlsContext.tls_ecec);
    while (n) {
        if (n->sym == (unsigned)sym) {
            n->number = number;
            return;
        }
        n = n->next;
    }
    n = (SymNumber *)getmem(0, 12);
    n->sym = (unsigned)sym;
    n->number = number;
    n->next = (SymNumber *)((void *&)tlsContext.tls_ecec);
    ((void *&)tlsContext.tls_ecec) = n;
}
