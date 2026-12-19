// Builds a store operand tuple (either an indirect memory reference or an equivalent symbol).
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    char pad_00[0x08];
    unsigned long opcode;  // 0x08
    unsigned char kind;    // 0x0c
    char pad_0d[0x17];
    tagSYM *sym;           // 0x24
    tagSYM *base;          // 0x28
    long offset;           // 0x2c
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b, unsigned int scale, unsigned char flags);
};

tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long n, long off);

// @ 0x1016e290 open 87% frame: whole body; original checks kind via bitmask (1<<kind)&6, reserves two push ecx frame slots with leave, and stores t->offset to [ebp-4] before MakeIndir
Tuple *__fastcall MscMakeStoreInstOpr(Tuple *t, TupleType type, int a3, unsigned int a4, unsigned char a5)
{
    (void)a3;
    switch (t->kind) {
    case 1:
    case 2:
        return Tuple::MakeIndir(0x4fe, type, 0, 0, t, 0, a4, a5);
    case 7:
        return Tuple::MakeIndir(0x504, type, t->base, 0, 0, 0, a4, a5);
    default: {
        tagSYM *eq = SymMakeEquiv(t->sym, type, 0, 0);
        return Tuple::MakeSym(t->opcode, type, eq);
    }
    }
}
