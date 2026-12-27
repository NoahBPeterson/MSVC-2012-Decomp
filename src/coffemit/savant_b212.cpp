// Opening a section (coffemit.obj).
// build: /Ob2

// ---------------------------------------------------------------------------
// coffemit.obj

#include <string.h>
#pragma intrinsic(strlen)
extern "C" long _InterlockedIncrement(volatile long *n);
extern "C" long _InterlockedDecrement(volatile long *n);
#pragma intrinsic(_InterlockedIncrement)
#pragma intrinsic(_InterlockedDecrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **lock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **lock);

class rwlock {
public:
    void *lock;               // 0x00
    long count;               // 0x04
    unsigned long owner;      // 0x08
    // Takes the lock for reading. The thread that holds it for writing only counts.
    __forceinline void AcquireShared()
    {
        unsigned long thread = GetCurrentThreadId();
        if (count < 0 && owner == thread) {
            count--;
        } else {
            AcquireSRWLockShared(&lock);
            _InterlockedIncrement(&count);
        }
    }
    // Gives the lock back: a reader while the count is above 0, otherwise the writer.
    __forceinline void Release()
    {
        if (count > 0) {
            _InterlockedDecrement(&count);
            ReleaseSRWLockShared(&lock);
        } else if (++count == 0) {
            owner = 0;
            ReleaseSRWLockExclusive(&lock);
        }
    }
};

extern rwlock *global_symtab_lock;

// A node of the index tree: its base index, then children (or the items, in a leaf).
struct BNode {
    unsigned index;           // 0x00
    void *items[1];           // 0x04
};

template<int Pool, class T> class BTree {
public:
    void *root;               // 0x00
    unsigned count;           // 0x04
    unsigned field_8;         // 0x08
    unsigned height;          // 0x0c
    unsigned leafSize;        // 0x10
    unsigned nodeSize;        // 0x14
    unsigned leafBits;        // 0x18
    unsigned nodeBits;        // 0x1c
    unsigned limit;           // 0x20
    char field_24[12];

    __forceinline T **FindCore(unsigned index)
    {
        unsigned level = height;
        BNode *node = (BNode *)root;
        unsigned shift = field_8;
        while (level > 1) {
            node = (BNode *)node->items[(index - node->index) >> shift];
            --level;
            shift -= level > 1 ? leafBits : nodeBits;
        }
        return (T **)&node->items[index - node->index];
    }
    __forceinline T *Find(unsigned index)
    {
        rwlock *lock = global_symtab_lock;
        lock->AcquireShared();
        T **slot = FindCore(index);
        lock->Release();
        return *slot;
    }
    __forceinline unsigned Append(T *item)
    {
        unsigned index = count++;
        Add(index, item);
        return index;
    }
private:
    void Add(unsigned index, T *item);
};

struct tagIFILE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x4d];
    unsigned char flag_0 : 1; // 0x4d
    unsigned char deferred : 1;
    char field_4e[0x19];
    tagIFILE *file;           // 0x67
};
#pragma pack(pop)

struct tagIFILE {
    void *tail;               // 0x00
    unsigned size;            // 0x04
    unsigned field_8;         // 0x08
    tagIFILE *next;           // 0x0c
    tagSYMBOL *section;       // 0x10
};

struct tagCOFF_VIRTSECT;
struct tagCOFF_PHYSSECT {
    tagCOFF_PHYSSECT *next;    // 0x00
    tagCOFF_VIRTSECT *section; // 0x04
    unsigned symbolIndex;     // 0x08
    tagIFILE *file;           // 0x0c
    unsigned long size;       // 0x10
    char field_14[0x10];
    unsigned index;           // 0x24
    unsigned short flags;     // 0x28
    char field_2a[6];
    unsigned long stringIndex; // 0x30
    char field_34[4];
};

struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *physical; // 0x00
    char *name;               // 0x04
    unsigned long flags;      // 0x08
    unsigned long size;       // 0x0c
    unsigned index;           // 0x10
    unsigned short flags_14;  // 0x14
    unsigned char field_16;
    char pad_17;
    long field_18;
    unsigned field_1c;
};

