// build: /GS /Oi /Zc:wchar_t-
// Writes a wide string to a file, converted to the console's code page, and gives its length.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
extern "C" __declspec(dllimport) unsigned __stdcall GetConsoleOutputCP();
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned, unsigned long, const unsigned short *, int, char *, int, const char *, int *);
int IsConsole(FILE *);
int UncMaxStrLenInCodepage(const unsigned short *, int);
void *p2malloc(unsigned);
void __cdecl StartSyncDiagnostic();
void __cdecl FinishSyncDiagnostic();
// @ 0x101942e0 forced 0,5,7,9,10,11,12,6,8/1,2,3,4; frame align pad
int OutputToFile(FILE *file, const unsigned short *text)
{
    if (IsConsole(file)) {
        StartSyncDiagnostic();
        __try {
            return _cputws(text);
        } __finally {
            FinishSyncDiagnostic();
        }
    }
    char buffer[256];
    char *converted = buffer;
    unsigned page = GetConsoleOutputCP();
    int size = UncMaxStrLenInCodepage(text, page);
    if (size > 256)
        converted = (char *)p2malloc(size);
    WideCharToMultiByte(page, 0, text, -1, converted, size, 0, 0);
    fputs(converted, file);
    fflush(file);
    if (size > 256)
        free(converted);
    return wcslen(text);
}
