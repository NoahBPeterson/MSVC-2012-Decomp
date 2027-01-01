// Makes a tuple for the address of a local, copied through a temporary for one storage class.
#include "fesymbol.h"
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagMOD;
struct initil;
#pragma pack(push, 1)
#pragma pack(pop)
struct tagSYM { TupleType type; };
enum tagMEMPOOL { POOL_DEFAULT };
tagSYM *SSGetBESym(tagSYMBOL *);
void ChangeToAddress(Tuple *);
class Tuple2 {
public:
    static Tuple *MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
};
// @ 0x101c3ad0 exact
Tuple *AddressOfLocal(tagSYMBOL *sym, Tuple *where)
{
    tagSYM *s = SSGetBESym(sym);
    Tuple *addr = Tuple::MakeSym(0x4fc, s->type, s);
    ChangeToAddress(addr);
    if (sym->field_35 == 0x26) {
        Tuple *tmp = Tuple::MakeTmpVar(addr->type);
        Tuple *move = Tuple::MakeUnary(0x510, addr->type, tmp, addr, Tuple::InsertBefore, where);
        addr = Tuple::Copy(move->dst, POOL_DEFAULT);
    }
    return addr;
}
