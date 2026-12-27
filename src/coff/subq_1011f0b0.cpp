// build: ltcg /O2 /Zc:wchar_t-
// Writes one static initializer into the object file (coff.obj).
struct tagMOD;
struct tagIFILE;

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;                 // 0x04
    char field_8[0x10];
    unsigned offset;            // 0x18
    int field_1c;
    unsigned flags;             // 0x20
    long index;                 // 0x24
    char field_28[0xc];
    unsigned char storage;      // 0x34
    char field_35[6];
    unsigned flags_3b;          // 0x3b: 0x400: imported
    char field_3f[4];
    int alignment;              // 0x43
    int field_47;
    unsigned char comdat;       // 0x4b: 7: the segment is a COMDAT
    unsigned char segmentClass; // 0x4c
    unsigned char flags_4d;     // 0x4d: 4: the alignment is set already
    long section;               // 0x4e
    char field_52[0xc];
    tagSYMBOL *comdatOwner;     // 0x5e
    unsigned char comdatKind;   // 0x62
};

// One initializer. What stands at 0x08 depends on the kind.
struct initil {
    int kind;                   // 0x00
    initil *next;
    union {
        int type;               // 0x08: 5: floating point, 6: bytes
        unsigned long key;      //       of a symbol
        int length;
        char alignment;
    };
    union {
        unsigned short size;    // 0x0c
        long offset;
        struct {
            short field_c;
            union {
                char byteValue; // 0x0e
                unsigned short shortValue;
                unsigned long longValue[2];
                const char *bytes;
            };
        };
        struct {
            int field_c_;
            char addressSize;   // 0x10
        };
    };
    int field_16;
    int count;                  // 0x1a
};

struct _IMAGE_RELOCATION {
    unsigned long address;
    unsigned long index;
    unsigned short type;
};
#pragma pack(pop)

struct tagCOFF_RELOC {
    int count;
    int capacity;
    tagCOFF_RELOC *next;
    _IMAGE_RELOCATION records[1];   // 0x0c
};

struct DATABUF {
    DATABUF *next;
    int size;
    char field_8[8];
    tagCOFF_RELOC *relocs;      // 0x10
};

struct tagIFILE {
    DATABUF *first;
    unsigned written;           // 0x04
    tagIFILE *previous;         // 0x08
};

struct tagCOFF_VIRTSECT;
struct tagCOFF_PHYSSECT {
    tagCOFF_PHYSSECT *next;
    tagCOFF_VIRTSECT *section;
    int field_8;
    tagIFILE *file;             // 0x0c
    char field_10[0x1c];
    unsigned long relocations;  // 0x2c
};

struct tagCOFF_VIRTSECT {
    tagCOFF_PHYSSECT *physical;
    char field_4[8];
    unsigned long offset;       // 0x0c
    unsigned index;
    unsigned short flags;       // 0x14: 1: has data, 2: open
};

struct ThreadState {
    char field_0[0x848];
    tagMOD *module;             // 0x848
    char field_854[0x58e4 - 0x854];
    tagCOFF_VIRTSECT *section;  // 0x58e4
    long sectionIndex;          // 0x58e8
    tagIFILE *file;             // 0x58ec
    char field_58f0[8];
    _IMAGE_RELOCATION *relocation;  // 0x58f8
    char field_58fc[0x123f4 - 0x58fc];
    int managed;                // 0x123f4
};
// The state stands 8 bytes into the block of the thread.
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

extern "C" long _InterlockedIncrement(volatile long *);
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);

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
            --count;
        } else {
            AcquireSRWLockShared(&lock);
            _InterlockedIncrement(&count);
        }
    }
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
    unsigned index;
    void *items[1];
};

