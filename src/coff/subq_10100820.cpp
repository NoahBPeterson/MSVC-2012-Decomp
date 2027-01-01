// @ 0x10100820 forced 0,1,2,3,4,6,7,8,9,10,11,13,14,15,16,20,24,25,21,22,23,17,18,19,5/12; spill k1
// build: ltcg
#include "fesymbol.h"

extern "C" int __cdecl memcmp(const void *, const void *, unsigned);
extern "C" __declspec(dllimport) char * __cdecl strstr(const char *, const char *);
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

#pragma pack(push, 1)
#pragma pack(pop)

extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Drectve;
extern AccessControlled<int, ValidateNoWorkerWrite> DirectivesAreUTF8;
extern AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;

bool __stdcall IsMSILSymbol(const char *);
int UncStrIsUTF8(const char *);
void __fastcall coff_setsection(tagSYMBOL *);
void __fastcall IfilePutNbytes(const char *, unsigned, int);

extern int g_patch_sink;

// Stand-in for the callee in coffemit.obj, so LTCG sees the arguments it ignores.
__declspec(noinline) inline void __fastcall IfilePatchNbytes(char *data, unsigned a, unsigned b)
{
    g_patch_sink += (unsigned char)data[0] + ((unsigned char)data[1] << 8) + ((unsigned char)data[2] << 16);
}

__declspec(noinline) inline void __fastcall SectionPatchNbytes(char *data, unsigned a, unsigned b)
{
    IfilePatchNbytes(data, 3, b);
}

static __forceinline void CoffWriteChar(char c)
{
    IfilePutNbytes(&c, 1, 0);
}

void __fastcall coff_directive(const char *prefix, const char *name, const char *extra, int quote)
{
    int n;

    if ((memcmp(prefix, "/EXPORT:", 9) == 0 && IsMSILSymbol(name)) || Fcvtcil.value)
        return;
    if (memcmp(prefix, "/EXPORT:", 9) == 0 && strstr(name, "__t2m@") == name)
        name += 6;
    coff_setsection(Drectve.value);
    n = strlen(prefix);
    IfilePutNbytes(prefix, n, 0);
    Drectve.value->section_size += n;
    if (!DirectivesAreUTF8.value) {
        if (UncStrIsUTF8(prefix) || UncStrIsUTF8(name) || UncStrIsUTF8(extra)) {
            unsigned char bom[3] = { 0xef, 0xbb, 0xbf };
            DirectivesAreUTF8.value = 1;
            SectionPatchNbytes((char *)bom, 0, 3);
        }
    }
    if (quote == 0) {
        n = strlen(name);
        IfilePutNbytes(name, n, 0);
    } else {
        CoffWriteChar('"');
        n = strlen(name);
        IfilePutNbytes(name, n, 0);
        CoffWriteChar('"');
        n += 2;
    }
    Drectve.value->section_size += n;
    if (extra) {
        n = strlen(extra);
        IfilePutNbytes(extra, n, 0);
        Drectve.value->section_size += n;
    }
    CoffWriteChar(' ');
    Drectve.value->section_size += 1;
}
