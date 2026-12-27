// build: /Zc:wchar_t-
// The name of the storage directive that goes with a symbol's storage class.
#include "fleet/mdlistw_s058.h"

// @ 0x101f47d0 exact
char *__fastcall WvmMdGetSymStorageSz(int storage)
{
    switch (storage) {
    case 8: return ".double";
    case 4: return ".word";
    case 2: return ".short";
    case 1: return ".byte";
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdlistw.c", 0x3a2);
    }
}
