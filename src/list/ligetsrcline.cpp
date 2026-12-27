// Reads one line of the source file for the listing; returns 1 when the line was already read.
typedef unsigned short wchar;
struct IOBUF {
    char *next;
    int count;
    char *base;
};
extern "C" {
__declspec(dllimport) int __cdecl strcpy_s(char *to, unsigned size, const char *from);
__declspec(dllimport) int __cdecl strcat_s(char *to, unsigned size, const char *from);
__declspec(dllimport) int __cdecl _snprintf_s(char *to, unsigned size, unsigned count, const char *format, ...);
__declspec(dllimport) int __cdecl _vsnwprintf_s(wchar *to, unsigned size, unsigned count, const wchar *format, char *args);
__declspec(dllimport) int __cdecl fprintf(IOBUF *file, const char *format, ...);
__declspec(dllimport) int __cdecl fgetc(IOBUF *file);
__declspec(dllimport) int __cdecl ungetc(int c, IOBUF *file);
__declspec(dllimport) char *__cdecl fgets(char *to, int size, IOBUF *file);
__declspec(dllimport) int __cdecl fseek(IOBUF *file, long offset, int origin);
__declspec(dllimport) long __cdecl ftell(IOBUF *file);
__declspec(dllimport) char *__cdecl strchr(const char *text, int c);
__declspec(dllimport) void __cdecl free(void *memory);
__declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned codepage, unsigned long flags, const wchar *from, int count, char *to, int size, const char *, int *);
unsigned __cdecl strlen(const char *text);
}
#pragma intrinsic(strlen)
struct SOURCE {
    int field_0;
    char *name;
    struct {
        char field_0[8];
        unsigned short *start;
    } *view;
    char field_c[9];
    bool missing;               // 0x15
};
struct THREAD {
    char field_0[0x9884];
    IOBUF *file;                // 0x9884
    long markOffset;            // 0x9888
    unsigned long markLine;     // 0x988c
    unsigned long line;         // 0x9890
    SOURCE *source;             // 0x9894
};
extern __declspec(thread) THREAD tls_0;
#include "accessors.h"
CHECKED_READ(file)
CHECKED_READ(source)
CHECKED_READ(line)
// @ 0x101ce8b0 exact
int LiGetSrcLine(char *text, unsigned long line)
{
    if (tls_0.source->missing) {
        _snprintf_s(text, 2048, (unsigned)-1, "Injected code %S", tls_0.source->name);
        return 0;
    }
    if (Read_file(&tls_0)) {
        if (!tls_0.file->base)
            ungetc(fgetc(tls_0.file), tls_0.file);
        if (*tls_0.source->view->start != 0xffef && *Read_source(&tls_0)->view->start != 0xfeff) {
            if (line <= tls_0.markLine) {
                tls_0.markLine = 0;
                tls_0.markOffset = 0;
            }
            if (tls_0.line >= line) {
                fseek(tls_0.file, tls_0.markOffset, 0);
                tls_0.line = tls_0.markLine;
            }
            while (tls_0.line != line) {
                if (!fgets(text, 2048, tls_0.file)) {
                    *text = 0;
                    return 0;
                }
                if (!strchr(text, '\n')) {
                    unsigned length = strlen(text);
                    if (length != 2047) {
                        text[length] = '\n';
                        text[length + 1] = 0;
                        return 0;
                    }
                    if (Read_line(&tls_0) == line - 1)
                        return 1;
                    tls_0.line--;
                }
                tls_0.line++;
            }
            if (!tls_0.markLine) {
                tls_0.markOffset = ftell(tls_0.file);
                tls_0.markLine = line;
            }
            char *end = strchr(text, '\r');
            if (end)
            {
                end[0] = '\n';
                end[1] = 0;
            }
            return 0;
        }
    }
    *text = 0;
    return 0;
}
