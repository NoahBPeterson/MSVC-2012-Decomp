// build: ltcg
// The names of symbols for the listing file, in the console's code page when the source had them in UTF-8.
#include "context.h"
struct tagSYMBOL {
    int field_0;
    char *name;
};
struct tagMOD {
    char field_0[0x394];
    unsigned char utf16 : 6;
    unsigned char keepUtf8 : 1;
};
enum { LIST_NAME_SIZE = 0x1020, CP_ANSI = 0, CP_UTF_8 = 0xfde9 };

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned, unsigned long, const char *, int,
    unsigned short *, int);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned long, const unsigned short *, int,
    char *, int, const char *, int *);
// Each read goes through a pointer of its own that is asserted: c2 then reads the module again for its flags.
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
char *namestring2(tagSYMBOL *, unsigned char);

// The body of unicode/isutf8.cpp: list_segnamestring relies on its leaving edx alone.
__declspec(noinline) int UncStrIsUTF8(const char *s)
{
    if (s) {
        while (*s) {
            if ((unsigned char)*s >= 0x80)
                return 1;
            ++s;
        }
    }
    return 0;
}

// @ 0x101e0930 exact
char *list_namestring(tagSYMBOL *sym)
{
    namestring2(sym, 1);
    if ((!State()->module || !State()->module->keepUtf8) && UncStrIsUTF8(State()->managedName)) {
        MultiByteToWideChar(CP_UTF_8, 0, State()->managedName, -1, State()->wideName, LIST_NAME_SIZE);
        WideCharToMultiByte(CP_ANSI, 0, State()->wideName, -1, State()->managedName, LIST_NAME_SIZE, 0, 0);
    }
    return State()->managedName;
}

// @ 0x101e09c0 exact
char *list_segnamestring(tagSYMBOL *sym)
{
    char *name = sym->name;
    if ((!State()->module || !State()->module->keepUtf8) && UncStrIsUTF8(name)) {
        MultiByteToWideChar(CP_UTF_8, 0, name, -1, State()->wideName, LIST_NAME_SIZE);
        WideCharToMultiByte(CP_ANSI, 0, State()->wideName, -1, State()->managedName, LIST_NAME_SIZE, 0, 0);
        return State()->managedName;
    }
    return name;
}
