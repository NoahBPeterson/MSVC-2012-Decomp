// Allocating a lister buffer from a pool (list.obj).
#include "fleet/list_s050.h"

// A buffer of T from pool Pool, constructed in place; 0 when the pool is empty.
// Arg is a forwarding reference because the public name carries the reference among the template arguments
// (tagSYMBOL * &): an ordinary `Arg &` would name tagSYMBOL * there.
template <int Pool, class T, class Arg>
T *__fastcall Allocate(Arg &&arg)
{
    T *p = (T *)getmem(Pool, sizeof(T));
    return p ? new (p) T(arg) : 0;
}

// @ 0x101cd9f0 exact
template LISTER_BUFFER *__fastcall Allocate<4, LISTER_BUFFER, tagSYMBOL *&>(tagSYMBOL *&);
