// build: ltcg /EHs-c- /O2 /Ob1
// The lists of initial values (ItfInsertInitValueRec), one for each of 256 kinds, and their start-up function.
#include "startup_table.h"
class rwlock;
extern rwlock *global_symtab_lock;
struct tagITFINITVALREC;

template <class T, rwlock *&Lock> class LockedAccess {
public:
    T value;
    LockedAccess() { (T volatile &)value = 0; }
    __forceinline LockedAccess(T initial) { (T volatile &)value = initial; }
};

// The original calls the iterator that constructs the elements. Without the pragma it is inlined here.
#pragma inline_depth(0)

// The first one is made from the 0, the other 255 by the constructor without arguments.
// @ 0x102573d0 exact
LockedAccess<tagITFINITVALREC *, global_symtab_lock> g_103e7aa0[256] = { 0 };

// Another user of the array constructor. In c2.dll it has many; with this file's one alone, the link would drop the
// arguments that never vary.
struct OtherElement {
    OtherElement();
    static __forceinline void *__cdecl operator new[](unsigned, void *where) { return where; }
    char pad[12];
};
void ConstructOthers(OtherElement *where, int n)
{
    new (where) OtherElement[n];
}
