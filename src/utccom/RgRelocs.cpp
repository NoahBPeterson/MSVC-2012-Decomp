// build: ltcg /GS /Ob1 /EHs-c-
#include <excpt.h>
#include <stddef.h>
#include <stdlib.h>

struct _GUID;
struct _EXCEPTION_POINTERS;
struct ILinkDataRO;
extern "C" const _GUID _GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
void __fastcall LtcgGetContribRelocs(void *, void *);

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

// Ignores the incoming size, as in the linked image.
void *CLinkData::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[6];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CLinkData));
}

struct CObjectContrib {
    CObjectContrib();
    void *contribution;
    int field_4;
    struct XObjectContrib {
        virtual long __stdcall RgRelocs(ILinkDataRO **);
    } iface;
};

// Out-of-line construction emits the interface vtable, keeping the method on its public stdcall convention.
CObjectContrib::CObjectContrib() : contribution(0), field_4(0) {}

// @ 0x100f5880 open 87% other: block order follows the profile (null-allocation, ExitPass and SEH filter/handler are cold blocks at the end in the original); SEH filter at 0x102d25f4 has no public counterpart
long __stdcall CObjectContrib::XObjectContrib::RgRelocs(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->field_c = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    CObjectContrib *owner = (CObjectContrib *)((char *)this - offsetof(CObjectContrib, iface));
    __try {
        LtcgGetContribRelocs(owner->contribution, data);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}
