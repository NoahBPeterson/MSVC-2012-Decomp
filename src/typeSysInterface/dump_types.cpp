// Dumping the type table to a file (typeSysInterface.obj).
#define WIN32_LEAN_AND_MEAN
#include <stdio.h>
#include "accesscontrolled.h"

struct _iobuf;

extern "C" __declspec(dllimport) struct _iobuf *__cdecl _fsopen(const char *, const char *, int);
extern "C" __declspec(dllimport) int __cdecl printf(const char *, ...);
extern "C" __declspec(dllimport) int __cdecl fclose(struct _iobuf *);


namespace TypeSystem {
extern AccessControlled<char, ValidateNoWorkerWrite> typeDumpFileName[260];
void __fastcall DumpNamesOfAggregateTypes(struct _iobuf *);
void __fastcall DumpTypesToFile();
}

// @ 0x101b3930 forced 0,5/1,2,3,4
void __fastcall TypeSystem::DumpTypesToFile()
{
    if (typeDumpFileName[0].value == 0)
        return;
    struct _iobuf *file = _fsopen((char *)typeDumpFileName, "a", 0x20);
    if (!file) {
        printf("Type dump file '%s' not opened.\n", (char *)typeDumpFileName);
        return;
    }
    DumpNamesOfAggregateTypes(file);
    fclose(file);
}
