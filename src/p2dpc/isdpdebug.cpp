// Returns whether DPC debug code generation is active.
#include "context.h"
int __fastcall IsDPDebugInfoGenerationEnabled();

// @ 0x100a3f90 forced 0,3/1,2; speed off
int __fastcall IsDPDebugCodegen()
{
    return !tlsContext.optimizing && IsDPDebugInfoGenerationEnabled();
}
