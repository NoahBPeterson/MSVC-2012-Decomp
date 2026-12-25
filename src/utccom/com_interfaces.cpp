// The COM wrapper objects around the compiler's object-file readers (utccom.obj).
// Each wrapper sits at a fixed offset inside its owner; the forwarding methods
// subtract that offset before calling the owner's helper.
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#pragma intrinsic(memset)
void *p2malloc(unsigned);
struct _GUID;
struct IEnumExternalFilenames;
struct ICOFFSymTabRW;
struct tagIFILE;
unsigned long IfileSize(tagIFILE *);
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long *);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long *);
extern "C" const _GUID _GUID_6d2c4950_b788_11d1_a71b_0060083e8c78;
extern "C" const _GUID _GUID_33640ad0_b2c6_11d1_a71b_0060083e8c78;
extern "C" const _GUID _GUID_01b3c322_b2fc_11d1_a71b_0060083e8c78;
extern "C" const _GUID _GUID_083de150_b461_11d1_a71b_0060083e8c78;
extern "C" const _GUID _GUID_3bfa6690_9113_11d1_a712_0060083e8c78;

struct Enumerator {
    virtual long __stdcall QueryInterface(const _GUID &, void **) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual long __stdcall Next(unsigned long, void **, unsigned long *) = 0;
    virtual long __stdcall Skip(unsigned long) = 0;
    virtual long __stdcall Reset() = 0;
};
struct IEnumCOFFSymRO : Enumerator {};
struct IEnumCOFFSymRW : Enumerator {};
struct IEnumAuxSym : Enumerator {};
struct IEnumPublics : Enumerator {};
enum __MIDL___MIDL_itf_objint_0000_0022_0001;

#define OWNER(type, member) ((type *)((char *)this - offsetof(type, member)))
struct CCOFF;
struct CoffTable {
    char field_0[0x20];
    unsigned long count;
};
extern CoffTable *g_103e6fe0;
extern CoffTable *g_103e6fe4;

struct CC2 {
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned long ExternalRelease();

    struct XObjFile2 {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual unsigned long __stdcall Release();
        virtual long __stdcall EnumPublics(IEnumPublics **, unsigned __int64);
    };
    struct XObjHandler6 {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual unsigned long __stdcall Release();
    };

    struct XCOFFObj {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual unsigned long __stdcall Release();
        virtual long __stdcall Close(int);
        virtual long __stdcall CSymbols(unsigned long *);
        virtual long __stdcall CContrib(unsigned long *);
        virtual long __stdcall GetSymbolTableRW(ICOFFSymTabRW **);
        virtual long __stdcall Skip(unsigned long);
    };
    struct XEnumPublics {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual unsigned long __stdcall Release();
        virtual long __stdcall Skip(unsigned long);
    };
    struct XCOFFSymTabRO { virtual unsigned long __stdcall AddRef(); };
    struct XCOFFSymTabRW { virtual unsigned long __stdcall AddRef(); };
    int field_0;
    CCOFF *coff;
    int field_8;
    volatile long references;
    XObjFile2 file;
    XObjHandler6 handler;
    XEnumPublics publics;
    XCOFFObj object;
};

struct CCOFFAuxSym {
    int ExternalQueryInterface(const _GUID *, void **);
    struct XCOFFAuxSym { virtual long __stdcall QueryInterface(const _GUID &, void **); };
};

struct CCOFF {
    static void *operator new(unsigned);
    static void operator delete(void *);
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned long ExternalRelease();
    struct XEnumCOFFSymRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
    };
    struct XEnumCOFFSymRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual unsigned long __stdcall Release();
    };
    struct XEnumContrib {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
    };
    struct XCOFFSymTabRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual unsigned long __stdcall Release();
        virtual long __stdcall CSymbols(unsigned long *);
        virtual long __stdcall EnumCOFFSymRO(IEnumCOFFSymRO **);
    };
    struct XCOFFSymTabRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall AddRef();
        virtual unsigned long __stdcall Release();
        virtual long __stdcall CSymbols(unsigned long *);
        virtual long __stdcall EnumCOFFSymRW(IEnumCOFFSymRW **);
    };
    volatile long references;
    XEnumContrib contributions;
    XEnumCOFFSymRO symbolsRO;
    XEnumCOFFSymRW symbolsRW;
    XCOFFSymTabRO tableRO;
    XCOFFSymTabRW tableRW;
};

