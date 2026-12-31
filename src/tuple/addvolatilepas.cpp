#include "tuple.h"
#include "context.h"

// Add the volatile pseudo-statement in front of t: everywhere asks for the general one (4).
// @ 0x101a2530 forced 0,2,3,1
void __fastcall Tuple::AddVolatilePAS(Tuple *t, int everywhere, Tuple *(__fastcall *make)(Tuple *, unsigned))
{
    unsigned pas = everywhere ? 4 : tlsContext.volatileSet;
    Tuple *tmp = make(t, pas);
    tmp->operandFlags |= 0x100;
}
