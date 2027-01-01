// Makes the named symbol of an initializer section with the given alignment, in the segment of another symbol.
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
#include "fesymbol.h"
#include <string.h>
#pragma intrinsic(strlen)
struct tagSYMTAB;
enum tagMEMPOOL { POOL_0 };
extern tagSYMTAB Symtab0;
char *getmem(unsigned, unsigned);
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char, int, int);
void SsrSegmap(tagSYMBOL *, int);
// @ 0x101c6bb0 exact
tagSYMBOL *CreateInitializerSymbol(char *name, tagSYMBOL *segment, long size, unsigned char align)
{
    unsigned len = strlen(name) + 1;
    char *copy = getmem(4, len);
    strcpy_s(copy, len, name);
    int log = 0;
    for (unsigned a = align; a >>= 1;)
        log++;
    tagSYMBOL *sym = newnametabwithname(copy, &Symtab0, 6, size, 4, (tagMEMPOOL)4, 4, 0x80, log + 1, 0, 1);
    sym->segment = segment;
    SsrSegmap(sym, 0);
    return sym;
}
