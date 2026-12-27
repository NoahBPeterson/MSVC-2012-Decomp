// Pulls in _fltused when floating point is used, and the OpenMP link check when the function asks for it.
#include "context.h"
struct tagSYMBOL;
tagSYMBOL *libname(char *, unsigned int, long, int);
struct tagMOD {
    char field_0[0x394];
    unsigned field_394;
    unsigned bit0 : 1;
    unsigned bit1 : 1;
};
struct tagFUNC {
    char field_0[0xe8];
    unsigned flags;
};
// @ 0x1011d730 forced 0,6,8,1,3,5,2,4/7; frame align pad
void initMD()
{
    if (tlsContext.optLevel) {
        tagMOD *opts = tlsContext.module;
        if (!(opts->bit1 && opts->bit0) && (!opts->bit1 || (opts->field_394 & 0x40000)))
            libname("_fltused", 1, 4, 1);
    }
    if (tlsContext.func->flags & 0x800000)
        libname("_You_must_link_with_Microsoft_OpenMP_library", 1, 4, 1);
}
