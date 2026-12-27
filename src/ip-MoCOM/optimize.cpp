#include "context.h"
struct tagFUNC;
struct tagSYMBOL {
    char field_0[0x5c];
    unsigned flags;
};

// @ 0x101367f0 exact
void enop_v()
{
}

namespace MoCOM {
void FixLineNumbers(tagFUNC *);

// @ 0x1017b6b0 forced frame align pad
void OptimizeFunction(tagFUNC *func)
{
    if (!tlsContext.funcSymbol || !(tlsContext.funcSymbol->flags & 0x8000000))
        FixLineNumbers(func);
}
}
