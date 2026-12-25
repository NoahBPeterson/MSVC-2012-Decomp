// build: ltcg /Zc:wchar_t-
// SymMakeUserVar (sym.obj): the back-end symbol of a front-end variable.
enum TyBaseType { TyStruct6 = 6, TyVector12 = 12, TyVector13 = 13, TyVector14 = 14, TyVector15 = 15 };
enum TyFEAlign { DefaultAlign = 0 };

class TupleType {
public:
    unsigned bits;                          // size in bits 0..11, base type in bits 12..16
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(unsigned base, unsigned long size) { Init((TyBaseType)base, (unsigned short)size, DefaultAlign); }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned Size() const { return bits & 0xfff; }
    __forceinline bool operator==(const TupleType &other) const { return bits == other.bits; }
private:
    friend TupleType ParsePackLength(unsigned long, unsigned short, unsigned short);
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *segment;                     // 0x0c
    char field_10[0xc];
    unsigned long size;                     // 0x1c
    unsigned flags;                         // 0x20
    char field_24[4];
    unsigned hash;                          // 0x28
    char field_2c[8];
    unsigned char kind;                     // 0x34
    char field_35[6];
    unsigned long typeFlags : 5;            // 0x3b: the front end's type
    unsigned long level : 4;
    unsigned long field_3c : 23;
    unsigned char : 1;                      // 0x3f
    unsigned char storageClass : 3;
    unsigned char : 4;
    unsigned char field_40;                 // 0x40: the alignment's code in the high four bits
    char field_41;
    unsigned char : 5;                      // 0x42
    unsigned char field_42_5 : 1;
    unsigned char : 2;
    char field_43;
    unsigned long parameterSize;            // 0x44
    char field_48[4];
    unsigned char segmentKind;              // 0x4c
    char field_4d[5];
    unsigned attributes;                    // 0x52
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;                      // 0x04
    unsigned char storage;                  // 0x08
    char field_9;
    unsigned char : 3;                      // 0x0a
    unsigned char field_a_3 : 1;
    unsigned char : 2;
    unsigned char field_a_6 : 1;
    unsigned char : 1;
    unsigned char : 4;                      // 0x0b
    unsigned char field_b_4 : 1;
    unsigned char field_b_5 : 1;
    unsigned char : 1;
    unsigned char isReadOnly : 1;
    tagSYM *base;                           // 0x0c
    char field_10[0x10];
    unsigned long number;                   // 0x20
    unsigned long size;                     // 0x24
    char field_28[8];
    unsigned char alignment;                // 0x30: the front end's code, plus 1
    unsigned char field_31_0 : 1;
    unsigned char : 7;
};

char *getmem(unsigned pool, unsigned bytes);

// The map from front-end to back-end symbols, with its GetEntry (src/p2symtab/map_entry.cpp) in line.
struct FESYMMAP {
    struct MapEntry {
        MapEntry *next;
        tagSYMBOL *sym;
        tagSYM *beSym;
        char field_c[0x18 - 0xc];
    };
    MapEntry *buckets[0x400];

    __forceinline MapEntry *GetEntry(tagSYMBOL *sym, bool insert)
    {
        unsigned bucket = sym->hash & 0x3ff;
        MapEntry *entry = buckets[bucket];
        while (entry) {
            if (entry->sym == sym)
                break;
            entry = entry->next;
        }
        if (!entry && insert) {
            entry = (MapEntry *)getmem(0, sizeof(MapEntry));
            entry->sym = sym;
            entry->next = buckets[bucket];
            buckets[bucket] = entry;
        }
        return entry;
    }
};

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
struct tagBV;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct SymTable {
    char field_0[0x48];
    tagBV *staticSyms;
};
struct GlobalOptions {
    char field_0[0x398];
    unsigned char : 1;
    unsigned char field_398_1 : 1;
    unsigned char : 6;
};
struct TypeWord {
    unsigned size : 12;
    unsigned base : 5;
    unsigned : 15;
};

// The compiling thread's state. In this file's own link the variable starts at 0x130 of the thread's block.
struct ThreadState {
    char field_130[0x850 - 0x130];
    GlobalOptions *options;                 // 0x850
    char field_854[4];
    FESYMMAP symbols;                       // 0x858
    char field_1858[0xdca0 - 0x1858];
    TypeWord pointerType, referenceType;    // 0xdca0, 0xdca4: the target's pointer types
    char field_dca8[0x11534 - 0xdca8];
    SymTable *symtab;                       // 0x11534
    char field_11538[0x12404 - 0x11538];
    int field_12404, field_12408;
};
extern __declspec(thread) ThreadState tls_130;
extern const TupleType g_103e7378, g_103e737c, g_103e7380, g_103e7384, g_103e7388;
extern const TupleType g_103e738c, g_103e7390, g_103e7394, g_103e7398;
extern const TupleType g_103f33a4, g_103f33a8, g_103f33ac, g_103f33b0;