struct CCOFFSym {
    static void *operator new(unsigned);
    static void operator delete(void *);
    int ExternalQueryInterface(const _GUID *, void **);
    struct XCOFFSymRO { virtual long __stdcall QueryInterface(const _GUID &, void **); };
    struct XEnumAuxSym {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
    };
    struct XCOFFSymRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual long __stdcall FCOMSymbol(int *);
        virtual long __stdcall EnumAuxSym(IEnumAuxSym **);
    };
    char field_0[0xc];
    volatile long references;
    XEnumAuxSym aux;
    XCOFFSymRO symbolRO;
    XCOFFSymRW symbolRW;
};

struct CLinkData {
    static void *operator new(unsigned);
    static void operator delete(void *);
    void *AllocBuffer(int);
    ~CLinkData();
    int ExternalQueryInterface(const _GUID *, void **);
    struct XLinkDataRO {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual long __stdcall GetDataPointer(unsigned char **, int *);
    };
    unsigned long ExternalRelease();
    struct XLinkDataRW {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
        virtual long __stdcall GetDataPointer(unsigned char **, int *);
    };
    unsigned char *data;
    int size;
    int ownsData;
    int field_c;
    volatile long references;
    XLinkDataRO dataRO;
    XLinkDataRW dataRW;
};

struct CLinkError {
    static void *operator new(unsigned);
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned ExternalRelease();
    struct XLinkError2 {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
        virtual long __stdcall DwInfo(unsigned long *);
        virtual long __stdcall Objtk1(unsigned long long *);
        virtual long __stdcall Objtk2(unsigned long long *);
        virtual long __stdcall ErrorType(__MIDL___MIDL_itf_objint_0000_0022_0001 *);
    };
    __MIDL___MIDL_itf_objint_0000_0022_0001 type;
    char field_4[0x1c];
    int valid;
    int field_24;
    XLinkError2 error;
    int field_2c;
};

struct CObjectContrib {
    static void *operator new(unsigned);
    int ExternalQueryInterface(const _GUID *, void **);
    struct XObjectContrib {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual long __stdcall ISection(unsigned long *);
        virtual long __stdcall Characteristics(unsigned long *);
        virtual long __stdcall CLineNo(unsigned long *);
        virtual long __stdcall CbContents(unsigned long *);
        virtual long __stdcall CRelocs(unsigned long *);
    };
    struct Section {
        char field_0[0xc];
        tagIFILE *file;
        char field_10[0x1c];
        unsigned long relocations;
    } *section;
    int field_4;
    XObjectContrib contribution;
};

struct CPublicSym {
    static void *operator new(unsigned);
    static void operator delete(void *);
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned long ExternalRelease();
    struct XPublicSym {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
    };
    int field_0;
    volatile long references;
    XPublicSym symbol;
};

struct CEnumExternalFilenames {
    static void *operator new(unsigned);
    static void operator delete(void *);
    void *AllocBuffer(int);
    int ExternalQueryInterface(const _GUID *, void **);
    unsigned long ExternalRelease();
    struct XEnumExternalFilenames {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
        virtual long __stdcall Reset();
        virtual long __stdcall Skip(unsigned long);
        virtual long __stdcall Next(unsigned long, char **, const char **);
        virtual long __stdcall Clone(IEnumExternalFilenames **);
    };
    struct XEnumExternalFilenames2 {
        virtual long __stdcall QueryInterface(const _GUID &, void **);
        virtual unsigned long __stdcall Release();
        virtual long __stdcall Reset();
    };
    unsigned short *buffer;
    int ownsBuffer;
    int count;
    int field_c;
    volatile long references;
    XEnumExternalFilenames names;
    XEnumExternalFilenames2 names2;
};

// Each class has a stack of five reusable objects in RecycleData.
struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];

