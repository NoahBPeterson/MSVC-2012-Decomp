// Comment and symbol listing helpers.
#include "fleet/list_s050.h"

// @ 0x101cec50 exact
void LiMdMasmListSymbols()
{
    ModWalkToBeEmittedSyms(LiPrintPublic);
    ModWalkToBeEmittedSyms(LiPrintExtern);
    ModWalkToBeEmittedSyms(LiPrintUninit);
    ModWalkToBeEmittedSyms(LiMarkSymListed);
}

// @ 0x101d0930 exact
void LiStartComment()
{
    tls_98a0 += LiPrint("%c", chMdComment);
}

// @ 0x101cedd0 exact
int LiNextComment(int flag)
{
    if (flag) {
        LiSetColumn(0x38);
        LiStartComment();
        tls_98a0 += LiPrint(" ");
    } else {
        tls_98a0 += LiPrint(", ");
    }
    return 0;
}

// @ 0x101cf270 forced frame align pad
void LiPrintFeSym(tagSYMBOL *sym)
{
    if (!sym) return;
    char *name = list_namestring(sym);
    tls_98a0 += LiPrint("%s", name);
}

// @ 0x101cef20 forced 0,1,2,3,5,6,4; frame align pad
void LiPrintBeSym(tagSYM *sym)
{
    if (!sym) return;
    tagSYM *p = sym;
    if (p->field_c) p = p->field_c;
    tagSYMBOL *q = p->field_4;
    if (q) {
        LiPrintFeSym(q);
        return;
    }
    tls_98a0 += LiPrint("tv%d", p->field_20);
}

// @ 0x101cfe90 exact
unsigned long LiPrintLineNum(unsigned long n)
{
    LiPrint("; Line %ld", n);
    tls_98a0 = 0;
    LiPrint(szNewline);
    return n;
}
