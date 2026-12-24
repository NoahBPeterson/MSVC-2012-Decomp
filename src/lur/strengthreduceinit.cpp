// build: ltcg /Ob1
// Computes the first value of a strength-reduced induction variable in front of the loop.
enum SR_Action { SR_None = 0 };
enum TyBaseType { TY_INT = 1 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
struct tagSYM;
struct tagBLOCK;
struct tagLOOP;
struct tagBV;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN_DEFAULT); }
    int IsCompatibleWith(TupleType other) const;
    unsigned BaseType() const { return bits >> 12 & 0x1f; }
    unsigned short Size() const { return bits & 0xfff; }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    unsigned link : 2;
    unsigned defNo : 30;
    Tuple *prev;                    // 0x18: for an operand, the instruction that defines it
    unsigned field_1c : 6;
    unsigned isAddress : 1;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;
    int field_28;
    tagBLOCK *owner;                // 0x2c
    Tuple *src;
    Tuple *dst;
    void set_ssa_DefNo(unsigned value);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *c, Tuple *d,
                                unsigned short number, void (*insert)(Tuple *, Tuple *), Tuple *where);
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
};
struct ThreadState {
    char field_0[0xf2dc];
    tagBV *reducedIvs;              // 0xf2dc
    char field_f2e0[0x114dc - 0xf2e0];
    unsigned lastDefNo;             // 0x114dc
};
__declspec(thread) ThreadState tls_0;
extern const TupleType g_103e7fc0;  // the type of a shift count

Tuple *LurFindIvWidenInsertionPoint(tagBLOCK *block);
void SbvSetBit(tagBV *bv, unsigned long bit);
unsigned short LurGetRotateOpcode(int size, int left);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}

// Another caller, so that the link does not turn Init's arguments into constants.
void OtherTypes(TupleType *a, unsigned short size)
{
    *a = TupleType((TyBaseType)size, size);
}

// The size of the leaf is read twice below: a local for it becomes a 32-bit value.
// @ 0x1019b930 forced 0,1,2,3,10,14,11,13,12/4,5,6,7,8,9; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; reg _one$1 ebx; reg t704 ecx; reg t705 eax; reg t708 eax; reg t682 ecx; reg t717 ecx; order 5 17 < 19 < 20 < 21 < 22 < 23 < 18
Tuple *LurStrengthReduceInitialValue(tagLOOP *, Tuple *iv, Tuple *leaf, tagBLOCK *block, TupleType type,
                                     SR_Action action)
{
    Tuple *result;
    iv->isAddress = 0;
    Tuple *where = LurFindIvWidenInsertionPoint(block);
    SbvSetBit(tls_0.reducedIvs, iv->defNo);
    if (!action) {
        if (leaf->type.BaseType() == 6 || leaf->type.BaseType() == 7) {
            tagSYM *sym = leaf->sym;
            TupleType intType(TY_INT, leaf->type.Size());
            sym = SymMakeEquiv(sym, intType, leaf->type.Size(), 0);
            result = Tuple::MakeUnary(0x514, type, iv,
                                      Tuple::MakeSym(sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6
                                                         ? 0x4fc : 0x4fd, intType, sym),
                                      Tuple::InsertAfter, where);
        } else
            result = Tuple::MakeUnary(0x514, type, iv, leaf, Tuple::InsertAfter, where);
        result->src->prev = leaf;
        result->src->link = 0;
    } else {
        Tuple *one = Tuple::MakeTmpUnary(0x50d, type, Tuple::MakeIntConst(type, 1), Tuple::InsertAfter, where);
        one->owner = block;
        one->dst->set_ssa_DefNo(++tls_0.lastDefNo);
        one->dst->link = 2;
        one->dst->prev = one;
        Tuple *value = leaf;
        if (!g_103e7fc0.IsCompatibleWith(leaf->type)) {
            Tuple *convert = Tuple::MakeTmpUnary(0x514, g_103e7fc0, leaf, Tuple::InsertBefore, one);
            convert->owner = block;
            convert->src->prev = leaf;
            convert->src->link = 0;
            convert->dst->set_ssa_DefNo(++tls_0.lastDefNo);
            convert->dst->link = 2;
            convert->dst->prev = convert;
            value = convert->dst;
        }
        Tuple *count = Tuple::MakeTmpUnary(0x50d, g_103e7fc0, value, Tuple::InsertAfter, one);
        one->owner = block;
        count->src->prev = value;
        count->src->link = 0;
        count->dst->set_ssa_DefNo(++tls_0.lastDefNo);
        count->dst->link = 2;
        count->dst->prev = count;
        TupleType copy(type);
        result = Tuple::MakeIntrinsic(0x553, copy, iv, one->dst, count->dst, 0, 0, LurGetRotateOpcode(copy.Size(), 1),
                                      Tuple::InsertAfter, count);
        one->src->prev = one->dst;
        one->src->link = 0;
        count->src->prev = count->dst;
        count->src->link = 0;
    }
    result->owner = block;
    return result;
}
