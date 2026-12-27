// build: /Zc:wchar_t-
// The end of an object file (coff.obj): every section is aligned and padded, then the file is closed.
// @ 0x10121620 forced 0,10,12,13,14,15,16,19,20,21,24,25,26,27,29,30,31,32,33,36,37,38,39,40,43,44,45,46,48,49,50,51,52,55,56,57,59,60,62,64,65,1,3,4,7,8,9,11,28,47,63,66,67,69,70,71,74,75,76,77,2~,72,73,61,58/5,6,17,18,22,23,34,35,41,42,53,54,68; frame align pad; cse L24#1 off
#include "context.h"
#include "mainmod.h"
extern "C" long _InterlockedIncrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement)
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedDecrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);
extern "C" __declspec(dllimport) int __cdecl fclose(struct _iobuf *);

class rwlock {
    void *lock;
    long count;
    unsigned long owner;
public:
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

struct FileBuffer {
    FileBuffer *next;
    unsigned long used;                             // 0x04
};
struct tagIFILE {
    FileBuffer *first;
    unsigned long size;                             // 0x04
    FileBuffer *current;                            // 0x08
};
struct tagCOFF_PHYSSECT {
    char field_0[0xc];
    tagIFILE *file;                                 // 0x0c
};
struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *physical;
    char *name;                                     // 0x04
    unsigned long characteristics;                  // 0x08
    unsigned long offset;                           // 0x0c
    unsigned index;                                 // 0x10
    unsigned short flags;                           // 0x14: 1 has contents, 2 can be the current section
};

// A node of the index tree: its base index, then children (or the items, in a leaf).
struct BNode {
    unsigned index;
    void *items[1];                                 // 0x04
};
template<int Pool, class T> class BTree {
    void *root;
    unsigned count;
    unsigned field_8;
    unsigned height;                                // 0x0c
    unsigned leafSize;
    unsigned nodeSize;
    unsigned leafBits;                              // 0x18
    unsigned nodeBits;                              // 0x1c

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
public:
    __forceinline T *Find(unsigned index)
    {
        rwlock *lock = global_symtab_lock;
        lock->AcquireShared();
        T **slot = FindCore(index);
        lock->Release();
        return *slot;
    }
};
template<class T, class V> class AccessControlled {
    public: T value;
public:
    operator T() const { return value; }
    void operator=(T v) { value = v; }
};
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_VIRTSECT> *, ValidateNoWorkerWrite> g_103e6fdc;     // the sections by number

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    unsigned long size;                             // 0x18: of the section
    char field_1c[0x27];
    unsigned alignment;                             // 0x43
    char field_47[5];
    unsigned char kind;                             // 0x4c
    char field_4d;
    long section;                                   // 0x4e
    unsigned long characteristics;                  // 0x52
};
#pragma pack(pop)

struct section_s {
    section_s *next;
    tagSYMBOL *symbol;
};
class rwlock;
extern rwlock *global_symtab_lock;
template <class T, rwlock *&Lock> class LockedAccess { public: T value; };
extern LockedAccess<section_s *, global_symtab_lock> g_103e5f60[16];    // the sections, by name

class ValidateNoWorkerWrite;
struct _iobuf;
extern AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM, CilToObjPass, FWvmSafe, ObjDirty;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> Obj;
// The flags of the intermediate language, as in ltcg/module.cpp.

__declspec(noreturn) void assert(const unsigned short *, int);
long coff_sectid(tagSYMBOL *);
unsigned long coff_scn_align(unsigned);
void CoffCloseAllSections();
void CoffTerm();
void CoffCleanupTmpFile();
void CoffDeleteSections();
void LtcgWriteCilObjHeader(_iobuf *, unsigned long, unsigned long);
unsigned long coff_gettime();
void IfilePutNbytes(const char *, unsigned, int);

static __forceinline unsigned long IfileSize(tagIFILE *file)
{
    return file->size + (file->current ? file->current->used : 0);
}

// CoffSetSection, inlined.
static __forceinline void SetSection(long index)
{
    tagCOFF_VIRTSECT *section = g_103e6fdc.value->Find(index);
    if (section && (section->flags & 2)) {
        tlsContext.tls_58e8 = index;
        tlsContext.section = section;
        tlsContext.tls_58ec = section->physical->file;
    }
}

// CoffGetOffset, inlined.
static __forceinline unsigned long GetOffset(long index)
{
    tagCOFF_VIRTSECT *section = g_103e6fdc.value->Find(index);
    if (!section)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x74a);
    if (section->flags & 1)
        return IfileSize(section->physical->file) + section->offset;
    return 0;
}

static __forceinline void FillBytes(char byte, unsigned count)
{
    IfilePutNbytes(&byte, count, 1);
}

// Makes the segment's section current and pads it to the segment's size.
static __forceinline void PadSection(tagSYMBOL *segment)
{
    long index = coff_sectid(segment);
    SetSection(index);
    unsigned long offset = GetOffset(index);
    if (offset < segment->size)
        FillBytes(0, segment->size - offset);
}

// Adds the segment's alignment to its section's characteristics.
static __forceinline void AlignSection(tagSYMBOL *segment)
{
    long index = segment->section;
    unsigned long alignment = coff_scn_align(segment->alignment);
    g_103e6fdc.value->Find(index)->characteristics |= alignment;
}

void coff_end()
{
    for (int i = 0; i < 16; i++) {
        for (section_s *node = g_103e5f60[i].value; node; node = node->next) {
            tagSYMBOL *segment = node->symbol;
            int kind = segment->kind;
            if (kind == 0x1d && !segment->section)
                continue;
            if (!(segment->characteristics & 0xf00000))
                AlignSection(segment);
            __assume(kind < 0x100);                 // for the bytes: keeps kind in its register up to here
            if (segment->size)
                PadSection(segment);
        }
    }
    CoffCloseAllSections();
    if (!P2IsCOM) {
        CoffTerm();
        CoffCleanupTmpFile();
        CoffDeleteSections();
        if (CilToObjPass) {
            int flags = MainMod.flags398;
            unsigned long header = (unsigned char)flags >> 1 & 1;
            header |= ((unsigned char)flags & 1) << 1;
            header |= FWvmSafe ? 4 : 0;
            header |= (flags & 8) && flags >= 0 ? 8 : 0;
            LtcgWriteCilObjHeader(Obj, coff_gettime(), header);
        }
        fclose(Obj);
    }
    ObjDirty = 0;
}
