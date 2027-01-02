// Maps a part of a file for reading and gives the size of that part; frees older maps when memory is short.
#include "accesscontrolled.h"
extern AccessControlled<int, ValidateNoWorkerWrite> g_fLowMemForFileMapping;
extern AccessControlled<int, ValidateNoWorkerWrite> g_fRetryOnFileMapFailure;
extern AccessControlled<int (*)(), ValidateNoWorkerWrite> pfn_FreeOneMappedFile;
extern "C" {
__declspec(dllimport) int __stdcall CloseHandle(void *);
__declspec(dllimport) void *__stdcall CreateFileW(const unsigned short *, unsigned long, unsigned long, void *, unsigned long, unsigned long, void *);
__declspec(dllimport) unsigned long __stdcall GetFileSize(void *, unsigned long *);
__declspec(dllimport) unsigned long __stdcall GetLastError();
__declspec(dllimport) void *__stdcall CreateFileMappingW(void *, void *, unsigned long, unsigned long, unsigned long, const unsigned short *);
__declspec(dllimport) void *__stdcall MapViewOfFile(void *, unsigned long, unsigned long, unsigned long, unsigned long);
}
__declspec(noreturn) void ilmap_error(unsigned short *, unsigned);
// @ 0x100fbb50 forced 0,3,5,6,8,9,10,11,13,14,20,25,12,7,15/4,1,2,16,17,18,19,21,22,23,24
char *FMapFile(unsigned short *path, unsigned *sizeOut, unsigned offset, unsigned length)
{
    void *file = CreateFileW(path, 0x80000000, 1, 0, 3, 0, 0);
    if (file == (void *)-1)
        ilmap_error(path, GetLastError());
    unsigned long high;
    unsigned size = GetFileSize(file, &high);
    if (size == 0xffffffff) {
        CloseHandle(file);
        ilmap_error(path, GetLastError());
    }
    if (offset + length < size && length)
        size = length;
    else
        size -= offset;
    if (sizeOut)
        *sizeOut = size;
    if (!size) {
        CloseHandle(file);
        return (char *)1;
    }
    void *mapping = CreateFileMappingW(file, 0, 2, 0, 0, 0);
    if (!mapping) {
        CloseHandle(file);
        ilmap_error(path, GetLastError());
    }
    char *view = (char *)MapViewOfFile(mapping, 4, 0, offset, size);
    while (!view && pfn_FreeOneMappedFile.value && pfn_FreeOneMappedFile.value())
        view = (char *)MapViewOfFile(mapping, 4, 0, offset, size);
    CloseHandle(file);
    CloseHandle(mapping);
    if (!view) {
        unsigned long error = GetLastError();
        if (!g_fRetryOnFileMapFailure.value || (error != 8 && error != 14))
            ilmap_error(path, error);
        g_fLowMemForFileMapping.value = 1;
        return 0;
    }
    return view;
}
