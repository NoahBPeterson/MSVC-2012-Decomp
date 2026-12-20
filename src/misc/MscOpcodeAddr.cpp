// Builds the address operand for an opcode-addressed tuple (misc.obj).
struct tagSYM;
enum TyBaseType { TY_PTR = 6 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &o) : bits(o.bits) {}
    void Init(TyBaseType, unsigned short, TyFEAlign);
};

class Tuple {
public:
    void *vtable;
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
    tagSYM *sym;
    int field_28;
    int field_2c;
    Tuple *field_30;
    Tuple *field_34;

    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeIndir(unsigned long op, TupleType type, tagSYM *sym, long off, Tuple *a, Tuple *b, unsigned int n, unsigned char cc);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *__fastcall MakeTmpUnary(unsigned long op, TupleType type, Tuple *t, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
};

tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long n, long off);

// @ 0x101aaa30 open 97% regalloc: original passes an uninitialised third Init argument as push ecx before mov esi,ecx and has a second 4-byte frame slot; ours hoists mov esi,ecx and has one slot
Tuple *__fastcall MscOpcodeAddr(Tuple *t, int size, unsigned char cc)
{
    Tuple *base = t->field_30;
    TupleType ty;
    ty.Init(TY_PTR, (unsigned short)size, (TyFEAlign)(int)t);  // the original passes ecx (the tuple) as the unused alignment
    if (base->kind <= 2)
        return Tuple::MakeIndir(0x4fe, ty, 0, 0, base, 0, 0, cc);
    if (base->kind == 3)
        return Tuple::MakeSym(base->opcode, ty, SymMakeEquiv(base->sym, ty, size, 0));
    Tuple *tmp = Tuple::MakeTmpUnary(0x510, t->type, base, Tuple::InsertBefore, t);
    return Tuple::MakeIndir(0x4fe, ty, 0, 0, tmp->field_34, 0, 0, cc);
}
