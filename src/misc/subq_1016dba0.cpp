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

// Init's base type is 1 in every call below; a second caller keeps the link from folding it into Init. Not in the original.
TupleType FloatType(unsigned short size) { return TupleType(TyFloat, size); }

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

    // A guess: with a plain `return next;` the registers come out differently.
    __forceinline Tuple *Next() { Tuple *&link = next; return link; }
    __forceinline Tuple *Src() { return src; }
    __forceinline Tuple *Dst() { return dst; }
    __forceinline tagSYM *Sym() { return sym; }
    __forceinline tagSYM *Reg() { return reg; }
    __forceinline unsigned char Kind() { return kind; }
    __forceinline __int64 Value() { return value; }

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
    static void Free(Tuple *t);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base, Tuple *index,
                            unsigned int symbolTag, unsigned char alignment);
};
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
// The link sees here that the third argument is not read, and drops it. The body as in misc/makestoreinstopr.cpp.
__declspec(noinline) Tuple *MscMakeStoreInstOpr(Tuple *t, TupleType type, int, unsigned symbolTag, unsigned char alignment)
{
    unsigned long forms = (1u << t->kind) & 6;
    if (forms)
        return Tuple::MakeIndir(0x4fe, type, 0, 0, t, 0, symbolTag, alignment);
    if (t->kind == 7) {
        __int64 address = t->value;
        return Tuple::MakeIndir(0x504, type, 0, (long)address, 0, 0, symbolTag, alignment);
    }
    return Tuple::MakeSym(t->opcode, type, SymMakeEquiv(t->sym, type, 0, 0));
}
// The same for the last argument. The body as in tuple/list_edits.cpp.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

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

extern const TupleType g_103e8194;
extern TupleType g_103e8168;      // the 4-byte and the 8-byte integer

// The compiler's own conversion of a floating-point constant. Its marker is in fmath/fmrt_r4.cpp, where the body reads
// `value` as volatile; without that this function comes out the same.
extern "C" int __cdecl _FMcheck(double *, short, int);
extern "C" __declspec(noinline) int __cdecl _FMrt_r4(const s_realt *src, float *out)
{
    double value = src->value;
    *out = (float)value;
    return _FMcheck(&value, 4, 1);
}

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
    int mask = (1 << leaf->Kind()) & 6;
    return mask;
}
static __forceinline const s_realt *Real(Tuple *leaf) { return (const s_realt *)&leaf->sym; }
// The value of a register that gets a second reader or another type. Both are macros because the original reads the leaf
// again for each use of it, which an inline function's parameter does not.
#define AllowMoreUses(leaf) \
    if ((leaf)->Kind() == 1 && (leaf)->Reg() && (leaf)->Sym()->kind == 3 && (leaf)->Sym()->def) \
        Tuple::ChangeSDSUtoSDMU((leaf)->Sym()->def)
#define SetReg(leaf) (leaf)->reg = (leaf)->Sym()

