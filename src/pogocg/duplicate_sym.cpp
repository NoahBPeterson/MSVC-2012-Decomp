// PogoCgDuplicateInternalSymbol (pogocg.obj).
#include "fesymbol.h"
#pragma pack(push, 1)
#pragma pack(pop)

struct tagSYMTAB;
enum tagMEMPOOL { MEMPOOL_4 = 4 };
enum PutSymFlags { PUTSYM_DEFAULT = 0 };

template <class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<long> ExtNumber;
extern tagSYMTAB Symtab0;

extern "C" long __cdecl _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)

tagSYMBOL *__fastcall dupsym(tagSYMBOL *, tagMEMPOOL);
unsigned long __fastcall newkey();
unsigned long __fastcall SSSetKey(tagSYMBOL *, unsigned long);
void __fastcall SsrSegmap(tagSYMBOL *, int);
tagSYMBOL *__fastcall putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);

// @ 0x10208330 forced frame align pad
tagSYMBOL *__fastcall PogoCgDuplicateInternalSymbol(tagSYMBOL *sym)
{
    tagSYMBOL *dup = dupsym(sym, MEMPOOL_4);
    *dup->field_84 = dup;
    tagSYMBOL *head = dup->field_80;
    if (head)
        head->field_84 = &dup->field_80;
    dup->field_aa = sym;
    sym->field_aa = dup;
    unsigned f = dup->flags_ae | 8;
    __assume(dup != 0);
    dup->flags_ae = f & ~1u;
    SSSetKey(dup, newkey());
    dup->field_88 = _InterlockedIncrement(&ExtNumber.value);
    dup->field_a6 = 0;
    dup->field_3b = (dup->field_3b & 0xfffffe7f) | 0x60;
    SsrSegmap(dup, 0);
    return putsym(&Symtab0, dup, PUTSYM_DEFAULT);
}
