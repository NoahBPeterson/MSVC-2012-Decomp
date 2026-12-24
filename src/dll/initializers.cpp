// build: ltcg /EHs-c-
// Initialisers of dll.obj's globals. None of them has a public name, so they carry their addresses.
#include <new>

class ValidateNoWorkerAccess {};
template <class T, class V> class AccessControlled {
public:
    AccessControlled();         // in utccom.obj
    volatile T value;
};

template <class T> class InterlockedCounter {
public:
    volatile T value;
};

typedef void (__cdecl *ExitFunction)();
extern AccessControlled<ExitFunction, ValidateNoWorkerAccess> g_103e7088[128];  // what DoAtExitFuncs calls
extern void *volatile g_103e7080;           // the event that says that the main thread has stopped
extern volatile int g_103e7084;             // how many entries of g_103e7088 are in use
extern InterlockedCounter<long> g_ServerLocks;

// @ 0x10256230 forced inline ??_H@YGXPAXIHP6EPAX0@Z@Z no; speed on
void sub_10256230()
{
    new ((void *)g_103e7088) AccessControlled<ExitFunction, ValidateNoWorkerAccess>[128];
}

// @ 0x10256250 exact
void sub_10256250()
{
    g_103e7080 = 0;
}

// @ 0x10256260 exact
void sub_10256260()
{
    g_103e7084 = 0;
}

// @ 0x10256270 exact
void sub_10256270()
{
    g_ServerLocks.value = 0;
}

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