// @ 0x1016dba0 forced 0,1,2,3,17,18,4,5,6,32,33,34,9,10,11,35,54,55,36,13,19,20,21,46,47,44,45,14,15,16,30,31,50,70,71,52,48,49,75,76,77,79,80,81,82,83,37,38,27,28,29,67,68,69,12,51,53,22,23,25,26,56,57,58,59,60,61,62,39,40,41,7,8,24,42,43/63,64,72,73,74,78,65,66; speed off; counts entry=1000 fill; frame align pad
void MscHandleBlockIntrinsic(Tuple *t, TupleType type)
{
    int size = type.bits & 0xfff;
    union { __int64 integer; float real4; double real8; } constant;
    constant.integer = 0;
    unsigned short intrin = t->intrinNum;
    Tuple *args = t->Src();
    unsigned char alignment = Log2((unsigned)args->Next()->Next()->Next()->Sym()->def->Src()->Value()) + 1;
    Tuple *address = args->Sym()->def;
    Tuple *fill = args->Next()->Sym()->def;
    Tuple *length = args->Next()->Next()->Sym()->def;

    unsigned typeBase = type.bits & 0x1f000;        // in a local: worked out before intrin is tested
    if (intrin == 0x97 && typeBase == TyFloat << 12) {
        if (fill->Src()->Kind() == 8) {
            if (size == 4) {
                _FMrt_r4(Real(fill->Src()), &constant.real4);
                Tuple::ReplaceSrc(fill, fill->Src(), Tuple::MakeIntConst(g_103e8168, constant.integer));
                fill->type = g_103e8168;
                Tuple::ChangeLeafType(fill->Dst(), g_103e8168);
                fill->type = g_103e8168;
                Tuple::ChangeLeafType(t->Src()->Next(), g_103e8168);
                SetReg(fill->Dst());
                SetReg(t->Src()->Next());
            } else if (size == 8) {
                constant.real8 = Real(fill->Src())->value;
                Tuple::ReplaceSrc(fill, fill->Src(), Tuple::MakeIntConst(g_103e8194, constant.integer));
                Tuple::ChangeLeafType(fill->Dst(), g_103e8194);
                fill->type = g_103e8194;
                Tuple::ChangeLeafType(t->Src()->Next(), g_103e8194);
                SetReg(fill->Dst());
                SetReg(t->Src()->Next());
            }
        }
    }

    if (!State().field_123ec && (!IsPowerOf2(size) || size > 8)) {
        if (intrin == 0x97) {
            // A fill with an element of another size: the first element is stored, the rest copied from it.
            if (size < 8)
                t->field_4a = 1;
            AllowMoreUses(address->Src());
            Tuple *store = MscMakeStoreInstOpr(address->Src(), type, 0, t->Dst()->symbolTag, alignment);
            if (type.Base() == TyBlock || type.Base() == TyMultiByte)
                Tuple::MakeMbUnary(0x525, type, store, fill->Src(), Tuple::MakeIntConst(g_103e8168, size),
                                   Tuple::InsertBefore, t);
            else
                Tuple::MakeUnary(0x510, type, store, fill->Src(), Tuple::InsertBefore, t);
            __int64 step = size;
            Tuple *second = Tuple::MakeTmpBinary(0x52c, State().pointerType, address->Src(),
                                                 Tuple::MakeIntConst(State().pointerType, step),
                                                 Tuple::InsertBefore, address);
            Tuple::ReplaceSrc(fill, fill->Src(), address->Src());
            fill->type = State().pointerType;
            Tuple::ChangeLeafType(fill->Dst(), State().pointerType);
            Tuple::ChangeLeafType(t->Src()->Next(), State().pointerType);
            SetReg(fill->Dst());
            SetReg(t->Src()->Next());
            Tuple::ReplaceSrc(address, address->Src(), second->Dst());
            if (fill->opcode == 0x524) {
                fill = Tuple::MakeUnary(0x50d, fill->type, fill->Dst(), fill->Src(), Tuple::InsertAfter, fill);
                if (fill->Dst()->Kind() == 1 && fill->Dst()->Sym()->def)
                    fill->Dst()->Sym()->def = fill;
                Tuple::Remove(fill->prev, 0);
            }
            Tuple::AppendSrc(t, t->Dst());
            t->intrinNum = 0x96;
            intrin = 0x96;
            Tuple::ReplaceSrc(length, length->Src(),
                              Tuple::MakeTmpBinary(0x52d, length->type, length->Src(),
                                                   Tuple::MakeIntConst(g_103e8168, step), Tuple::InsertBefore,
                                                   length)->dst);
        }
        for (int element = 8; element > 0; element >>= 1)
            if (size % element == 0) {
                size = element;
                break;
            }
    }

    if (intrin == 0x97) {
        unsigned base = fill->type.Base();
        if (base == TyFloat || (base == TyInt && size != fill->type.Size()) ||
            (base == TyUInt && size != fill->type.Size())) {
            AllowMoreUses(fill->Src());
            Tuple::ChangeLeafType(fill->Src(), TupleType(TyInt, size));
            fill->type = TupleType(TyInt, size);
            Tuple::ChangeLeafType(fill->Dst(), TupleType(TyInt, size));
            Tuple::ChangeLeafType(t->Src()->Next(), TupleType(TyInt, size));
            SetReg(fill->Dst());
            SetReg(t->Src()->Next());
        }
    }
    if (size > 1 && !State().field_123ec) {
        // The length in elements. A shift that made bytes of them is taken off again.
        Tuple *elements;
        Tuple *shift;
        if (IsPowerOf2(size) && IsRegister(length->Src()) && length->Src()->Sym()->def &&
            (shift = length->Src()->Sym()->def)->opcode == 0x530 && shift->Src()->Next()->Kind() == 7 &&
            shift->Src()->Next()->Value() == Log2(size)) {
            elements = Tuple::Copy(shift->Src(), POOL_0);
            Tuple::Remove(shift, 0);
        } else {
            elements = Tuple::MakeTmpBinary(0x534, length->type, length->Src(), Tuple::MakeIntConst(g_103e8168, size),
                                            Tuple::InsertBefore, length)->dst;
        }
        Tuple::ReplaceSrc(length, length->Src(), elements);
    }
    // The assertion keeps the test above from jumping past this one, which has the same condition.
    ThreadState *state = &State();
    __assume(state != 0);
    t->elementSize = state->field_123ec ? 1 : size;
}
