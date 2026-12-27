// build: ltcg /EHs-c- /O2
// The table of the objects behind the tokens of the metadata (TkHashAdd), and its start-up function.
#include "startup.h"
#include <new>

struct OBJTKHASH;

// The original calls the iterator that constructs the elements. Without this it is inlined here.
#pragma inline_depth(0)

// @ 0x10296a60 exact
AccessControlled<OBJTKHASH *, ValidateNoWorkerAccess> g_103fa408[41];

// The compiler has more arrays of objects, of other sizes. One of them has to be here, or the link sees that the
// constructor iterator is always given the same values and stops passing them.
struct ArrayElement {
    ArrayElement();
    char pad[12];
};

void *MakeArray(void *memory, unsigned n)
{
    return ::new (memory) ArrayElement[n];
}
