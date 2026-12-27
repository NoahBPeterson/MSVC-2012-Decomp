// build: /GS
// Registers the name and checksum of every source file of the module, converted to UTF-8.
#include <malloc.h>
#include "context.h"
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned, unsigned long, const wchar_t *, int, char *, int, const char *, int *);
extern "C" void __fastcall DbgNewSourceFile(const char *, unsigned char, unsigned char, unsigned char *);
struct SourceFile {
    SourceFile *next;
    int field_4;
    const wchar_t *name;
    unsigned char *checksum;
};
#include "accessors.h"
CHECKED_READ(first)
struct Bucket { SourceFile *first; };
struct FileHash { Bucket buckets[127]; };
struct tagMOD { char field_0[0x2c]; FileHash hash; };
// @ 0x1018caf0 forced 0,1,5,2,6,3,4; frame align pad
extern "C" void __fastcall DbgEmitAllFileNames()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    for (int i = 0; i < 127; i++) {
        for (SourceFile *file = Read_first(&state->module->hash.buckets[i]); file; file = file->next) {
            int size = WideCharToMultiByte(0xfde9, 0, file->name, -1, 0, 0, 0, 0);
            char *name = (char *)_alloca(size);
            WideCharToMultiByte(0xfde9, 0, file->name, -1, name, size, 0, 0);
            unsigned char *checksum = file->checksum;
            DbgNewSourceFile(name, checksum[0], checksum[1], checksum + 2);
        }
    }
}
