// build: /GS
// Writing one symbol table entry, a symbol or one of its auxiliary records, to the object file (coffemit.obj).
typedef struct _iobuf FILE;
extern "C" __declspec(dllimport) unsigned __cdecl fwrite(const void *, unsigned, unsigned, FILE *);
extern "C" __declspec(dllimport) int __cdecl fputc(int, FILE *);
extern "C" __declspec(dllimport) void *__cdecl memcpy(void *, const void *, unsigned);
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" long _InterlockedIncrement(volatile long *);
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(_InterlockedIncrement, _InterlockedDecrement)
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);

class rwlock {
    void *lock;                 // 0x00
    long count;                 // 0x04: above 0 readers, below 0 the writer
    unsigned long owner;        // 0x08: the writer's thread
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

template<int Pool, class T> class BTree {
    struct Node {
        unsigned base;
        union {
            Node *children[1];
            T *items[1];
        };
    };
    Node *root;                 // 0x00
    unsigned count;             // 0x04
    int shift;                  // 0x08
    unsigned height;            // 0x0c
    unsigned leafSize, nodeSize;
    unsigned leafBits, nodeBits; // 0x18
public:
    __forceinline T **FindCore(unsigned index)
    {
        Node *node = root;
        unsigned bits = shift;
        unsigned level = height;
        while (level > 1) {
            node = node->children[(index - node->base) >> bits];
            --level;
            bits -= level > 1 ? leafBits : nodeBits;
        }
        return &node->items[index - node->base];
    }
    __forceinline T *FindLocked(unsigned index)
    {
        rwlock *lock = global_symtab_lock;
        lock->AcquireShared();
        T **slot = FindCore(index);
        lock->Release();
        return *slot;
    }
};

struct tagSTRINGTABLEITEM {
    char *text;
    unsigned short size;
    unsigned char emitted : 1;
};
struct tagCOFF_VIRTSECT {
    int field_0;
    char *name;                 // 0x04
};
struct tagCOFF_PHYSSECT {
    int field_0;
    tagCOFF_VIRTSECT *section;  // 0x04
    char field_8[0x1c];
    long index;                 // 0x24
    char field_28[8];
    unsigned long stringIndex;  // 0x30: of a name of more than 8 characters
};

#pragma pack(push, 2)
struct SymbolName {
    unsigned long zero;         // 0: the name is in the string table
    unsigned long index;
};
struct _IMAGE_SYMBOL {
    SymbolName name;            // 0x00
    unsigned long value;        // 0x08
    short section;              // 0x0c
    unsigned short type;        // 0x0e
    unsigned char storage;      // 0x10
    unsigned char auxCount;     // 0x11
};
// The form for objects with more than 65279 sections.
struct _IMAGE_SYMBOL_EX {
    SymbolName name;            // 0x00
    unsigned long value;        // 0x08
    long section;               // 0x0c
    unsigned short type;        // 0x10
    unsigned char storage;      // 0x12
    unsigned char auxCount;     // 0x13
};
union _IMAGE_AUX_SYMBOL {
    unsigned char bytes[18];
    struct {
        char field_0[0xc];
        short number;           // 0x0c
    } section;
};
union _IMAGE_AUX_SYMBOL_EX {
    unsigned char bytes[20];
    struct {
        char field_0[0x10];
        short highNumber;       // 0x10
    } section;
};
#pragma pack(pop)

struct FileInfo {
    char *name;                 // 0x00
    unsigned long value;        // 0x04
};
struct tagCOFF_SYM {
    int kind;                   // 0x00
    union {
        long section;           // 0x04
        short sectionHalves[2];
    };
    struct tagSYMBOL *symbol;   // 0x08
    union {                     // 0x0c
        FileInfo *file;
        tagCOFF_PHYSSECT *physical;
        _IMAGE_SYMBOL *record;
        _IMAGE_AUX_SYMBOL *aux;
    };
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg, Fcvtcil, ECoff;
extern BTree<10, tagSTRINGTABLEITEM> *g_103e6fcc;
extern FILE *g_103e6fa8;
extern void (__fastcall *g_103e6fb8)(int, const unsigned short *, int);
extern unsigned long g_103e6fd0; // bytes in the string table so far
extern const unsigned short g_10016428[];
__declspec(noreturn) void __cdecl fatal(int, ...);
__declspec(noreturn) void assert(const unsigned short *, int);
unsigned long CoffAddString(char *, int);
unsigned long CoffEmitString(int);
long CoffGetSectionAuxSym(_IMAGE_AUX_SYMBOL_EX *, tagCOFF_SYM *);

// The assertion keeps each read a load of its own.
static __forceinline char *NameOf(tagCOFF_VIRTSECT *section)
{
    __assume(section != 0);
    return section->name;
}

static __forceinline unsigned long EmitString(int index)
{
    tagSTRINGTABLEITEM *item = g_103e6fcc->FindLocked(index);
    item->emitted = 1;
    unsigned long offset = g_103e6fd0;
    g_103e6fd0 += item->size;
    return offset;
}

// A symbol in whichever form the object file has.
struct SymbolImage {
    _IMAGE_SYMBOL_EX big;
    _IMAGE_SYMBOL plain;

