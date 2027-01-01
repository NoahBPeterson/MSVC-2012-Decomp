// Warning emission in misc.obj.
#include "fleet/tuple_s057.h"
#include "func.h"

#pragma pack(push, 1)
struct FuncSym {
    char pad_0[0x3b];                               // 0..0x3a
    unsigned int flags;                             // 0x3b
};
#pragma pack(pop)

void __cdecl warning(unsigned int, int, ...);          // ?warning@@YAXIHZZ
unsigned short *__fastcall und_namew(tagSYMBOL *sym, int); // ?und_namew@@YIPAGPAUtagSYMBOL@@H@Z
tagSYMBOL *__fastcall get_nonimport(tagSYMBOL *sym);  // ?get_nonimport@@YIPAUtagSYMBOL@@PAU1@@Z

// @ 0x101d5f70 forced frame align pad
void __fastcall MscEmitWarning(tagFUNC *f, Tuple *, unsigned long level)
{
    FuncSym *s = (FuncSym *)f->sym;
    tagSYMBOL *sym = (tagSYMBOL *)s;
    if (s->flags & 0x400)
        sym = get_nonimport(sym);
    warning(1, level, und_namew(sym, 0));
}
