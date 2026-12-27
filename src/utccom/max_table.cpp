// build: ltcg /EHs-c- /O2
// The initialiser of utccom.obj's table of 41 maxima.
#include <new>

template <class T> class InterlockedMax {
public:
    InterlockedMax();
    volatile T value;
};

struct TokenEntry;
extern TokenEntry *g_103fa408[41];

// @ 0x10296a60 forced inline ??_H@YGXPAXIHP6EPAX0@Z@Z no
void sub_10296a60()
{
    ::new ((void *)((TokenEntry *)g_103fa408)) InterlockedMax<unsigned long>[41];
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
