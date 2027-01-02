#include "fleet/list_s050.h"
#include "context.h"

struct ListingModule {
    char field_0[0x394];
    unsigned char flags;
};

char *LiSizeToMasmSz(unsigned type, int size);

// Declares an external symbol in the listing: EXTRN name:PROC, or name:size for data.
// @ 0x101cf160 exact
void LiPrintExtern(tagSYMBOL *sym)
{
    if (!(sym->flags_36 & 1) || (sym->flags_36 & 4) ||
        !(reinterpret_cast<ListingModule *>(((tagSYMBOL *&)tlsContext.module))->flags & 1))
        return;

    if ((sym->kind == 4 && (sym->flags_3b & 0x1e0) == 0x80) ||
        (sym->kind == 1 && (sym->flags_3b & 0x1e0) == 0x40)) {
        const char *size;
        tlsContext.segment = LiPrintSegEnd(tlsContext.segment);
        if (sym->kind == 4) {
            size = "PROC";
        } else {
            size = LiSizeToMasmSz(sym->flags_3b & 0x1f, sym->type_1c);
            if (!size)
                size = LiSizeToMasmSz(1, 1);
        }
        tlsContext.column += LiPrint("EXTRN");
        LiSetColumn(8);
        tlsContext.column += LiPrint("%s:%s", list_namestring(sym), size);
        if (sym->name[0] == '?')
            LiUndnameComment(sym, 1);
        tlsContext.column = 0;
        LiPrint(szNewline);
    }
}
