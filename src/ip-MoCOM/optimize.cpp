#include "fesymbol.h"
#include "context.h"
struct tagFUNC;

// @ 0x101367f0 exact
void enop_v()
{
}

namespace MoCOM {
void FixLineNumbers(tagFUNC *);

// @ 0x1017b6b0 forced frame align pad
void OptimizeFunction(tagFUNC *func)
{
    if (!tlsContext.funcSymbol || !(tlsContext.funcSymbol->flags_5c & 0x8000000))
        FixLineNumbers(func);
}
}
