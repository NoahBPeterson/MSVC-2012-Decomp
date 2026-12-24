// MscCxxGenVirtBaseHelper from misc.obj: the instructions that take the address of a virtual base class.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

enum TyBaseType { TyInt = 1 };
enum TyFEAlign {};
class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, (TyFEAlign)0); }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
private:
    void Init(TyBaseType, unsigned short, TyFEAlign);
};
struct tagSYM {
    TupleType type;                                 // 0x00
    char field_4[8];
    tagSYM *base;                                   // 0x0c
    char field_10[0x18];
    int offset;                                     // 0x28
};
enum tagMEMPOOL {};
class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;                             // 0x0c
    TupleType type;                                 // 0x10
    char field_14[0x10];
    tagSYM *sym;                                    // 0x24
    char field_28[0xc];
    Tuple *dst;                                     // 0x34

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *src1, Tuple *src2,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned scale, unsigned char pas);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void ChangeToExtract(Tuple *t);
};

extern TupleType g_103e8170, g_103e8168;            // the types of a pointer and of an int

void RdrSetUnionAccess(Tuple *t);
Tuple *RdrAddCvts(Tuple **leaf, TupleType type, Tuple **where);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long flags, long offset);

static __forceinline unsigned TypeBits(tagSYM *sym)
{
    _ReadWriteBarrier();            // read again for the second test
    return sym->type.bits;
}

// @ 0x1019f8c0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15/16,17,18; counts entry=1000 fill L3=500/500 L5=900/100 L12=900/100 L20#1=50/950 L20#2=900/50 L23=50/50 L26#1=50/0 L26#2=0/0 L30#1=0/900 L30#2=900/0; speed off; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad
Tuple *__fastcall MscCxxGenVirtBaseHelper(Tuple *object, Tuple *table, int entry, int tableOffset, unsigned char pas,
                                          Tuple *where)
{
    Tuple *t;
    if (object == table)
        object = Tuple::Copy(table, (tagMEMPOOL)0);
    if (tableOffset) {
        t = Tuple::MakeTmpBinary(0x52c, object->type, object,
                                 Tuple::MakeIntConst(TupleType(TyInt, object->type.Size()), tableOffset),
                                 Tuple::InsertBefore, where);
        object = t->dst;
    }
    RdrSetUnionAccess(object);
    if (tableOffset) {
        t = Tuple::MakeTmpBinary(0x52c, table->type, table,
                                 Tuple::MakeIntConst(TupleType(TyInt, table->type.Size()), tableOffset),
                                 Tuple::InsertBefore, where);
        table = t->dst;
    }
    RdrSetUnionAccess(table);
    if (table->kind == 3 ||
        table->kind == 5) {
        Tuple::ChangeToExtract(table);
        table->type = g_103e8170;
        if (table->kind == 2) {
            tagSYM *sym = table->sym;
            if ((sym->type.bits & 0x1f000) == 0x6000 ||
                (TypeBits(sym) & 0x1f000) == 0x7000)
                table->sym = SymMakeEquiv(sym->base, g_103e8170, 0, sym->offset - sym->base->offset);
        }
    } else if (table->kind == 6 ||
               table->kind == 7) {
        t = Tuple::MakeTmpUnary(0x510, table->type, table, Tuple::InsertBefore, where);
        table = Tuple::MakeIndir(0x4fe, t->type, 0, 0, t->dst, 0, 0, pas);
    } else {
        table = Tuple::MakeIndir(0x4fe, g_103e8170, 0, 0, table, 0, 0, pas);
    }
    t = Tuple::MakeTmpBinary(0x52c, table->type, table,
                             Tuple::MakeIntConst(TupleType(TyInt, table->type.Size()), entry),
                             Tuple::InsertBefore, where);
    RdrSetUnionAccess(t);
    Tuple *offset = Tuple::MakeIndir(0x4fe, g_103e8168, 0, 0, t->dst, 0, 0, 0xff);
    RdrAddCvts(&offset, TupleType(TyInt, object->type.Size()), &t);
    t = Tuple::MakeTmpBinary(0x52c, object->type, object, offset, Tuple::InsertBefore, where);
    RdrSetUnionAccess(t);
    return t;
}
