// Builds an address tuple for an opcode.
struct tagSYM;

enum TyBaseType { TyUnknown6 = 6 };
enum TyFEAlign { TyAlignDefault = 0 };

class TupleType {
    void Init(TyBaseType, unsigned short, TyFEAlign);
public:
    unsigned bits;
    TupleType() {}
    TupleType(TyBaseType type, unsigned short size) { Init(type, size, TyAlignDefault); }
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;       // 0x08
    unsigned char kind;         // 0x0c
    char pad_0d[3];
    TupleType type;             // 0x10
    char pad_14[0x10];
    union {
        int field_24;
        tagSYM *sym;            // 0x24
    };
    char pad_28[8];
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34

    static Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off,
                                        Tuple *a, Tuple *b, unsigned int scale, unsigned char flags);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeTmpUnary(unsigned long op, TupleType type, Tuple *a,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long n, long off);

// @ 0x101aaa30 forced 0,1,5,6,2,3,4; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
Tuple *__fastcall MscOpcodeAddr(Tuple *base, int size, unsigned char flags)
{
    Tuple *op = base->src;
    TupleType type(TyUnknown6, (unsigned short)size);
    if (op->kind <= 2)
        return Tuple::MakeIndir(0x4fe, type, 0, 0, op, 0, 0, flags);
    if (op->kind == 3) {
        TupleType saved;
        saved.bits = type.bits;
        return Tuple::MakeSym(op->opcode, saved, SymMakeEquiv(op->sym, saved, size, 0));
    }
    Tuple *temp = Tuple::MakeTmpUnary(0x510, base->type, op, Tuple::InsertBefore, base);
    return Tuple::MakeIndir(0x4fe, type, 0, 0, temp->dst, 0, 0, flags);
}
