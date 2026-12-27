// Small range classifiers.
#include "fleet/list_s050.h"

// Is this a character that may appear in the listing?
// @ 0x101d1640 exact
int utcIsPrint(int c)
{
    if ((unsigned)(c - 0x61) <= 0x19) return 1;
    if ((unsigned)(c - 0x41) <= 0x19) return 1;
    if ((unsigned)(c - 0x30) <= 9) return 1;
    if ((unsigned)(c - 0x21) <= 0xe) return 1;
    if ((unsigned)(c - 0x3a) <= 6) return 1;
    if ((unsigned)(c - 0x5b) <= 5) return 1;
    if ((unsigned)(c - 0x7b) <= 3) return 1;
    return c == 0x20;
}

// MASM size suffix for a listing value, by the size of the type in bytes.
// @ 0x101d0890 exact
char *LiSizeToMasmSz(unsigned v, int size)
{
    switch (size) {
    case 1: return "BYTE";
    case 2: return "WORD";
    case 4: return "DWORD";
    case 8:
        if (v == 13) return "MMWORD";
        return "QWORD";
    case 16: return (unsigned)(v - 17) <= 2 ? "XMMWORD" : 0;
    case 32: return (unsigned)(v - 20) <= 2 ? "YMMWORD" : 0;
    }
    return 0;
}
