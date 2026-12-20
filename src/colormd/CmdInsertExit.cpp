// Builds the exit-style unary tuple for a symbol and inserts it after a tuple.
struct tagSYM;
class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

struct tagSYM {
    TupleType field_0;      // the symbol's type
    char field_4[4];
    unsigned char kind;     // 0x08
};

typedef void (__fastcall *TupleBinOp)(Tuple *, Tuple *);

extern TupleType g_103fa62c, g_103fa628;

Tuple *__fastcall MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
Tuple *__fastcall MakeSym(unsigned long, TupleType, tagSYM *);
Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, TupleBinOp, Tuple *);
void __fastcall InsertAfter(Tuple *, Tuple *);

// @ 0x10186800 open 92% schedule: the original tests kind==4 first and moves the 5/3/6 tests and the 0x4fd default out of line after ret (profile block order); the build keeps the chain inline and sets 0x4fd up front
Tuple *__fastcall CmdInsertExit(tagSYM *sym, tagSYM *reg, Tuple *where)
{
    const TupleType *pt = &g_103fa62c;
    if (sym->field_0.bits != g_103fa628.bits)
        pt = &sym->field_0;
    unsigned char k = sym->kind;
    TupleType t = *pt;
    unsigned long op = 0x4fd;
    if (k == 4 || k == 5 || k == 3 || k == 6)
        op = 0x4fc;
    return MakeUnary(0x519, t, MakeSym(op, t, sym), MakeReg(0x4fb, t, sym, reg), InsertAfter, where);
}
