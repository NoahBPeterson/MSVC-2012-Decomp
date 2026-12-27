// build: ltcg
// Cache the transitive initializer references under the symbol-table lock. The whole-program link knows that
// ItfFindInitValueRec and SSGetBESym leave ecx (their argument) alone, so it is not loaded again after them. Both are
// the real bodies (interf/pasfree.cpp, 0x1012d380; p2symtab-accessors/attributes.cpp, 0x1005fc70).
#include "accessors.h"
#include "context.h"

CHECKED_READ(kind)

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
struct tagBV;
struct tagFUNC;
struct InitNode {
    unsigned kind;
    InitNode *next;
    int id;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x20];
    unsigned char flags;
    char pad_21[7];
    union {
        unsigned bit;
        unsigned char hash;
    };
    char pad_2c[8];
    unsigned char kind;
    char pad_35[2];
    InitNode *values;
};
#pragma pack(pop)
struct tagSYM {
    char pad_0[0xb];
    unsigned char flags;
};
struct tagITFINITVALREC {
    tagSYMBOL *sym;
    tagBV *bv;
    tagITFINITVALREC *next;
};
class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    T value;
};
extern LockedAccess<tagITFINITVALREC *, global_symtab_lock> g_103e7aa0[256];
struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};

extern rwlock *global_symtab_lock;
tagBV *__fastcall ItfInsertInitValueRec(tagSYMBOL *sym);
tagSYMBOL *__fastcall SsrInitSymLookup(tagFUNC *func, tagSYMBOL *parent, int id);
unsigned char __fastcall SbvTestAndSetBit(tagBV *bv, unsigned long bit);
void __fastcall SbvOr(tagBV *dst, tagBV *src);

__declspec(noinline) tagBV *ItfFindInitValueRec(tagSYMBOL *sym)
{
    tagITFINITVALREC *r;
    for (r = g_103e7aa0[sym->hash].value; r; r = r->next)
        if (r->sym == sym)
            break;
    if (!r)
        return 0;
    return r->bv;
}

__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    BeSymMap *map = &(*(BeSymMap *)tlsContext.symbolMap);
    __assume(map != 0);
    BeSymEntry *entry = map->buckets[sym->bit & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

// @ 0x1012d2d0 forced 0,1,2,3,6,8,4,5,7,9,10/11,12; speed off; counts entry=1000 fill; frame align pad
tagBV *__fastcall ItfGetInitValues(tagSYMBOL *sym)
{
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    tagBV *bv = ItfFindInitValueRec(sym);
    if (!bv) {
        bv = ItfInsertInitValueRec(sym);
        InitNode *node = sym->values;
        if (node && Read_kind(node) == 0) {
            while ((node = node->next) != 0) {
                if (Read_kind(node) != 2)
                    continue;
                CContext *state = &tlsContext;
                tagSYMBOL *found = SsrInitSymLookup(state->func, sym, node->id);
                if (Read_kind(found) == 1 && !SbvTestAndSetBit(bv, found->bit) &&
                    (found->flags & 0x80) && SSGetBESym(found) && (SSGetBESym(found)->flags & 0x80))
                    SbvOr(bv, ItfGetInitValues(found));
            }
        }
    }
    lock->Release();
    return bv;
}
