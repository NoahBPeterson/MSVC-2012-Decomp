#include "bitvector.h"
#include "flowblocks.h"
#include <string.h>
#include "context.h"
#include "symbol.h"

struct SymbolPage {
    SymbolPage *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct tagBESYMTAB {
    char field_0[0x10];
    SymbolPage *pages;
    char field_14[0x34];
    int count;
};
enum tagMEMPOOL { FlowPool = 12 };
tagBV *BvAllocPbv(tagMEMPOOL);

// @ 0x10187dc0 forced 0,7,8,9,1,6,2,3,4,5,10,11,12; shrinkwrap off
void GdfInitFunc(tagFUNC *func)
{
    for (SymbolPage *page = tlsContext.symtab->pages; page; page = page->next) {
        for (tagSYM *sym = page->symbols; sym < page->end; ++sym) {
            if (sym->kind != 0x10) {
                memset(&sym->field_34, 0, 0x30);
                if (sym->kind != 9)
                    sym->field_2c = 0;
            }
        }
    }
    ((int &)tlsContext.exitLive) = tlsContext.symtab->count;
    tagBV *bits = BvAllocPbv(FlowPool);
    bits->pool = FlowPool;
    tlsContext.tls_dd50 = bits;
    for (Tuple *t = func->graph->first->marker; t; t = t->next)
        t->rangeNumber = 0;
    tlsContext.generation = 0;
}