template<class T> __forceinline void *AllocateRecycled(tagRECYCLEDATA &cache)
{
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(T));
}

template<class T> __forceinline void Recycle(void *p, tagRECYCLEDATA &cache)
{
    if (cache.count < 5) {
        memset(p, 0, sizeof(T));
        cache.objects[cache.count] = p;
        // The original increments the count in memory after indexing.
        ++(volatile int &)cache.count;
    } else {
        free(p);
    }
}

// @ 0x100f7b00 exact
void *CCOFF::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[0];
    if (cache.count <= 0)
        return malloc(sizeof(CCOFF));
    return cache.objects[--cache.count];
}

// @ 0x10119680 exact
void *CObjectContrib::operator new(unsigned)
{
    return AllocateRecycled<CObjectContrib>(RecycleData[1]);
}

// @ 0x1011e560 exact
void *CCOFFSym::operator new(unsigned)
{
    return AllocateRecycled<CCOFFSym>(RecycleData[2]);
}

// @ 0x101186c0 exact
void *CPublicSym::operator new(unsigned)
{
    return AllocateRecycled<CPublicSym>(RecycleData[4]);
}

// @ 0x100f20d0 exact
void CCOFF::operator delete(void *p)
{
    Recycle<CCOFF>(p, RecycleData[0]);
}

// @ 0x10194f60 exact
void CCOFFSym::operator delete(void *p)
{
    Recycle<CCOFFSym>(p, RecycleData[2]);
}

// @ 0x10198960 exact
void CPublicSym::operator delete(void *p)
{
    Recycle<CPublicSym>(p, RecycleData[4]);
}

template<class T> __forceinline unsigned long ReleaseObject(T *owner)
{
    if (owner->references) {
        InterlockedDecrement(&owner->references);
        long remaining = owner->references;
        if (remaining)
            return remaining;
        delete owner;
    }
    return 0;
}

// @ 0x10198930 exact
unsigned long CPublicSym::ExternalRelease()
{
    return ReleaseObject(this);
}

// @ 0x10198030 forced 0,1,4,2,3
unsigned long CCOFF::ExternalRelease()
{
    return ReleaseObject(this);
}

// @ 0x10194f20 forced 0,1,2,4,3
unsigned long __stdcall CCOFFSym::XEnumAuxSym::Release()
{
    CCOFFSym *owner = OWNER(CCOFFSym, aux);
    unsigned long remaining = 0;
    if (owner->references) {
        InterlockedDecrement(&owner->references);
        if (owner->references)
            remaining = owner->references;
        else
            delete owner;
    }
    return remaining;
}

// QueryInterface returns the owner's enumerator, so restart it before use.
// @ 0x100f7410 exact
long __stdcall CCOFF::XCOFFSymTabRO::EnumCOFFSymRO(IEnumCOFFSymRO **out)
{
    long status = QueryInterface(_GUID_33640ad0_b2c6_11d1_a71b_0060083e8c78, (void **)out);
    (*out)->Reset();
    return status;
}

// @ 0x101b2680 exact
long __stdcall CCOFF::XCOFFSymTabRW::EnumCOFFSymRW(IEnumCOFFSymRW **out)
{
    long status = QueryInterface(_GUID_01b3c322_b2fc_11d1_a71b_0060083e8c78, (void **)out);
    (*out)->Reset();
    return status;
}

// @ 0x1011e3b0 exact
long __stdcall CCOFFSym::XCOFFSymRW::EnumAuxSym(IEnumAuxSym **out)
{
    long status = QueryInterface(_GUID_083de150_b461_11d1_a71b_0060083e8c78, (void **)out);
    (*out)->Reset();
    return status;
}

// @ 0x100f8180 exact
long __stdcall CC2::XObjFile2::EnumPublics(IEnumPublics **out, unsigned __int64)
{
    long status = QueryInterface(_GUID_3bfa6690_9113_11d1_a712_0060083e8c78, (void **)out);
    (*out)->Reset();
    return status;
}

