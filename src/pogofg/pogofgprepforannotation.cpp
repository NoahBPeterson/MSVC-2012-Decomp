// Allocates the per-block count tables for annotating the flow graph and empties the region list.
char *getmem(unsigned, unsigned);
extern __declspec(thread) char tls_0[];
#define TLS(type, offset) (*(type *)(tls_0 + offset))
struct tagFUNC;
// @ 0x1020d6d0 forced frame align pad
void PogoFgPrepForAnnotation(tagFUNC *func, int flag)
{
    TLS(char *, 0x10868) = getmem(8, TLS(unsigned, 0xdc50) * 4);
    TLS(char *, 0x10874) = getmem(8, TLS(unsigned, 0xdc50) * 8);
    TLS(char *, 0x1086c) = getmem(8, TLS(unsigned, 0xdc50) * 4);
    TLS(char *, 0x10878) = getmem(8, TLS(unsigned, 0xdc50) * 8);
    TLS(char *, 0x10870) = getmem(8, TLS(unsigned, 0xdc50) * 4);
    TLS(void *, 0x10880) = 0;
}
