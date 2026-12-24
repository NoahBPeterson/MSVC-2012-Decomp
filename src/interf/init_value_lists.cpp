// build: ltcg /EHs-c- /O2 /Ob1
// The global initialiser of the lists of initial values (ItfInsertInitValueRec), one list for each of 256 kinds.
class rwlock;
extern rwlock *global_symtab_lock;
struct tagITFINITVALREC;

template <class T, rwlock *&Lock> class LockedAccess {
public:
    LockedAccess();
    static __forceinline void *__cdecl operator new[](unsigned, void *where) { return where; }
    volatile T value;
};
template <class T, rwlock *&Lock> LockedAccess<T, Lock>::LockedAccess() { value = 0; }

typedef LockedAccess<tagITFINITVALREC *, global_symtab_lock> InitValueList;
extern InitValueList g_103e7aa0[256];

// Without this the call of the array constructor (??_H) is inlined.
#pragma inline_depth(0)

// The original looks like the initialiser of an array with `= { 0 }`: the first element is built from the 0, the
// other 255 by the default constructor.
// @ 0x102573d0 exact
void sub_102573d0()
{
    g_103e7aa0[0].value = 0;
    new (&g_103e7aa0[1]) InitValueList[255];
}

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
