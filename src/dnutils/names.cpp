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

// @ 0x101b4740 forced headmerge L49#1 off
static bool __stdcall sub_101b4740(const char *name, char *native, unsigned machine)
{
    if (!name || !native)
        return false;

    bool isItanium = machine == MACHINE_IA64;               // its code symbols start with a dot
    bool isX64 = machine == MACHINE_AMD64;
    bool isArm = machine == MACHINE_ARM;

    const char *mark = strstr(name, "@$$");
    for (;;) {
        if (!mark) {
            mark = strstr(name, "@$");
            if (!mark)
                break;
            --mark;
            if (*mark != 'Z' && !isdigit((unsigned char)*mark))
                return false;
            continue;
        }
        mark += 3;
        if (*mark >= 'F' && *mark <= 'P')
            break;
        mark = strstr(mark, "@$$");
    }

    const char *in;                                 // both branches set it: a copy after the `if` stays in name's register
    if (!mark) {                                    // behind the name of an operator, "??_G@$F..": no name before the mark
        in = name;
        int length;
        if (in[0] == '?' && in[1] == '?')
            length = 2;
        else if (in[0] == '.' && in[1] == '?' && in[2] == '?')
            length = 3;
        else
            return false;
        if (in[length] == '_')
            length++;
        length++;
        if (in[length] != '@')
            return false;
        const char *next = in + 1;
        __assume(next != 0);                        // keeps `in + 1` the base of the address, as in the original
        if (next[length] != '$')
            return false;
        mark = in + 2 + length;
    } else {
        in = name;
    }
    if (!mark)
        return false;

    bool skipLetter = false;
    if (*mark == 'P')
        skipLetter++;
    const char *end = mark - 2;
    if (skipLetter)
        mark++;

    switch (*mark) {
    case 'N':
    case 'O': {                                     // up to the @ in front of it
        if (mark - in < 4)
            return false;
        int length = mark - in - 4;
        strncpy(native, in, length);
        native[length] = 0;
        break;
    }

    case 'L':
    case 'M': {                                     // without the mark
        int length = end - in;
        strncpy(native, in, length);
        strcpy(native + length, mark + 1);
        break;
    }

    case 'J':
    case 'K': {                                     // extern "C": then the size of the parameters, as a count of digits and the digits
        mark++;
        char digits = *mark - '0';
        const char *type;
        if (digits) {
            mark++;
            type = mark + digits;
        } else {
            type = mark + 1;
        }

        bool isCdecl = false;
        bool hasPrefix;
        if (!isItanium && !isX64 && !isArm) {
            hasPrefix = true;
            char prefix;
            switch (type[1]) {                      // the calling convention
            case 'A':                               // __cdecl
            case 'M':                               // __clrcall
                isCdecl = true;
                prefix = '_';
                break;
            case 'G':                               // __stdcall
                prefix = '_';
                break;
            case 'I':                               // __fastcall
            case 'O':
                prefix = '@';
                break;
            default:
                return false;
            }
            *native = prefix;
        } else {
            hasPrefix = false;
        }

        char *out = native + (hasPrefix ? 1 : 0);
        if (isItanium && *in == '.')
            in += 2;
        else
            in++;
        do {
            *out++ = *in++;
        } while (*in != '@');

        const char *space = strstr(in, "?A0x");     // in an unnamed namespace: ten characters name the file
        if (space) {
            *out++ = '@';
            space += 2;
            *out++ = *space++;
            *out++ = *space++;
            for (int i = 0; i < 8; i++) {
                if (!isxdigit(*space)) {
                    *native = 0;
                    return false;
                }
                *out++ = *space++;
            }
        }

        if (!isItanium && !isX64 && !isArm && !isCdecl) {
            *out++ = '@';
            if (digits) {
                do {
                    *out++ = *mark++;
                    digits--;
                } while (digits > 0);
            } else {
                *out++ = '0';
            }
        }
        *out = 0;
        break;
    }

    case 'H':
    case 'I': {                                     // where a program starts
        const char *plain = isItanium && *in == '.' ? in + 2 : in + 1;
        if (strncmp(plain, "main", 4) == 0)
            strcpy(native, isItanium ? ".main" : isX64 || isArm ? "main" : "_main");
        else if (strncmp(plain, "wmain", 5) == 0)
            strcpy(native, isItanium ? ".wmain" : isX64 || isArm ? "wmain" : "_wmain");
        else if (strncmp(plain, "WinMain", 7) == 0)
            strcpy(native, isItanium ? ".WinMain" : isX64 || isArm ? "WinMain" : "_WinMain@16");
        else if (strncmp(plain, "wWinMain", 8) == 0)
            strcpy(native, isItanium ? ".wWinMain" : isX64 || isArm ? "wWinMain" : "_wWinMain@16");
        else if (strncmp(plain, "DllMain", 7) == 0)
            strcpy(native, isItanium ? ".DllMain" : isX64 || isArm ? "DllMain" : "_DllMain@12");
        else
            return false;
        break;
    }

    case 'F':
    case 'G': {                                     // without the mark
        int length = end - in;
        strncpy(native, in, length);
        strcpy(native + length, mark + 1);
        break;
    }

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
