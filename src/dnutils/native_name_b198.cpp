#include <ctype.h>
#include <string.h>

#pragma intrinsic(strcpy)

// Turns the decorated name of a managed function (`name@@$$F...`) into the name of its native twin for `machine`:
// 0x200 is Itanium, 0x8664 x64, 0x1c4 ARM, anything else x86. The letter after `$$` says how the name was made.
// @ 0x101b4740 forced headmerge L49#1 off
bool __stdcall sub_101b4740(const char *name, char *native, int machine)
{
    if (!name || !native)
        return false;

    bool isItanium = machine == 0x200;
    bool isX64 = machine == 0x8664;
    bool isArm = machine == 0x1c4;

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
    if (!mark) {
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
    case 'O': {
        if (mark - in < 4)
            return false;
        int length = mark - in - 4;
        strncpy(native, in, length);
        native[length] = 0;
        break;
    }

    case 'L':
    case 'M': {
        int length = end - in;
        strncpy(native, in, length);
        strcpy(native + length, mark + 1);
        break;
    }

    case 'J':
    case 'K': {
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
            switch (type[1]) {
            case 'A':
            case 'M':
                isCdecl = true;
                prefix = '_';
                break;
            case 'G':
                prefix = '_';
                break;
            case 'I':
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

        const char *space = strstr(in, "?A0x");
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
    case 'I': {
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
    case 'G': {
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
