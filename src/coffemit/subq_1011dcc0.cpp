// build: /GS /Zc:wchar_t-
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
extern AccessControlled<BTree<10, tagSTRINGTABLEITEM> *, ValidateNoWorkerWrite> g_103e6fcc;
extern AccessControlled<_iobuf *, ValidateNoWorkerWrite> g_103e6fa8;
extern AccessControlled<void (__fastcall *)(int, const unsigned short *, int), ValidateNoWorkerWrite> g_103e6fb8;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> g_103e6fd0; // bytes in the string table so far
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
    tagSTRINGTABLEITEM *item = g_103e6fcc.value->FindLocked(index);
    item->emitted = 1;
    unsigned long offset = g_103e6fd0.value;
    g_103e6fd0.value += item->size;
    return offset;
}

// The symbol being written, in whichever of the two forms the object file has.
static __forceinline SymbolName *SymbolNameOf(_IMAGE_SYMBOL &plain, _IMAGE_SYMBOL_EX &big)
{
    return ECoff.value ? &big.name : &plain.name;
}

static __forceinline void *RecordOf(_IMAGE_SYMBOL &plain, _IMAGE_SYMBOL_EX &big)
{
    return ECoff.value ? (void *)&big : (void *)&plain;
}

static __forceinline unsigned SymbolSize()
{
    if (ECoff.value)
        return sizeof(_IMAGE_SYMBOL_EX);
    return sizeof(_IMAGE_SYMBOL);
}

// Stores a field of the form in use. A macro, because the value is read separately for each form.
#define SET_FIELD(field, v) \
    if (ECoff.value) \
        big.field = (v); \
    else \
        plain.field = (v)

// @ 0x1011dcc0 forced 0,1,2,13,15,16,18,19,21,22,24,25,27,28,30,31,33,34,35,36,37,38,39,42,43,44,45,47,48,49,50,51,54,55,56,57,136,3,4,60,70,71,72,73,74,75,78,80,81,85,86,88,90,92,93,95,96,98,99,100,101,103,14,17,20,23,26,29,32,46,79,89,91,94,97,6,7,8,10,11,12,61,63,64,66,67,68,69,77,58,62,65,87/5,9,40,41,52,53,59,76,82,83,84,102,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,135; reg t686 edi; reg t606 ecx; reg t581 ecx
void SymbolWrite(tagCOFF_SYM *sym)
{
    // Both forms of each record are locals of their own, not members of one struct: the order of the other stack slots
    // depends on how many buffers there are.
    _IMAGE_SYMBOL plain;
    _IMAGE_SYMBOL_EX big;
    _IMAGE_AUX_SYMBOL plainAux;
    _IMAGE_AUX_SYMBOL_EX bigAux;
    switch (sym->kind) {
    case 1: {
        memcpy(SymbolNameOf(plain, big), ".file\0\0", 8);
        SET_FIELD(value, sym->file->value);
        SET_FIELD(section, -2);
        SET_FIELD(type, 0);
        SET_FIELD(storage, 0x67);
        unsigned length = strlen(sym->file->name);
        if (ECoff.value)
            big.auxCount = (unsigned char)(length / sizeof(_IMAGE_SYMBOL_EX) + 1);
        else
            plain.auxCount = (unsigned char)(length / sizeof(_IMAGE_SYMBOL) + 1);
        if (fwrite(RecordOf(plain, big), SymbolSize(), 1, ((FILE *)g_103e6fa8.value)) != 1)
            g_103e6fb8.value(0xe, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x99e);
        if (fwrite(sym->file->name, length + 1, 1, ((FILE *)g_103e6fa8.value)) != 1)
            g_103e6fb8.value(0xe, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x9a2);
        for (int rest = (ECoff.value ? big.auxCount : plain.auxCount) * SymbolSize() - length - 1; rest; --rest)
            fputc(0, ((FILE *)g_103e6fa8.value));
        break;
    }
    case 2: {
        tagCOFF_PHYSSECT *physical = sym->physical;
        tagCOFF_VIRTSECT *section = physical->section;
        if (physical->stringIndex) {
            SET_FIELD(name.zero, 0);
            SET_FIELD(name.index, physical->stringIndex);
            SymbolName *name = SymbolNameOf(plain, big);
            name->index = CoffEmitString(name->index);
        } else {
            SymbolName *name = SymbolNameOf(plain, big);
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
        SET_FIELD(value, 0);
        long number = physical->index;
        if ((!Ltcg.value || Fcvtcil.value) && !ECoff.value && number > 0xfeff)
            fatal(0x80);
        SET_FIELD(section, number);
        SET_FIELD(type, 0);
        SET_FIELD(storage, 3);
        SET_FIELD(auxCount, 1);
        if (fwrite(RecordOf(plain, big), SymbolSize(), 1, ((FILE *)g_103e6fa8.value)) != 1)
            g_103e6fb8.value(0xe, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x9ca);
        CoffGetSectionAuxSym(&bigAux, sym);
        if (fwrite(&bigAux, ECoff.value ? sizeof(_IMAGE_SYMBOL_EX) : sizeof(_IMAGE_SYMBOL), 1, ((FILE *)g_103e6fa8.value)) != 1)
            g_103e6fb8.value(0xe, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x9cd);
        break;
    }
    case 3: {
        _IMAGE_SYMBOL *record = sym->record;
        SET_FIELD(name.zero, record->name.zero);
        SET_FIELD(name.index, record->name.index);
        SET_FIELD(value, record->value);
        SET_FIELD(type, record->type);
        SET_FIELD(storage, record->storage);
        SET_FIELD(auxCount, record->auxCount);
        SET_FIELD(section, sym->section);
        if (!(ECoff.value ? big.name.zero : plain.name.zero)) {
            SymbolName *name = SymbolNameOf(plain, big);
            name->index = EmitString(name->index);
        }
        if (fwrite(RecordOf(plain, big), SymbolSize(), 1, ((FILE *)g_103e6fa8.value)) != 1)
            g_103e6fb8.value(0xe, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0x9f2);
        break;
    }
    case 5: {
        _IMAGE_AUX_SYMBOL *aux = sym->aux;
        aux->section.number = sym->sectionHalves[0];
        void *out = ECoff.value ? (void *)&bigAux : (void *)&plainAux;
        unsigned size = sizeof(plainAux);
        memcpy(out, aux, size);
        int extended = ECoff.value;
        _ReadWriteBarrier();
        if (extended) {
            bigAux.section.highNumber = sym->sectionHalves[1];
            size = sizeof(bigAux);
            out = &bigAux;
        } else {
            out = &plainAux;
        }
        if (fwrite(out, size, 1, ((FILE *)g_103e6fa8.value)) != 1)
            g_103e6fb8.value(0xe, L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xa05);
        break;
    }
    case 6:
        break;
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\coffemit.c", 0xa0d);
    }
}
