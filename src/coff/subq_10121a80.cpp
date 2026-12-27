// The COFF symbol of a front-end symbol (coff.obj).
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockShared(void **);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void **);
extern "C" __declspec(dllimport) int __cdecl strncmp(const char *, const char *, unsigned);
extern "C" void *__cdecl memcpy(void *, const void *, unsigned);
// The import itself: the original calls memcpy both ways, as it was linked from several files.
extern "C" void *(__cdecl *const _imp__memcpy)(void *, const void *, unsigned);
extern "C" void *__cdecl memset(void *, int, unsigned);
extern "C" unsigned __cdecl strlen(const char *);
extern "C" long _InterlockedIncrement(volatile long *);
extern "C" long _InterlockedDecrement(volatile long *);
#pragma intrinsic(strlen, memset, _InterlockedIncrement, _InterlockedDecrement)

struct tagMOD {
    char field_0[0x38c];
    unsigned maxSharedName;     // 0x38c
};
// What an initializer starts with.
struct initil {
    int field_0;
    initil *next;               // 0x04
    char field_8[8];
    char offset;                // 0x10
};
// What a function symbol points to.
struct FunctionInfo {
    char field_0[0xc];
    unsigned long tokenSymbol;  // 0x0c: the COFF index of the token's symbol
    unsigned long token;        // 0x10
    unsigned char kind;         // 0x14
};
enum StorageKind { STORAGE_1 = 1, STORAGE_2 = 2, STORAGE_3 = 3, STORAGE_EXTERN = 4, STORAGE_5 = 5 };

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];
    char *name;                 // 0x04
    tagMOD *module;             // 0x08
    tagSYMBOL *segment;         // 0x0c
    char field_10[8];
    unsigned long offset;       // 0x18
    unsigned long field_1c;     // 0x1c
    unsigned long flags;        // 0x20
    unsigned long coffIndex;    // 0x24
    char field_28[0xc];
    unsigned char kind;         // 0x34
    unsigned char typeKind;     // 0x35
    unsigned char : 1;          // 0x36
    unsigned char written : 1;
    unsigned char : 3;
    unsigned char permanent : 1;
    unsigned char : 2;
    initil *init;               // 0x37
    unsigned long : 5;          // 0x3b
    unsigned long storage : 4;
    unsigned long exported : 1;
    unsigned long : 5;
    unsigned long instantiated : 1;
    unsigned long alias : 1;
    unsigned long : 15;
    unsigned char : 1;          // 0x3f
    unsigned char scope : 3;
    unsigned char : 4;
    char field_40[0xd];
    union {
        struct {
            unsigned long token; // 0x4d: of data
            unsigned long tokenSymbol; // 0x51
        };
        struct {
            char field_4d[7];
            FunctionInfo *function; // 0x54
        };
    };
    char field_58[4];
    unsigned long aliasKey;     // 0x5c
    char field_60[0x3e];
    unsigned long nativeToken;  // 0x9e
    unsigned long nativeKey;    // 0xa2

    // With the assertions after the reads, the fields are taken out before they are tested.
    __forceinline unsigned Exported() { unsigned v = exported; __assume(this != 0); return v; }
    __forceinline unsigned long NativeKey()
    {
        const unsigned long *key = &nativeKey;
        __assume(key != 0);
        return *key;
    }
    __forceinline bool Written() { unsigned char v = written; __assume(this != 0); return v; }
    __forceinline unsigned Alias() { unsigned v = alias; __assume(this != 0); return v; }
    __forceinline unsigned Instantiated() { unsigned v = instantiated; __assume(this != 0); return v; }
    __forceinline unsigned Storage() { unsigned v = storage; __assume(this != 0); return v; }
};
struct SymbolRecord {
    union {
        char name[8];
        struct { unsigned long zero, index; } longName;
    };                          // 0x00
    unsigned long value;        // 0x08
    short sectionNumber;        // 0x0c
    unsigned short type;        // 0x0e
    unsigned char storageClass; // 0x10
    unsigned char auxCount;     // 0x11
};
union _IMAGE_AUX_SYMBOL {
    struct { unsigned long index, characteristics; } weak;
    struct { char field_0[14]; unsigned char selection; } section;
    unsigned char bytes[18];
};
#pragma pack(pop)