// @ 0x10192d20 forced 0,1,3,2
long __stdcall CLinkData::XLinkDataRO::GetDataPointer(unsigned char **out, int *length)
{
    CLinkData *owner = OWNER(CLinkData, dataRO);
    if (owner->data) {
        *out = owner->data;
        *length = owner->size;
        return 0;
    }
    return 0x80004005;
}

// @ 0x101b30d0 forced 0,1,3,2
long __stdcall CLinkData::XLinkDataRW::GetDataPointer(unsigned char **out, int *length)
{
    CLinkData *owner = OWNER(CLinkData, dataRW);
    if (owner->data) {
        *out = owner->data;
        *length = owner->size;
        return 0;
    }
    return 0x80004005;
}

// @ 0x101b4520 forced 0,1,3,2
long __stdcall CLinkError::XLinkError2::ErrorType(__MIDL___MIDL_itf_objint_0000_0022_0001 *out)
{
    CLinkError *owner = OWNER(CLinkError, error);
    if (owner->valid) {
        *out = owner->type;
        return 0;
    }
    return 0x80004005;
}

// @ 0x100f65f0 exact
void *CLinkData::AllocBuffer(int bytes)
{
    ownsData = 1;
    size = bytes;
    return data = (unsigned char *)p2malloc(bytes);
}

// @ 0x101b1fc0 exact
CLinkData::~CLinkData()
{
    if (ownsData && data)
        free(data);
}

// @ 0x10194a60 exact
void *CEnumExternalFilenames::AllocBuffer(int chars)
{
    count = chars;
    ownsBuffer = 1;
    return buffer = (unsigned short *)p2malloc(chars * sizeof(*buffer));
}

// @ 0x100f5b40 exact
void *CLinkData::operator new(unsigned)
{
    return AllocateRecycled<CLinkData>(RecycleData[6]);
}

// @ 0x101b1f80 exact
void CLinkData::operator delete(void *p)
{
    Recycle<CLinkData>(p, RecycleData[6]);
}

// @ 0x10194a30 exact
void *CEnumExternalFilenames::operator new(unsigned)
{
    return AllocateRecycled<CEnumExternalFilenames>(RecycleData[5]);
}

// @ 0x10194700 exact
void CEnumExternalFilenames::operator delete(void *p)
{
    Recycle<CEnumExternalFilenames>(p, RecycleData[5]);
}

// @ 0x10194bb0 exact
void *CLinkError::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[7];
    if (cache.count <= 0)
        return malloc(sizeof(CLinkError));
    return cache.objects[--cache.count];
}

struct CilObjHeader {
    unsigned short signature[2];
    unsigned short version;
};

// @ 0x101a96d0 exact
unsigned long UtcCOMGetCilObjHeaderSize(char *data)
{
    if (data) {
        switch (((CilObjHeader *)data)->version) {
        case 1:
            return 0x20;
        }
    }
    return 0x2c;
}

// @ 0x1019a1a0 exact
unsigned long __stdcall CC2::XObjFile2::AddRef()
{
    CC2 *owner = OWNER(CC2, file);
    InterlockedIncrement(&owner->references);
    return owner->references;
}

// @ 0x101ae280 exact
unsigned long __stdcall CC2::XObjHandler6::AddRef()
{
    CC2 *owner = OWNER(CC2, handler);
    InterlockedIncrement(&owner->references);
    return owner->references;
}

// @ 0x100f2000 exact
unsigned long __stdcall CC2::XObjHandler6::Release()
{
    return OWNER(CC2, handler)->ExternalRelease();
}

// @ 0x100f2020 exact
unsigned long __stdcall CC2::XObjFile2::Release()
{
    return OWNER(CC2, file)->ExternalRelease();
}

// @ 0x100f2040 exact
unsigned long __stdcall CC2::XEnumPublics::Release()
{
    return OWNER(CC2, publics)->ExternalRelease();
}

// @ 0x100f2060 exact
unsigned long __stdcall CC2::XCOFFObj::Release()
{
    return OWNER(CC2, object)->ExternalRelease();
}

// @ 0x10197fd0 exact
unsigned long __stdcall CCOFF::XEnumContrib::Release()
{
    return OWNER(CCOFF, contributions)->ExternalRelease();
}