__declspec(noreturn) void assert(const unsigned short *file, int line);
tagSYM *SymAlloc(unsigned char storage);
tagSBV *SbvGetOrAddNode(tagBV *bv, unsigned long bit);
int WpaSymbolIsGlobConst(tagSYMBOL *sym);

// Three callees with their matched bodies, kept as calls. The original was linked as a whole program: it does not compute the
// arguments that Init and ParsePackLength never read, and it knows that FeSymIsReadOnly leaves ecx alone.

// As in src/tupleType/init.cpp.
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}

// As in src/getattr/pack.cpp.
__declspec(noinline) TupleType ParsePackLength(unsigned long n, unsigned short, unsigned short)
{
    TupleType init;
    TupleType result = g_103e7378;
    switch (n) {
    case 16: result = g_103e737c; break;
    case 17: result = g_103e7380; break;
    case 18: result = g_103e7384; break;
    case 29: result = g_103e7388; break;
    case 30: result = g_103e738c; break;
    case 31: result = g_103e7390; break;
    case 8:
        init.Init(TyStruct6, 8, DefaultAlign);
        result = init;
        break;
    }
    return result;
}

// As in src/sym/promote.cpp.
__declspec(noinline) unsigned char FeSymIsReadOnly(tagSYMBOL *sym)
{
    tagSYMBOL *seg = sym->segment;
    if (!seg || (seg->attributes && (seg->attributes & 0x80000000)))
        return 0;
    unsigned char kind = seg->segmentKind;
    return kind == 0 || kind == 4 || kind == 0x1b || kind == 0x20 ||
           kind == 0x1f || kind == 5 || kind == 0x23;
}

// SSGetBESym and SSSetBESym in line.
static __forceinline tagSYM *GetBackendSym(tagSYMBOL *sym)
{
    FESYMMAP::MapEntry *entry = tls_130.symbols.GetEntry(sym, false);
    return entry ? entry->beSym : 0;
}

static __forceinline void SetBackendSym(tagSYMBOL *sym, tagSYM *s)
{
    tls_130.symbols.GetEntry(sym, true)->beSym = s;
}

static __forceinline void SbvSetBit(tagBV *bv, unsigned long bit)
{
    tagSBV *node = SbvGetOrAddNode(bv, bit);
    node->bits |= BIT_masks[bit & 63];
}

// How many bits the value takes.
static __forceinline unsigned char BitLength(unsigned value)
{
    unsigned n = 0;
    do {
        n++;
    } while (value >>= 1);
    return (unsigned char)n;
}

// Fields that the original takes out of their word before it uses them: each has a local of its own.
static __forceinline unsigned LevelOf(tagSYMBOL *sym)
{
    unsigned level = sym->level;
    return level;
}

static __forceinline unsigned FlagsOf(tagSYMBOL *sym)
{
    unsigned flags = sym->flags;
    return flags;
}

static __forceinline unsigned short AlignmentOf(tagSYMBOL *sym)
{
    unsigned bits = sym->field_40;
    unsigned short log2 = (unsigned short)(bits >> 4);
    return log2;
}

// As in p2type (src/getattr/savant_b171.cpp). The assertion keeps the base type's own mask apart from the one below.
static __forceinline unsigned BaseOf(const TypeWord *type)
{
    unsigned base = type->base;
    __assume(type != 0);
    return base;
}

// What TupleType::Init does, in line.
static __forceinline unsigned Pack(unsigned base, unsigned long size)
{
    return (base & 0x1f) << 12 | (size & 0xfff);
}

static __forceinline bool IsVectorType(const TupleType &type)
{
    return type == g_103f33a8 || type == g_103f33ac || type == g_103f33b0 ||
           (type.BaseType() == TyVector12 && type.Size() <= 16) || (type.BaseType() == TyVector13 && type.Size() <= 16) ||
           (type.BaseType() == TyVector14 && type.Size() <= 16);
}