    __forceinline SymbolName *Name() { return ECoff.value ? &big.name : &plain.name; }
    __forceinline void *Record() { return ECoff.value ? (void *)&big : (void *)&plain; }
    __forceinline unsigned Size() { if (ECoff.value) return sizeof(_IMAGE_SYMBOL_EX); return sizeof(_IMAGE_SYMBOL); }
    __forceinline unsigned long Zero() { return ECoff.value ? big.name.zero : plain.name.zero; }
    __forceinline unsigned char AuxCount() { return ECoff.value ? big.auxCount : plain.auxCount; }
};

// The same for an auxiliary record.
struct AuxImage {
    _IMAGE_AUX_SYMBOL plain;
    __declspec(align(4)) _IMAGE_AUX_SYMBOL_EX big;
};

// Stores a field of the form in use. A macro, because the value is read separately for each form.
#define SET_FIELD(image, field, v) \
    if (ECoff.value) \
        image.big.field = (v); \
    else \
        image.plain.field = (v)

// @ 0x1011dcc0 open 89% frame: with reg sym$GSCopy esi, reg t687 edi, reg t606 ecx and reg t581 ecx forced, all that is left besides the block order is that two stack slots are exchanged: [ebp-58h] (section, node and the tree) and [ebp-60h] (physical and the two names); c2force refuses corder and slot in a function with a GS cookie. The slots are sorted by how often they are used, so one use of `physical` or a name too many (or one of `node` too few) at that point would do it. Tried: declaration order and scope, order of the cases, names, pointers to the index instead of the name, other spellings of FindCore and FindLocked, a guessed profile
void SymbolWrite(tagCOFF_SYM *sym)
{
    SymbolImage image;
    AuxImage extra;
    switch (sym->kind) {
    case 1: {
        memcpy(image.Name(), ".file\0\0", 8);
        SET_FIELD(image, value, sym->file->value);
        SET_FIELD(image, section, -2);
        SET_FIELD(image, type, 0);
        SET_FIELD(image, storage, 0x67);
        unsigned length = strlen(sym->file->name);
        if (ECoff.value)
            image.big.auxCount = (unsigned char)(length / sizeof(_IMAGE_SYMBOL_EX) + 1);
        else
            image.plain.auxCount = (unsigned char)(length / sizeof(_IMAGE_SYMBOL) + 1);
        if (fwrite(image.Record(), image.Size(), 1, g_103e6fa8) != 1)
            g_103e6fb8(0xe, g_10016428, 0x99e);
        if (fwrite(sym->file->name, length + 1, 1, g_103e6fa8) != 1)
            g_103e6fb8(0xe, g_10016428, 0x9a2);
        for (int rest = image.AuxCount() * image.Size() - length - 1; rest; --rest)
            fputc(0, g_103e6fa8);
        break;
    }
    case 2: {
        tagCOFF_PHYSSECT *physical = sym->physical;
        tagCOFF_VIRTSECT *section = physical->section;
        if (physical->stringIndex) {
            SET_FIELD(image, name.zero, 0);
            SET_FIELD(image, name.index, physical->stringIndex);
            SymbolName *name = image.Name();
            name->index = CoffEmitString(name->index);
        } else {
            SymbolName *name = image.Name();
            int length = strlen(NameOf(section));
            if (length < 9) {
                memcpy(name, NameOf(section), length);
                memset((char *)name + length, 0, 8 - length);
            } else {
                unsigned long index = CoffAddString(NameOf(section), length);
                name->zero = 0;
                name->index = index;
            }
        }
        SET_FIELD(image, value, 0);
        long number = physical->index;
        if ((!Ltcg.value || Fcvtcil.value) && !ECoff.value && number > 0xfeff)
            fatal(0x80);
        SET_FIELD(image, section, number);
        SET_FIELD(image, type, 0);
        SET_FIELD(image, storage, 3);
        SET_FIELD(image, auxCount, 1);
        if (fwrite(image.Record(), image.Size(), 1, g_103e6fa8) != 1)
            g_103e6fb8(0xe, g_10016428, 0x9ca);
        CoffGetSectionAuxSym(&extra.big, sym);
        if (fwrite(&extra.big, ECoff.value ? sizeof(_IMAGE_SYMBOL_EX) : sizeof(_IMAGE_SYMBOL), 1, g_103e6fa8) != 1)
            g_103e6fb8(0xe, g_10016428, 0x9cd);
        break;
    }
    case 3: {
        _IMAGE_SYMBOL *record = sym->record;
        SET_FIELD(image, name.zero, record->name.zero);
        SET_FIELD(image, name.index, record->name.index);
        SET_FIELD(image, value, record->value);
        SET_FIELD(image, type, record->type);
        SET_FIELD(image, storage, record->storage);
        SET_FIELD(image, auxCount, record->auxCount);
        SET_FIELD(image, section, sym->section);
        if (!image.Zero()) {
            SymbolName *name = image.Name();
            name->index = EmitString(name->index);
        }
        if (fwrite(image.Record(), image.Size(), 1, g_103e6fa8) != 1)
            g_103e6fb8(0xe, g_10016428, 0x9f2);
        break;
    }
    case 5: {
        _IMAGE_AUX_SYMBOL *aux = sym->aux;
        aux->section.number = sym->sectionHalves[0];
        void *out = ECoff.value ? (void *)&extra.big : (void *)&extra.plain;
        unsigned size = sizeof(extra.plain);
        memcpy(out, aux, size);
        int extended = ECoff.value;
        _ReadWriteBarrier();
        if (extended) {
            extra.big.section.highNumber = sym->sectionHalves[1];
            size = sizeof(extra.big);
            out = &extra.big;
        } else {
            out = &extra.plain;
        }
        if (fwrite(out, size, 1, g_103e6fa8) != 1)
            g_103e6fb8(0xe, g_10016428, 0xa05);
        break;
    }
    case 6:
        break;
    default:
        assert(g_10016428, 0xa0d);
    }
}
