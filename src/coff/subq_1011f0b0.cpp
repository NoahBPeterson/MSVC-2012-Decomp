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
__declspec(thread) ThreadBlock tls_block;

extern "C" long _InterlockedIncrement(volatile long *);
extern "C" long _InterlockedDecrement(volatile long *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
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
    // Find for a caller that drops the result.
    __forceinline void Visit(unsigned index)
    {
        rwlock *lock = global_symtab_lock;
        lock->AcquireShared();
        unsigned level = height;
        unsigned shift = field_8;
        BNode *node = (BNode *)root;
        while (level > 1) {
            _ReadWriteBarrier();                    // the original keeps the loop, whose result nothing reads
            node = (BNode *)node->items[(index - node->index) >> shift];
            --level;
            shift -= level > 1 ? leafBits : nodeBits;
        }
        lock->Release();
    }
};
extern BTree<10, tagCOFF_VIRTSECT> *g_103e6fdc;
extern void *(__fastcall *g_103e6fb4)(unsigned);        // allocates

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
        section = tls_block.state.section;
        index = tls_block.state.sectionIndex;
        g_103e6fdc->Visit(index);
    } else {
        section = g_103e6fdc->Find(index);
    }
    return OffsetIn(section);
}

// CoffSetSection, inlined.
static __forceinline void SetSection(long index)
{
    tagCOFF_VIRTSECT *section = g_103e6fdc->Find(index);
    if (section && (section->flags & 2)) {
        tls_block.state.sectionIndex = index;
        tls_block.state.section = section;
        tls_block.state.file = section->physical->file;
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

static __forceinline tagCOFF_RELOC *GetNextReloc(tagCOFF_RELOC *chunk)
{
    if (!chunk || chunk->count == chunk->capacity) {
        int capacity = chunk ? chunk->capacity * 2 : 10;
        tagCOFF_RELOC *added = (tagCOFF_RELOC *)g_103e6fb4(capacity * 10 + 12);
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
    tagCOFF_VIRTSECT *section = tls_block.state.section;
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
    tls_block.state.relocation = record;
    record->address = offset;
    record->index = index;
    record->type = 3;
    if (!index)
        HashRelocInsert(sym, record);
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
        index = CoffCreateComdatSection(name, flags | 0x1000, coff_comdat_type(seg->comdatKind), owner, 0);
    } else {
        index = CoffCreateSection(name, flags, 0);
    }
    seg->section = index;
    CoffOpenSection(index, flags, seg);
    add_section(seg);
    return index;
}

// Writes the initializer `rec` of `var` at its place in the segment `seg`. Returns the number of bytes.
// @ 0x1011f0b0 open 86% layout: the whole body; what is left is the block order (rare blocks at the end, returns shared there), the constant 1 kept in a stack slot here and written three times there, and the registers of `rec`, `seg` and `section`; tried: with and without ltcg, for size, other forms of the tree lookup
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
    unsigned long at = OffsetIn(g_103e6fdc->Find(section));
    if (at < seg->offset)
        FillBytes(0, seg->offset - at);

    switch (rec->kind) {
    case 1: {
        int count = rec->count;
        int total = 0;
        while (count > 0) {
            if (rec->type == 6) {
                IfilePutNbytes(rec->bytes, rec->size, 0);
            } else {
                switch (rec->size) {
                case 1:
                    FillBytes(rec->byteValue, count);
                    if (count > 1)
                        total += (count - 1) * rec->size;
                    count = 0;
                    break;
                case 2:
                    WriteShort(rec->shortValue);
                    break;
                case 4:
                    if (rec->type == 5)
                        IfilePutNbytes((char *)rec->longValue, 4, 0);
                    else
                        CoffWriteLong(rec->longValue[0]);
                    break;
                case 8:
                    if (rec->type == 5) {
                        IfilePutNbytes((char *)rec->longValue, 8, 0);
                    } else {
                        CoffWriteLong(rec->longValue[0]);
                        CoffWriteLong(rec->longValue[1]);
                    }
                    break;
                default:
                    __assume(0);
                }
            }
            total += rec->size;
            --count;
        }
        return total;
    }

    case 2: {
        int size = rec->addressSize;
        tagSYMBOL *sym = symlook(rec->key, tls_block.state.module);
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
            if (tls_block.state.managed) {
                coff_fixWvmoffset(0, sym, 0, 0, managedFlags);
            } else {
                unsigned short type = coff_GetFixOffsetType(sym, 1);
                CoffEmitRelocation(sym, 0, coff_fixup_helper(sym, type, 0), type);
            }
            CoffWriteLong(offset);
            if (Storage(sym) == 1 && rec->offset < 0)
                fill = -1;
        }
        if (rec->addressSize > 4)
            FillBytes(fill, rec->addressSize - 4);
        return size;
    }

    case 4: {
        int rest = CoffGetOffset(0) % rec->alignment;
        if (rest)
            FillBytes(0, 1);
        return rest;
    }

    case 8: {
        int length = rec->length;
        FillBytes(0, length);
        return length;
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
        return rec->size;

    case 0x12: {
        int size = rec->addressSize;
        tagSYMBOL *sym = symlook(rec->key, tls_block.state.module);
        long offset = rec->offset;
        if (sym->storage != 3 && IsImported(sym))
            sym = get_nonimport(sym);
        EmitImageRelative(sym);
        CoffWriteLong(offset);
        return size;
    }

    case 0x14:
    case 0x1a: {
        int size = 4;
        coff_fixTokenOffset(0, symlook(rec->key, tls_block.state.module), 0);
        CoffWriteLong(0);
        return size;
    }

    default:
        __assume(0);
    }
}
