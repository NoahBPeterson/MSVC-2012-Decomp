// build: /GS
#include <malloc.h>
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(
    unsigned, unsigned, const wchar_t *, int, char *, int, const char *, const char *);
extern "C" unsigned long DbgNewSourceFile(const char *, unsigned char, unsigned char, unsigned char *);
struct SourceFile {
    SourceFile *next;
    int field_4;
    const wchar_t *path;
    unsigned char *checksum;
};
struct tagMOD {
    char field_0[0x2c];
    SourceFile *files[127];
};
struct FileState {
    char field_0[0x848];
    tagMOD *module;
};
extern __declspec(thread) char tls_0[];

// @ 0x1018caf0 open 88% regalloc: frame align pad and layout 0,1,5,6,2,3,4 leave one byte at +38: the file bucket load uses ebx as base and eax as index instead of the reverse.
extern "C" void DbgEmitAllFileNames()
{
    FileState *state = (FileState *)(tls_0 + 8);
    for (int i = 0; i < 127; ++i) {
        for (SourceFile *file = state->module->files[i]; file; file = file->next) {
            int size = WideCharToMultiByte(65001, 0, file->path, -1, 0, 0, 0, 0);
            char *path = (char *)_alloca(size);
            WideCharToMultiByte(65001, 0, file->path, -1, path, size, 0, 0);
            unsigned char *checksum = file->checksum;
            DbgNewSourceFile(path, checksum[0], checksum[1], checksum + 2);
        }
    }
}
