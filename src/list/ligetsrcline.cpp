// Reads one line of the source file for the listing; returns 1 when the line was already read.
#include "context.h"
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
struct LiSrc {
    int field_0;
    char *name;
    struct {
        char field_0[8];
        unsigned short *start;
    } *view;
    char field_c[9];
    bool missing;               // 0x15
};
#include "accessors.h"
CHECKED_READ(stream)
CHECKED_READ(tls_9894)
CHECKED_READ(tls_9890)
// @ 0x101ce8b0 exact
int LiGetSrcLine(char *text, unsigned long line)
{
    if (tlsContext.tls_9894->missing) {
        _snprintf_s(text, 2048, (unsigned)-1, "Injected code %S", tlsContext.tls_9894->name);
        return 0;
    }
    if (Read_stream(&tlsContext)) {
        if (!tlsContext.stream->base)
            ungetc(fgetc(tlsContext.stream), tlsContext.stream);
        if (*tlsContext.tls_9894->view->start != 0xffef && *((LiSrc *)Read_tls_9894(&tlsContext))->view->start != 0xfeff) {
            if (line <= ((unsigned long &)tlsContext.markLine)) {
                tlsContext.markLine = 0;
                tlsContext.markOffset = 0;
            }
            if (((unsigned long &)tlsContext.tls_9890) >= line) {
                fseek(tlsContext.stream, ((long &)tlsContext.markOffset), 0);
                ((unsigned long &)tlsContext.tls_9890) = ((unsigned long &)tlsContext.markLine);
            }
            while (((unsigned long &)tlsContext.tls_9890) != line) {
                if (!fgets(text, 2048, tlsContext.stream)) {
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
                    if (((unsigned long)Read_tls_9890(&tlsContext)) == line - 1)
                        return 1;
                    ((unsigned long &)tlsContext.tls_9890)--;
                }
                ((unsigned long &)tlsContext.tls_9890)++;
            }
            if (!((unsigned long &)tlsContext.markLine)) {
                ((long &)tlsContext.markOffset) = ftell(tlsContext.stream);
                ((unsigned long &)tlsContext.markLine) = line;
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
