// build: ltcg /Ob1 /EHs-c- /GS
#include <excpt.h>
#include <stddef.h>
#include <stdlib.h>

struct _GUID;
struct _EXCEPTION_POINTERS;
struct ILinkDataRO;
struct tagSYMBOL;
extern "C" const _GUID _GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
void LtcgGetSymName(tagSYMBOL *, void *);

struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

struct CLinkData {
    void *buffer;
    int field_4, size, field_c, field_10;
    struct XLinkDataRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } ro;
    struct XLinkDataRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } rw;
    static void *operator new(unsigned);
    int ExternalQueryInterface(const _GUID *, void **);
    __forceinline CLinkData() {
        field_10 = 0;
        buffer = 0;
        size = 0;
        field_c = 0;
    }
};

void *CLinkData::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[6];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CLinkData));
}

struct CPublicSym {
    CPublicSym();
    tagSYMBOL *symbol;
    long references;
    struct XPublicSym {
        virtual long __stdcall SzName(ILinkDataRO **);
    } iface;
};

// Out-of-line construction emits the interface vtable, keeping SzName on its public stdcall
// convention in the whole-program link (same trick as CObjectContrib in link_factories.cpp).
CPublicSym::CPublicSym() : symbol(0), references(0) {}

// @ 0x100f59b0 open 87% layout: profile moves the alloc-fail, null-skip and ExitPass blocks out of line; SEH filter and handler funclets have no public counterpart
long __stdcall CPublicSym::XPublicSym::SzName(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->field_c = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    CPublicSym *owner = (CPublicSym *)((char *)this - offsetof(CPublicSym, iface));
    __try {
        LtcgGetSymName(owner->symbol, data);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}
