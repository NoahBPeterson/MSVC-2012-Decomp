// build: ltcg /EHs-c-
// Initialisers of two global arrays from tuple.obj: the vector constructor iterator runs the element's empty constructor
// over each. The functions have no public names, so they carry their addresses and build the arrays in place.
#include <new>

class rwlock;
extern rwlock *global_symtab_lock;
struct tagCALLSIGNATURE;

template <class T, rwlock *&Lock> class LockedAccess {
public:
    LockedAccess();
    T ptr;
};
template <class T> class InterlockedMax {
public:
    InterlockedMax();
    T value;
};

extern LockedAccess<tagCALLSIGNATURE *, global_symtab_lock> TupCallSignatureList[128];
extern InterlockedMax<unsigned long> TupsMaxAllocated[32];

// Another user of the vector constructor iterator, with a size and a count of its own. The link of c2.dll has many (one is
// in coff.obj, 0x100ec960), so the iterator keeps all its parameters; without one here they would be dropped as constants.
struct OtherElement {
    OtherElement();
    char pad[12];
};
void ConstructOthers(void *memory, unsigned count)
{
    new (memory) OtherElement[count];
}

// @ 0x10294fb0 forced inline ??_H@YGXPAXIHP6EPAX0@Z@Z no; speed on
void sub_10294fb0()
{
    new (TupCallSignatureList) LockedAccess<tagCALLSIGNATURE *, global_symtab_lock>[128];
}

// @ 0x10294fd0 forced inline ??_H@YGXPAXIHP6EPAX0@Z@Z no; speed on
void sub_10294fd0()
{
    new (TupsMaxAllocated) InterlockedMax<unsigned long>[32];
}
