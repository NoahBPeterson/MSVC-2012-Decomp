// build: ltcg /EHs-c-
// Initialisers of dll.obj's globals. None of them has a public name, so they carry their addresses.
#include "startup.h"

#include <new>

typedef void (__cdecl *ExitFunction)();
extern AccessControlled<ExitFunction, ValidateNoWorkerAccess> g_103e7088[128];  // what DoAtExitFuncs calls

// @ 0x10256230 forced inline ??_H@YGXPAXIHP6EPAX0@Z@Z no; speed on
void sub_10256230()
{
    new ((void *)g_103e7088) AccessControlled<ExitFunction, ValidateNoWorkerAccess>[128];
}

// @ 0x10256250 exact
AccessControlled<void *, ValidateNoWorkerWrite> g_103e7080;

// @ 0x10256260 exact
AccessControlled<int, ValidateNoWorkerWrite> g_103e7084;

// @ 0x10256270 exact
InterlockedCounter<long> g_ServerLocks;

// A stand-in for the other places that construct an array this way (the constructor of tagMOD is one). With a second
// caller the link leaves the vector constructor iterator all four of its arguments.
struct OtherElement {
    OtherElement();
    int fields[2];
};
void ConstructOthers(void *place)
{
    new (place) OtherElement[4];
}
