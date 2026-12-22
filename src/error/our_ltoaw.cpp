// build: /GS /Oi /Zc:wchar_t-
// Writes a number as wide text in the given base and gives its length.
__declspec(noreturn) void assert(const unsigned short *, int);
extern const char g_10003a08[];
// @ 0x101941a0 forced 0,1,7,8,9,10,12,13,14,16,11/2,3,6,4,15,5
int our_ltoaw(long number, unsigned short *out, int capacity, int radix)
{
    int count = 0;
    unsigned short digits[32];
    if (radix < 2 || radix > 16)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x35b);
    digits[0] = 0;
    unsigned short *end = digits + 1;
    unsigned long magnitude = number;
    if (number < 0 && radix == 10) {
        if (capacity <= 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x362);
        *out++ = '-';
        --capacity;
        magnitude = -magnitude;
        count = 1;
    }
    do {
        *end++ = g_10003a08[magnitude % radix];
        magnitude /= radix;
    } while (magnitude);
    if (capacity < end - digits)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x36f);
    while ((*out = *--end) != 0) {
        ++out;
        ++count;
    }
    return count;
}
