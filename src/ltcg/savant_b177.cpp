// ltcg.obj: LtcgDirective - write one LTCG directive ("/EXPORT:name", ...) and its parts.
// build: ltcg

#include <string.h>
#pragma intrinsic(strlen)

extern char g_100163d8[];   // "/EXPORT:"
extern char g_10016380[];   // "__t2m@"
extern char g_100176cc[];   // " "
extern char g_1001775c[];   // "\""
extern int g_103e7f8c;      // mbyte tracing enabled

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> DirectivesAreUTF8;

void __fastcall LtcgWriteMbyte(const char *, int);
int __fastcall UncStrIsUTF8(const char *);
bool __stdcall IsMSILSymbol(const char *);

// The body is here because the one-file LTCG link needs it to propagate the constants of the call in
// LtcgDirective into it (pos = 0, count = 3); with it the call passes only the string.
extern char *g_103e7f88;
__declspec(noinline) void __fastcall LtcgPatchMbyte(const char *str, int pos, int count)
{
    if (g_103e7f8c) {
        if (count) {
            do {
                g_103e7f88[pos] = *str;
                ++pos;
                ++str;
            } while (--count);
        }
    }
}

// @ 0x101006b0 forced 0,1,2,3,5,6,7,8,9,10,11,13,17,18,19,20,24,25,14,15,16,21,22,23,4/12
void __fastcall LtcgDirective(const char *a, char *b, const char *c, int d)
{
    if (memcmp(a, g_100163d8, 9) == 0 && IsMSILSymbol(b))
        return;
    if (memcmp(a, g_100163d8, 9) == 0 && strstr(b, g_10016380) == b)
        b += 6;
    LtcgWriteMbyte(a, strlen(a));
    if (g_103e7f8c && !DirectivesAreUTF8.value) {
        if (UncStrIsUTF8(a) || UncStrIsUTF8(b) || UncStrIsUTF8(c)) {
            char bom[3] = {'\xef', '\xbb', '\xbf'};
            DirectivesAreUTF8.value = 1;
            LtcgPatchMbyte(bom, 0, 3);
        }
    }
    if (d) {
        LtcgWriteMbyte(g_1001775c, 1);
        LtcgWriteMbyte(b, strlen(b));
        LtcgWriteMbyte(g_1001775c, 1);
    } else {
        LtcgWriteMbyte(b, strlen(b));
    }
    if (c)
        LtcgWriteMbyte(c, strlen(c));
    LtcgWriteMbyte(g_100176cc, 1);
}