struct tagCOFF_SYM {
    int field_0;              // 0x00
    int field_4;              // 0x04
    tagSYMBOL *symbol;        // 0x08
    void *field_c;            // 0x0c
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
template<class T, rwlock *&Lock> class LockedAccess { public: T value; };

extern AccessControlled<BTree<10, tagCOFF_VIRTSECT> *, ValidateNoWorkerWrite> g_103e6fdc;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;
extern AccessControlled<BTree<10, tagCOFF_PHYSSECT> *, ValidateNoWorkerWrite> g_103e6fe0;
extern AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e6fb0;
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e6fc4;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e6fd8;      // number of open sections
extern AccessControlled<tagIFILE *, ValidateNoWorkerWrite> g_103e6ff0;
extern AccessControlled<tagIFILE *, ValidateNoWorkerWrite> g_103e6fec;
extern LockedAccess<int, global_symtab_lock> NumberOfSections;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil, ECoff;
__declspec(noreturn) void __cdecl fatal(int, ...);
__forceinline void CoffCheckNumberOfSections(long count)
{
    if ((!Ltcg.value || Fcvtcil.value) && count > 0xfeff && !ECoff.value) {
        fatal(0x80);
    }
}
unsigned long __fastcall CoffAddString(char *text, int length);

// @ 0x10122530 forced 0,3,4,5,6,8,9,10,11,12,15,17,18,21,23,25,27,29,31,34,35,37,38,39,40,42,43,44,26,7,30,32,33,28,41,16/1,2,13,14,19,20,22,24,36
int __fastcall CoffOpenSection(long index, unsigned long flags, tagSYMBOL *sym)
{
    tagCOFF_VIRTSECT *section = g_103e6fdc.value->Find(index);
    if (!section)
        return 0;
    if (section->flags_14 & 2)
        return 0;
    if (section->flags_14 & 1) {
        if ((section->flags & 0x1000) || g_103e6fc4.value)
            return 0;
    }
    if (g_103e6fb0.value == 3 && g_103e6fd8.value >= 1)
        return 0;
    tagCOFF_PHYSSECT *last = section->physical;
    if (!last || (last->flags & 1)) {
        tagCOFF_PHYSSECT *phys = (tagCOFF_PHYSSECT *)g_103e6fb4.value(0x38);
        phys->flags = 0;
        int deferred = (flags & 0xc0000080) == 0xc0000080;
        __assume(sym != 0); // Keeps the test apart from the use of its result.
        if (sym->file) {
            phys->file = sym->file;
        } else {
            tagIFILE *file = (tagIFILE *)g_103e6fb4.value(0x14);
            file->section = sym;
            sym->deferred = deferred;
            sym->file = file;
            file->size = 0;
            file->tail = 0;
            file->field_8 = 0;
            if (!g_103e6fec.value)
                g_103e6ff0.value = file;
            file->next = g_103e6fec.value;
            g_103e6fec.value = file;
            CoffCheckNumberOfSections(++NumberOfSections.value);
            phys->file = file;
        }
        phys->section = section;
        if (last) {
            phys->next = last->next;
            last->next = phys;
            section->physical = phys;
            section->size += last->size;
        } else {
            phys->next = phys;
            section->size = 0;
            section->physical = phys;
        }
        tagCOFF_SYM *entry = (tagCOFF_SYM *)g_103e6fb4.value(0x10);
        entry->field_0 = 2;
        entry->field_c = phys;
        entry->symbol = sym;
        unsigned i = g_103e6fe4.value->Append(entry);
        phys->symbolIndex = i;
        char *name = phys->section->name;
        int len = (int)strlen(name);
        if (len > 8)
            phys->stringIndex = CoffAddString(name, len);
        tagCOFF_SYM *entry2 = (tagCOFF_SYM *)g_103e6fb4.value(0x10);
        entry2->field_0 = 6;
        g_103e6fe4.value->Append(entry2);
        phys->index = g_103e6fe0.value->Append(phys);
    }
    section->flags_14 |= 3;
    ++g_103e6fd8.value;
    return 1;
}
