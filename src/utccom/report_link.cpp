// build: ltcg /Ob1 /EHs-c-
#include <stdlib.h>
#include "utccom.h"

struct ILinkNotify2 {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall ReportError(ILinkError2 *) = 0;
};
class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
class InitLinkNotify {
public:
    static ILinkNotify2 *create_new_value();
};
extern rwlock *ErrorReportingLock;
template<class T, rwlock *&Lock, class Init> class SingletonPtr {
    T volatile value;
public:
    operator T();
};
SingletonPtr<ILinkNotify2 *, ErrorReportingLock, InitLinkNotify> pLinkNotify;

template<class T, rwlock *&Lock, class Init>
SingletonPtr<T, Lock, Init>::operator T()
{
    if (!value) {
        rwlock *lock = Lock;
        lock->AcquireExclusive();
        if (!value)
            value = Init::create_new_value();
        lock->Release();
    }
    return value;
}

// How many are kept to be used again (linkerror_s041.cpp).
static __forceinline volatile int &Kept() { return RecycleData[RecycledLinkError].count; }
// Keep allocation and Set visible to the link for their unused arguments.
void *CLinkError::operator new(unsigned)
{
    if (Kept() > 0)
        return RecycleData[RecycledLinkError].objects[--Kept()];
    return malloc(sizeof(CLinkError));
}
extern "C" __declspec(dllimport) void __stdcall SysFreeString(unsigned short *);
extern "C" __declspec(dllimport) unsigned short *__stdcall SysAllocString(const unsigned short *);
void CLinkError::Set(ErrorKind type, unsigned __int64 location, unsigned __int64, unsigned short *message, unsigned long)
{
    kind = type;
    address = location;
    size = 0;
    SysFreeString(text);
    text = SysAllocString(message);
    field_1c = 0;
    valid = 1;
}

// @ 0x10194480 forced 0,1,3,4,5,2
void UtcCOMReportError(ErrorKind kind, unsigned __int64 address, unsigned __int64 size,
                       unsigned short *text, unsigned long info)
{
    CLinkError *error = new CLinkError;
    if (error) {
        ILinkError2 *report;
        error->ExternalQueryInterface(&__uuidof(ILinkError2), (void **)&report);
        error->Set(kind, address, size, text, info);
        ILinkNotify2 *notify = pLinkNotify;
        notify->ReportError(report);
    }
}

// @ 0x10194460 exact
void UtcCOMReportWarning(unsigned __int64 address, unsigned short *text)
{
    UtcCOMReportError(kWarning, address, 0, text, 0);
}

// @ 0x10224ef0 exact
void UtcCOMReportError1(unsigned __int64 address, unsigned short *text)
{
    UtcCOMReportError(kError, address, 0, text, 0);
}

// @ 0x10224f10 exact
void UtcCOMReportFatal(unsigned __int64 address, unsigned short *text)
{
    UtcCOMReportError(kFatal, address, 0, text, 0);
}

// @ 0x10224f30 exact
void UtcCOMReportMessage(unsigned __int64 address, unsigned short *text)
{
    UtcCOMReportError(kMessage, address, 0, text, 0);
}