// @ 0x10197ff0 exact
unsigned long __stdcall CCOFF::XEnumCOFFSymRO::Release()
{
    return OWNER(CCOFF, symbolsRO)->ExternalRelease();
}

// @ 0x10197f90 exact
unsigned long __stdcall CCOFF::XEnumCOFFSymRW::Release()
{
    return OWNER(CCOFF, symbolsRW)->ExternalRelease();
}

// @ 0x10198010 exact
unsigned long __stdcall CCOFF::XCOFFSymTabRO::Release()
{
    return OWNER(CCOFF, tableRO)->ExternalRelease();
}

// @ 0x10197fb0 exact
unsigned long __stdcall CCOFF::XCOFFSymTabRW::Release()
{
    return OWNER(CCOFF, tableRW)->ExternalRelease();
}

// @ 0x101b1f10 exact
unsigned long __stdcall CLinkData::XLinkDataRW::Release()
{
    return OWNER(CLinkData, dataRW)->ExternalRelease();
}

// @ 0x10198910 exact
unsigned long __stdcall CPublicSym::XPublicSym::Release()
{
    return OWNER(CPublicSym, symbol)->ExternalRelease();
}

// @ 0x10194670 exact
unsigned long __stdcall CEnumExternalFilenames::XEnumExternalFilenames::Release()
{
    return OWNER(CEnumExternalFilenames, names)->ExternalRelease();
}

// @ 0x10194690 exact
unsigned long __stdcall CEnumExternalFilenames::XEnumExternalFilenames2::Release()
{
    return OWNER(CEnumExternalFilenames, names2)->ExternalRelease();
}

// @ 0x100f8160 exact
long __stdcall CC2::XObjHandler6::QueryInterface(const _GUID &id, void **out)
{
    return OWNER(CC2, handler)->ExternalQueryInterface(&id, out);
}

// @ 0x100f8200 exact
long __stdcall CC2::XObjFile2::QueryInterface(const _GUID &id, void **out)
{
    return OWNER(CC2, file)->ExternalQueryInterface(&id, out);
}

// @ 0x100f7440 exact
long __stdcall CCOFF::XCOFFSymTabRO::QueryInterface(const _GUID &id, void **out)
{
    return OWNER(CCOFF, tableRO)->ExternalQueryInterface(&id, out);
}

// @ 0x101b26b0 exact
long __stdcall CCOFF::XCOFFSymTabRW::QueryInterface(const _GUID &id, void **out)
{
    return OWNER(CCOFF, tableRW)->ExternalQueryInterface(&id, out);
}

// @ 0x1011e3e0 exact
long __stdcall CCOFFSym::XCOFFSymRW::QueryInterface(const _GUID &id, void **out)
{
    return OWNER(CCOFFSym, symbolRW)->ExternalQueryInterface(&id, out);
}

// @ 0x10194740 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames::QueryInterface(const _GUID &id, void **out)
{
    return OWNER(CEnumExternalFilenames, names)->ExternalQueryInterface(&id, out);
}

// @ 0x101b2c50 exact
long __stdcall CC2::XCOFFObj::CContrib(unsigned long *count)
{
    *count = g_103e6fe0->count;
    return 0;
}

// @ 0x101b2e00 exact
long __stdcall CC2::XCOFFObj::CSymbols(unsigned long *count)
{
    *count = g_103e6fe4->count;
    return 0;
}

// @ 0x100f7730 exact
long __stdcall CC2::XCOFFObj::GetSymbolTableRW(ICOFFSymTabRW **out)
{
    OWNER(CC2, object)->coff->ExternalQueryInterface(&_GUID_6d2c4950_b788_11d1_a71b_0060083e8c78, (void **)out);
    return 0;
}

// @ 0x101b2de0 exact
long __stdcall CCOFF::XCOFFSymTabRO::CSymbols(unsigned long *count)
{
    XCOFFSymTabRW *table = &OWNER(CCOFF, tableRO)->tableRW;
    return table->CSymbols(count);
}

// @ 0x1019a180 exact
long __stdcall CObjectContrib::XObjectContrib::CbContents(unsigned long *size)
{
    *size = IfileSize(OWNER(CObjectContrib, contribution)->section->file);
    return 0;
}

