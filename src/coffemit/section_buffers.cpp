// build: /Zc:wchar_t- /Ob1
struct tagSYMBOL;
struct _IMAGE_RELOCATION;
struct DATABUF {
    DATABUF *next;
    int field_4;
    unsigned size;
    void *data;
    char field_10[8];
    tagSYMBOL *symbol;
    unsigned field_1c;
    _IMAGE_RELOCATION *CoffGetNextReloc();
};
struct tagIFILE { DATABUF *first; };
struct tagCOFF_PHYSSECT {
    char field_0[0xc];
    tagIFILE *file;
    char field_10[0x1c];
    unsigned long relocations;
};
struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *physical;
    char field_4[8];
    unsigned long offset;
    unsigned index;
    unsigned short flags;
};
extern __declspec(thread) tagCOFF_VIRTSECT *tls_58e4;
extern __declspec(thread) long tls_58e8;
extern __declspec(thread) tagIFILE *tls_58ec;
extern __declspec(thread) DATABUF *tls_ca04;
extern __declspec(thread) unsigned tls_dd24;
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
class rwlock {
    void *lock;
    long count;
    unsigned long owner;
public:
    __forceinline void AcquireShared()
    {
        unsigned long thread = GetCurrentThreadId();
        if (count < 0 && owner == thread)
            --count;
        else {
            AcquireSRWLockShared(&lock);
            _InterlockedIncrement(&count);
        }
    }
    void Release();
};
extern rwlock *global_symtab_lock;
template<int Pool, class T> class BTree {
    T **FindCore(unsigned);
public:
    T *Find(unsigned);
    __forceinline T *FindLocked(unsigned index)
    {
        rwlock *lock = global_symtab_lock;
        lock->AcquireShared();
        T **slot = FindCore(index);
        lock->Release();
        return *slot;
    }
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_VIRTSECT> *, ValidateNoWorkerWrite> g_103e6fdc;
unsigned long IfileSize(tagIFILE *);
DATABUF *IfileAllocFixedBuf(unsigned long, int);
void *p2malloc(unsigned);
__declspec(noreturn) void assert(const unsigned short *, int);
void CoffEmitRelocationCommon(_IMAGE_RELOCATION *, tagSYMBOL *, unsigned long, unsigned long, unsigned short);

// @ 0x1011b0b0 forced 0,3,4,5,6,8,1,2,7
long CoffSetSection(long index)
{
    tagCOFF_VIRTSECT *section = g_103e6fdc.value->FindLocked(index);
    if (!section || !(section->flags & 2))
        return 0;
    long previous = tls_58e8;
    tls_58e8 = index;
    tls_58e4 = section;
    tls_58ec = section->physical->file;
    return previous;
}

// @ 0x1011af00 forced 0,1,3,5,6,8,2,7/4
unsigned long CoffGetOffset(long index)
{
    tagCOFF_VIRTSECT *section;
    if (!index) {
        section = tls_58e4;
        g_103e6fdc.value->Find(tls_58e8);
    } else {
        section = g_103e6fdc.value->Find(index);
    }
    if (!section)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x74a);
    if (section->flags & 1)
        return IfileSize(section->physical->file) + section->offset;
    return 0;
}

// @ 0x1011ae80 forced 0,1,3,5,6,8,2,7,4
DATABUF *CoffGetDataBuffer(tagSYMBOL *sym, int allocate)
{
    DATABUF *buf;
    for (buf = tls_ca04; buf; buf = buf->next)
        if (buf->symbol == sym)
            break;
    if (!buf) {
        buf = IfileAllocFixedBuf(0, 1);
        buf->symbol = sym;
        buf->field_1c = tls_dd24;
        buf->next = tls_ca04;
        tls_ca04 = buf;
    }
    if (allocate && !buf->data)
        buf->data = p2malloc(buf->size);
    return buf;
}

// @ 0x1011a5f0 forced 0,2,1; frame align pad
void CoffEmitRelocation(tagSYMBOL *sym, unsigned long offset, unsigned long value, unsigned short type)
{
    tagCOFF_VIRTSECT *section = tls_58e4;
    tagCOFF_PHYSSECT *physical = section->physical;
    tagIFILE *file = physical->file;
    DATABUF *buf = file->first;
    if (!buf) {
        file->first = buf = IfileAllocFixedBuf(40, 0);
        buf->next = buf;
    }
    _IMAGE_RELOCATION *reloc = buf->CoffGetNextReloc();
    offset += CoffGetOffset(0);
    offset -= section->offset;
    ++physical->relocations;
    CoffEmitRelocationCommon(reloc, sym, offset, value, type);
}
