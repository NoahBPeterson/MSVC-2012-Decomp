// ModGetILMap: the IL section of an object file, mapped or promoted on demand (whole-program optimisation). From
// mod.obj.
// build: /EHs-c-

struct tagILMAP {
    char *cursor;           // 0x00
    char *start;            // 0x04
    int size;               // 0x08
};

struct tagFILEMAPLIST {
    tagFILEMAPLIST *next;   // 0x00
    tagFILEMAPLIST *prev;   // 0x04
    unsigned short *name;   // 0x08
    char field_c[8];
    unsigned long base;     // 0x14
    int field_18;           // 0x18
    int offset : 24;        // 0x1c
};

// The sections of an object file: where each is mapped or was copied to, and its state.
struct tagOBJMAPLIST {
    char field_0[0xc];
    char *sectionBase[8];   // 0x0c
    void *views[8];         // 0x2c
    int sectionSize[8];     // 0x4c
    char field_6c[0x20];
    unsigned sizes[8];      // 0x8c
    int states[8];          // 0xac  -1: copied
};

struct tagMOD {
    char field_0[0x250];
    int offset;             // 0x250
};

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);
extern "C" __declspec(dllimport) int __stdcall UnmapViewOfFile(const void *);
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedDecrement)

class rwlock {
    void *lock;             // 0x00
    long count;             // 0x04  the readers, or how often the writer holds it (negative)
    unsigned long owner;    // 0x08  the writer's thread
public:
    void AcquireExclusive()
    {
        unsigned long thread = GetCurrentThreadId();
        if (owner != thread) {
            AcquireSRWLockExclusive(&lock);
            owner = thread;
        }
        count--;
    }
    void Release()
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

class AutoWriteLock {
    rwlock *lock;
    bool held;
public:
    // The file and line of the caller go unread.
    AutoWriteLock(rwlock *l, const char *, int) : lock(l), held(true) { lock->AcquireExclusive(); }
    ~AutoWriteLock() { if (held) lock->Release(); }
};

template <class T, rwlock *&Lock> class LockedAccess {
public:
    T ptr;
};
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapList;      // 0x103049e0
extern LockedAccess<tagFILEMAPLIST *, global_symtab_lock> FileMapListEnd;   // 0x103049d8

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

extern __declspec(thread) tagMOD *tls_850;              // the module
extern AccessControlled<unsigned, ValidateNoWorkerWrite> g_103e7f9c;                             // bytes of mapped views

unsigned roundUp(unsigned size);
void ModRepointILPtrs(unsigned long base);
void LtcgPromoteObj(tagOBJMAPLIST *);
char *LtcgMapILSection(unsigned short *name, tagOBJMAPLIST *, int section, int *size);

// Moves the file to the front of the list.
static __forceinline void PromoteFile(tagFILEMAPLIST *map)
{
    AutoWriteLock guard(global_symtab_lock, 0, 0);
    if (!map->prev)
        return;
    map->prev->next = map->next;
    if (map->next) {
        map->next->prev = map->prev;
    } else {
        FileMapListEnd.ptr = FileMapListEnd.ptr->prev;
        FileMapListEnd.ptr->next = 0;
    }
    map->next = FileMapList.ptr;
    map->prev = 0;
    FileMapList.ptr->prev = map;
    FileMapList.ptr = map;
}

// @ 0x100fb1f0 forced 0,1,2,3,4,5,7,9,10,12,14,15,17,26,27,29,30,31,19,20,22,21,8/6,11,13,16,18,23,24,25,28; frame align on; inline ?AcquireExclusive@rwlock@@QAEXXZ yes; inline ?PromoteFile@@YIXPAUtagFILEMAPLIST@@@Z#1/??1AutoWriteLock@@QAE@XZ#1/?Release@rwlock@@QAEXXZ yes; inline ??1AutoWriteLock@@QAE@XZ#1/?Release@rwlock@@QAEXXZ yes; reg t637 ecx; reg _offset$1 eax; reg _file$1 edi
tagILMAP *ModGetILMap(tagILMAP *map, tagFILEMAPLIST *file, tagOBJMAPLIST *object, int section)
{
    if (Ltcg.value) {
        AutoWriteLock guard(global_symtab_lock, 0, 0);
        if (file->base) {
            for (int i = 0; i < 8; i++) {
                if (object->states[i] == i) {
                    UnmapViewOfFile(object->views[i]);
                    g_103e7f9c.value -= roundUp(object->sizes[i]);
                }
                if (object->states[i] != -1)
                    object->states[i] = -1;
            }
            int current = tls_850->offset;
            __assume(current < 0x1000000);     // keeps the value in a register of its own
            if (file->offset != current) {
                ModRepointILPtrs(file->base);
                int offset = file->offset;
                __assume(offset < 0x1000000);
                tls_850->offset = offset;
            }
            PromoteFile(file);
        } else if (object->states[section] == -1) {
            int used = map->cursor - map->start;
            LtcgPromoteObj(object);
            int size;
            map->start = LtcgMapILSection(file->name, object, section, &size);
            map->cursor = map->start + used;
            map->size = size;
        } else {
            int used = map->cursor - map->start;
            map->start = object->sectionBase[section];
            map->cursor = map->start + used;
            map->size = object->sectionSize[section];
            LtcgPromoteObj(object);
        }
    }
    return map;
}
