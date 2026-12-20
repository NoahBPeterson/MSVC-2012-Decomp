// Startup: copies the initialised data to the heap on first load, then runs the static initialisers.
// build: /GS
#include <string.h>
#include <excpt.h>

void *__fastcall p2malloc(unsigned int size);

extern char BackendDataStart[];
extern char BackendDataEnd[];
extern char BackendBssStart[];
extern char BackendBssEnd[];
typedef void (__cdecl *InitFunc)();
extern InitFunc InitFuncStart[];
extern InitFunc InitFuncEnd[];
extern int DllFirstTime;
extern void *pInitDataOnHeap;

// @ 0x100f8c20 open 71% other: the original has no inline filter/handler (filter is the shared sub_1029a44c) and keeps a zero local at ebp-0x20 with edi=0 reused; first-load branch is placed last in the original
int __fastcall DoStartupInits()
{
    int failed = 0;
    if (!DllFirstTime) {
        memcpy(BackendDataStart, pInitDataOnHeap, BackendDataEnd - BackendDataStart);
        memset(BackendBssStart, 0, BackendBssEnd - BackendBssStart);
    } else {
        pInitDataOnHeap = p2malloc(BackendDataEnd - BackendDataStart);
        memcpy(pInitDataOnHeap, BackendDataStart, BackendDataEnd - BackendDataStart);
    }
    DllFirstTime = 0;
    for (InitFunc *p = InitFuncStart; p < InitFuncEnd; ++p) {
        if (*p) {
            __try {
                (*p)();
            } __except (0) {
                failed = 1;
            }
        }
    }
    return failed;
}