struct tagCOFF_PHYSSECT {
    char field_0[0x24];
    int index;                  // 0x24
};
struct tagCOFF_VIRTSECT { tagCOFF_PHYSSECT *physical; };
struct tagCOFF_SYM {
    int kind;                   // 0x00
    int section;                // 0x04
    tagSYMBOL *symbol;          // 0x08
    SymbolRecord *record;       // 0x0c
};
struct tagSTRINGTABLEITEM {
    char *text;
    unsigned short size;
    unsigned char emitted : 1;
};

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
    void *root;
    unsigned count;
    int field_8;
    unsigned height;
    unsigned leafSize, nodeSize;
    unsigned leafBits, nodeBits;
    void Add(unsigned index, T *item);
public:
    unsigned Count() const { return count; }
    __forceinline T **FindCore(unsigned index)
    {
        struct Node {
            unsigned base;
            union {
                Node *children[1];
                T *items[1];
            };
        };
        unsigned shift = field_8;
        unsigned level = height;
        Node *node = (Node *)root;
        for (;;) {
            if (level <= 1)
                return &node->items[index - node->base];
            node = node->children[(index - node->base) >> shift];
            --level;
            shift -= level > 1 ? leafBits : nodeBits;
        }
    }
    __forceinline T *FindLocked(unsigned index)
    {
        rwlock *lock = global_symtab_lock;
        lock->AcquireShared();
        T **slot = FindCore(index);
        lock->Release();
        T *item = *slot;
        return item;
    }
    __forceinline unsigned Append(T *item)
    {
        unsigned index = count++;
        Add(index, item);
        return index;
    }
};






class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_SYM> *, ValidateNoWorkerWrite> g_103e6fe4;
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_VIRTSECT> *, ValidateNoWorkerWrite> g_103e6fdc;
class ValidateNoWorkerWrite;
extern AccessControlled<tagSTRINGTABLEITEM *, ValidateNoWorkerWrite> g_103e6fd4;
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagSTRINGTABLEITEM> *, ValidateNoWorkerWrite> g_103e6fcc;
class ValidateNoWorkerWrite;
extern AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};
struct FunctionState {
    char field_0[0xe0];
    unsigned long tokenSymbol;  // 0xe0
};
// The thread's block, from its start.
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;             // 0x850
    char field_854[0x5090];
    tagCOFF_VIRTSECT *section;  // 0x58e4: the current section
    char field_58e8[0x83e4];
    FunctionState *function;    // 0xdccc
    char field_dcd0[0x54];
    tagSYMBOL *native;          // 0xdd24
    char field_dd28[0x46cc];
    int field_123f4;            // 0x123f4

    // Read again at each use.
};
extern __declspec(thread) ThreadState tls_0;

// Read again at each use.
static __forceinline tagMOD *Module()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    tagMOD *module = state->module;
    __assume(module != 0);
    return module;
}

char *getmem(unsigned, unsigned);
char *namestring2(tagSYMBOL *, unsigned char);
char *coff_namestring(tagSYMBOL *);
void coff_symbol(tagSYMBOL *);
long coff_sectid(tagSYMBOL *);
unsigned short coff_type(tagSYMBOL *);
void coff_directive(const char *, const char *, const char *, int);
tagSYMBOL *symlook(unsigned long, tagMOD *);
int to_be_emitted(tagSYMBOL *);
void CgMarkInstantiateAndPropagate(tagSYMBOL *, int);
void RemoveOrPatchReloc(tagSYMBOL *, unsigned long, int, int);
long CoffSetSection(long);
void CoffProcessSection(tagCOFF_PHYSSECT *);
unsigned long CoffEmitSymbol(char *, long, unsigned char, unsigned long, unsigned short, tagSYMBOL *);
unsigned long CoffEmitSymAndAux(char *, long, unsigned char, unsigned long, unsigned short,
                                _IMAGE_AUX_SYMBOL **, tagSYMBOL *);
unsigned long CoffEmitTokenRef(tagSYMBOL *, unsigned long, unsigned short, unsigned char);
unsigned long CoffEmitTokenDef(tagSYMBOL *, long, unsigned long, unsigned long, unsigned short, unsigned long);

