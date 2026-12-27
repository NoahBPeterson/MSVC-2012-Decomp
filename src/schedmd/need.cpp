// When to schedule.
#include "tuple.h"
#include "context.h"

// @ 0x101a4330 exact
int SchmdFuncNeedSchedule(tagFUNC *func, int)
{
    return tlsContext.profileMode != 1;
}
