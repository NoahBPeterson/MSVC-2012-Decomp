// build: ltcg /Oi /GS /Zc:wchar_t-
// The formatter behind the compiler's messages (error.obj).
#include <stdarg.h>
#include <malloc.h>
#include <string.h>

extern "C" {
void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
__declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int, unsigned long, const char *, int, unsigned short *, int);
__declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned int, const unsigned short *);
size_t __cdecl wcslen(const unsigned short *);
}
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
int __fastcall our_ltoaw(long number, unsigned short *out, int capacity, int radix);

static const unsigned short k_error_c[] = L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c";

// Ends the text at the last place that fits and stops the compiler.
#define CHECK_ROOM(room, line) \
    if (!(room)) { \
        *buf = 0; \
        assert(k_error_c, line); \
    }

// @ 0x10194010 forced 0,1,2,3,4,5,45,46,47,53,55,6,7,8,9,10,16,26,29,13,30,37,38,39,40,41,42,43,44,11,12,17,18/14,15,19,20,21,22,23,24,25,27,28,31,32,33,34,35,36,50,54,49,51,52,48; speed off
void __cdecl do_format(unsigned short *buf, int capacity, const unsigned short *format, int narrow, va_list args)
{
    unsigned short *end = buf + capacity;
    int isLong = 0;
    int first = 1;                               // only the first argument can be a narrow string
    for (; *format; isLong = 0) {
        if (*format != L'%') {
            CHECK_ROOM(buf + 1 < end, 0x2fc);
            *buf++ = *format++;
            continue;
        }
        for (;;) {
            switch (format[1]) {
            case L'l':
                isLong = 1;
                ++format;
                continue;
            case L'w':
            case L'F':
                ++format;
                continue;
            case L'$': {
                int kind = format[2];
                ++format;
                if (kind == L'p' && format[2] == L'D') {
                    ++format;
                } else {
                    // Without the barrier c2 sends a 'p' that has no 'D' past the three tests.
                    _ReadWriteBarrier();
                    if (kind != L'M' && kind != L'*' && kind != L'S')
                        break;
                }
            }
            // fall through
            case L's': {
                const unsigned short *text;
                if (narrow && first) {
                    const char *source = va_arg(args, const char *);
                    unsigned short *wide = (unsigned short *)_alloca((strlen(source) + 1) * sizeof(unsigned short));
                    MultiByteToWideChar(0xfde9, 0, source, -1, wide, strlen(source) + 1);
                    text = wide;
                } else {
                    text = va_arg(args, const unsigned short *);
                }
                if (text && *text) {
                    unsigned short *next = buf + wcslen(text);
                    CHECK_ROOM(next < end, 0x2d4);
                    wcscpy_s(buf, end - buf, text);
                    buf = next;
                }
                format += 2;
                first = 0;
                break;
            }
            case L'c': {
                unsigned short c = va_arg(args, unsigned short);
                CHECK_ROOM(buf + 1 < end, 0x2ef);
                *buf++ = c;
                format += 2;
                first = 0;
                break;
            }
            case L'd':
            case L'x': {
                // The two calls stay apart in the source: c2 joins them again but keeps the test of isLong.
                int radix = format[1] == L'd' ? 10 : 16;
                if (isLong)
                    buf += our_ltoaw(va_arg(args, long), buf, end - buf, radix);
                else
                    buf += our_ltoaw(va_arg(args, int), buf, end - buf, radix);
                format += 2;
                first = 0;
                break;
            }
            default:
                CHECK_ROOM(buf + 1 < end, 0x2f8);
                *buf++ = *format++;
                break;
            }
            break;
        }
    }
    CHECK_ROOM(buf + 1 < end, 0x301);
    *buf = 0;
}

void __cdecl format_wide(unsigned short *buffer, int capacity, const unsigned short *pattern, ...)
{
    va_list args;
    va_start(args, pattern);
    do_format(buffer, capacity, pattern, 0, args);
    va_end(args);
}

void __cdecl format_narrow(unsigned short *buffer, int capacity, const unsigned short *pattern, ...)
{
    va_list args;
    va_start(args, pattern);
    do_format(buffer, capacity, pattern, 1, args);
    va_end(args);
}
