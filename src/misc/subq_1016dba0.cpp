// build: ltcg /Ob1
// MscHandleBlockIntrinsic (misc.obj): prepares a block copy (intrinsic 0x96) or block fill (0x97) for the back end. The
// element gets a size the machine has, the fill value an integer type, and the length becomes a number of elements.
enum TyBaseType { TyInt = 1, TyUInt = 2, TyFloat = 5, TyBlock = 6, TyMultiByte = 7 };
enum TyFEAlign { TyAlignDefault = 0 };
class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, TyAlignDefault); }
    __forceinline unsigned Base() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};
// The whole-program link knows that Init does not keep the object's address. The real body (tupleType/init.cpp).
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}

class Tuple;
struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    char field_9[0xf];
    Tuple *def;                     // 0x18
};
struct s_realt {
    double value;
    short precision;
};
enum tagMEMPOOL { POOL_0 };
class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    char field_e[2];
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c[2];
    union { tagSYM *sym; unsigned symbolTag; };     // 0x24; a floating-point constant starts here too, unaligned
    union { __int64 value; tagSYM *reg; };          // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38[2];
    unsigned short elementSize;     // 0x40
    char field_42[6];
    unsigned short intrinNum;       // 0x48
    unsigned char field_4a;

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeMbUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Tuple *size,
                              void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *src1, Tuple *src2,
                                void (*insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *with);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
    static void ChangeSDSUtoSDMU(Tuple *def);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Remove(Tuple *t, int flag);
};
Tuple *MscMakeStoreInstOpr(Tuple *address, TupleType type, int unused, unsigned symbolTag, unsigned char alignment);

struct ThreadState {
    char field_0[0xdc98];
    TupleType pointerType;          // 0xdc98
    char field_dc9c[0x123ec - 0xdc9c];
    int field_123ec;                // 0x123ec
    ThreadState();
};
// The thread's block, defined here so that this file's own link gives the state its real place, 8 bytes in.
struct ThreadBlock { char field_0[8]; char state[sizeof(ThreadState)]; };
__declspec(thread) ThreadBlock tls_0;
static __forceinline ThreadState &State() { return *(ThreadState *)tls_0.state; }

extern const TupleType g_103e8168, g_103e8194;      // the 4-byte and the 8-byte integer

// The compiler's own conversion of a floating-point constant (get_err/fmrt.cpp).
extern "C" int __cdecl _FMcheck(double *, short, int);
extern "C" __declspec(noinline) int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)(volatile double &)value;
    return _FMcheck(&value, 4, 1);
}

static __forceinline Tuple *Next(Tuple *t) { Tuple *next = t->next; __assume(t != 0); return next; }
static __forceinline tagSYM *Sym(Tuple *leaf) { tagSYM *sym = leaf->sym; __assume(leaf != 0); return sym; }
static __forceinline Tuple *Def(tagSYM *sym) { Tuple *def = sym->def; __assume(sym != 0); return def; }

static __forceinline __int64 IntValue(Tuple *leaf) { __int64 value = leaf->value; __assume(leaf != 0); return value; }
static __forceinline unsigned char Kind(Tuple *leaf) { unsigned char kind = leaf->kind; __assume(leaf != 0); return kind; }

static __forceinline int Log2(unsigned value)
{
    int log = 0;
    while (value >>= 1)
        log++;
    return log;
}
static __forceinline int IsPowerOf2(int value) { return value > 0 && !(value & (value - 1)); }
// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md).
static __forceinline int IsRegister(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    return mask;
}
// The value of a register that gets a second reader or another type.
static __forceinline void AllowMoreUses(Tuple *leaf)
{
    if (leaf->kind == 1 && leaf->reg && leaf->sym->kind == 3 && Def(leaf->sym))
        Tuple::ChangeSDSUtoSDMU(Def(leaf->sym));
}
static __forceinline const s_realt *Real(Tuple *leaf) { return (const s_realt *)&leaf->sym; }
static __forceinline void SetReg(Tuple *leaf) { leaf->reg = leaf->sym; }

