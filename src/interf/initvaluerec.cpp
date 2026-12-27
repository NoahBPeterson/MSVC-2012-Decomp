// Inserting a new record into a symbol's initial-value points-to set.
#include "internal.h"

struct tagSYMBOL {
    char pad[0x28];
    volatile unsigned field_28;             // read as a dword, then narrowed to a byte
};

struct tagBV {
    int field_0;
    unsigned char field_4;                  // the pool that owns the bit vector
};

struct tagITFINITVALREC {
    tagSYMBOL *sym;                         // 0x00
    tagBV *bv;                              // 0x04
    tagITFINITVALREC *next;                     // 0x08
};

char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);

class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    T value;
};
extern LockedAccess<tagITFINITVALREC *, global_symtab_lock> g_103e7aa0[256];

// @ 0x1012d440 exact
tagBV *__fastcall ItfInsertInitValueRec(tagSYMBOL *sym)
{
    unsigned raw = sym->field_28;
    unsigned kind = (unsigned char)raw;
    tagITFINITVALREC *rec = (tagITFINITVALREC *)getmem(5, 0xc);
    rec->sym = sym;
    tagBV *bv = BvAllocPbv((tagMEMPOOL)5);
    bv->field_4 = 5;
    rec->bv = bv;
    rec->next = g_103e7aa0[kind].value;
    g_103e7aa0[kind].value = rec;
    return rec->bv;
}
