// build: ltcg /Ob1 /EHs-c-
struct _GUID;
struct tagPDBFILELIST;
struct IEnumExternalFilenames {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};
extern "C" const _GUID _GUID_47bfade0_1ca7_4b72_83db_018c5a316b54;

class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *ErrorReportingLock;

struct ILinkNotify2 {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall slot_0c() = 0;
    virtual long __stdcall UpdateStatus(unsigned long, unsigned long) = 0;
    virtual long __stdcall NotifyExternalFilenames(IEnumExternalFilenames *) = 0;
};
class InitLinkNotify {
public:
    static ILinkNotify2 *create_new_value();
};
template<class T, rwlock *&Lock, class Init> class SingletonPtr {
    T volatile value;
public:
    operator T();
};
SingletonPtr<ILinkNotify2 *, ErrorReportingLock, InitLinkNotify> pLinkNotify;

// Same body as in report_link.cpp; kept visible so the call leaves ecx alone.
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

struct CEnumExternalFilenames {
    static void *operator new(unsigned);
    void *AllocBuffer(int);
    int ExternalQueryInterface(const _GUID *, void **);
    struct XEnumExternalFilenames {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    };
    struct XEnumExternalFilenames2 {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    };
    unsigned short *buffer;
    int ownsBuffer;
    int count;
    int field_c;
    volatile long references;
    XEnumExternalFilenames names;
    XEnumExternalFilenames2 names2;
    __forceinline CEnumExternalFilenames()
    {
        ownsBuffer = 0;
        buffer = 0;
        field_c = 0;
        count = 0;
        references = 0;
    }
};

unsigned long ModEnumerateOneExternalFilename(tagPDBFILELIST *, unsigned short *, unsigned);

extern void *p2malloc(unsigned);
// Visible here so the unused size argument is dropped.
void *CEnumExternalFilenames::operator new(unsigned)
{
    return p2malloc(sizeof(CEnumExternalFilenames));
}

// @ 0x10194590 layout
void __fastcall WpaNotifyPdbToLinker(tagPDBFILELIST *files)
{
    CEnumExternalFilenames *names = new CEnumExternalFilenames;
    IEnumExternalFilenames *iface;
    if (names && names->ExternalQueryInterface(&_GUID_47bfade0_1ca7_4b72_83db_018c5a316b54, (void **)&iface)) {
        unsigned count = ModEnumerateOneExternalFilename(files, 0, 0);
        unsigned short *buffer = (unsigned short *)names->AllocBuffer(count);
        ModEnumerateOneExternalFilename(files, buffer, count);
        ILinkNotify2 *notify = pLinkNotify;
        IEnumExternalFilenames *list = iface;
        notify->NotifyExternalFilenames(list);
        list->Release();
    }
}
