// build: /O2
// SymMakeUserVar: the back-end symbol of a front-end variable.
enum TyBaseType { TY_NONE = 0 };
enum TyFEAlign { FEALIGN_NONE = 0 };

class TupleType {
public:
    unsigned bits;                          // size in bits 0..11, base type in bits 12..16
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(unsigned base, unsigned long size)
    {
        TyFEAlign align;                    // not set: Init does not read it
        Init((TyBaseType)base, (unsigned short)size, align);
    }
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned Size() const { return bits & 0xfff; }
    __forceinline bool operator==(const TupleType &other) const { return bits == other.bits; }
private:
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
    unsigned char field_40;                 // 0x40: the alignment (log2) in the high four bits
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
    unsigned char alignment;                // 0x30: log2, plus 1
    unsigned char field_31_0 : 1;
    unsigned char : 7;
};

// The map from front-end to back-end symbols (src/include/symtab.h, FESYMMAP).
struct MapEntry {
    MapEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
    char field_c[0x18 - 0xc];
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

extern __declspec(thread) GlobalOptions *tls_850;
extern __declspec(thread) MapEntry *tls_858[0x400];
struct TypeWord {
    unsigned size : 12;
    unsigned base : 5;
    unsigned : 15;
};
extern __declspec(thread) TypeWord tls_dca0, tls_dca4;     // the target's pointer types
extern __declspec(thread) SymTable *tls_11534;
extern __declspec(thread) int tls_12404, tls_12408;
extern const TupleType g_103e7378, g_103e737c, g_103e7380, g_103e7384, g_103e7388;
extern const TupleType g_103e738c, g_103e7390, g_103e7394, g_103e7398;
extern const TupleType g_103f33a4, g_103f33a8, g_103f33ac, g_103f33b0;

__declspec(noreturn) void assert(const wchar_t *file, int line);
char *getmem(unsigned pool, unsigned bytes);
tagSYM *SymAlloc(unsigned char storage);
tagSBV *SbvGetOrAddNode(tagBV *bv, unsigned long bit);
TupleType ParsePackLength(unsigned long, unsigned short, unsigned short);
int WpaSymbolIsGlobConst(tagSYMBOL *sym);

static __forceinline unsigned char bitLength(unsigned value)
{
    unsigned n = 0;
    do {
        n++;
    } while (value >>= 1);
    return (unsigned char)n;
}

// Reads with an assertion: the original takes the field out before it uses it (docs/codegen.md, *Reading fields*).
static __forceinline unsigned LevelOf(tagSYMBOL *sym)
{
    unsigned level = sym->level;
    __assume(sym != 0);
    return level;
}

static __forceinline unsigned FlagsOf(tagSYMBOL *sym)
{
    unsigned flags = sym->flags;
    __assume(sym != 0);
    return flags;
}

static __forceinline unsigned BaseOf(const TypeWord *type)
{
    unsigned base = type->base;
    __assume(type != 0);
    return base;
}

static __forceinline unsigned short AlignmentOf(tagSYMBOL *sym)
{
    unsigned bits = sym->field_40;
    unsigned short log2 = (unsigned short)(bits >> 4);
    __assume(sym != 0);
    return log2;
}

// As in src/sym/promote.cpp, which has the marker. The body is here because the original's call after this one relies
// on ecx being left alone.
unsigned char FeSymIsReadOnly(tagSYMBOL *sym)
{
    tagSYMBOL *seg = sym->segment;
    if (!seg || (seg->attributes && (seg->attributes & 0x80000000)))
        return 0;
    unsigned char kind = seg->segmentKind;
    return kind == 0 || kind == 4 || kind == 0x1b || kind == 0x20 ||
           kind == 0x1f || kind == 5 || kind == 0x23;
}

// @ 0x100a8210 open 81% regalloc: with frame align pad, conv dead=3 for Init and dead=2,3 for ParsePackLength, a weight for each branch and case (counts fill; v@1 with vflags@1=2, so that kind 1 is tested first; no weight for storage class 5, type 13 and the default of the type; L79#1=100/1), prio 5 and edi for frontType and ecx for size, the switches come out as in the original and 61 instructions differ: in case 3 the original has the base type in eax and masks size in ecx, so that size is read from its slot (into eax) at the end; ours the other way round. The thread block is reloaded into ecx, not eax, and ecx is loaded again before WpaSymbolIsGlobConst, although FeSymIsReadOnly stands in the file
tagSYM *SymMakeUserVar(tagSYMBOL *sym)
{
    int isPacked = 0;
    MapEntry *entry = tls_858[sym->hash & 0x3ff];
    while (entry) {
        if (entry->sym == sym)
            break;
        entry = entry->next;
    }
    if (entry && entry->beSym)
        return entry->beSym;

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
        case 0: storage = 0; __assume(0); break;
        case 5: storage = (FlagsOf(sym) & 0x20) ? 7 : 5; break;
        default: __assume(0);
        }
        break;
    case 0: storage = 0; __assume(0); break;
    case 2: storage = 4; break;
    case 3: storage = 11; break;
    case 4: storage = 10; break;
    default: __assume(0);
    }

    tagSYM *s = SymAlloc(storage);
    MapEntry **bucket = &tls_858[sym->hash & 0x3ff];
    for (entry = *bucket; entry; entry = entry->next) {
        if (entry->sym == sym)
            break;
    }
    if (!entry) {
        entry = (MapEntry *)getmem(0, sizeof(MapEntry));
        entry->sym = sym;
        entry->next = *bucket;
        *bucket = entry;
    }
    entry->beSym = s;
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
            alignment = bitLength(kind);    // log2, plus 1, of the size of a parameter: 4 bytes
        s->alignment = (unsigned char)(alignment + 1);
        size = sym->kind == 4 ? sym->parameterSize : sym->size;

        // p2type (src/mdmiscw/parameters.cpp), inlined, and TupleType::Init in most of its cases.
        unsigned frontType = sym->typeFlags;
        switch (frontType) {
        case 0: type = g_103e7378; break;
        case 1: type.bits = 0x1000 | (size & 0xfff); break;
        case 2: type.bits = 0x2000 | (size & 0xfff); break;
        case 3: case 11: case 12: type.bits = (BaseOf(&tls_dca0) << 12) | (size & 0xfff); break;
        case 4: type = TupleType(BaseOf(&tls_dca4), size); break;
        case 5: case 10: type.bits = 0x5000 | (size & 0xfff); break;
        case 6: {
            unsigned long small = size;
            if (small >= 0x1000)
                small = 0;
            type.bits = 0x6000 | (small & 0xfff);
            break;
        }
        case 7:
            if (size)
                type = TupleType(6, size);
            else
                type = g_103e7394;
            break;
        case 13: type = ParsePackLength(size, 0, 0); break;
        case 14: type = g_103e7398; break;
        case 17: type = g_103e7384; break;
        case 18: type = g_103e7380; break;
        case 19: type = g_103e737c; break;
        case 20: type = g_103e7388; break;
        case 21: type = g_103e7390; break;
        case 22: type = g_103e738c; break;
        default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\getattr.c", 0x3e4);
        }
        isPacked = frontType == 12;
    }

    unsigned base = type.BaseType();
    if (base == 15 || type == g_103f33a8 || type == g_103f33ac || type == g_103f33b0 ||
        (base == 12 && type.Size() <= 16) || (base == 13 && type.Size() <= 16) ||
        (base == 14 && type.Size() <= 16))
        type = TupleType(base, size);

    s->type = type;
    s->size = size;
    s->storage = storage;
    s->base = s;
    if (sym->kind == 1)
        s->field_b_4 = sym->field_42_5;
    else
        s->field_b_4 = 0;
    if (sym->flags & 0x20000000)
        tls_12408 = 1;
    if (isPacked) {
        if (tls_850->field_398_1) {
            s->field_a_6 = 1;
            tls_12404 = 1;
        } else {
            s->field_31_0 = 1;
        }
    }
    if (storage == 7 || storage == 8) {
        if (FeSymIsReadOnly(sym) || WpaSymbolIsGlobConst(sym)) {
            s->isReadOnly = 1;
        } else {
            unsigned long number = s->number;
            tagSBV *node = SbvGetOrAddNode(tls_11534->staticSyms, number);
            node->bits |= BIT_masks[number & 63];
        }
    }
    if (sym->kind == 1 && (sym->typeFlags == 3 || sym->typeFlags == 12 || sym->typeFlags == 4)) {
        s->field_a_3 = 1;
        s->field_b_5 = 1;
    }
    return s;
}
