// Clears a chain table and picks the combined type and size from the first store.
#include <string.h>
enum TyBaseType { TyInt = 2 };
enum TyFEAlign { TyAlignDefault = 0 };
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
};
union tagYMMVALTYPE {
    unsigned char bytes[32];
    __int64 quads[4];
};
class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char field_f;
    TupleType type;                 // 0x10
    unsigned defFlags : 2;          // 0x14
    unsigned defNo : 30;
    Tuple *def;                     // 0x18
    unsigned field_1c_lo : 4;       // 0x1c
    unsigned field_1c_hi : 28;
    unsigned short line;            // 0x20
    short field_22;
    tagSYM *sym;                    // 0x24
    union { tagSYM *reg; unsigned pas; };   // 0x28
    tagSYM *indirect;               // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    long field_38;
    unsigned char field_3c;
};
// A table of store chains: rows of stores to combine, one column per element.
struct Chaintbl {
    int rows;
    int cols;
    Tuple *chain[4][10];            // 0x08
    TupleType type;                 // 0xa8: the type of the combined value
    int total;                      // 0xac: its size in bytes
    int elemSize;                   // 0xb0
    int row;                        // 0xb4
    int field_b8;
    Tuple *end[10];                 // 0xbc
    Tuple *last;                    // 0xe4
    int field_e8[9];
    Tuple *packed[10];              // 0x10c
    Tuple *result;                  // 0x134
};
struct SsaUse {
    Tuple **slot;
    Tuple *use;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
};
extern __declspec(thread) SsaDefUses *tls_114cc;
extern const unsigned long RegAttrib[];
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
static __forceinline int IsPhysReg(Tuple *t) { return IsKind(t->kind, 1) && t->reg && t->reg->kind == 1; }
static __forceinline Tuple *SsaDef(Tuple *t)
{
    if (!In(t->kind, 6) && !In(t->kind, 0x60))
        return 0;
    if (IsPhysReg(t) && RegAttrib[t->reg->number] & 4)
        return 0;
    return t->def;
}
struct tagMOD {
    char field_0[0x363];
    unsigned char field_363;
    unsigned char field_364;
};
struct TLSSTATE { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) TLSSTATE tls_8;
int PpSsaIsIntConst(Tuple *, __int64 *);
extern TupleType g_103fa2f4;
extern TupleType g_103fa2f8;
// @ 0x1007eb50 forced 0,1,2,3,4,5,7,16,17,8,9,15,10,12,13,6,11/14; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
int PpSsaInitChaintbl(Chaintbl &table, Tuple *t)
{
    table.rows = 0;
    table.cols = 0;
    for (int col = 0; col < 10; col++) {
        table.packed[col] = 0;
        for (int row = 0; row < 4; row++)
            table.chain[row][col] = 0;
    }
    table.result = 0;
    table.elemSize = t->dst->type.size();
    if (In(t->type.bits >> 12 & 0x1f, 0x1e)) {
        if (!PpSsaIsIntConst(t->src, 0))
            return 0;
        table.total = table.elemSize * 2;
        table.type.bits = (unsigned short)table.total & 0xfff | 0x2000;
        return 1;
    }
    table.total = 16;
    if (table.elemSize == 8)
        table.type = g_103fa2f8;
    else if (table.elemSize == 4)
        table.type = g_103fa2f4;
    else {
        if (table.elemSize != 16)
            return 0;
        TLSSTATE *state = &tls_8;
        __assume(state != 0);
        if (!state->module->field_364)
            return 0;
        TyBaseType base = (TyBaseType)(t->dst->type.bits >> 12 & 0x1f);
        table.total = 0x20;
        table.type = TupleType(base, 0x20, TyAlignDefault);
    }
    return 1;
}
