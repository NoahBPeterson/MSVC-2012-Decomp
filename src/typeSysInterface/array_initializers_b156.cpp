// build: ltcg /EHs-c-
// Initialisers of two global file name buffers from typeSysInterface.obj: the vector constructor iterator runs the
// element's empty constructor over each. The functions have no public names, so they carry their addresses and build the
// arrays in place.
#include <new>

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    AccessControlled();
    T value;
};
namespace TypeSystem {
extern AccessControlled<char, ValidateNoWorkerWrite> devirtParamFileName[260];
extern AccessControlled<char, ValidateNoWorkerWrite> typeDumpFileName[260];
}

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

// @ 0x10294ef0 forced inline ??_H@YGXPAXIHP6EPAX0@Z@Z no; speed on
void sub_10294ef0()
{
    new (TypeSystem::devirtParamFileName) AccessControlled<char, ValidateNoWorkerWrite>[260];
}

// @ 0x10294f30 forced inline ??_H@YGXPAXIHP6EPAX0@Z@Z no; speed on
void sub_10294f30()
{
    new (TypeSystem::typeDumpFileName) AccessControlled<char, ValidateNoWorkerWrite>[260];
}
