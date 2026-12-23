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
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;
};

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
    friend struct CObjectContrib::XObjectContrib;
    T **FindCore(unsigned);
};
extern BTree<10, tagCOFF_SYM> *g_103e6fe4;
unsigned __int64 CoffGetSymToken(void *);

// @ 0x1011af90 forced 0,2,6,1/3,4,5
long __stdcall CObjectContrib::XObjectContrib::TkFile(unsigned __int64 *out)
{
    CObjectContrib *self = owner<CObjectContrib>(this);
    __try {
        unsigned index = self->contribution->index;
        BTree<10, tagCOFF_SYM> *tree = g_103e6fe4;
        tagCOFF_SYM **slot;
        {
            AutoReadLock guard = { global_symtab_lock, true };
            guard.lock->AcquireShared();
            slot = tree->FindCore(index);
        }
        *out = CoffGetSymToken(*slot);
        if (AbortInProgress)
            ExitPass(0x80);
        return 0;
    } __except (ComExceptFilter(GetExceptionCode(), GetExceptionInformation())) {
        return 0x80004004;
    }
}
