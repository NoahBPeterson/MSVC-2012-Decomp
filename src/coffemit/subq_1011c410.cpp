// build: ltcg
// Attaching the data buffers that were kept back to their segments (coffemit.obj).
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void **);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void *__cdecl memset(void *, int, unsigned);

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
    void Release();
};
extern rwlock *global_symtab_lock;

struct tagIFILE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    unsigned long size;         // 0x18: of the segment
    char field_1c[4];
    unsigned long flags;        // 0x20
    char field_24[0x12];
    unsigned char : 5;          // 0x36
    unsigned char emitFlag : 1;
    unsigned char : 2;
    char field_37[0x14];
    unsigned char segmentKind;  // 0x4b
    unsigned char segmentClass; // 0x4c
    unsigned char : 3;          // 0x4d
    unsigned char hasBuffers : 1;
    unsigned char : 4;
    char field_4e[0x10];
    tagSYMBOL *base;            // 0x5e
    unsigned char association;  // 0x62
    char field_63[4];
    tagIFILE *file;             // 0x67
};
#pragma pack(pop)

struct DATABUF {
    DATABUF *next;              // 0x00: a ring; the segment's file points to the last one
    unsigned size;              // 0x04
    int field_8;
    void *data;                 // 0x0c
    int field_10;
    unsigned char isSymbol : 1; // 0x14
    tagSYMBOL *segment;         // 0x18
    tagSYMBOL *symbol;          // 0x1c
    bool operator<(const DATABUF &other) const;
};
struct tagIFILE {
    DATABUF *tail;              // 0x00
};

struct tagMOD {
    char field_0[0x398];
    unsigned long target;       // 0x398
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> obj_setcurrent;
extern AccessControlled<int, ValidateNoWorkerWrite> BGIEnabled, Ltcg;

class SymbolEmission {
    friend void CoffAttachDataBuffersToSegments();
    static int CompareSymOrderInternal(tagSYMBOL *, tagSYMBOL *);
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

// The thread's state in one piece: the link decides where it starts.
struct ThreadState {
    char field_f0[0x850 - 0xf0];
    tagMOD *module;             // 0x850
    char field_854[0xca04 - 0x854];
    DATABUF *deferredBuffers;   // 0xca04
};
extern __declspec(thread) ThreadState tls_f0;

int to_be_emitted(tagSYMBOL *, int);
tagIFILE *IfileCreate(int, int, tagSYMBOL *);
unsigned long IfileSize(tagIFILE *);
void IFileUpdateCurUsed(tagIFILE *, unsigned);
DATABUF *IfileAllocFixedBuf(unsigned long, int);
int GetSegmentType(tagSYMBOL *);
int GetSegmentAlign(int, tagSYMBOL *, int);
int SSUpdateAlign(tagSYMBOL *, int);

// Here for its register use: the caller keeps a value in edx over the call (src/emit/segments.cpp has it).
__declspec(noinline) tagSYMBOL *GetSymbolSegment(tagSYMBOL *seg)
{
    volatile tagSYMBOL *fields = seg;
    unsigned char kind = fields->segmentKind;
    _ReadWriteBarrier();
    if (kind == 7 && seg->association != 5 && seg->association != 8)
        seg = seg->base;
    return seg;
}

// The read stays a load of its own because of the assertion.
static __forceinline unsigned char SegmentClass(tagSYMBOL *sym)
{
    unsigned char value = GetSymbolSegment(sym)->segmentClass;
    __assume(sym != 0);
    return value;
}
// Read again for the second comparison: hence the volatile.
static __forceinline unsigned long Target()
{
    return (*(tagMOD *volatile *)&tls_f0.module)->target;
}

// The class is asked for again at every test.
#define IS_DATA_SEGMENT(sym) \
    (SegmentClass(sym) != 0 && SegmentClass(sym) != 0x1b && \
     SegmentClass(sym) != 0x20 && SegmentClass(sym) != 0x1f && \
     SegmentClass(sym) != 0x12)

// @ 0x1011c410 forced 0,1,2,3,4,6,7,8,13,24,25,36,37,38,39,26,27,28,29,30,31,32,33,34,35,5/9,11,10,12,14,15,16,17,18,19,20,21,22,23; frame align on; conv ?IfileCreate@@YIPAUtagIFILE@@HHPAUtagSYMBOL@@@Z dead=0; reg buf edi; reg seg ebx; corder tail < lock
void CoffAttachDataBuffersToSegments()
{
    DATABUF *buf = tls_f0.deferredBuffers;
    while (buf) {
        DATABUF *next = buf->next;
        rwlock *lock = global_symtab_lock;
        tagSYMBOL *seg = buf->segment;
        lock->AcquireExclusive();
        if (SymbolEmission::DeferSymbolEmission.value)
            to_be_emitted(seg, seg->emitFlag);
        else
            obj_setcurrent.value(seg);
        if (!seg->file)
            IfileCreate(0, 0, seg);
        seg->hasBuffers = 1;
        DATABUF *tail = seg->file->tail;
        unsigned long used = IfileSize(seg->file);
        if (used < seg->size) {
            unsigned long gap = seg->size - used;
            DATABUF *fill = IfileAllocFixedBuf(gap, 0);
            fill->size = gap;
            memset(fill->data, 0, gap);
            if (tail) {
                fill->next = tail->next;
                tail->next = fill;
            } else {
                fill->next = fill;
            }
            tail = fill;
            IFileUpdateCurUsed(seg->file, gap);
        }
        int type = GetSegmentType(seg);
        int align = GetSegmentAlign(type, GetSymbolSegment(seg), 1);
        if (BGIEnabled.value && !IS_DATA_SEGMENT(seg)
            && ((Target() & 0x78000000) == 0x20000000 || (Target() & 0x78000000) == 0x28000000)
            && (!Ltcg.value || (buf->symbol->flags & 0x2000)))
            align = 0x10;
        SSUpdateAlign(seg, align);
        if (!tail) {
            buf->next = buf;
            tail = buf;
        } else if (SymbolEmission::DeferSymbolEmission.value && tail->isSymbol && !(*tail < *buf)) {
            DATABUF *prev = tail;
            DATABUF *cur = tail;
            do {
                cur = cur->next;
                if (cur->isSymbol && SymbolEmission::CompareSymOrderInternal(buf->symbol, cur->symbol) == -1) {
                    buf->next = cur;
                    prev->next = buf;
                    break;
                }
                prev = cur;
            } while (cur != tail);
        } else {
            buf->next = tail->next;
            tail->next = buf;
            tail = buf;
        }
        seg->file->tail = tail;
        IFileUpdateCurUsed(seg->file, buf->size);
        seg->size += buf->size;
        lock->Release();
        buf = next;
    }
    tls_f0.deferredBuffers = 0;
}
