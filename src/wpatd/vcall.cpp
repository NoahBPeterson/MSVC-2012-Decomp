// Creating the virtual-call-table symbol.
#include "wpatd.h"

// newseg and SSSetKey use unsigned long in the public symbol (K), not unsigned.
tagSYMBOL *__fastcall newseg(const char *name, char *secname, unsigned long key, int a4, int a5);
unsigned long __fastcall SSSetKey(tagSYMBOL *sym, unsigned long key);

// @ 0x101ed0b0 forced reg _key$1 edi; reg _sym$1 ebx; frame align pad
void __fastcall PogoCreateVCallTableSymbol(int key)
{
    unsigned long k = newkey();
    char *secname = "CONST";
    const char *name = ".rdata";
    tagSYMBOL *seg = newseg(name, secname, k, 4, 1);
    seginit(seg);
    seg->alignment = 8;
    tagSYMBOL *sym = newsym((tagSSR_TYPE)1, (tagMEMPOOL)4);
    unsigned int flags = (unsigned int)key << 3;
    sym->flags_20 |= 0x2080;
    sym->size_u = flags;
    unsigned int b = sym->field_3b & 0xfffffe23;
    unsigned char c = sym->field_3f & 0xf9;
    sym->name_04 = "__PogoVCallTable";
    sym->seg = seg;
    sym->field_3b = b | 0x23;
    sym->field_3f = c | 8;
    SSSetKey(sym, newkey());
    symadd(sym, 0);
}
