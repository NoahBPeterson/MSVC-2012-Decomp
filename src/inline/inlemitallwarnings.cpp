// Prints the warnings that were put off while functions were inlined.
#include "context.h"
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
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
