// The table the factoring pass hashes its facts into.
extern __declspec(thread) int tls_dc00[16];       // the 16 buckets of the thread's fact hash

// Empty the fact hash.
// @ 0x1018f600 exact
void FactHashInit()
{
    for (int i = 0; i < 16; i++)
        tls_dc00[i] = 0;
}
