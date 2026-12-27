// build: ltcg /O2 /EHs-c-
// The table of the file names, by their hash (LookupFilenameString), and its start-up function.
#include "startup.h"
#include <new>

struct FILENAMESTRINGITEM;

// The original calls the iterator that constructs the elements. Without this it is inlined here.
#pragma inline_depth(0)

// @ 0x10284a90 exact
AccessControlled<FILENAMESTRINGITEM *, ValidateNoWorkerAccess> g_103e8220[0x7ff];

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