// share_namestring, inlined: whether the symbol's own name can be used.
static __forceinline int ShareName(tagSYMBOL *sym, char *name)
{
    if (!name)
        return 0;
    if (Module()->maxSharedName > 0 && strlen(name) > Module()->maxSharedName)
        return 0;
    switch (sym->kind) {
    case 1:
        return sym->Storage() == STORAGE_1 && *name == '?';
    case 4:
    case 9:
        return 1;
    }
    return 0;
}

// coff_namestring, inlined.
static __forceinline char *SymbolName(tagSYMBOL *sym)
{
    char *name = sym->name;
    if (!ShareName(sym, name)) {
        name = namestring2(sym, 0);
        unsigned length = strlen(name);
        if (length > 8) {
            char *copy = getmem(4, length + 1);
            memcpy(copy, name, length + 1);
            name = copy;
        }
    }
    return name;
}

// CoffAllocSTI, inlined.
static __forceinline tagSTRINGTABLEITEM *AllocString(unsigned long *index)
{
    *index = g_103e6fcc.value->Count();
    // String table indices start at one. Allocate another page every 512 items.
    if ((*index & 511) == 1)
        g_103e6fd4.value = (tagSTRINGTABLEITEM *)getmem(4, 512 * sizeof(tagSTRINGTABLEITEM));
    g_103e6fcc.value->Append(g_103e6fd4.value);
    return g_103e6fd4.value++;
}

// CoffEmitSymbol, inlined.
static __forceinline unsigned long EmitSymbol(char *name, long section, unsigned char storage, unsigned long value,
                                              unsigned short type, tagSYMBOL *sym)
{
    tagCOFF_SYM *entry = (tagCOFF_SYM *)g_103e6fb4.value(sizeof(tagCOFF_SYM));
    SymbolRecord *record = (SymbolRecord *)g_103e6fb4.value(sizeof(SymbolRecord));
    record->value = value;
    record->storageClass = storage;
    if (section == 0)
        entry->section = 0;
    else if (section == -1)
        entry->section = -1;
    else
        entry->section = g_103e6fdc.value->FindLocked(section)->physical->index;
    record->auxCount = 0;
    record->type = type;
    int length = strlen(name);
    if (length >= 9) {
        unsigned long index;
        tagSTRINGTABLEITEM *item = AllocString(&index);
        item->text = name;
        item->size = (unsigned short)(length + 1);
        record->longName.zero = 0;
        record->longName.index = index;
    } else {
        _imp__memcpy(record->name, name, length);
        memset(record->name + length, 0, 8 - length);
    }
    entry->record = record;
    entry->kind = 3;
    entry->symbol = sym;
    unsigned long index = g_103e6fe4.value->Append(entry);
    if (sym)
        RemoveOrPatchReloc(sym, index, 1, 0);
    return index;
}

// The kind of a metadata token is its high byte.
static __forceinline bool IsToken(unsigned long token, unsigned long kind)
{
    return (token & 0xff000000) == kind;
}

static __forceinline void EmitFunctionTokenRef(tagSYMBOL *sym, unsigned long token)
{
    unsigned long index = CoffEmitTokenRef(sym, token, coff_type(sym), 0);
    sym->function->tokenSymbol = index;
}

// Whether a function that is only referenced is known by its token alone.
static __forceinline bool HasOnlyToken(FunctionInfo *function)
{
    return !function || function->kind != 6 || IsToken(function->token, 0x2b000000);
}

