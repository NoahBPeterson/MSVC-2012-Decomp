// build: ltcg
// Copies a parameter that an overrun could change into a local variable that is safe from it.
#include <stdio.h>
#include <string.h>
#pragma intrinsic(strlen)

struct tagSYMTAB;
struct tagSYMBOL;
enum tagMEMPOOL { POOL_0 };
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType &operator=(const TupleType &other) { bits = other.bits; return *this; }
    static bool EquivType(const TupleType &, const TupleType &);
};
struct FrontSymbol {
    char field_0[0x10];
    int field_10;
    char field_14[0x28];
    int guarded;                                    // 0x3c
};
struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_a;
    unsigned char field_b;
    FrontSymbol *front;                             // 0x0c
    char field_10[0x14];
    int size;                                       // 0x24
    char field_28[8];
    unsigned char align;                            // 0x30: one more than the power of two
    char field_31[7];
    tagSYM *copy;                                   // 0x38: the safe variable
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x18];
    unsigned flags;                                 // 0x20
    int field_24;
    unsigned hash;                                  // 0x28
    char field_2c[0xb];
    tagSYM *original;                               // 0x37
    unsigned storage : 5;                           // 0x3b
    unsigned field_3b : 27;
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    int field_c;
    TupleType type;
    char field_14[0x10];
    tagSYM *sym;                                    // 0x24
    char field_28[0xc];
    Tuple *dst;                                     // 0x34
    int field_38;
    unsigned char exceptFlags;                      // 0x3c

    typedef void (*Insert)(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeDataAddr(unsigned long, tagSYM *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *, long, Tuple *, Tuple *, unsigned, unsigned char);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, Insert, Tuple *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
};

struct tagFUNC {
    char field_0[0x18];
    tagSYMTAB *symbols;
};
struct tagPROBEINFO {
    char field_0[0x49];
    unsigned char flags;
};
struct RealSize {
    RealSize *next;
    tagSYMBOL *symbol;
    int size;
};

struct BeSymEntry {
    BeSymEntry *next;
    tagSYMBOL *sym;
    tagSYM *beSym;
};
struct BeSymMap {
    BeSymEntry *buckets[0x400];
};
// The thread's state, from offset 8 of its block.
struct ThreadState {
    char field_8[0x850];
    BeSymMap beSyms;                                // 0x858
    char field_1858[0xc448];
    unsigned pointerType;                           // 0xdca0
    char field_dca4[0x2a8c];
    RealSize *realSizes;                            // 0x10730: structs passed by address, with the size of what is pointed to
    char field_10734[8];
    int field_1073c;
    char field_10740[0x14];
    int field_10754;
};
struct ThreadBlock { int field_0[2]; ThreadState state; };
// Defined here, so that the link puts it at the start of the thread's block.
__declspec(thread) ThreadBlock tls_0;
extern TupleType g_103e79a0, g_103e79a4;
extern const unsigned long SymExtractOpcode[];

TupleType p2type(unsigned, unsigned long, unsigned short, unsigned short);
tagSYMBOL *newnametab(tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long, unsigned char);
char *getmem(unsigned, unsigned);
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
void SymSetAddrTaken(tagSYM *);
void ChangeSymbolAlignment(tagSYMBOL *, unsigned);
unsigned LoGetCorrectOprAlignment(Tuple *, unsigned, unsigned);
tagPROBEINFO *PogoSetCallIntrInfo(Tuple *, unsigned);

// The bodies of two it calls: the caller relies on the registers they leave alone.
__declspec(noinline) tagSYM *SSGetBESym(tagSYMBOL *sym)
{
    BeSymMap *map = &tls_0.state.beSyms;
    __assume(map != 0);
    BeSymEntry *entry = map->buckets[sym->hash & 0x3ff];
    while (entry && entry->sym != sym)
        entry = entry->next;
    return entry ? entry->beSym : 0;
}

__declspec(noinline) int PogoMdIntrinIsCall(unsigned short op)
{
    int opcode = op;
    return opcode == 0xd8 || opcode == 0xdb || opcode == 0x11e || opcode == 0x12b
        || (opcode > 0x150 && opcode <= 0x152);
}

__declspec(noinline) int CgiIntrinProducesFlow(unsigned short op)
{
    int x = op;
    return x >= 0xa3 && (x <= 0xa7 || x == 0xaa || x == 0xd8 || (unsigned)(x - 843) <= 4);
}

static __forceinline const TupleType &PointerType()
{
    return (const TupleType &)tls_0.state.pointerType;
}

// A second caller, so that the two above keep their parameter.
int IsCallLike(unsigned short op)
{
    return PogoMdIntrinIsCall(op) || CgiIntrinProducesFlow(op);
}

static __forceinline unsigned BaseOf(const TupleType &type)
{
    return (type.bits >> 12) & 0x1f;
}

static __forceinline unsigned short ByteSize(unsigned bits)
{
    unsigned size = bits & 0xfff;
    __assume(size < 0x1000);
    return size;
}

static __forceinline unsigned short SizeOf(const TupleType &type)
{
    return type.bits & 0xfff;
}

static __forceinline bool IsBlock(const TupleType &type)
{
    return BaseOf(type) == 6 || BaseOf(type) == 7;
}

static __forceinline Tuple *Constant(__int64 value, Tuple *where)
{
    return Tuple::MakeTmpUnary(0x50d, g_103e79a4, Tuple::MakeIntConst(g_103e79a4, value), Tuple::InsertBefore, where);
}

