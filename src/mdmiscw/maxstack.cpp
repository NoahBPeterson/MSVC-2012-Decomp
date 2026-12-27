// build: /GS
// mdmiscw.obj: the deepest stack a managed function's evaluation needs.

#include <excpt.h>
#include "context.h"

__declspec(noreturn) void __cdecl fatal(int, ...);

class Tuple;

int WvmGetMaxStackLevelRecurse(Tuple *t, int level);

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tlsContext.tls_12850) &State_12850()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((decltype (tlsContext.tls_12850)&)state->tls_12850);
}

// The verdict goes through a variable, as in the original (0xc00000fd: STATUS_STACK_OVERFLOW).
static __forceinline int StackOverflow(unsigned long code)
{
    int overflow = code == 0xc00000fd;
    return overflow;
}

// The search calls itself for every operand: running out of stack is reported as an error of its own, any other
// exception is left alone. The second parameter is not read.
// @ 0x100efe60 forced 0,4/1,2,3; frame align pad
int WvmGetMaxStackLevel(Tuple *t, int, int start)
{
    State_12850() = start;
    __try {
        return WvmGetMaxStackLevelRecurse(t, 0);
    }
    __except (StackOverflow(GetExceptionCode()))
    {
        fatal(0x138);
    }
}
