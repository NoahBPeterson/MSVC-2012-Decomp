// build: ltcg /EHs-c- /O2
// Initialisers of two global arrays from tuple.obj: the vector constructor iterator runs the element's empty constructor
// over each.
#include "startup_table.h"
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

// The original calls the iterator that constructs the elements. Without the pragma it is inlined here.
#pragma inline_depth(0)

// @ 0x10294fb0 exact
LockedAccess<tagCALLSIGNATURE *, global_symtab_lock> TupCallSignatureList[128];

// @ 0x10294fd0 exact
InterlockedMax<unsigned long> TupsMaxAllocated[32];
