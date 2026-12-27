// The state that each thread has of its own: one structure, 8 bytes into the thread's block. The members, with their
// offsets in the block, are in context.h.
#include "context.h"

static_assert(sizeof(CContext) == 0x129b0, "what ResetContext and AllocateContext clear together");

__declspec(thread) CContext tlsContext;
