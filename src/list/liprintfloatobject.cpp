// Prints a run of equal floating-point values to the listing, with the decimal value as a comment.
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
int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
void LiStartComment();
// @ 0x101cf2a0 forced frame align pad
void LiPrintFloatObject(int type, char *data, long count)
{
    switch (type) {
    default:
        __assume(0);
    case 0x1008:
        LiSetColumn(8);
        tlsContext.column += LiPrint("DQ");
        LiSetColumn(16);
        if (count != 1)
            tlsContext.column += LiPrint("%ld DUP(", count);
        tlsContext.column += LiPrint("0%.8lx%.8lxr", ((long *)data)[1], ((long *)data)[0]);
        if (count != 1)
            tlsContext.column += LiPrint(")");
        LiSetColumn(48);
        LiStartComment();
        tlsContext.column += LiPrint(" %g", *(double *)data);
        break;
    case 0x1004:
        LiSetColumn(8);
        tlsContext.column += LiPrint("DD");
        LiSetColumn(16);
        if (count != 1)
            tlsContext.column += LiPrint("%ld DUP(", count);
        tlsContext.column += LiPrint("0%.8lxr", *(long *)data);
        if (count != 1)
            tlsContext.column += LiPrint(")");
        LiSetColumn(48);
        LiStartComment();
        tlsContext.column += LiPrint(" %g", *(float *)data);
        break;
    }
}
