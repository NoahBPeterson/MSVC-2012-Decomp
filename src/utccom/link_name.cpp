// The COFF object's file name for a symbol, handed back as a new link-data buffer (utccom).
// build: ltcg /EHs-c- /GS
#include <excpt.h>

struct _EXCEPTION_POINTERS;
int __fastcall ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern "C" void *__cdecl malloc(unsigned);
struct _GUID;
extern "C" const _GUID _GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78;       // ILinkDataRO
struct ILinkDataRO;
void __fastcall LtcgGetISymModuleName(unsigned __int64, void *);

struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

struct CLinkData {
    unsigned char *data;
    int size, ownsData, mode;
    long references;
    struct XLinkDataRO { virtual long __stdcall QueryInterface(const _GUID &, void **); } ro;
    struct XLinkDataRW { virtual long __stdcall QueryInterface(const _GUID &, void **); } rw;
    static void *operator new(unsigned);
    int ExternalQueryInterface(const _GUID *, void **);
    __forceinline CLinkData() {
        references = 0;
        data = 0;
        ownsData = 0;
        mode = 0;
    }
};

// The allocator does not read its size: the whole-program link drops the argument at the call.
__declspec(noinline) void *CLinkData::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[6];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CLinkData));
}

struct CC2 {
    CC2();
    struct XCOFFObj {
        virtual long __stdcall SzRefForIsym(unsigned long long, ILinkDataRO **);
    } coffObj;
};

// An out-of-line constructor emits the interface's vtable, which keeps the whole-program link from changing how
// callers pass SzRefForIsym its arguments.
CC2::CC2() {}

// @ 0x10224c90 exact
long CC2::XCOFFObj::SzRefForIsym(unsigned long long isym, ILinkDataRO **name)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    __try {
        data->mode = 1;
        data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)name);
        LtcgGetISymModuleName(isym, data);
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation()))
    {
        return 0x80004004;
    }
    return 0;
}
