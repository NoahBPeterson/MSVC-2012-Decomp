#include "mdlistw.h"
#include "context.h"

struct initil {
    int kind;
    initil *next;
    int field_8;
    long offset;
    unsigned long symbolKey;
};

void __fastcall LiPrintInitSymName(tagSYMBOL *, long, tagSYMBOL *);
long __fastcall LiPrintInit(initil *);
void __fastcall MdPrintOrg(long);

// @ 0x101cf950 exact
void __fastcall LiPrintInitSym(initil *init)
{
    tagSYMBOL *sym = symlook(init->symbolKey, reinterpret_cast<tagMOD *>(((tagMDOPTIONS *&)tlsContext.module)));
    if ((sym->kind == 4 || sym->kind == 1) && (sym->flags3b & 0x400))
        sym = get_nonimport(sym);

    tagSYMBOL *segment = reinterpret_cast<tagSYMBOL *>(sym->section_c_int);
    LiPrintInitSymName(sym, init->offset, segment);
    for (initil *p = init->next; p; p = p->next) {
        if (p->kind == 0) {
            long delta = p->offset + sym->sectStart - segment->count;
            if (delta) {
                MdPrintOrg(delta);
                tlsContext.column = 0;
                LiPrint(szNewline);
                segment->count += delta;
            }
        } else {
            long size = LiPrintInit(p);
            if (p == init->next && sym->name && *sym->name == '?')
                LiUndnameComment(sym, 1);
            tlsContext.column = 0;
            LiPrint(szNewline);
            segment->count += size;
        }
    }
}
