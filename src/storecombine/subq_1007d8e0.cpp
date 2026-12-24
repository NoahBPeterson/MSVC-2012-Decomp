// PpSsaCanCreatePackedConstLeafChainTable (storecombine.obj): can the two constants of a chain be packed into one
// of the combined size?
enum TyBaseType { TyInt = 2 };
enum TyFEAlign { TyAlignDefault = 0 };
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;             // 0x08
    char field_9[3];
    tagSYM *base;                   // 0x0c
    char field_10[0x10];
    unsigned number;                // 0x20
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
    void set_ssa_DefNo(unsigned number);
    static __int64 FixIval(__int64 value, TupleType type);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
};
// A table of store chains: rows of stores to combine, one column per element.
struct Chaintbl {
    int rows;                       // 0
    int cols;                       // 4
    Tuple *chain[4][10];            // 0x08
    TupleType type;                 // 0xa8: the type of the combined value
    int total;                      // 0xac: its size in bytes
    int elemSize;                   // 0xb0
    int row;                        // 0xb4: the row with the lowest address
    Tuple *stores[11];              // 0xb8
    Tuple *last;                    // 0xe4
    char field_e8[0x134 - 0xe8];
    Tuple *result;                  // 0x134
};

int PpSsaIsIntConst(Tuple *, __int64 *);
Tuple *PpSsaFindDef(Tuple *, Tuple **);
int PpSsaIsBroadcast(Tuple *, int);
tagSYM *RegGetSubReg(tagSYM *, int size, int offset);

static __forceinline void SetDef(Tuple *t, Tuple *def)
{
    t->defFlags = 0;
    t->def = def;
}

// @ 0x1007d8e0 forced 0,1,3,7,8,12,13,14,4,5,6,9,10,11,2; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
int __fastcall PpSsaCanCreatePackedConstLeafChainTable(Chaintbl &table)
{
    Tuple *store = table.stores[table.cols];
    Tuple *last = table.last;
    __int64 first, second;
    {
        __int64 a, b;
        PpSsaIsIntConst(store->src, &a);
        PpSsaIsIntConst(last->src, &b);
        first = Tuple::FixIval(a, TupleType(TyInt, table.elemSize, TyAlignDefault));
        second = Tuple::FixIval(b, TupleType(TyInt, table.elemSize, TyAlignDefault));
    }
    __int64 packed;
    if (table.chain[table.row][0] == store)
        packed = second << (table.elemSize * 8) | first;
    else
        packed = first << (table.elemSize * 8) | second;
    if (table.elemSize == 4 && packed != (int)packed)
        return 0;
    Tuple *leaf = 0;
    if (first == second) {
        Tuple *link;
        Tuple *def = PpSsaFindDef(store->src, &link);
        if (def && PpSsaIsBroadcast(def, table.total)) {
            leaf = Tuple::MakePhysReg(RegGetSubReg(store->src->reg->base, table.total * 8, 0)->number, table.type);
            leaf->set_ssa_DefNo(0);
            SetDef(leaf, link);
        }
    }
    if (!leaf)
        leaf = Tuple::MakeIntConst(table.type, packed);
    table.result = leaf;
    return 1;
}
