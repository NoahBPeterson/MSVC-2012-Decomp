// Merges a saved set of the managed code flags of a function into the current ones.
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
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_123f8;
extern __declspec(thread) int tls_123fc;
extern __declspec(thread) int tls_12404;
extern __declspec(thread) int tls_12408;
extern __declspec(thread) int tls_1240c;
extern __declspec(thread) int tls_12410;
extern __declspec(thread) int tls_12414;
extern __declspec(thread) int tls_12418;
// @ 0x10095b20 forced 0,2,3,5,6,7,9,10,12,13,15,16,18,19,21,22,24,17,8,11,14,20,23/1,4
void WvmAddFuncFlagState(tagWVMFUNCFLAGSSTATE *state)
{
    tls_123f4 = tls_123f4 && state->field_0;
    tls_123f8 = tls_123f8 && state->field_4;
    tls_123fc = tls_123fc || state->field_8;
    tls_12404 = tls_12404 || state->field_c;
    tls_12408 = tls_12408 || state->field_10;
    tls_1240c = tls_1240c || state->field_14;
    tls_12414 = tls_12414 || state->field_18;
    tls_12418 |= state->field_1c;
    tls_12410 = tls_12410 || state->field_20;
}
