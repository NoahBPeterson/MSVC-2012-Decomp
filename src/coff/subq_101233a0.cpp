// build: /O2
// The segment that belongs to another one, such as the exception data of a COMDAT function (coff.obj).
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" long _InterlockedIncrement(volatile long *);
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma function(memset)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class rwlock {
    void *lock;                 // 0x00
    long count;                 // 0x04: above 0 readers, below 0 the writer
    unsigned long owner;        // 0x08: the writer's thread
public:
    __forceinline void AcquireExclusive()
    {
        unsigned long thread = GetCurrentThreadId();
        if (owner != thread) {
            AcquireSRWLockExclusive(&lock);
            owner = thread;
        }
        --count;
    }
    __forceinline long *Counter() { return &count; }
    __forceinline void Release(long *counter)
    {
        if (*counter > 0) {
            _InterlockedDecrement(counter);
            ReleaseSRWLockShared(&lock);
        } else if (++*counter == 0) {
            owner = 0;
            ReleaseSRWLockExclusive(&lock);
        }
    }
};
extern rwlock *global_symtab_lock;

struct tagMOD;
struct initil {
    char field_0[0x10];
    unsigned long owner;        // 0x10
};
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;            // 0x00
    const char *name;           // 0x04
    tagMOD *module;             // 0x08
    char field_c[0x14];
    unsigned long flags;        // 0x20
    char field_24[4];
    unsigned long key;          // 0x28
    char field_2c[8];
    unsigned char kind;         // 0x34
    unsigned char field_35;
    unsigned char : 4;          // 0x36
    unsigned char field_36_4 : 1;
    unsigned char permanent : 1;
    unsigned char : 2;
    union {                     // 0x37
        initil *init;
        tagSYMBOL *nextSegment;
    };
    union {                     // 0x3b
        const char *className;  // of a segment
        struct {
            unsigned long : 5;
            unsigned long ssrKind : 4;
            unsigned long field_3b_9 : 1;
            unsigned long : 22;
        };
        struct {
            char field_3b[2];
            unsigned short field_3d_0 : 1; // 0x3d
            unsigned short : 15;
        };
    };
    union {                     // 0x3f
        int field_3f;
        struct {
            unsigned char : 5;
            unsigned char field_3f_5 : 1;
            unsigned char : 2;
        };
    };
    unsigned long alignment;    // 0x43
    char field_47[4];
    unsigned char segmentKind;  // 0x4b
    unsigned char sectionType;  // 0x4c
    unsigned char field_4d_0 : 1; // 0x4d
    unsigned char : 7;
    char field_4e[4];
    unsigned long attributes;   // 0x52
    tagSYMBOL *field_56;        // 0x56
    union {
        struct {
            tagSYMBOL *field_5a; // 0x5a
            tagSYMBOL *base;    // 0x5e
        };
        struct {
            char field_5a_[2];
            unsigned long field_5c; // 0x5c
        };
    };
    unsigned char association;  // 0x62

    // With the assertions after the reads, the fields are taken out before they are tested; the kind is read each time.
    __forceinline unsigned getSsrKind() { unsigned v = ((volatile tagSYMBOL *)this)->ssrKind; __assume(this != 0); return v; }
    __forceinline unsigned getBit3b9() { unsigned v = field_3b_9; __assume(this != 0); return v; }
    __forceinline unsigned getBit3d0() { unsigned v = field_3d_0; __assume(this != 0); return v; }
    __forceinline unsigned getBit3f5() { unsigned v = field_3f_5; __assume(this != 0); return v; }
};
#pragma pack(pop)
struct tagMOD {
    char field_0[0x228];
    tagSYMBOL *segments, *tail; // 0x228
    char field_230[0x164];
    unsigned char ownSegments : 1; // 0x394
};
struct tagSYMTAB {
    tagSYMBOL *buckets[0x400];
};
class FESYMMAP {
public:
    int TransferEntry(tagSYMBOL *, unsigned long);
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
template<class T> class InterlockedCounter { public: volatile T value; };
extern InterlockedCounter<unsigned long> Key, L2Key;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> GlobalSegments, GlobalSegmentTail;
extern int g_103ea430;
extern tagSYMTAB Symtab0;
extern const char g_100163e4[], g_100163ec[];
// The thread's block: the free lists of the symbol kinds, the module that is read, the map of the front end's symbols.
struct ThreadState {
    char field_0[0x3bc];
    tagSYMBOL *freeSymbols[0x125]; // 0x3bc
    tagMOD *module;             // 0x850
    int field_854;
    FESYMMAP symbols;           // 0x858
    char field_859[0x5924 - 0x859];
    tagSYMBOL symbol_5924;      // 0x5924
};
extern __declspec(thread) ThreadState tls_0;

enum tagSSR_TYPE { SSR_SEGMENT = 9 };
__declspec(noreturn) void __cdecl fatal(int, ...);
int ssr_sizeof(tagSSR_TYPE);
char *getmem(unsigned, unsigned);
int SsrMapSectionAttributes(tagSYMBOL *, char **, unsigned long *);
tagSYMBOL *ModPutSsr(tagSYMBOL *);
tagSYMBOL *symlook(unsigned long, tagMOD *);
void SsrTryAddEntryPredefinedInfo(tagSYMBOL *);

static __forceinline unsigned long NewKey()
{
    if (!Key.value)
        fatal(0x37);
    unsigned long key = _InterlockedIncrement((volatile long *)&Key.value);
    if (!key)
        fatal(0x37);
    return key - 1;
}

// Read again after the test.
static __forceinline tagSYMBOL *FreeSymbols()
{
    return *(tagSYMBOL *volatile *)&tls_0.freeSymbols[SSR_SEGMENT];
}

static __forceinline tagSYMBOL *NewSegment()
{
    int size = ssr_sizeof(SSR_SEGMENT);
    tagSYMBOL *sym;
    if (FreeSymbols()) {
        sym = tls_0.freeSymbols[SSR_SEGMENT];
        tls_0.freeSymbols[SSR_SEGMENT] = sym->next;
        memset(sym, 0, size);
    } else {
        sym = (tagSYMBOL *)getmem(4, size);
    }
    sym->kind = SSR_SEGMENT;
    sym->module = tls_0.module;
    sym->permanent = 1;
    return sym;
}

static __forceinline void SetKey(tagSYMBOL *sym, unsigned long key)
{
    if (sym->key != key) {
        if (sym->key && key && sym != &tls_0.symbol_5924) {
            tls_0.symbols.TransferEntry(sym, key);
            if ((sym->flags & 0x480) && sym->init)
                sym->init->owner = key;
            if (!Ltcg.value || key < L2Key.value)
                sym->field_36_4 = 0;
        }
        sym->key = key;
    }
}

// SsrFixAaAddressed, inlined.
static __forceinline void FixAddressTaken(tagSYMBOL *sym)
{
    unsigned flags = sym->flags;
    if (flags & 0x2000)
        return;
    if (!g_103ea430) {
        sym->flags = flags | 0x2000;
        return;
    }
    unsigned kind = sym->kind;
    if (kind != 1 && kind != 4)
        return;
    _ReadWriteBarrier();            // keeps the two tests of the kind apart
    if (kind == 1 && (sym->getBit3f5() || (flags & 0x400))) {
        sym->flags = flags | 0x2000;
        return;
    }
    unsigned updated;
    if (kind == 4) {
        if (sym->getBit3d0()) {
            tagSYMBOL *found = symlook(sym->field_5c, sym->module);
            if (found)
                found->flags |= 0x2000;
        }
        updated = sym->flags;
        if (updated & 0x200000) {
            sym->flags = updated | 0x2000;
            return;
        }
    } else if ((flags & 0x200000) && (flags & 0x1000000)) {
        sym->flags = flags | 0x2000;
        return;
    } else {
        updated = *(volatile unsigned *)&flags;     // two variables in the original: not merged with flags
    }
    if (sym->getBit3b9()) {
        sym->flags = updated | 0x2000;
        return;
    }
    if (Ltcg.value && !Fcvtcil.value)
        return;
    unsigned now = sym->kind;
    if (now == 1 && sym->getSsrKind() != 4) {
        sym->flags = updated | 0x2000;
        return;
    }
    _ReadWriteBarrier();            // and these two
    if (now == 4 && sym->getSsrKind() != 3)
        sym->flags = updated | 0x2000;
}

static __forceinline void AddSegment(tagSYMBOL *seg)
{
    tagMOD *module = seg->module;
    if (!module) {
        if (GlobalSegments.value) {
            GlobalSegmentTail.value->nextSegment = seg;
            GlobalSegmentTail.value = seg;
        } else {
            GlobalSegments.value = seg;
            GlobalSegmentTail.value = seg;
        }
    } else if (module->ownSegments) {
        if (module->segments) {
            module->tail->nextSegment = seg;
            module->tail = seg;
        } else {
            module->segments = seg;
            module->tail = seg;
        }
    }
}

static __forceinline tagSYMBOL *PutSegment(tagSYMBOL *given)
{
    tagSYMBOL *sym = given;
    rwlock *lock = global_symtab_lock;
    lock->AcquireExclusive();
    long *counter = lock->Counter();
    unsigned index = sym->key & 0x3ff;
    if (Ltcg.value) {
        sym = ModPutSsr(sym);
    } else {
        sym->next = Symtab0.buckets[index];
        Symtab0.buckets[index] = sym;
    }
    FixAddressTaken(sym);
    if (sym->kind == 4)
        SsrTryAddEntryPredefinedInfo(sym);
    if (sym->kind == SSR_SEGMENT && given == sym)
        AddSegment(sym);
    lock->Release(counter);
    return sym;
}

static __forceinline bool IsDebugType(unsigned char type)
{
    return type == 0 || type == 0x12 || type == 0x1b || type == 0x20 || type == 0x1f;
}

// @ 0x101233a0 open 80% other: with frame align on, a weight for each branch (counts, helpers too), prio 24 and ebx for base, edx for index, prio 10 and edx for kind, ecx for the thread block, ftail L34#10 off and the block order, all agrees but the slots and one instruction: `and eax, 1` (field_3f_5) comes out as `and eax, edx`, as kind is known to be 1 there; in the original the first test of the kind jumps straight to that block, so it has a label. A switch on the kind gives the and, but then tests with dec
tagSYMBOL *new_assocseg(tagSYMBOL *base, tagSYMBOL *seg, int association)
{
    unsigned char type = seg->sectionType;
    unsigned long key = NewKey();
    const char *className = seg->className;
    const char *name = seg->name;
    tagSYMBOL *sym = NewSegment();
    SetKey(sym, key);
    sym->name = name;
    sym->className = className;
    sym->sectionType = type;
    sym->segmentKind = 7;
    sym->association = (unsigned char)association;
    sym->base = base;
    if (association == 5)
        base->field_4d_0 = 1;
    else if (association != 8)
        sym->attributes = base->attributes;
    unsigned long attributes;
    SsrMapSectionAttributes(sym, 0, &attributes);
    sym->attributes = attributes;
    if (!IsDebugType(sym->sectionType))
        sym->alignment = seg->alignment;
    sym->attributes = seg->attributes;
    if (seg->sectionType == 1)
        sym->name = g_100163e4;
    else if (seg->sectionType == 7)
        sym->name = g_100163ec;
    else if (sym->sectionType == 0x12)
        sym->field_5a = new_assocseg(sym, seg->field_5a, 5);
    else if (sym->sectionType == 0x20) {
        sym->field_5a = new_assocseg(base, seg->field_5a, 5);
        sym->field_56 = new_assocseg(base, seg->field_56, 5);
    }
    sym = PutSegment(sym);
    if (association == 5)
        base->field_4d_0 = 1;
    return sym;
}
