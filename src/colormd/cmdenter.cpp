// The entry transfer for a colored symbol, paired with CmdInsertExit.
// Tuple::Copy takes tagMEMPOOL here, as in the public name.
#include "tuple.h"
enum tagMEMPOOL { MEMPOOL_DEFAULT };
struct tagSYM;

struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind;
    char pad_9[0x23];
    Tuple *value;
    char pad_30[0xc];
    tagSYM *home;
};
extern TupleType g_103fa628, g_103fa62c;

// @ 0x100ce5b0 forced 0,7,9,10,11,15,16,17,1,2,3,4,6,12,13,14,5,8; frame align on
Tuple *CmdInsertEnter(tagSYM *sym, tagSYM *reg, Tuple *where)
{
    if (sym->kind == 13) {
        TupleType type = sym->type.bits == g_103fa628.bits ? g_103fa62c : sym->type;
        Tuple *value = sym->value;
        Tuple *src = value->kind == 7
            ? Tuple::MakeIntConst(type, value->integer)
            : Tuple::Copy(value, MEMPOOL_DEFAULT);
        return Tuple::MakeUnary(0x518, type, Tuple::MakeReg(0x4fb, type, sym, reg),
                                src, Tuple::InsertBefore, where);
    }
    if (sym->home)
        sym = sym->home;
    TupleType type = sym->type.bits == g_103fa628.bits ? g_103fa62c : sym->type;
    unsigned char kind = sym->kind;
    unsigned long op = kind == 4 || kind == 5 || kind == 3 || kind == 6 ? 0x4fc : 0x4fd;
    return Tuple::MakeUnary(0x518, type, Tuple::MakeReg(0x4fb, type, sym, reg),
                            Tuple::MakeSym(op, type, sym), Tuple::InsertBefore, where);
}
