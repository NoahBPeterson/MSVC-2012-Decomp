// build: /Oi /Zc:wchar_t-
#include "symbol.h"
#include <string.h>
extern "C" __declspec(dllimport) int __cdecl sprintf_s(char *, unsigned, const char *, ...);
__declspec(noreturn) void assert(const unsigned short *, int);
enum tagMEMPOOL { MP_SYMBOL = 0 };
struct tagSYMBOL {
    int field_0;
    char *name;
};
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYM *SymMakeUserVar(tagSYMBOL *);
char *getmem(unsigned, unsigned);

// @ 0x100c6420 forced 0,1,2,4/3
tagSYM *WvmEHMakeVar(unsigned type, long size, const char *name, int index)
{
    if (strlen(name) > 8)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\sehgenw.c", 0x1ee);
    tagSYM *sym = SymMakeUserVar(newname(type, size, 1, MP_SYMBOL, 4, 0));
    sym->symbol->name = getmem(4, 20);
    sprintf_s(sym->symbol->name, 20, "_%s$%x", name, index);
    return sym;
}
