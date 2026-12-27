#include "context.h"
int LiPrint(const char *fmt, ...);
// @ 0x101d0570 forced copyprop L9#1 off; shrinkwrap off; order 2 4 < 3
void __fastcall LiSetColumn(int col)
{
    int cur = tlsContext.column;
    if (col <= cur) {
        tlsContext.column += LiPrint(" ");
        return;
    }
    int count = col - cur;
    int tab = 8;
    int toTab = tab - cur % tab;
    if (toTab <= count && toTab != 0) {
        count -= toTab;
        LiPrint("\t");
        tlsContext.column += toTab;
    }
    while (count >= tab) {
        count -= tab;
        LiPrint("\t");
        tlsContext.column += tab;
    }
    while (count > 0) {
        --count;
        tlsContext.column += LiPrint(" ");
    }
}
