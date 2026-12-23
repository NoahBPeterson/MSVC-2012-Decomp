// Lowering: patch the allocation tuples of a function.
#include "fleet/lower_main.h"

extern __declspec(thread) char *tls_113f4;

struct PatchFuncBody { char pad[0x1c]; Tuple *first; };
struct PatchFunc {
    char pad0[8];
    struct { PatchFuncBody *body; } *field_8;
    char pad1[0x98];
    int field_a4;
};