static __forceinline Tuple *AddressOf(tagSYM *sym, Tuple *where)
{
    return Tuple::MakeTmpUnary(0x50d, PointerType(), Tuple::MakeDataAddr(SymExtractOpcode[sym->kind], sym),
                               Tuple::InsertBefore, where)->dst;
}

static __forceinline unsigned StorageOf(tagSYMBOL *symbol)
{
    unsigned storage = symbol->storage;
    __assume(symbol != 0);
    return storage;
}

static __forceinline const char *NameOf(tagSYMBOL *symbol)
{
    __assume(symbol != 0);
    return *(char *volatile *)&symbol->name;
}

// @ 0x101c4430 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; frame align pad; reg t1070 edx; reg s1357 esi; reg s1358 edx; reg t1120 esi
tagSYMBOL *BGIMakeProtectedCopy(tagFUNC *fn, Tuple *, tagSYM *sym, Tuple *leaf, Tuple *where, Tuple **except)
{
    unsigned char storage = StorageOf(sym->symbol);
    Tuple *source = leaf;
    int size = IsBlock(leaf->type) ? sym->size : SizeOf(leaf->type);
    if (sym->symbol->flags & 8) {
        ThreadState *state = &tls_0.state;
        __assume(state != 0);
        RealSize *real = state->realSizes;
        while (real && real->symbol != sym->symbol)
            real = real->next;
        if (real) {
            size = real->size;
            storage = 6;
            TupleType block;
            block = p2type(6, size, 0, 0);
            source = Tuple::MakeIndir(0x4fe, block, 0, 0, leaf, 0, 0, 0xff);
        }
    }

    tagSYMBOL *copy = newnametab(fn->symbols, storage, size, 1, POOL_0, 1, sym->symbol->flags & 0x44000000, 0);
    tagSYMBOL *symbol = sym->symbol;
    if (NameOf(symbol)) {
        unsigned length = strlen(NameOf(symbol)) + 13;
        char *name = getmem(0, length);
        sprintf_s(name, length, "%s$%s", NameOf(symbol), "GuardedCopy");
        copy->name = name;
        copy->original = sym;
    }
    sym->copy = SymMakeUserVar(copy);
    TupleType type = sym->copy->type;
    tagSYM *whole = SymMakeEquiv(sym->copy, type, ByteSize(type.bits), 0);
    Tuple *dst = Tuple::MakeSym(SymExtractOpcode[whole->kind], type, whole);

    if (IsBlock(type)) {
        if (size >= 0x1000) {
            Tuple *count = Constant(size, where)->dst;
            Tuple *call = AddressOf(sym, where);
            Tuple *to = AddressOf(whole, where);
            if (source != leaf)
                Tuple::MakeTmpUnary(0x50d, (const TupleType &)tls_0.state.pointerType, Tuple::Copy(leaf, POOL_0), Tuple::InsertBefore, where);
            else
                call = Tuple::MakeIntrinsic(0, (const TupleType &)tls_0.state.pointerType, 0, to, call, count, 0, 0xac, Tuple::InsertBefore, where);
            if (source != leaf) {
                unsigned toAlign = LoGetCorrectOprAlignment(dst, 8, 8);
                unsigned fromAlign = LoGetCorrectOprAlignment(source, 8, 8);
                Tuple *a = Constant(toAlign, call);
                Tuple *b = Constant(fromAlign, call);
                Tuple::AppendSrc(call, a->dst);
                Tuple::AppendSrc(call, b->dst);
            }
            if (tls_0.state.field_1073c && (PogoMdIntrinIsCall(0xac) || CgiIntrinProducesFlow(0xac))) {
                tls_0.state.field_10754 = 1;
                PogoSetCallIntrInfo(call, 0)->flags |= 0x20;
            }
        } else {
            __int64 bytes = ByteSize(type.bits);
            Tuple::MakeMbUnary(0x525, type, dst, source, Tuple::MakeIntConst(g_103e79a0, bytes),
                               Tuple::InsertBefore, where);
        }
    } else {
        Tuple::MakeUnary(0x510, type, dst, leaf, Tuple::InsertBefore, where);
    }

    if (leaf->sym->field_b & 0x10) {
        tagSYM *safe = dst->sym;
        ChangeSymbolAlignment(safe->symbol, (unsigned)(1ui64 << (unsigned char)(leaf->sym->align - 1)));
    }

    ThreadBlock *types = &tls_0;
    __assume(types != 0);
    if (!TupleType::EquivType((const TupleType &)types->state.pointerType, leaf->type)) {
        Tuple *marker = Tuple::MakeExcept(0x577, leaf->type);
        marker->exceptFlags |= 2;
        Tuple::AppendDst(marker, leaf);
        Tuple::InsertBefore(where, marker);
    } else {
        if (!*except) {
            Tuple *marker = Tuple::MakeExcept(0x577, (const TupleType &)tls_0.state.pointerType);
            marker->exceptFlags |= 2;
            *except = marker;
        }
        Tuple::AppendDst(*except, leaf);
    }

    copy->flags |= 0x2000;
    if (SSGetBESym(copy)->front->field_10 == 0)
        SSGetBESym(copy)->flags |= 2;
    else
        SymSetAddrTaken(SSGetBESym(copy));
    SSGetBESym(copy)->front->guarded = 1;
    return copy;
}
