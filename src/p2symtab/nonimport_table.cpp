// build: ltcg /EHs-c- /O2
// The initialiser of the hash table of nonimport symbols: it constructs the
// 128 pointers with the vector constructor iterator. The wrapper's type is a guess: its constructor
// is one of those the original folded into the one the iterator gets here.
class rwlock;
extern rwlock *global_symtab_lock;
struct tagSYMBOL;
template <class T, rwlock *&Lock> class LockedAccess {
public:
    LockedAccess();
    static __forceinline void *__cdecl operator new[](unsigned, void *place) { return place; }
    volatile T value;
};
typedef LockedAccess<tagSYMBOL *, global_symtab_lock> SymbolSlot;
extern tagSYMBOL *g_103ea220[0x80];

// Keeps the iterator out of line, as in the original.
#pragma inline_depth(0)

// @ 0x10284af0 exact
void sub_10284af0()
{
    new ((void *)((tagSYMBOL *)g_103ea220)) SymbolSlot[0x80];
}

// A second array of another element type and an unknown length: without it the
// link sees one caller and removes the iterator's constant arguments.
struct OtherSlot {
    OtherSlot();
    static __forceinline void *__cdecl operator new[](unsigned, void *place) { return place; }
    int field_0[3];
};
void construct_others(SymbolSlot *slots, OtherSlot *others, unsigned count)
{
    new ((void *)slots) SymbolSlot[count];
    new ((void *)others) OtherSlot[count];
}
