// build: ltcg /EHs-c- /O2
// The initialiser of coffemit.obj's table of 1024 maxima.
#include <new>

template <class T> class InterlockedMax {
public:
    InterlockedMax();
    volatile T value;
};

struct RelocNode;
extern RelocNode *g_103e5fa0[1024];

// @ 0x102560d0 forced inline ??_H@YGXPAXIHP6EPAX0@Z@Z no
void sub_102560d0()
{
    ::new ((void *)((RelocNode *)g_103e5fa0)) InterlockedMax<unsigned long>[1024];
}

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
