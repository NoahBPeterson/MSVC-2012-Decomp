// The one-word global initialiser from gc.obj. Neither the function nor its global has a public name, so both carry
// their addresses. That the global is a tuple type is inferred from its value, which other objects give to theirs.
#include "startup.h"

// @ 0x10295410 exact
TupleType g_103f9980(TY_9, 0);
