// build: /GS /Oi
// The names of functions compiled with /clr. Such a function has "$$" and a letter in its decorated name, where one of native code has
// nothing: ?f@@$$FYAXXZ. The letter says how the name of the native function is made from it.
extern "C" {
__declspec(dllimport) char *__cdecl strstr(const char *, const char *);
__declspec(dllimport) char *__cdecl strncpy(char *, const char *, unsigned);
__declspec(dllimport) int __cdecl strncmp(const char *, const char *, unsigned);
__declspec(dllimport) int __cdecl strcpy_s(char *, unsigned, const char *);
__declspec(dllimport) int __cdecl isdigit(int);
__declspec(dllimport) int __cdecl isxdigit(int);
char *__cdecl strcpy(char *, const char *);
unsigned __cdecl strlen(const char *);
void *__cdecl _alloca(unsigned);
}
#pragma intrinsic(strcpy, strlen, _alloca)

enum { MACHINE_IA64 = 0x200, MACHINE_ARM = 0x1c4, MACHINE_AMD64 = 0x8664 };

// Every second letter stands for a function that native code calls; `native` says which kind is asked for.
// @ 0x101b4cf4 exact
static bool __stdcall sub_101b4cf4(const char *name, bool native)
{
    bool result = false;
    const char *p = strstr(name, "@$$");
    if (!p)
        p = strstr(name, "Z@$");
    if (p) {
        p += 3;
    } else {
        int i;
        if (name[0] == '?' && name[1] == '?')
            i = 2;
        else if (name[0] == '.' && name[1] == '?' && name[2] == '?')
            i = 3;
        else
            return false;
        while (name[i] == '_')
            i++;
        i++;
        if (name[i] != '@')
            return false;
        if (name[i + 1] == '$')
            p = name + 2 + i;
    }
    bool more = true;
    while (more && p) {
        if (*p == 'P')
            p++;
        switch (*p) {
        case 'F': case 'H': case 'J': case 'L': case 'N':
            result = native;
            more = false;
            break;
        case 'G': case 'I': case 'K': case 'M': case 'O':
            result = !native;
            more = false;
            break;
        default:
            p = strstr(p, "@$$");
            if (p)
                p += 3;
        }
    }
    return result;
}

// Behind the name of an operator, "??_G@$F.." or ".??_G@$F..": the mark follows without a name.
static __forceinline bool OperatorMark(const char *s, const char **mark)
{
    int i;
    if (s[0] == '?' && s[1] == '?')
        i = 2;
    else if (s[0] == '.' && s[1] == '?' && s[2] == '?')
        i = 3;
    else
        return false;
    if (s[i] == '_')
        i++;
    i++;
    if (s[i] != '@')
        return false;
    if (s[i + 1] == '$')
        *mark = s + 2 + i;
    return true;
}

// @ 0x101b4740 open 91% regalloc: with `reg _file$1 edx; reg t967 cl` forced one byte is left, base and index of the read s[i + 1]
static bool __stdcall sub_101b4740(const char *name, char *out, unsigned machine)
{
    if (!name || !out)
        return false;
    bool ia64 = machine == MACHINE_IA64;            // its code symbols start with a dot
    bool amd64 = machine == MACHINE_AMD64;
    bool arm = machine == MACHINE_ARM;

    const char *p = strstr(name, "@$$");
    for (;;) {
        if (!p) {
            p = strstr(name, "@$");
            if (!p) {
                if (!OperatorMark(name, &p))
                    return false;
                break;
            }
            p--;
            if (*p != 'Z' && !isdigit((unsigned char)*p))
                return false;
        } else {
            p += 3;
            if (*p >= 'F' && *p <= 'P')
                break;
            p = strstr(p, "@$$");
        }
    }
    if (!p)
        return false;
    const char *s = name;
    bool pointer = false;
    if (*p == 'P')
        pointer = true;
    const char *mark = p - 2;                       // "$$F"
    if (pointer)
        p++;

    switch (*p) {
    case 'N': case 'O':                             // up to the @ in front of it
    {
        int length = p - s;
        if (length < 4)
            return false;
        int end = length - 4;
        strncpy(out, s, end);
        out[end] = 0;
        break;
    }
    case 'L': case 'M':                             // without the mark
        strncpy(out, s, mark - s);
        strcpy(out + (mark - s), p + 1);
        break;
    case 'J': case 'K': {                           // extern "C": then the size of the parameters, as a count of digits and the digits
        p++;
        char digits = *p - '0';
        const char *type;
        if (digits) {
            p++;
            type = p + digits;
        } else {
            type = p + 1;
        }
        bool noSize = false;
        char prefix;
        if (!ia64 && !amd64 && !arm) {
            prefix = 1;
            char first;
            switch (type[1]) {                      // the calling convention
            case 'A': case 'M':                     // __cdecl, __clrcall
                noSize = true;
                first = '_';
                break;
            case 'G':                               // __stdcall
                first = '_';
                break;
            case 'I': case 'O':                     // __fastcall
                first = '@';
                break;
            default:
                return false;
            }
            out[0] = first;
        } else {
            prefix = 0;
        }
        char *o = out + (prefix != 0);
        if (ia64 && *s == '.')
            s += 2;
        else
            s++;
        do
            *o++ = *s++;
        while (*s != '@');
        const char *file = strstr(s, "?A0x");    // in an unnamed namespace: the number of the file
        if (file) {
            *o++ = '@';
            *o++ = file[2];
            *o++ = file[3];
            file += 4;
            for (int i = 0; i < 8; i++) {          // eight more digits
                if (!isxdigit(*file)) {
                    out[0] = 0;
                    return false;
                }
                *o++ = *file++;
            }
        }
        if (!ia64 && !amd64 && !arm && !noSize) {
            *o++ = '@';
            if (digits) {
                do
                    *o++ = *p++;
                while (--digits > 0);
            } else {
                *o++ = '0';
            }
        }
        *o = 0;
        break;
    }
    case 'H': case 'I': {                           // where a program starts
        const char *start = ia64 && *s == '.' ? s + 2 : s + 1;
        if (!strncmp(start, "main", 4))
            strcpy(out, ia64 ? ".main" : amd64 || arm ? "main" : "_main");
        else if (!strncmp(start, "wmain", 5))
            strcpy(out, ia64 ? ".wmain" : amd64 || arm ? "wmain" : "_wmain");
        else if (!strncmp(start, "WinMain", 7))
            strcpy(out, ia64 ? ".WinMain" : amd64 || arm ? "WinMain" : "_WinMain@16");
        else if (!strncmp(start, "wWinMain", 8))
            strcpy(out, ia64 ? ".wWinMain" : amd64 || arm ? "wWinMain" : "_wWinMain@16");
        else if (!strncmp(start, "DllMain", 7))
            strcpy(out, ia64 ? ".DllMain" : amd64 || arm ? "DllMain" : "_DllMain@12");
        else
            return false;
        break;
    }
    case 'F': case 'G':                             // without the mark
        strncpy(out, s, mark - s);
        strcpy(out + (mark - s), p + 1);
        break;
    default:
        return false;
    }
    return true;
}

// Makes the native name; one that has two marks loses both.
// @ 0x101b46cd exact
bool __stdcall ConvertDName(const char *name, char *out, unsigned machine)
{
    int size = strlen(name) + 1;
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