static __forceinline void EmitFunction(tagSYMBOL *sym, unsigned char &storage)
{
    FunctionInfo *function;
    unsigned short type = coff_type(sym);
    if (sym->Exported())
        coff_directive("/EXPORT:", namestring2(sym, 0), 0, 0);
    if (sym->Alias()) {
        tagSYMBOL *target = symlook(sym->aliasKey, sym->module);
        to_be_emitted(target);
        if (target->Instantiated())
            CgMarkInstantiateAndPropagate(target, 0);
        if (SymbolEmission::DeferSymbolEmission.value || target->kind != 4
            || (target->Storage() != STORAGE_3 && target->Storage() != STORAGE_5))
            coff_symbol(target);
        if (!target->coffIndex)
            target->coffIndex = CoffEmitSymbol(coff_namestring(target), 0, 2, 0, coff_type(target), target);
        if ((sym->flags & 0x200000) && HasOnlyToken(function = sym->function)) {
            unsigned long reference = CoffEmitTokenRef(sym, function->token, coff_type(sym), 0);
            sym->function->tokenSymbol = reference;
            sym->coffIndex = 0;
            return;
        }
        unsigned long index = target->coffIndex;
        unsigned long offset = sym->offset;
        _IMAGE_AUX_SYMBOL *aux;
        unsigned short aliasType = coff_type(sym);
        char *name = coff_namestring(sym);
        unsigned long symbol = CoffEmitSymAndAux(name, 0, 0x69, offset, aliasType, &aux, sym);
        _IMAGE_AUX_SYMBOL *record = aux;
        record->weak.index = index;
        record->weak.characteristics = 2;
        sym->coffIndex = symbol;
        if (sym->flags & 0x200000)
            EmitFunctionTokenRef(sym, sym->function->token);
        return;
    }
    long section;
    unsigned long offset;
    switch (sym->Storage()) {
    case STORAGE_EXTERN:
        if ((sym->flags & 0x200000) && HasOnlyToken(function = sym->function)) {
            unsigned long reference = CoffEmitTokenRef(sym, function->token, coff_type(sym), 0);
            sym->function->tokenSymbol = reference;
            sym->coffIndex = 0;
            return;
        }
        section = 0;
        storage = 2;
        offset = 0;
        break;
    case STORAGE_3:
        storage = 3;
        offset = sym->offset;
        section = coff_sectid(sym->segment);
        break;
    default:
        storage = 2;
        offset = sym->offset;
        section = coff_sectid(sym->segment);
        break;
    }
    sym->coffIndex = CoffEmitSymbol(coff_namestring(sym), section, storage, offset, type, sym);
    if (!(sym->flags & 0x200000))
        return;
    if (sym->Storage() == STORAGE_EXTERN) {
        EmitFunctionTokenRef(sym, sym->function->token);
        return;
    }
    if (!tls_0.field_123f4)
        return;
    offset = sym->offset;
    unsigned long token = sym->function->token;
    if (token != sym->nativeToken)
        EmitFunctionTokenRef(sym, token);
    unsigned long definition = CoffEmitTokenDef(sym, coff_sectid(sym->segment), sym->nativeToken, offset,
                                                coff_type(sym), sym->coffIndex);
    tls_0.function->tokenSymbol = definition;
    if (sym->function->token == sym->nativeToken)
        sym->function->tokenSymbol = tls_0.function->tokenSymbol;
}

// Whether data of managed code has a field token and an address relative to the image.
static __forceinline bool HasFieldToken(tagSYMBOL *sym)
{
    return (sym->flags & 0x200000) && IsToken(sym->token, 0x4000000) && (sym->flags & 0x20000000);
}

// Read again at each use.
static __forceinline tagSYMBOL *Native()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state->native;
}

// Read again at each use.
static __forceinline unsigned Flags(const tagSYMBOL *sym)
{
    const unsigned *flags = (const unsigned *)&sym->flags;
    __assume(flags != 0);
    return *flags;
}

static __forceinline bool IsNativeEntry(tagSYMBOL *sym)
{
    if (!(Flags(sym) & 0x200000) || !Native())
        return false;
    tagSYMBOL *native = Native();
    return native->NativeKey() && sym == symlook(native->nativeKey, native->module);
}

// The symbol is written with its second offset, as an absolute one.
static __forceinline void UseOtherOffset(tagSYMBOL *sym, long &section, unsigned long &value)
{
    section = -1;
    unsigned long offset = sym->field_1c;
    sym->segment = 0;
    value = offset;
}

