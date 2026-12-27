// build: /Oi /Zc:wchar_t-
#include <string.h>
#include "context.h"
struct tagMOD;
#pragma pack(push, 1)
struct tagSYMBOL {
    unsigned field_0;
    char *name;
    tagMOD *module;
    char field_c[0x14];
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned attributes;
};
#pragma pack(pop)
enum tagMEMPOOL { SymbolPool = 4 };
char *pstrdup(const char *, tagMEMPOOL);
tagSYMBOL *add_import(tagSYMBOL *);
__declspec(noreturn) void assert(const unsigned short *, int);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

static __forceinline unsigned Imported(tagSYMBOL *sym)
{
    unsigned imported = (sym->attributes >> 10) & 1;
    __assume(imported <= 1);
    return imported;
}

// @ 0x101a75a0 forced 0,14,1,2,10,11,3,4,5,6,7,8,9,13/12; prio count first; reg count ebx; reg sym ecx; prio t238 first; reg t238 edx; reg __tls_array$1#1 edx
void LtcgMarkImportedSyms(unsigned __int64 *symbols, int count)
{
    while (count) {
        tagSYMBOL *sym = (tagSYMBOL *)(unsigned)symbols[--count];
        if (sym->kind == 4 && !Imported(sym) && !(sym->flags & 0x200000)
            && (_ReadWriteBarrier(), !(sym->flags & 0x1000000))) {
            char *name = sym->name;
            if (strlen(name) + 6 >= sizeof(tlsContext.nameBuffer) - 2)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\ltcg.c", 1187);
            strcpy_s(tlsContext.nameBuffer, sizeof(tlsContext.nameBuffer), "__imp_");
            strcat_s(tlsContext.nameBuffer, sizeof(tlsContext.nameBuffer), name);
            sym->name = pstrdup(tlsContext.nameBuffer, SymbolPool);
            sym->attributes |= 0x400;
            tlsContext.module = sym->module;
            add_import(sym);
        }
        tlsContext.module = 0;
    }
}
