// build: ltcg /O2 /EHs-c-
// The global initialiser that constructs the hash table of file names (g_103e8220, 0x7ff buckets; see
// filenamestring.cpp). The link folded the bucket's own constructor with the one of InterlockedMax<unsigned long>,
// which also only clears one word, so that is the name the original carries.
#include <new>
template <class T> class InterlockedMax {
public:
    InterlockedMax();
    volatile T value;
};
struct ArrayElement {
    ArrayElement();
    char pad[8];
};
struct FILENAMESTRINGITEM;
extern FILENAMESTRINGITEM *g_103e8220[0x7ff];

// @ 0x10284a90 forced inline ??_H@YGXPAXIHP6EPAX0@Z@Z no
void sub_10284a90()
{
    ::new ((void *)((FILENAMESTRINGITEM *)g_103e8220)) InterlockedMax<unsigned long>[0x7ff];
}

// Another user of the vector constructor, with other arguments. Without one the link sees that this file always passes
// the same four and drops them from the call.
ArrayElement *MakeArray(void *memory, unsigned count)
{
    return ::new (memory) ArrayElement[count];
}
