// Calling a function through its checking wrapper (bgi.obj).
#include "func.h"
#include "tuple.h"
#include "context.h"
struct tagSYMBOL;



const char *_GetWrapperName(char *name, const char *prefix);
tagSYMBOL *GetWrapper(const char *name);

// Replace the callee of `call` by the wrapper of the function `name`, with the call's line current for the messages.
// @ 0x101c9780 exact
void WrapFunctionCall(tagFUNC *func, Tuple *call, Tuple *callee, char *name)
{
    ((unsigned &)tlsContext.line) = call->line;
    if (call->line)
        ((unsigned &)tlsContext.sourceLine) = call->line + func->firstLine_u;
    Tuple::ReplaceSrc(call, callee, Tuple::MakeCodeAddr(0x505, GetWrapper(_GetWrapperName(name, "_guard_"))));
}
