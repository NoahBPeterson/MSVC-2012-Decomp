// Generating a call to an internal (thunk) symbol.
#include "tuple.h"
#include <stddef.h>

struct tagSYMBOL;

// This file declares its own Tuple layout with the two makers it calls.

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoNoMDSThunks;

// @ 0x10204210 exact
tagSYMBOL *__fastcall PogoGenInternalCall(Tuple *t, tagSYMBOL *sym)
{
    Tuple *src = t->src;
    tagSYMBOL *result;
    if (PogoNoMDSThunks.value == 0)
        result = *(tagSYMBOL **)((char *)sym + 0xaa);
    else {
        *(unsigned char *)((char *)t + 0x41) |= 2;
        result = sym;
    }
    if (src->kind == 4)
        src->feSym = result;
    else
        Tuple::ReplaceSrc(t, src, Tuple::MakeCodeAddr(0x505, result));
    return result;
}