// @ 0x1016dba0 open 90% regalloc: whole body with the same calls. A profile decides the rest: with speed off, conv Init dead=3, Remove dead=1, MscMakeStoreInstOpr dead=2, cse L9#2 and L10#2 off, a guessed profile (entry=1000, L12#1 99/1, L14#1 1/0, L36#2 1/9, L36#3 99/1, L74#2 1/9, L79#1 1/0) and 16 short-lived values forced, the lines that differ (both listings, branches normalised) go from 268 to 58. Left: the constant 1 stands in edx in the original and is an immediate for the TupleType calls, ours has it in ecx for both; the operands around AllowMoreUses and the last SetReg. Forcing or spilling the values of that 1 (t1488, t1504, t1505) changes nothing or makes it 59 to 81; a volatile read of args->next makes it worse
void MscHandleBlockIntrinsic(Tuple *t, TupleType type)
{
    int size = type.bits & 0xfff;
    union { __int64 integer; float real4; double real8; } constant;
    constant.integer = 0;
    unsigned short intrin = t->intrinNum;
    Tuple *args = t->src;
    unsigned char alignment = Log2((unsigned)IntValue(Next(Next(Next(args)))->sym->def->src)) + 1;
    Tuple *address = args->sym->def;
    Tuple *fill = Next(args)->sym->def;
    Tuple *length = Next(Next(args))->sym->def;

    if (intrin == 0x97 && type.Base() == TyFloat) {
        Tuple *value = fill->src;
        if (value->kind == 8) {
            if (size == 4) {
                _FMrt_r4(Real(value), &constant.real4);
                Tuple::ReplaceSrc(fill, fill->src, Tuple::MakeIntConst(g_103e8168, constant.integer));
                fill->type = g_103e8168;
                Tuple::ChangeLeafType(fill->dst, g_103e8168);
                fill->type = g_103e8168;
                Tuple::ChangeLeafType(t->src->next, g_103e8168);
                SetReg(fill->dst);
                SetReg(t->src->next);
            } else if (size == 8) {
                constant.real8 = Real(value)->value;
                Tuple::ReplaceSrc(fill, fill->src, Tuple::MakeIntConst(g_103e8194, constant.integer));
                Tuple::ChangeLeafType(fill->dst, g_103e8194);
                fill->type = g_103e8194;
                Tuple::ChangeLeafType(t->src->next, g_103e8194);
                SetReg(fill->dst);
                SetReg(t->src->next);
            }
        }
    }

    if (!State().field_123ec && (!IsPowerOf2(size) || size > 8)) {
        if (intrin == 0x97) {
            // A fill with an element of another size: the first element is stored, the rest copied from it.
            if (size < 8)
                t->field_4a = 1;
            AllowMoreUses(address->src);
            Tuple *store = MscMakeStoreInstOpr(address->src, type, 0, t->dst->symbolTag, alignment);
            if (type.Base() == TyBlock || type.Base() == TyMultiByte)
                Tuple::MakeMbUnary(0x525, type, store, fill->src, Tuple::MakeIntConst(g_103e8168, size),
                                   Tuple::InsertBefore, t);
            else
                Tuple::MakeUnary(0x510, type, store, fill->src, Tuple::InsertBefore, t);
            __int64 step = size;
            Tuple *second = Tuple::MakeTmpBinary(0x52c, State().pointerType, address->src,
                                                 Tuple::MakeIntConst(State().pointerType, step),
                                                 Tuple::InsertBefore, address);
            Tuple::ReplaceSrc(fill, fill->src, address->src);
            fill->type = State().pointerType;
            Tuple::ChangeLeafType(fill->dst, State().pointerType);
            Tuple::ChangeLeafType(t->src->next, State().pointerType);
            SetReg(fill->dst);
            SetReg(t->src->next);
            Tuple::ReplaceSrc(address, address->src, second->dst);
            if (fill->opcode == 0x524) {
                Tuple *copy = Tuple::MakeUnary(0x50d, fill->type, fill->dst, fill->src, Tuple::InsertAfter, fill);
                if (copy->dst->kind == 1 && Def(copy->dst->sym))
                    copy->dst->sym->def = copy;
                Tuple::Remove(copy->prev, 0);
            }
            Tuple::AppendSrc(t, t->dst);
            t->intrinNum = 0x96;
            intrin = 0x96;
            Tuple::ReplaceSrc(length, length->src,
                              Tuple::MakeTmpBinary(0x52d, length->type, length->src,
                                                   Tuple::MakeIntConst(g_103e8168, step), Tuple::InsertBefore,
                                                   length)->dst);
        }
        int element;
        for (element = 8; element > 0 && size % element; element >>= 1)
            ;
        size = element;
    }

    if (intrin == 0x97) {
        unsigned base = fill->type.Base();
        if (base == TyFloat || (base == TyInt && size != fill->type.Size()) ||
            (base == TyUInt && size != fill->type.Size())) {
            AllowMoreUses(fill->src);
            Tuple::ChangeLeafType(fill->src, TupleType(TyInt, size));
            fill->type = TupleType(TyInt, size);
            Tuple::ChangeLeafType(fill->dst, TupleType(TyInt, size));
            Tuple::ChangeLeafType(t->src->next, TupleType(TyInt, size));
            SetReg(fill->dst);
            SetReg(t->src->next);
        }
    }
    if (size > 1 && !State().field_123ec) {
        // The length in elements. A shift that made bytes of them is taken off again.
        Tuple *elements;
        Tuple *shift;
        if (IsPowerOf2(size) && IsRegister(length->src) && Def(length->src->sym) &&
            (shift = Def(length->src->sym))->opcode == 0x530 && Kind(Next(shift->src)) == 7 &&
            IntValue(Next(shift->src)) == Log2(size)) {
            elements = Tuple::Copy(shift->src, POOL_0);
            Tuple::Remove(shift, 0);
        } else {
            elements = Tuple::MakeTmpBinary(0x534, length->type, length->src, Tuple::MakeIntConst(g_103e8168, size),
                                            Tuple::InsertBefore, length)->dst;
        }
        Tuple::ReplaceSrc(length, length->src, elements);
    }
    t->elementSize = State().field_123ec ? 1 : size;
}
