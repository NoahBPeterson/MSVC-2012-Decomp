#include "fleet/list_s050.h"
#include "context.h"

struct ListingModule {
    char field_0[0x394];
    unsigned char flags;
};

// @ 0x101cfed0 exact
void __fastcall LiPrintPublic(tagSYMBOL *sym)
{
    tagSYMBOL *module = ((tagSYMBOL *&)tlsContext.module);
    if (sym->segment != module || !(sym->flags2 & 1) || (sym->flags2 & 4) ||
        !(reinterpret_cast<ListingModule *>(module)->flags & 1))
        return;

    if ((sym->kind == 4 && (sym->flags & 0x1e0) == 0xa0) ||
        (sym->kind == 1 && (sym->flags & 0x1e0) == 0x20)) {
        tlsContext.segment = LiPrintSegEnd(tlsContext.segment);
        tlsContext.column += LiPrint("PUBLIC");
        LiSetColumn(8);
        tlsContext.column += LiPrint("%s", list_namestring(sym));
        if (sym->name && sym->name[0] == '?')
            LiUndnameComment(sym, 1);
        tlsContext.column = 0;
        LiPrint(szNewline);
    }
}
