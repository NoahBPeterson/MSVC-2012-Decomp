// build: /Ob1 /EHs-c-
#include <new>

class Tuple;
enum tagMEMPOOL { TuplePool = 8 };            // the pool that arrays of tuple pointers come from
char *getmem(unsigned, unsigned);

inline void *__cdecl operator new[](unsigned size, tagMEMPOOL pool)
{
    return getmem(pool, size);
}

// An array of `count` pointers to tuples, from the pool.
template<int Pool, class T> T *AllocateArray(unsigned count)
{
    return new ((tagMEMPOOL)Pool) T[count];
}
// @ 0x1016dab0 forced frame align pad
template Tuple **AllocateArray<8, Tuple *>(unsigned);
