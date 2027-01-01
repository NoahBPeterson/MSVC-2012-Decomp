#include "fesymbol.h"
struct tagBV;
struct tagCONSTGLOBINFO {
    tagSYMBOL *symbol;
    int field_4;
    unsigned char isConstant;
    char field_9[0xf];
};
tagCONSTGLOBINFO *WpaEntryConstGlobInfo(tagSYMBOL *function);
int WpaSbvTestBit(tagBV *bv, unsigned long bit);

// Drops the globals a function's caller is not known to leave constant.
// @ 0x1007b1d0 forced 0,1,8,9,2,3,4,5,6,7
void WpaKillImplicitConstGlobs(tagSYMBOL *function, tagBV *known)
{
    tagCONSTGLOBINFO *info = WpaEntryConstGlobInfo(function);
    if (info)
        for (unsigned char i = 0; info[i].symbol; i++)
            if (info[i].isConstant && !WpaSbvTestBit(known, info[i].symbol->number))
                info[i].isConstant = 0;
}
