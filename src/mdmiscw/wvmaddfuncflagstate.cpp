// Merges a saved set of the managed code flags of a function into the current ones.
#include "context.h"
struct tagWVMFUNCFLAGSSTATE {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
};
// @ 0x10095b20 forced 0,2,3,5,6,7,9,10,12,13,15,16,18,19,21,22,24,17,8,11,14,20,23/1,4
void WvmAddFuncFlagState(tagWVMFUNCFLAGSSTATE *state)
{
    tlsContext.managed = tlsContext.managed && state->field_0;
    tlsContext.tls_123f8 = tlsContext.tls_123f8 && state->field_4;
    tlsContext.tls_123fc = tlsContext.tls_123fc || state->field_8;
    tlsContext.tls_12404 = tlsContext.tls_12404 || state->field_c;
    tlsContext.tls_12408 = tlsContext.tls_12408 || state->field_10;
    tlsContext.hasExplicitAlignment = tlsContext.hasExplicitAlignment || state->field_14;
    tlsContext.tls_12414 = tlsContext.tls_12414 || state->field_18;
    tlsContext.tls_12418 |= state->field_1c;
    tlsContext.tls_12410 = tlsContext.tls_12410 || state->field_20;
}
