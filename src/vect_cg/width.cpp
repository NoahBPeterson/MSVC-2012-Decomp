// The width of a memory operation once the vectorizer has changed the type it is done for.
#include "tuple.h"

// The value's width for the new type when the sizes of the two types differ: x is scaled from the tuple's
// size to the new one. x itself when they are the same. (The tuple's type word is read as its low word, as
// the original does.)
// @ 0x101752d0 forced 0,2,3,1
int __fastcall VECT_CgGetMemoryOperationWidth(Tuple *t, TupleType type, int x)
{
    unsigned short from = (unsigned short)t->type.bits;
    int to = type.bits;
    if ((from ^ to) & 0xfff)
        return (from & 0xfff) * x / (to & 0xfff);
    return x;
}
