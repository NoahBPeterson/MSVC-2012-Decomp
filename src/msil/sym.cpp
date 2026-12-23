// MSIL symbol lookup helpers.
#include "msil.h"

extern __declspec(thread) unsigned tls_129b0;
extern __declspec(thread) void *tls_dcd0;
extern __declspec(thread) void *tls_850;

struct tagSYM { char pad[0x62]; short field_62; };
struct SymTable {
    void *field_0;
    char pad[0x4];
    char pad2[0xd0 - 8];
    unsigned field_d0;
    void *field_d4;
    void *field_d8;
};

void __declspec(noreturn) __cdecl fatal_sz(int code, ...);

// @ 0x101fd980 open
Tuple *__fastcall MSILGetArgSym(unsigned index)
{
    unsigned i = index;
    if (tls_129b0)
        return 0;
    SymTable *st = (SymTable *)tls_dcd0;
    tagSYM *sym = (tagSYM *)st->field_0;
    if ((int)i < (int)sym->field_62) {
        void **table = (void **)((char *)st + 0xd8);
        return Tuple::MakeUserAddr((tagSYMBOL *)table[i]);
    }
    fatal_sz(0x160, *(void **)((char *)sym + 4), *(void **)((char *)tls_850 + 4));
}
