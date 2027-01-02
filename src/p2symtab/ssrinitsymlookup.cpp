// build: /Oi
#include "symtab.h"
#include "context.h"
extern tagSYMTAB Symtab0;
tagSYMBOL *symtablook(tagSYMTAB *, unsigned long);

// @ 0x1012d3b0 forced 0,1,3,2; frame align pad; reg t172 eax; reg t173 eax
tagSYMBOL *SsrInitSymLookup(tagFUNC *func, tagSYMBOL *sym, int key)
{
    tagSYMBOL *result;
    if (tlsContext.module != sym->module) {
        tlsContext.module = sym->module;
        result = symtablook(&Symtab0, key);
        tlsContext.module = func->symbol->module;
    } else {
        result = symtablook(func->symbols, key);
    }
    return result;
}

