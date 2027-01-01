// Prints the warnings that were put off while functions were inlined.
#include "fesymbol.h"
#include "context.h"
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagINL_WARNING {
    tagINL_WARNING *next;
    unsigned number;
    int level;
    tagSYMBOL *sym;
    void *file;
    int line;
    tagMOD *module;
    void *symtab;
};
int WillEmitWarning(unsigned, int);
void __cdecl warning(unsigned, int, ...);
unsigned short *und_namew(tagSYMBOL *, int);
tagSYMBOL *get_nonimport(tagSYMBOL *);
// @ 0x100fa420 forced 0,7,1,5,6/2,3,4
void InlEmitAllWarnings()
{
    void *file = ((void *&)tlsContext.tls_dcb8);
    int line = tlsContext.sourceLine;
    tagMOD *module = tlsContext.module;
    void *symtab = tlsContext.moduleName;
    for (tagINL_WARNING *item = tlsContext.warningHead; item; item = item->next) {
        ((void *&)tlsContext.tls_dcb8) = item->file;
        tlsContext.sourceLine = item->line;
        tlsContext.module = item->module;
        tlsContext.moduleName = item->symtab;
        tagSYMBOL *sym = item->sym;
        if (WillEmitWarning(item->number, item->level)) {
            if (sym->bits & 0x400)
                sym = get_nonimport(sym);
            warning(item->number, item->level, und_namew(sym, 1));
        }
    }
    ((void *&)tlsContext.tls_dcb8) = file;
    tlsContext.sourceLine = line;
    tlsContext.module = module;
    tlsContext.moduleName = symtab;
    tlsContext.warningHead = 0;
    tlsContext.warningTail = &tlsContext.warningHead;
}
