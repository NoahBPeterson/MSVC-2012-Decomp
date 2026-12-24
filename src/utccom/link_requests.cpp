// build: ltcg /Ob1 /EHs-c- /GS
#include <excpt.h>
#include <stddef.h>
#include <stdlib.h>

struct _EXCEPTION_POINTERS;
int ComExceptFilter(unsigned long, _EXCEPTION_POINTERS *);
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
struct _GUID;
struct ILinkDataRO;
struct ILinkDataRW;
extern "C" const _GUID _GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78;
extern "C" const _GUID _GUID_db97c491_ae41_11d1_a719_0060083e8c78;
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};
void LtcgGetContribRelocs(void *, void *);
void LtcgGetContribContentsRW(void *, void *);
void LtcgGetSymName(tagSYMBOL *, void *);
void LtcgGetDirectives(void *, void *);
void LtcgGetSymType(tagSYMBOL *, int *, int *);

// As in link_factories.cpp, the linked allocator ignores the size argument.
struct tagRECYCLEDATA {
    int count;
    void *objects[5];
};
extern tagRECYCLEDATA RecycleData[];
struct CLinkData {
    void *buffer;
    int field_4, size, mode, field_10;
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
        mode = 0;
    }
};

void *CLinkData::operator new(unsigned)
{
    tagRECYCLEDATA &cache = RecycleData[6];
    if (cache.count > 0)
        return cache.objects[--cache.count];
    return malloc(sizeof(CLinkData));
}

enum __MIDL___MIDL_itf_objint_0000_0000_0001 { };
typedef __MIDL___MIDL_itf_objint_0000_0000_0001 SymKind;
struct Contribution {
    char field_0[8];
    unsigned index;
};
struct CObjectContrib {
    CObjectContrib();
    Contribution *contribution;
    int field_4;
    struct XObjectContrib {
        virtual long __stdcall RgRelocs(ILinkDataRO **);
        virtual long __stdcall PbContentsRW(ILinkDataRW **);
        virtual long __stdcall TkFile(unsigned __int64 *);
    } iface;
};
struct CPublicSym {
    CPublicSym();
    tagSYMBOL *symbol;
    int field_4;
    struct XPublicSym {
        virtual long __stdcall SzName(ILinkDataRO **);
        virtual long __stdcall SymType(SymKind *);
    } iface;
};
struct CC2 {
    CC2();
    void *module;
    char field_4[12];
    struct XObjFile2 {
        virtual long __stdcall PbDirectives(ILinkDataRO **);
    } iface;
};

// Emit the vtables so LTCG keeps the public stdcall entry points.
CObjectContrib::CObjectContrib() : contribution(0), field_4(0) {}
CPublicSym::CPublicSym() : symbol(0), field_4(0) {}
CC2::CC2() : module(0) {}

template<class T, class I>
__forceinline T *owner(I *iface)
{
    return (T *)((char *)iface - offsetof(T, iface));
}

// @ 0x100f5880 forced 0,1,3,5,7,11,2,4,6/8,9,10
long __stdcall CObjectContrib::XObjectContrib::RgRelocs(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    CObjectContrib *self = owner<CObjectContrib>(this);
    __try {
        LtcgGetContribRelocs(self->contribution, data);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x101b2560 forced 0,1,3,5,7,11,2,4,6/8,9,10
long __stdcall CObjectContrib::XObjectContrib::PbContentsRW(ILinkDataRW **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 2;
    data->ExternalQueryInterface(&_GUID_db97c491_ae41_11d1_a719_0060083e8c78, (void **)out);
    CObjectContrib *self = owner<CObjectContrib>(this);
    __try {
        LtcgGetContribContentsRW(self->contribution, data);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x100f59b0 forced 0,1,3,5,7,11,2,4,6/8,9,10
long __stdcall CPublicSym::XPublicSym::SzName(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    CPublicSym *self = owner<CPublicSym>(this);
    __try {
        LtcgGetSymName(self->symbol, data);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x100f6f00 forced 0,1,3,5,7,11,2,4,6/8,9,10
long __stdcall CC2::XObjFile2::PbDirectives(ILinkDataRO **out)
{
    CLinkData *data = new CLinkData;
    if (!data)
        return 0x8007000e;
    data->mode = 1;
    data->ExternalQueryInterface(&_GUID_0ce9b320_ae0f_11d1_a719_0060083e8c78, (void **)out);
    CC2 *self = owner<CC2>(this);
    __try {
        LtcgGetDirectives(data, self->module);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

// @ 0x101173f0 forced 0,1,2,3,4,5,6,9,21,12,16,17,10,7,8,11,13,14,15/18,19,20; speed off; headmerge L21#1 off
long __stdcall CPublicSym::XPublicSym::SymType(SymKind *out)
{
    CPublicSym *self = owner<CPublicSym>(this);
    __try {
        tagSYMBOL *sym = self->symbol;
        int type, subtype;
        LtcgGetSymType(sym, &type, &subtype);
        if (type > 2) {
            if (type == 14) {
                switch (subtype) {
                case 2:
                case 4:
                    *out = SymKind(1);
                    return 0;
                case 3:
                    *out = SymKind(2);
                    return 0;
                }
                *out = SymKind(2);
                return 0;
            }
            if (type == 4) {
                *out = SymKind(1);
                return 0;
            }
            *out = SymKind(7);
            return 0;
        }
        switch (subtype) {
        case 1:
            if (sym->flags & 0x20000000) {
                *out = SymKind(3);
                return 0;
            }
            *out = SymKind(2);
            return 0;
        case 2:
            *out = SymKind(1);
            return 0;
        }
        if (sym->flags & 0x20000000) {
            *out = SymKind(3);
            return 0;
        }
        *out = SymKind(4);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}

class rwlock {
public:
    void AcquireShared();
    void Release();
};
extern rwlock *global_symtab_lock;
struct AutoReadLock {
    rwlock *lock;
    bool locked;
    ~AutoReadLock() { if (locked) lock->Release(); }
};

struct tagCOFF_SYM;
template<int Pool, class T> class BTree {
public:
    T **FindCore(unsigned);
};
extern BTree<10, tagCOFF_SYM> *g_103e6fe4;
unsigned __int64 CoffGetSymToken(void *);
