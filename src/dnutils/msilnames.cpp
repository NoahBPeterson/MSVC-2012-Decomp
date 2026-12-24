// build: /GS
// Tells the decorated names of managed functions from native ones, and finds the native name of a managed one.
#include <malloc.h>
#include <string.h>
#pragma intrinsic(strlen)

// Writes the native name for `name` to `out`; false when it has none.
bool __stdcall sub_101b4740(const char *name, char *out, unsigned machine);
bool __stdcall sub_101b4cf4(const char *name, bool msil);

// @ 0x101b46cd exact
bool __stdcall ConvertDName(const char *name, char *out, unsigned machine)
{
    unsigned size = strlen(name) + 1;
    char *copy = (char *)_alloca(size);
    strcpy_s(copy, size, name);
    while (sub_101b4740(copy, out, machine)) {
        if (!sub_101b4cf4(out, true))
            return true;
        strcpy_s(copy, size, out);
    }
    return false;
}

// @ 0x101b4ce3 exact
bool __stdcall IsMSILSymbol(const char *name)
{
    return sub_101b4cf4(name, true);
}

// Whether the calling convention in a decorated name is the managed one (`msil`) or the native one (not `msil`). The
// letter stands behind `@$$`, or behind the `$` of a template's name.
// @ 0x101b4cf4 forced 0,7,8,14,15,9,10,26,27,16,17,18,19,11,20,21,29,1,2,3,4,5,24,6,22,23,28,25,12,13; counts entry=1000 bi@49.0=0:0:0 fill; speed off
bool __stdcall sub_101b4cf4(const char *name, bool msil)
{
    bool result = false;
    const char *p = strstr(name, "@$$");
    if (!p)
        p = strstr(name, "Z@$");
    if (p)
        p += 3;
    else {
        int i;
        if (name[0] == '?' && name[1] == '?')
            i = 2;
        else if (name[0] == '.' && name[1] == '?' && name[2] == '?')
            i = 3;
        else
            return false;
        while (name[i] == '_')
            ++i;
        ++i;
        if (name[i] != '@')
            return false;
        if (name[i + 1] == '$')
            p = name + i + 2;
    }
    for (;;) {             // `while (p)` compiles to other code
        if (p) {
            if (*p == 'P')
                ++p;
            switch (*p) {
            default:
                p = strstr(p, "@$$");
                if (p) {
                    p += 3;
                    continue;
                }
                break;
            case 'F': case 'H': case 'J': case 'L': case 'N':
                result = msil;
                break;
            case 'G': case 'I': case 'K': case 'M': case 'O':
                result = !msil;
                break;
            }
        }
        break;
    }
    return result;
}