static __forceinline void EmitData(tagSYMBOL *sym, unsigned char &storage)
{
    if ((sym->flags & 0x200000) && (sym->flags & 0x1000000)) {
        unsigned long reference = CoffEmitTokenRef(sym, sym->token, coff_type(sym), 0);
        sym->coffIndex = 0;
        sym->tokenSymbol = reference;
        return;
    }
    unsigned scope = sym->scope;
    if (scope == 1 || scope == 3)
        return;
    if (sym->Exported())
        coff_directive("/EXPORT:", namestring2(sym, 0), ",DATA", 0);
    long section;
    unsigned long value;
    switch (sym->Storage()) {
    case STORAGE_1:
        storage = 2;
        value = sym->flags & 0x80000 ? sym->init->next->offset : sym->offset;
        if (HasFieldToken(sym) && strncmp(sym->name, "__unep@", 7) != 0) {
            UseOtherOffset(sym, section, value);
        } else {
            section = coff_sectid(sym->segment);
        }
        break;
    case STORAGE_2:
        storage = 2;
        value = 0;
        section = 0;
        break;
    case STORAGE_3:
        value = sym->field_1c;
        storage = 2;
        if (HasFieldToken(sym)) {
            UseOtherOffset(sym, section, value);
        } else {
            section = 0;
        }
        break;
    default:
        storage = 3;
        value = sym->offset;
        if ((sym->flags & 0x200000) && (sym->flags & 0x20000000) && IsToken(sym->token, 0x4000000)) {
            UseOtherOffset(sym, section, value);
        } else if (IsNativeEntry(sym)) {
            section = -1;
        } else {
            section = coff_sectid(sym->segment);
        }
        break;
    }
    unsigned long index;
    if (sym->flags & 0x20000000) {
        _IMAGE_AUX_SYMBOL *aux;
        index = CoffEmitSymAndAux(coff_namestring(sym), section, storage, value, coff_type(sym), &aux,
                                  sym->permanent ? sym : 0);
        _IMAGE_AUX_SYMBOL *record = aux;
        memset(record, 0, sizeof(*record));
        record->section.selection = (sym->flags & 0x20) ? 2 : 1;
    } else {
        tagSYMBOL *owner = sym->permanent ? sym : 0;
        char *name = SymbolName(sym);
        index = EmitSymbol(name, section, storage, value, coff_type(sym), owner);
    }
    sym->coffIndex = index;
    if (sym->flags & 0x200000) {
        if (IsToken(sym->token, 0x4000000))
            sym->tokenSymbol = CoffEmitTokenDef(sym, section, sym->token, value, coff_type(sym), index);
        else
            sym->tokenSymbol = CoffEmitTokenRef(sym, sym->token, coff_type(sym), 0);
    }
}

static __forceinline void EmitLabel(tagSYMBOL *sym, unsigned char &storage)
{
    unsigned short type = coff_type(sym);
    if (sym->typeKind == 2 || (type & 0x30) == 0x20)
        storage = 3;
    else
        storage = 6;
    unsigned long offset = sym->offset;
    long section = coff_sectid(sym->segment);
    tagSYMBOL *owner = sym->permanent ? sym : 0;
    sym->coffIndex = CoffEmitSymbol(coff_namestring(sym), section, storage, offset, type, owner);
}

// Writes the symbol, and the one of its metadata token, once.
// @ 0x10121a80 forced 0,1,2,3,5,7,25,26,27,35,36,37,38,39,40,41,42,43,48,51,52,53,55,56,57,58,65,72,83,85,86,87,88,89,90,91,94,97,98,99,100,101,103,104,107,108,109,110,112,113,114,115,116,119,120,121,122,123,124,126,127,129,130,131,136,4,111,44,45,47,73,75,76,82,95,96,34,6,28,33,128,74,102,70,71,46,54,8,9,10,14,15,17,23,24,125,66,49,50,132,133,135,77,78,29,30,32,22,59,61,62,63,64,134,31/11,12,13,16,18,19,20,21,60,67,68,69,79,80,81,84,92,93,105,106,117,118; frame align on; conv ?CoffEmitTokenRef@@YIKPAUtagSYMBOL@@KGE@Z dead=3; conv _memcpy align; spill _shift$1#2; reg _native$1#1 eax; reg t1405 ecx; reg __tls_index$1#2 eax; reg __tls_index$1#1 ecx
void coff_symbol(tagSYMBOL *sym)
{
    if (sym->Written())
        return;
    sym->written = 1;
    unsigned char storage;
    switch (sym->kind) {
    case 1:
        EmitData(sym, storage);
        break;
    case 3:
        EmitLabel(sym, storage);
        break;
    case 4:
        EmitFunction(sym, storage);
        break;
    default:
        CoffSetSection(coff_sectid(sym));
        CoffProcessSection(tls_0.section->physical);
        break;
    }
}
