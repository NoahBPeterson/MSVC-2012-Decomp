// build: /GS /Ob1 /EHs-c-
// Read/write contents of a contribution, handed out as a new link-data object.
#include <excpt.h>

struct _GUID;
struct _EXCEPTION_POINTERS;
struct ILinkDataRW;
extern "C" const _GUID GUID_db97c491_ae41_11d1_a719_0060083e8c78;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
void LtcgGetContribContentsRW(void *, void *);

struct CLinkData {
    unsigned char *data;
    int field_4;
    int size;
    int ownsData;
    int field_10;
    struct XLinkDataRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } dataRO;
    struct XLinkDataRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
    } dataRW;
    static void *__fastcall operator new(unsigned);
    int ExternalQueryInterface(const _GUID *, void **);
    __forceinline CLinkData() {
        field_10 = 0;
        data = 0;
        size = 0;
        ownsData = 0;
    }
};

struct CObjectContrib {
    void *contribution;
    int field_4;
    struct XObjectContrib {
        virtual long __stdcall PbContentsRW(ILinkDataRW **);
    } iface;
};

// @ 0x101b2560 open 87% other: unnamed SEH filter/handler funclets at 0x102d2507 are separate in the original; cold blocks (null check, ExitPass) sit at the end there
long __stdcall CObjectContrib::XObjectContrib::PbContentsRW(ILinkDataRW **out)
{
    CLinkData *link = new CLinkData;
    if (!link)
        return 0x8007000e;
    link->ownsData = 2;
    link->ExternalQueryInterface(&GUID_db97c491_ae41_11d1_a719_0060083e8c78, (void **)out);
    __try {
        LtcgGetContribContentsRW(*(void **)((char *)this - 8), link);
        if (AbortInProgress)
            ExitPass(0x80);
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
    return 0;
}
