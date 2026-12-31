// PpSsaCanCreatePackedConstLeafChainTable (storecombine.obj): can the two constants of a chain be packed into one
// of the combined size?
#include "tuple.h"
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
