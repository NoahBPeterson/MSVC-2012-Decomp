#include "fleet/list_s050.h"
#include "context.h"

void __fastcall MdPrintOrg(long displacement);

// @ 0x101cfa40 exact
void __fastcall LiPrintInitSymName(tagSYMBOL *sym, long size, tagSYMBOL *segment)
{
    tlsContext.segment = LiPrintSegDef(segment, size);
    if (sym->offset != segment->pos) {
        MdPrintOrg(static_cast<long>(sym->offset) - segment->pos);
        tlsContext.column = 0;
        LiPrint(szNewline);
        segment->pos = sym->offset;
    }
    tlsContext.column += LiPrint("%s", list_namestring(sym));
    if (size) {
        LiSetColumn(8);
        tlsContext.column += LiPrint("DB");
        LiSetColumn(16);
        LiPrint("0%xH DUP (?)", size);
        tlsContext.column = 0;
        LiPrint(szNewline);
        segment->pos += size;
    }
}