// Kind 0 and storage class 0 do not occur, but the original's jump tables have an (empty) entry for them. The assignment in
// front of the assertion is what keeps the entry here.
// @ 0x100a8210 forced 0,5,6,7,8,9,10,1,2,62,13,14,15,35,36,37,49,39,50,78,52,53,17,18,59,60,67,68,69,79,80,20,21,22,24,27,28,31,32,56,57,58,33,34,55,42,43,44,88,91,93,29,45,46,89,106,25,61,11,30,3,4,12,51,70,71,72,94,95,105,54,77,41,47,48,64,65,66,73,74,75,38,92,90,83,84,19,100,76,16,26,99,85,86,107,87,97,98,101,102,103/63,104,96,81,82,23,40; counts entry=1000000 fill vflags@1=2 v@1=0:0,2:900000,4:20000,6:20000,8:20000 v@3=0:80000,2:10000,4:10000 @5=1 @6=20 @121=0 @122=1 @145=1000 @146=1; frame align pad; prio _frontType$1 first; prio _s$2 first; prio _sym$1 first; reg _s$2 ebx; reg _bucket$1#2 ecx
tagSYM *SymMakeUserVar(tagSYMBOL *sym)
{
    int isPacked = 0;
    tagSYM *s = GetBackendSym(sym);
    if (s)
        return s;

    unsigned char storage;
    switch (sym->kind) {
    case 1:
        switch (sym->storageClass) {
        case 1: storage = 4; break;
        case 2: case 6: storage = LevelOf(sym) == 4 ? 8 : 7; break;
        case 3: storage = 5; break;
        case 4: case 7:
            switch (LevelOf(sym)) {
            case 1: case 2: storage = 7; break;
            case 4: storage = 8; break;
            default: storage = 9; break;
            }
            break;
        case 5: storage = (FlagsOf(sym) & 0x20) ? 7 : 5; break;
        case 0: storage = 0;
        default: __assume(0);
        }
        break;
    case 2: storage = 4; break;
    case 3: storage = 11; break;
    case 4: storage = 10; break;
    case 0: storage = 0;
    default: __assume(0);
    }

    s = SymAlloc(storage);
    SetBackendSym(sym, s);
    s->symbol = sym;

    TupleType type;
    unsigned long size;
    unsigned kind = sym->kind;
    if (kind == 3) {
        type = g_103f33a4;
        size = 4;
    } else {
        unsigned alignment = 0;
        if (kind == 1 || kind == 2 || kind == 8)
            alignment = AlignmentOf(sym);
        else if (kind == 4)
            alignment = BitLength(4);       // for a parameter: 4 is probably the size of its slot
        s->alignment = (unsigned char)(alignment + 1);
        size = sym->kind == 4 ? sym->parameterSize : sym->size;

        // p2type(frontType, size, 0, 0), written here in full.
        unsigned frontType = sym->typeFlags;
        unsigned long packedSize = size;
        TupleType converted;                // copied after the switch, as p2type's result is
        switch (frontType) {
        case 0: converted = g_103e7378; break;
        case 1: converted.bits = Pack(1, packedSize); break;
        case 2: converted.bits = Pack(2, packedSize); break;
        case 3: case 11: case 12: converted.bits = Pack(BaseOf(&tls_130.pointerType), packedSize); break;
        case 4: converted = TupleType(BaseOf(&tls_130.referenceType), packedSize); break;
        case 5: case 10: converted.bits = Pack(5, packedSize); break;
        case 6:
            if (packedSize >= 0x1000)
                packedSize = 0;
            converted.bits = Pack(TyStruct6, packedSize);
            break;
        case 7:
            if (packedSize)
                converted = TupleType(TyStruct6, packedSize);
            else
                converted = g_103e7394;
            break;
        case 13: converted = ParsePackLength(packedSize, 0, 0); break;
        case 14: converted = g_103e7398; break;
        case 17: converted = g_103e7384; break;
        case 18: converted = g_103e7380; break;
        case 19: converted = g_103e737c; break;
        case 20: converted = g_103e7388; break;
        case 21: converted = g_103e7390; break;
        case 22: converted = g_103e738c; break;
        default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\getattr.c", 0x3e4);
        }
        type = converted;
        isPacked = frontType == 12;
    }

    if (type.BaseType() == TyVector15 || IsVectorType(type))
        type = TupleType(type.BaseType(), size);

    s->type = type;
    s->size = size;
    s->storage = storage;
    s->base = s;
    if (sym->kind == 1)
        s->field_b_4 = sym->field_42_5;
    else
        s->field_b_4 = 0;
    if (sym->flags & 0x20000000)
        tls_130.field_12408 = 1;
    if (isPacked) {
        if (tls_130.options->field_398_1) {
            s->field_a_6 = 1;
            tls_130.field_12404 = 1;
        } else {
            s->field_31_0 = 1;
        }
    }
    if (storage == 7 || storage == 8) {
        if (FeSymIsReadOnly(sym) || WpaSymbolIsGlobConst(sym))
            s->isReadOnly = 1;
        else
            SbvSetBit(tls_130.symtab->staticSyms, s->number);
    }
    if (sym->kind == 1 && (sym->typeFlags == 3 || sym->typeFlags == 12 || sym->typeFlags == 4)) {
        s->field_a_3 = 1;
        s->field_b_5 = 1;
    }
    return s;
}
