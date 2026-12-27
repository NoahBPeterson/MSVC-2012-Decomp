// Advances the listing output by `count` columns using tabs and spaces.
#include "context.h"
int LiPrint(const char *fmt, ...);

// @ 0x101cea50 forced 0,1,2,4,3,5,6,7,8,9,10,11,12; copyprop L10#3 off; shrinkwrap off
void __fastcall LiIndent(int count)
{
    if (count <= 0) {
        tlsContext.column += LiPrint(" ");
        return;
    }
    int cur = tlsContext.column;
    int tab = 8;
    int toTab = tab;
    if (cur > tab)
        toTab -= cur % tab;
    else
        toTab -= cur;
    if (toTab <= count) {
        count -= toTab;
        LiPrint("\t");
        tlsContext.column += toTab;
        while (count >= 8) {
            LiPrint("\t");
            tlsContext.column += 8;
            count -= 8;
        }
    }
    while (count > 0) {
        --count;
        LiPrint(" ");
    }
}
