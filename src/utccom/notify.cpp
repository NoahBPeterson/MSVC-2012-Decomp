// build: ltcg /Ob1
#include "rwlock.h"
extern rwlock *ErrorReportingLock;

// Keep the constructor visible so LTCG can omit the unused file and line.
class AutoWriteLock {
public:
    rwlock *lock;
    bool locked;
    AutoWriteLock(rwlock *, char *, int);
};
AutoWriteLock::AutoWriteLock(rwlock *l, char *, int) : lock(l), locked(true)
{
    lock->AcquireExclusive();
}

struct _GUID;
struct IUnknown {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
struct __declspec(uuid("c0c21495-7642-4e6b-8181-94ca7789b241")) ILinkNotify2 : IUnknown {
    virtual void __stdcall slot_0c() = 0;
    virtual long __stdcall UpdateStatus(unsigned long, unsigned long) = 0;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<IUnknown *, ValidateNoWorkerWrite> pLinkerIUnknown;

class InitLinkNotify {
public:
    static ILinkNotify2 *create_new_value();
};

// @ 0x10194b30 forced 0,1,3,2; prio linker first; reg linker eax
ILinkNotify2 *InitLinkNotify::create_new_value()
{
    ILinkNotify2 *notify = 0;
    IUnknown *linker = pLinkerIUnknown.value;
    if (!linker || linker->QueryInterface(__uuidof(ILinkNotify2), (void **)&notify) < 0)
        __debugbreak();
    return notify;
}

template<class T, rwlock *&Lock, class Init>
class SingletonPtr {
    T volatile value;
public:
    operator T();
};
SingletonPtr<ILinkNotify2 *, ErrorReportingLock, InitLinkNotify> pLinkNotify;

// @ 0x10194ae0 forced 0,5,1,2,3,4
template<class T, rwlock *&Lock, class Init>
SingletonPtr<T, Lock, Init>::operator T()
{
    if (!value) {
        // Keep the lock load at the call site in this single-caller LTCG build.
        rwlock *volatile &lock = Lock;
        AutoWriteLock guard(lock, 0, 0);
        if (!value)
            value = Init::create_new_value();
        if (guard.locked)
            guard.lock->Release();
    }
    return value;
}

// @ 0x10194ac0 exact
void UtcCOMUpdateStatus(unsigned long current, unsigned long total)
{
    ILinkNotify2 *notify = pLinkNotify;
    notify->UpdateStatus(total, current);
}
