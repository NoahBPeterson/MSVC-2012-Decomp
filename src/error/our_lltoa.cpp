// build: ltcg /GS /Oi /Zc:wchar_t-
// Writes a 64-bit number as decimal text and gives its length.
#include "context.h"
__declspec(noreturn) void assert(const unsigned short *, int);
extern const char g_10003a18[];

// @ 0x101eda00 exact
__declspec(noinline) int our_lltoa(__int64 number, char *out, int capacity, int)
{
    int count = 0;
    char digits[32];
    digits[0] = 0;
    char *end = digits + 1;
    unsigned __int64 magnitude = number;
    if (number < 0) {
        *out++ = '-';
        magnitude = -number;
        count = 1;
    }
    do {
        *end++ = g_10003a18[magnitude % 10];
        magnitude /= 10;
    } while (magnitude);
    if (capacity < end - digits)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x38d);
    while ((*out = *--end) != 0) {
        ++out;
        ++count;
    }
    return count;
}

// The only call in the compiler is SymName's (0x101e6830) for a constant; the whole-program link puts its buffer size
// and base into our_lltoa. This is that part of SymName.
const char *ConstantName(__int64 value)
{
    our_lltoa(value, tlsContext.tls_98a8, sizeof tlsContext.tls_98a8, 10);
    return tlsContext.tls_98a8;
}
