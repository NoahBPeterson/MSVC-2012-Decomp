// build: /Zc:wchar_t-
#include "coffemit.h"
#include "context.h"

// These two checks tail-jump to assert. CoffUpdateChecksum calls it instead.
void assert(const unsigned short *, int);

class DATABUF {
public:
    void Write(const char *, unsigned);
    void Write(const char *, unsigned, int, unsigned char);
};

// @ 0x100c4910 exact
void DATABUF::Write(const char *data, unsigned length)
{
    Write(data, length, 0, (unsigned char)tlsContext.makesChecksums);
}

// @ 0x1011d7f0 forced 0,2/1
void CoffStartChecksum()
{
    if (tlsContext.makesChecksums) {
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x777);
        __assume(0);
    }
    tlsContext.makesChecksums = 1;
}

// @ 0x1011b530 forced 0,2/1
void CoffStopChecksum()
{
    if (tlsContext.makesChecksums != 1) {
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x78c);
        __assume(0);
    }
    tlsContext.makesChecksums = 0;
}
