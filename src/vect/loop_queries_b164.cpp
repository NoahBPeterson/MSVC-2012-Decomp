// Vectoriser: small questions about a loop, asked before it is given to several threads.
#include <string.h>

struct tagBV;
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

struct tagSYMBOL {
    int field_0;
    const char *name;
};

// One storage record of a symbol; the records of a symbol form a list.
struct SymStorage {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[7];
    SymStorage *next;               // 0x10
};

struct tagSYM {
    union {
        int field_0;
        struct { int pad; tagSYMBOL *symbol; };
    };
    int field_8;
    SymStorage *storage;            // 0xc
    char field_10[0x10];
    unsigned long number;           // 0x20
    tagSYMBOL *function;            // 0x24
    char field_28[0x15];
    unsigned char field_3d;
};

struct LoopInfo;

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    int field_20;
    tagSYMBOL *symbol;              // 0x24
    union { __int64 value; tagBLOCK *block; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    LoopInfo *loop;                 // 0x3c
    static __int64 FixIval(__int64 value, TupleType type);
};

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *start;                   // 0x1c
    Tuple *end;                     // 0x20
};

struct LoopInfo {
    char field_0[0x24];
    Tuple *first;                   // 0x24
    char field_28[0x38];
    tagBV *field_60;
    tagBV *field_64;
};

enum tagMEMPOOL { MEMPOOL_0 };
int iltype(TupleType);
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYM *SymMakeUserVar(tagSYMBOL *);
unsigned long SSMarkWasUsed(tagSYMBOL *);
unsigned char SbvTestBit(tagBV *, unsigned long);

extern TupleType g_103f38a0;        // a 4-byte integer (0x1004)

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline tagSYMBOL *SymbolOf(Tuple *leaf)
{
    __assume(leaf != 0);
    return leaf->symbol;
}
static __forceinline const char *NameOf(tagSYMBOL *symbol)
{
    __assume(symbol != 0);
    return symbol->name;
}

// Makes a new local variable of the type.
// @ 0x101e8070 exact
tagSYM *sub_101e8070(TupleType type)
{
    tagSYM *sym = SymMakeUserVar(newname(iltype(type), type.Size(), 3, MEMPOOL_0, 4, 0));
    sym->field_3d = 1;
    SymStorage *first = sym->storage;
    for (SymStorage *s = first; s; s = s->next)
        s->kind = 5;
    SSMarkWasUsed(first->symbol);
    return sym;
}

// Is the symbol in neither of the loop's two sets?
// @ 0x101e80d0 exact
bool sub_101e80d0(tagSYM *sym, Tuple *loop)
{
    unsigned long number = sym->number;
    LoopInfo *info = loop->loop;
    if (SbvTestBit(info->field_60, number))
        return false;
    if (SbvTestBit(info->field_64, number))
        return false;
    return true;
}

// Is the operand a 4-byte integer, or a constant that fits one?
// @ 0x101e8100 exact
bool sub_101e8100(Tuple *t)
{
    if (TupleType::EquivType(t->type, g_103f38a0))
        return true;
    if (KindOf(t) == 7) {
        __int64 value = t->value;
        if (value == (int)Tuple::FixIval(value, g_103f38a0))
            return true;
    }
    return false;
}

// Does the loop, or one inside it, call the runtime's "C2VectParallel"?
// @ 0x101e8150 exact
bool sub_101e8150(Tuple *loop)
{
    for (Tuple *t = loop->loop->first; t; t = t->next) {
        if ((t->flags & 1) && KindOf(t) == 0xe && SymbolOf(t->src) && NameOf(SymbolOf(t->src)) &&
            strstr(NameOf(SymbolOf(t->src)), "C2VectParallel"))
            return true;
        if ((t->flags & 1) && t->kind == 0x1f && sub_101e8150(t))
            return true;
    }
    return false;
}
