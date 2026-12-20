// build: ltcg /Ob1 /GS /EHs-c-
// Linker directives of an object file, handed out as read-only link data (utccom.obj).
#include <stddef.h>
#include <stdlib.h>
#include <excpt.h>

struct _GUID;
struct _EXCEPTION_POINTERS;
struct ILinkDataRO;
extern "C" const _GUID _GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern int AbortInProgress;
void __fastcall ExitPass(unsigned long);
void __fastcall LtcgGetDirectives(void *data, void *file);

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

struct CC2 {
    CC2();
    struct XObjFile2 {
        virtual long __stdcall PbDirectives(ILinkDataRO **);
    } objFile;
};

CC2::CC2() {}

// @ 0x100f6f00 open 71% other: body matches; SEH filter/handler are shared outlined funclets (sub_102d2528) in the original, cold ExitPass block is last, and edi=0 is kept live (profile-driven) where ours uses and-to-memory
long __stdcall CC2::XObjFile2::PbDirectives(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->field_c = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    __try {
        LtcgGetDirectives(data, *(void **)((char *)this - 0x10));
        if (AbortInProgress)
            ExitPass(0x80);
    }
    __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}
