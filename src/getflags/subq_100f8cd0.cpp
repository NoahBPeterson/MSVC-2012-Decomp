// build: /Oi
// Splits the wide command line into Argv entries: spaces split, double quotes group and are removed, \" is a literal
// quote.
typedef unsigned short WChar;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };


extern AccessControlled<int, ValidateNoWorkerWrite> Argc;
extern const WChar g_1003a688[];        // the name of this source file

__declspec(noreturn) void __fastcall assert(const WChar *file, int line);
char *__fastcall getmem(unsigned, unsigned);
extern "C" unsigned __cdecl wcslen(const WChar *);
extern "C" __declspec(dllimport) int __cdecl wcscpy_s(WChar *, unsigned, const WChar *);
WChar **__fastcall copyover();

// @ 0x100f8cd0 forced 0,25/1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,24,23
void __fastcall unconcat(WChar *p)
{
    int inq = 0;

    if (p == 0)
        return;
    WChar **out = copyover();
    while (*p) {
        while (*p == ' ')
            p++;
        if (*p == 0)
            break;
        WChar *w = p;
        WChar *arg = p;
        if (Argc.value >= 0x32) {
            assert(g_1003a688, 0x19d);
        }
        Argc.value++;
        while (*p) {
            if (*p == ' ' && !inq)
                break;
            if (*p == '"') {
                if (p[-1] == '\\')
                    w[-1] = '"';
                else
                    inq = !inq;
            } else {
                *w++ = *p;
            }
            p++;
        }
        if (*p)
            p++;
        *w = 0;
        unsigned n = wcslen(arg) + 1;
        *out = (WChar *)getmem(4, n * 2);
        wcscpy_s(*out, n, arg);
        out++;
    }
    *out = 0;
}