template<int Pool, class T> class BTree {
    void *root;
    unsigned count;
    unsigned field_8;
    unsigned height;            // 0x0c
    unsigned leafSize;
    unsigned nodeSize;
    unsigned leafBits;          // 0x18
    unsigned nodeBits;          // 0x1c

    __forceinline T **FindCore(unsigned index)
    {
        unsigned level = height;
        unsigned shift = field_8;
        BNode *node = (BNode *)root;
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

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_VIRTSECT> *, ValidateNoWorkerWrite> g_103e6fdc;
class ValidateNoWorkerWrite;
extern AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;        // allocates

__declspec(noreturn) void assert(const unsigned short *, int);
__declspec(noreturn) void __cdecl fatal(int, ...);
tagSYMBOL *symlook(unsigned long, tagMOD *);
tagSYMBOL *get_nonimport(tagSYMBOL *);
unsigned short *cxx_undnamew(char *, int);
void __cdecl CoffWriteLong(unsigned long);
void IfilePutNbytes(const char *, unsigned, int);
DATABUF *IfileAllocFixedBuf(unsigned long, int);
unsigned long CoffGetOffset(long);
unsigned short coff_GetFixOffsetType(tagSYMBOL *, unsigned short);
unsigned long coff_fixup_helper(tagSYMBOL *, unsigned short, unsigned char);
void CoffEmitRelocation(tagSYMBOL *, unsigned long, unsigned long, unsigned short);
void HashRelocInsert(tagSYMBOL *, _IMAGE_RELOCATION *);
void coff_fixTokenOffset(unsigned long, tagSYMBOL *, unsigned char);
void coff_fixWvmoffset(unsigned long, tagSYMBOL *, tagSYMBOL *, tagSYMBOL *, int);
void coff_fixX8664offset32nb(unsigned long, tagSYMBOL *);
int GetSegmentType(tagSYMBOL *);
int GetSegmentAlign(int, tagSYMBOL *, int);
int SsrMapSectionAttributes(tagSYMBOL *, char **, unsigned long *);
long CoffCreateSection(char *, unsigned long, int);
long CoffCreateComdatSection(char *, unsigned long, unsigned char, long, int);
unsigned char coff_comdat_type(unsigned char);
long coff_sectid(tagSYMBOL *);
int CoffOpenSection(long, unsigned long, tagSYMBOL *);
struct section_s *add_section(tagSYMBOL *);
tagSYMBOL *SsrFindInitializerSeg(tagSYMBOL *);
void CoffRecreateSection(tagSYMBOL *);

// The __assume keeps each read of a member apart, as in the original.
static __forceinline int Storage(tagSYMBOL *sym)
{
    int storage = sym->storage;
    __assume(sym != 0);
    return storage;
}

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

static __forceinline int IsImported(tagSYMBOL *sym)
{
    int imported = sym->flags_3b >> 10 & 1;
    __assume(sym != 0);
    return imported;
}

static __forceinline unsigned char Comdat(tagSYMBOL *seg)
{
    unsigned char comdat = seg->comdat;
    __assume(seg != 0);
    return comdat;
}

static __forceinline unsigned long IfileSize(tagIFILE *file)
{
    unsigned before = (unsigned)file->previous;     // one variable for both, as in the original
    if (before)
        before = file->previous->written;
    return file->written + before;
}

static __forceinline unsigned long OffsetIn(tagCOFF_VIRTSECT *section)
{
    if (!section)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x74a);
    if (section->flags & 1)
        return IfileSize(section->physical->file) + section->offset;
    return 0;
}

// CoffGetOffset, inlined.
static __forceinline unsigned long GetOffset(long index)
{
    tagCOFF_VIRTSECT *section;
    if (!index) {
        ThreadState *state = State();
        section = state->section;
        index = state->sectionIndex;
        tagCOFF_VIRTSECT *open = g_103e6fdc.value->Find(index);
        __assume(open == section);                  // keeps the walk through the tree, whose result nothing else reads
    } else {
        section = g_103e6fdc.value->Find(index);
    }
    return OffsetIn(section);
}

// CoffSetSection, inlined.
static __forceinline void SetSection(long index)
{
    tagCOFF_VIRTSECT *section = g_103e6fdc.value->Find(index);
    if (section && (section->flags & 2)) {
        tls_0.state.sectionIndex = index;
        tls_0.state.section = section;
        tls_0.state.file = section->physical->file;
    }
}

static __forceinline void FillBytes(char byte, unsigned count)
{
    IfilePutNbytes(&byte, count, 1);
}

static __forceinline void WriteShort(unsigned short number)
{
    IfilePutNbytes((char *)&number, 2, 0);
}

// The bytes a record asks for behind its 4-byte address.
static __forceinline int PaddingAfterAddress(initil *rec)
{
    int padding = rec->addressSize - 4;
    __assume(rec != 0);
    return padding;
}

static __forceinline tagCOFF_RELOC *GetNextReloc(tagCOFF_RELOC *chunk)
{
    if (!chunk || chunk->count == chunk->capacity) {
        int capacity = chunk ? chunk->capacity * 2 : 10;
        tagCOFF_RELOC *added = (tagCOFF_RELOC *)g_103e6fb4.value(capacity * 10 + 12);
        added->count = 0;
        added->capacity = capacity;
        if (!chunk) {
            added->next = added;
        } else {
            added->next = chunk->next;
            chunk->next = added;
        }
        chunk = added;
    }
    chunk->count++;
    return chunk;
}

// A relocation of type 3 (relative to the image) at the end of the open section.
static __forceinline void EmitImageRelative(tagSYMBOL *sym)
{
    long index = sym->index;
    tagCOFF_VIRTSECT *section = tls_0.state.section;
    tagCOFF_PHYSSECT *physical = section->physical;
    tagIFILE *file = physical->file;
    DATABUF *buf = file->first;
    if (!buf) {
        file->first = buf = IfileAllocFixedBuf(0x28, 0);
        buf->next = buf;
    }
    tagCOFF_RELOC *chunk = buf->relocs = GetNextReloc(buf->relocs);
    _IMAGE_RELOCATION *record = &chunk->records[chunk->count - 1];
    unsigned long offset = GetOffset(0) - section->offset;
    ++physical->relocations;
    tls_0.state.relocation = record;
    record->address = offset;
    record->index = index;
    record->type = 3;
    if (!index)
        HashRelocInsert(sym, record);
}

// Read on its own, like the members above.
static __forceinline unsigned char ComdatKind(tagSYMBOL *seg)
{
    unsigned char kind = seg->comdatKind;
    __assume(seg != 0);
    return kind;
}

// Stands in for the real one (0x10123640, src/p2symtab/subq_10123640.cpp), which picks the name and the flags by the
// section's type. Like it, this one keeps neither pointer; with that in sight the build reads `flags` once, into edi.
// With the real body copied here the function is byte-exact too, with the same forced lines; that takes 183 more lines,
// nearly all of that file, so the short one stays.
__declspec(noinline) int SsrMapSectionAttributes(tagSYMBOL *seg, char **name, unsigned long *flags)
{
    *name = seg->name;
    *flags = seg->flags;
    return 0;
}

static __forceinline long OpenSegment(tagSYMBOL *seg)
{
    char *name;
    unsigned long flags;
    int type = GetSegmentType(seg);
    if (!(seg->flags_4d & 4))
        seg->alignment = GetSegmentAlign(type, seg, 0);
    SsrMapSectionAttributes(seg, &name, &flags);
    long index;
    if (Comdat(seg) == 7) {
        long owner;
        if (seg->comdatKind == 5)
            owner = coff_sectid(seg->comdatOwner);
        else if (seg->comdatKind == 8)
            owner = seg->comdatOwner->index;
        else
            owner = 0;
        index = CoffCreateComdatSection(name, flags | 0x1000, coff_comdat_type(ComdatKind(seg)), owner, 0);
    } else {
        index = CoffCreateSection(name, flags, 0);
    }
    seg->section = index;
    CoffOpenSection(index, flags, seg);
    add_section(seg);
    return index;
}

// Writes the initializer `rec` of `var` at its place in the segment `seg`. Returns the number of bytes.
// @ 0x1011f0b0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,86,87,42,43,94,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,68,69,70,71,44,45,46,47,91,72,73,74,75,76,77,78,79,80,81,82,83,84,85,98,99,100,101,109,88,89,90,120,119,96,92,93,95,121,122,102,103,104,105,123,107,108,110,118,67,111,112,113,114,115,116,97,117,106/124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156; frame align pad+callee; conv ?CoffCreateSection@@YIJPADKH@Z dead=2; conv ?CoffCreateComdatSection@@YIJPADKEJH@Z dead=4; conv ?coff_fixWvmoffset@@YIXKPAUtagSYMBOL@@00H@Z dead=0,2,3; conv ?coff_fixX8664offset32nb@@YIXKPAUtagSYMBOL@@@Z dead=0; conv ?cxx_undnamew@@YIPAGPADH@Z dead=1; counts entry=10000000 fill L3#1=9988843/11157 L9#1=9998999/1001 L13#1=9999972/28 @59=13883 @60=5486118 L30#1=5489156/22 L48#1=42084/2952948 @57=5486118 @58=3060 L98#1=3155875/412557 L108#1=819523/25632 L108#3=845155/0 L123#1=845155/0 L125#1=3381/841774 L125#2=839999/1775 L129#1=839930/69 L137#1=823531/16468 L140#1=1690/843465 L98#2=412557/0 L137#2=14543/1925 L5#1=22/11110 L5#2=11109/1 v@1=2:5500001,4:845155,8:84516,12:3568432,14:939,16:939 vflags@1=2 v@2=2:1382902,4:950376,6:2995032,8:160846 vflags@2=2 v@4=2:399647,5:445508; prio _owner$1 69; prio t1714 92; prio _var$1 94; prio _sym$1#1 95; prio _bytes$1 99; prio t1717 100; prio _file$1 102; prio _buf$1 104; prio s2011 109; prio _physical$1 115; prio _fill$1 120; prio t1716 126; prio _lock$1#3 135; prio _size$1 135; reg _var$1#1 edx; reg _offset$1#4 eax; reg _offset$1#5 eax; slot _zero 8; order 33 2 < 15; lines docs/forced/1011f0b0.txt
long coff_initrec(initil *rec, tagSYMBOL *var, tagSYMBOL *seg, int managedFlags)
{
    char fill = 0;
    if (seg->segmentClass == 0x1d && (var->flags & 0x20)) {
        tagSYMBOL *initializers = SsrFindInitializerSeg(seg);
        if (initializers && initializers->offset > 0)
            CoffRecreateSection(initializers);
    }
    long section = seg->section;
    if (!section)
        section = OpenSegment(seg);
    SetSection(section);
    unsigned long at = OffsetIn(g_103e6fdc.value->Find(section));
    if (at < seg->offset) {
        char zero = 0;
        IfilePutNbytes(&zero, seg->offset - at, 1);
    }

    long size;                                      // the number of bytes the record puts into the section
    switch (rec->kind) {
    case 1: {
        int count = rec->count;
        size = 0;
        for (; count > 0; size += rec->size, --count) {
            const char *bytes;
            union {                                 // a value of one or two bytes, on its way to the file
                char byte;
                unsigned long number;
            } value;
            unsigned length;
            if (rec->type == 6) {
                bytes = rec->bytes;
                length = rec->size;
            } else {
                switch (rec->size) {
                case 1:
                    value.byte = rec->byteValue;
                    IfilePutNbytes(&value.byte, count, 1);
                    if (count > 1)
                        size += (count - 1) * rec->size;
                    count = 0;
                    continue;
                case 2:
                    value.number = rec->shortValue;
                    length = 2;
                    bytes = (char *)&value;
                    break;
                case 4:
                    if (rec->type != 5) {
                        CoffWriteLong(rec->longValue[0]);
                        continue;
                    }
                    length = 4;
                    bytes = (char *)rec->longValue;
                    break;
                case 8:
                    if (rec->type != 5) {
                        CoffWriteLong(rec->longValue[0]);
                        CoffWriteLong(rec->longValue[1]);
                        continue;
                    }
                    length = 8;
                    bytes = (char *)rec->longValue;
                    break;
                default:
                    __assume(0);
                }
            }
            IfilePutNbytes(bytes, length, 0);
        }
        break;
    }

    case 0x10:
        switch (rec->size) {
        case 1:
            FillBytes(rec->byteValue, 1);
            break;
        case 2:
            WriteShort(rec->shortValue);
            break;
        case 4:
            CoffWriteLong(rec->longValue[0]);
            break;
        case 8:
            CoffWriteLong(rec->longValue[0]);
            CoffWriteLong(rec->longValue[1]);
            break;
        default:
            __assume(0);
        }
        size = rec->size;
        break;

    case 0x12: {
        size = rec->addressSize;
        tagSYMBOL *sym = symlook(rec->key, tls_0.state.module);
        long offset = rec->offset;
        if (sym->storage != 3 && IsImported(sym))
            sym = get_nonimport(sym);
        EmitImageRelative(sym);
        CoffWriteLong(offset);
        break;
    }

    case 2: {
        size = rec->addressSize;
        tagSYMBOL *sym = symlook(rec->key, tls_0.state.module);
        if ((Storage(sym) == 4 || Storage(sym) == 1) && IsImported(sym))
            sym = get_nonimport(sym);
        long offset;
        switch (Storage(sym)) {
        case 3:
            offset = 0;
            break;
        case 1:
            offset = rec->offset;
            offset += 0;                            // keeps the case apart from the default
            break;
        default:
            offset = rec->offset;
            break;
        }
        if (rec->addressSize < 4)
            fatal(0x137, cxx_undnamew(var->name, 0), rec->addressSize);
        if (seg->segmentClass == 0x10 || seg->segmentClass == 0xe) {
            coff_fixX8664offset32nb(0, sym);
            CoffWriteLong(offset);
        } else {
            if (tls_0.state.managed) {
                coff_fixWvmoffset(0, sym, 0, 0, managedFlags);
            } else {
                unsigned short type = coff_GetFixOffsetType(sym, 1);
                unsigned long fixup = coff_fixup_helper(sym, type, 0);
                CoffEmitRelocation(sym, 0, fixup, type);
            }
            CoffWriteLong(offset);
            if (Storage(sym) == 1 && rec->offset < 0)
                fill = -1;
        }
        if (rec->addressSize > 4)
            FillBytes(fill, PaddingAfterAddress(rec));
        break;
    }

    case 4: {
        size = CoffGetOffset(0) % rec->alignment;
        if (size)
            FillBytes(0, 1);
        break;
    }

    case 8: {
        size = rec->length;
        FillBytes(0, size);
        break;
    }

    case 0x14:
    case 0x1a: {
        size = 4;
        tagSYMBOL *token = symlook(rec->key, State()->module);
        coff_fixTokenOffset(0, token, 0);
        CoffWriteLong(0);
        break;
    }

    default:
        __assume(0);
    }
    return size;
}
