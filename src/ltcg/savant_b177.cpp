// ltcg.obj: LtcgDirective - write one LTCG directive ("/EXPORT:name", ...) and its parts.
// build: ltcg

#include <string.h>
#pragma intrinsic(strlen)

      // mbyte tracing enabled

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f8c;
extern AccessControlled<int, ValidateNoWorkerWrite> DirectivesAreUTF8;

void __fastcall LtcgWriteMbyte(const char *, int);
int __fastcall UncStrIsUTF8(const char *);
bool __stdcall IsMSILSymbol(const char *);

// The body is here because the one-file LTCG link needs it to propagate the constants of the call in
// LtcgDirective into it (pos = 0, count = 3); with it the call passes only the string.
extern AccessControlled<char *, ValidateNoWorkerWrite> g_103e7f88;
__declspec(noinline) void __fastcall LtcgPatchMbyte(const char *str, int pos, int count)
{
    if (g_103e7f8c.value) {
        if (count) {
            do {
                g_103e7f88.value[pos] = *str;
                ++pos;
                ++str;
            } while (--count);
        }
    }
}

// @ 0x101006b0 forced 0,1,2,3,5,6,7,8,9,10,11,13,17,18,19,20,24,25,14,15,16,21,22,23,4/12
void __fastcall LtcgDirective(const char *a, char *b, const char *c, int d)
{
    if (memcmp(a, "/EXPORT:", 9) == 0 && IsMSILSymbol(b))
        return;
    if (memcmp(a, "/EXPORT:", 9) == 0 && strstr(b, "__t2m@") == b)
        b += 6;
    LtcgWriteMbyte(a, strlen(a));
    if (g_103e7f8c.value && !DirectivesAreUTF8.value) {
        if (UncStrIsUTF8(a) || UncStrIsUTF8(b) || UncStrIsUTF8(c)) {
            char bom[3] = {'\xef', '\xbb', '\xbf'};
            DirectivesAreUTF8.value = 1;
            LtcgPatchMbyte(bom, 0, 3);
        }
    }
    if (d) {
        LtcgWriteMbyte("\"", 1);
        LtcgWriteMbyte(b, strlen(b));
        LtcgWriteMbyte("\"", 1);
    } else {
        LtcgWriteMbyte(b, strlen(b));
    }
    if (c)
        LtcgWriteMbyte(c, strlen(c));
    LtcgWriteMbyte(" ", 1);
}
