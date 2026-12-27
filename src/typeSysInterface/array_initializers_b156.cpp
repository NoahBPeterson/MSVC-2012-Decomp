// build: ltcg /EHs-c- /O2
// The names of two files that the options give, and their start-up functions.
#include "startup.h"
#include <new>

namespace TypeSystem {
extern AccessControlled<char, ValidateNoWorkerWrite> devirtParamFileName[260];
extern AccessControlled<char, ValidateNoWorkerWrite> typeDumpFileName[260];
}

// The original calls the iterator that constructs the elements. Without the pragma it is inlined here.
#pragma inline_depth(0)

// @ 0x10294ef0 exact
AccessControlled<char, ValidateNoWorkerWrite> TypeSystem::devirtParamFileName[260];

// @ 0x10294f30 exact
AccessControlled<char, ValidateNoWorkerWrite> TypeSystem::typeDumpFileName[260];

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
