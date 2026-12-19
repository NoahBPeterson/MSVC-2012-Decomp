// lvalue.obj: the table of the value-table entries starts over, from its own pool.

struct tagVALTABLEENTRY;

enum tagMEMPOOL { ValueTablePool = 0xd };        // the pool the entries come from
void __fastcall freemem(tagMEMPOOL pool);
char *getmem(unsigned pool, unsigned size);

extern __declspec(thread) unsigned tls_114dc;
// Throws the pool away and takes room for one more entry than was asked for last time.
// @ 0x101a0790 exact
void __fastcall VtInit(tagVALTABLEENTRY **table)
{
    freemem(ValueTablePool);
    *table = (tagVALTABLEENTRY *)getmem(ValueTablePool, (tls_114dc + 1) * 0xc);
}
