#include "context.h"
struct warning_struct {
    short code, level;
};
struct tagFUNC {
    char field_0[0x48];
    unsigned long firstLine;
};
class Tuple {
public:
    char field_0[12];
    unsigned char kind;
    char field_d[0x1b];
    __int64 value;
};
void MscAssignWarning(Tuple *, __int64);
void SetUserWarningLevel(short, short);
unsigned long LinSetLinenum(unsigned long);

// @ 0x101540d0 forced frame align on
void MscMemCpyWarning(Tuple *dst, Tuple *count, int size)
{
    if (dst->kind == 3 && count->kind == 7)
        MscAssignWarning(dst, count->value * size);
}

// @ 0x100fa2f0 forced 0,1,2,4,5,6,7,3; shrinkwrap off
void MscProcessWarnings(warning_struct *warnings)
{
    if (warnings) {
        if (!tlsContext.compilingInlinee && ((int &)tlsContext.funcSymbol))
            tlsContext.tls_11560 = 0;
        for (; warnings->code != -1; ++warnings)
            SetUserWarningLevel(warnings->code, warnings->level);
    }
}

// @ 0x10198a10 forced frame align pad
void MscSetSkipLinenumber(tagFUNC *function)
{
    if (((int &)tlsContext.fileName)) {
        ((unsigned long &)tlsContext.sourceLine) = LinSetLinenum(0xfeefee);
        unsigned long delta = ((unsigned long &)tlsContext.sourceLine) - function->firstLine;
        ((unsigned long &)tlsContext.line) = (unsigned short)(delta > 0xffff ? 0xffff : delta);
    }
}
