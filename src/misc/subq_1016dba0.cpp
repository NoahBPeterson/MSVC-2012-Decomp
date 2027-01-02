// build: ltcg /Ob1
// MscHandleBlockIntrinsic (misc.obj): prepares a block copy (intrinsic 0x96) or block fill (0x97) for the back end. The
// element gets a size the machine has, the fill value an integer type, and the length becomes a number of elements.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "context.h"
#include "symbol.h"
enum TyBaseType { TyInt = 1, TyUInt = 2, TyFloat = 5, TyBlock = 6, TyMultiByte = 7 };
enum TyFEAlign { TyAlignDefault = 0 };
// The whole-program link knows that Init does not keep the object's address. The real body (tupleType/init.cpp).
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}

// Init's base type is 1 in every call below; a second caller keeps the link from folding it into Init. Not in the original.
TupleType FloatType(unsigned short size) { return TupleType(TyFloat, size); }

struct s_realt {
    double value;
    short precision;
};
enum tagMEMPOOL { POOL_0 };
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
    return Tuple::MakeSym(t->opcode_u32, type, SymMakeEquiv(t->sym, type, 0, 0));
}
// The same for the last argument. The body as in tuple/list_edits.cpp.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline CContext &State() { return tlsContext; }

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
static __forceinline tagSYM *Reg(Tuple *leaf) { return leaf->reg; }
static __forceinline __int64 Value(Tuple *leaf) { return leaf->value; }
// The value of a register that gets a second reader or another type. Both are macros because the original reads the leaf
// again for each use of it, which an inline function's parameter does not.
#define AllowMoreUses(leaf) \
    if ((leaf)->Kind() == 1 && Reg(leaf) && (leaf)->Sym()->kind == 3 && (leaf)->Sym()->def) \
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
    unsigned char alignment = Log2((unsigned)Value(args->Next()->Next()->Next()->Sym()->def->Src())) + 1;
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

    if (!State().managed && (!IsPowerOf2(size) || size > 8)) {
        if (intrin == 0x97) {
            // A fill with an element of another size: the first element is stored, the rest copied from it.
            if (size < 8)
                t->field_4a_u8 = 1;
            AllowMoreUses(address->Src());
            Tuple *store = MscMakeStoreInstOpr(address->Src(), type, 0, t->Dst()->symSet, alignment);
            if (type.Base() == TyBlock || type.Base() == TyMultiByte)
                Tuple::MakeMbUnary(0x525, type, store, fill->Src(), Tuple::MakeIntConst(g_103e8168, size),
                                   Tuple::InsertBefore, t);
            else
                Tuple::MakeUnary(0x510, type, store, fill->Src(), Tuple::InsertBefore, t);
            __int64 step = size;
            Tuple *second = Tuple::MakeTmpBinary(0x52c, ((TupleType &)State().pointerType), address->Src(),
                                                 Tuple::MakeIntConst(((TupleType &)State().pointerType), step),
                                                 Tuple::InsertBefore, address);
            Tuple::ReplaceSrc(fill, fill->Src(), address->Src());
            fill->type = ((TupleType &)State().pointerType);
            Tuple::ChangeLeafType(fill->Dst(), ((TupleType &)State().pointerType));
            Tuple::ChangeLeafType(t->Src()->Next(), ((TupleType &)State().pointerType));
            SetReg(fill->Dst());
            SetReg(t->Src()->Next());
            Tuple::ReplaceSrc(address, address->Src(), second->Dst());
            if (fill->opcode_u32 == 0x524) {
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
    if (size > 1 && !State().managed) {
        // The length in elements. A shift that made bytes of them is taken off again.
        Tuple *elements;
        Tuple *shift;
        if (IsPowerOf2(size) && IsRegister(length->Src()) && length->Src()->Sym()->def &&
            (shift = length->Src()->Sym()->def)->opcode_u32 == 0x530 && shift->Src()->Next()->Kind() == 7 &&
            Value(shift->Src()->Next()) == Log2(size)) {
            elements = Tuple::Copy(shift->Src(), POOL_0);
            Tuple::Remove(shift, 0);
        } else {
            elements = Tuple::MakeTmpBinary(0x534, length->type, length->Src(), Tuple::MakeIntConst(g_103e8168, size),
                                            Tuple::InsertBefore, length)->dst;
        }
        Tuple::ReplaceSrc(length, length->Src(), elements);
    }
    // The assertion keeps the test above from jumping past this one, which has the same condition.
    CContext *state = &State();
    __assume(state != 0);
    t->elementSize = state->managed ? 1 : size;
}
