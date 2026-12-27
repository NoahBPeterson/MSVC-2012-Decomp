// Creation of the symbol used for indirect calls.
#include "fleet/lowerw_s007.h"

// The fields of tagSYMBOL that this function touches. The original's tagSYMBOL has other members too;
// this definition keeps their names where they are unknown so that the offsets stay readable.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    void *field_4;                                  // the symbol's name, a copy of g_1001ac44
    char field_8[0x2e];
    unsigned char flags_36;
    char field_37[4];
    unsigned flags_3b;
    unsigned char flags_3f;
    char field_40[0x1d];
    unsigned short field_5d;
};
#pragma pack(pop)

enum tagSSR_TYPE { SSR_ONE = 1 };
enum tagMEMPOOL { MEMPOOL_FOUR = 4 };

tagSYMBOL *__fastcall newsym(tagSSR_TYPE, tagMEMPOOL);
unsigned long __fastcall newkey();
unsigned long __fastcall SSSetKey(tagSYMBOL *, unsigned long);
char *__fastcall pstrdup(const char *, tagMEMPOOL);
unsigned long __fastcall SSMarkWasUsed(tagSYMBOL *);

template <class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> WvmIndirCallSymbol;

// @ 0x101974f0 exact
void __fastcall WvmCreateIndirCallSymbol()
{
    tagSYMBOL *sym = newsym(SSR_ONE, MEMPOOL_FOUR);
    SSSetKey(sym, newkey());
    sym->field_4 = pstrdup("<indirect>", MEMPOOL_FOUR);
    sym->flags_3f = (unsigned char)((sym->flags_3f & 0xf5) | 4);
    sym->flags_3b = (sym->flags_3b & 0xfffffe47) | 0x47;
    SSMarkWasUsed(sym);
    sym->flags_36 |= 2;
    sym->field_5d = 1;
    WvmIndirCallSymbol.value = sym;
}