// COFF stores an overflow count in an extra relocation when the count reaches 0xffff.
// @ 0x10197660 forced 0,2,1
long __stdcall CObjectContrib::XObjectContrib::CRelocs(unsigned long *count)
{
    unsigned long n = OWNER(CObjectContrib, contribution)->section->relocations;
    if (n >= 0xffff)
        ++n;
    *count = n;
    return 0;
}

// ---- constructors ----------------------------------------------------------

// @ 0x10224180 exact
template <class T> struct InterlockedMax { volatile T value; InterlockedMax(); };
template <class T> InterlockedMax<T>::InterlockedMax() { value = 0; }
template struct InterlockedMax<unsigned long>;

// ---- COFF object: methods --------------------------------------------------

// @ 0x102242c0 exact
long __stdcall CC2::XCOFFObj::Close(int) { return 0x80004001; }

// @ 0x102248a0 exact
long __stdcall CC2::XCOFFObj::QueryInterface(const _GUID &r, void **p)
{
    return ((CC2 *)((char *)this - 0x1c))->ExternalQueryInterface(&r, p);
}

// @ 0x10224880 exact
long __stdcall CCOFFAuxSym::XCOFFAuxSym::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFFAuxSym *)((char *)this - 8))->ExternalQueryInterface(&r, p);
}

// @ 0x102248c0 exact
long __stdcall CCOFFSym::XCOFFSymRO::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFFSym *)((char *)this - 0x14))->ExternalQueryInterface(&r, p);
}

// @ 0x102248e0 exact
long __stdcall CCOFFSym::XEnumAuxSym::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFFSym *)((char *)this - 0x10))->ExternalQueryInterface(&r, p);
}

// @ 0x10224900 exact
long __stdcall CCOFF::XEnumCOFFSymRO::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFF *)((char *)this - 8))->ExternalQueryInterface(&r, p);
}

// @ 0x10224920 exact
long __stdcall CCOFF::XEnumCOFFSymRW::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFF *)((char *)this - 0xc))->ExternalQueryInterface(&r, p);
}

// @ 0x10224940 exact
long __stdcall CCOFF::XEnumContrib::QueryInterface(const _GUID &r, void **p)
{
    return ((CCOFF *)((char *)this - 4))->ExternalQueryInterface(&r, p);
}

// @ 0x10224960 exact
long __stdcall CEnumExternalFilenames::XEnumExternalFilenames2::QueryInterface(const _GUID &r, void **p)
{
    return ((CEnumExternalFilenames *)((char *)this - 0x18))->ExternalQueryInterface(&r, p);
}

// @ 0x10224980 exact
long __stdcall CC2::XEnumPublics::QueryInterface(const _GUID &r, void **p)
{
    return ((CC2 *)((char *)this - 0x18))->ExternalQueryInterface(&r, p);
}

// @ 0x102249a0 exact
long __stdcall CLinkData::XLinkDataRO::QueryInterface(const _GUID &r, void **p)
{
    return ((CLinkData *)((char *)this - 0x14))->ExternalQueryInterface(&r, p);
}

// @ 0x102249c0 exact
long __stdcall CLinkData::XLinkDataRW::QueryInterface(const _GUID &r, void **p)
{
    return ((CLinkData *)((char *)this - 0x18))->ExternalQueryInterface(&r, p);
}

// @ 0x102249e0 exact
long __stdcall CLinkError::XLinkError2::QueryInterface(const _GUID &r, void **p)
{
    return ((CLinkError *)((char *)this - 0x28))->ExternalQueryInterface(&r, p);
}

// @ 0x10224a00 exact
long __stdcall CObjectContrib::XObjectContrib::QueryInterface(const _GUID &r, void **p)
{
    return ((CObjectContrib *)((char *)this - 8))->ExternalQueryInterface(&r, p);
}

// @ 0x10224a20 exact
long __stdcall CPublicSym::XPublicSym::QueryInterface(const _GUID &r, void **p)
{
    return ((CPublicSym *)((char *)this - 8))->ExternalQueryInterface(&r, p);
}
