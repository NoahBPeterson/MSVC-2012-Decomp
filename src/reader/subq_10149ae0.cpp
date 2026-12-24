// build: ltcg /O2
// RdrAddCvts (reader.obj): give the tuple *leafPtr the wanted type, with a conversion after *where when one is needed.
#include <intrin.h>
#include <new>

struct tagSYMBOL;
struct tagSYM;
struct tagSYMTAB;
enum tagMEMPOOL { POOL_0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return bits & 0xfff; }
    __forceinline unsigned BaseType() const { return bits >> 12 & 0x1f; }
    __forceinline bool IsMultiByte() const { return BaseType() == 6 || BaseType() == 7; }
    __forceinline bool IsInteger() const { return (1 << BaseType() & 0x1e) != 0; }
    __forceinline bool IsFloat() const
    {
        return BaseType() == 5 || BaseType() == 0xc && Size() <= 16 || BaseType() == 0xd && Size() <= 16 ||
               BaseType() == 0xe && Size() <= 16;
    }
};

class Tuple {
public:
    Tuple *next;                    // 0x04 (the vtable comes first)
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c  1: a register
    unsigned char flags;            // 0x0d  1: an instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    unsigned operandFlags;          // 0x1c  0x40: shared, copy before a change; 0x100: volatile
    int line;
    tagSYM *sym;                    // 0x24

    __forceinline Tuple(unsigned char k) : kind(k) {}
    virtual int virtual_function_to_aid_debuggability();
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static int HasVolatileSrc(Tuple *);
    static int HasVolatileDst(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpMbUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void Unlink(Tuple *);
    static void Free(Tuple *);

private:
    static void *operator new(unsigned, tagMEMPOOL);
    friend class RegTuple;
};

class RegTuple : public Tuple {
public:
    tagSYM *reg;                    // 0x28
    __forceinline RegTuple() : Tuple(1) {}
    static __forceinline RegTuple *Make() { return new(POOL_0) RegTuple; }
    virtual int virtual_function_to_aid_debuggability();
};

class InstrTuple : public Tuple {
public:
    int field_28, field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct tagSYM {
    TupleType type;                 // 0x00
    tagSYMBOL *symbol;              // 0x04
    unsigned char kind;             // 0x08  3: a temporary
    char field_9[3];
    tagSYM *base;                   // 0x0c
    tagSYM *nextEquiv;              // 0x10
    int field_14;
    InstrTuple *definition;         // 0x18
};

struct tagMOD {
    char field_0[0x388];
    unsigned char field_388;        // 0x388
};
struct ReaderState {                // the offsets in names count from the start of the thread's block
    char field_0[0x850 - 8];
    tagMOD *module;                 // 0x850
    char field_854[0x123f4 - 0x854];
    int wvm;                        // 0x123f4
};
struct ThreadState {
    char field_0[8];
    ReaderState state;
};
__declspec(thread) ThreadState tls_0;

extern TupleType g_103ea4b4, g_103ea4bc;    // int and unsigned, four bytes

Tuple *const_cvt(Tuple *, TupleType, Tuple *);
unsigned long MapOpcode(unsigned long);
int MdmPutShorteningConverts();
void SymFree(tagSYM *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagSYM *SymMakeTmpReg(TupleType);
void SymSetSyDef(tagSYM *, Tuple *);

static __forceinline ReaderState *State()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// The real body (0x100b8a80): it leaves ecx alone, and RdrAddCvts goes on using it.
__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    Tuple *next = t->next;
    Tuple *prev = t->prev;
    if (next) {
        next->prev = prev;
        t->next = 0;
    }
    if (prev) {
        prev->next = next;
        t->prev = 0;
    }
}

// The mask, not a bool: the original has `and`, not `test`.
static __forceinline int IsKind(Tuple *t, int kinds)
{
    int mask = 1 << t->kind & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline unsigned FlagsOf(Tuple *t) { _ReadWriteBarrier(); return t->operandFlags; }
static __forceinline int IsVolatile(Tuple *t)
{
    if (IsKind(t, 0x7e))
        return FlagsOf(t) & 0x100;
    if (!(t->flags & 1))
        return 0;
    if (Tuple::HasVolatileSrc(t))
        return 1;
    return Tuple::HasVolatileDst(t);
}

// Read again each time, as the original does.
static __forceinline Tuple *Leaf(Tuple **leafPtr) { _ReadWriteBarrier(); return *leafPtr; }
static __forceinline unsigned short SizeOf(Tuple *t) { return *(volatile unsigned short *)&t->type.bits & 0xfff; }
static __forceinline unsigned BaseTypeOf(Tuple *t) { _ReadWriteBarrier(); return t->type.bits >> 12 & 0x1f; }
static __forceinline int IsBase(TupleType type, unsigned base) { return (type.bits & 0x1f000) == base << 12; }
static __forceinline int IsBase(Tuple *t, unsigned base) { _ReadWriteBarrier(); return (t->type.bits & 0x1f000) == base << 12; }
static __forceinline int IsInteger(Tuple *t)
{
    int mask = 1 << BaseTypeOf(t) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline bool IsMultiByte(Tuple *t)
{
    unsigned base = BaseTypeOf(t);
    return base == 6 || base == 7;
}
static __forceinline bool IsFloat(Tuple *t)
{
    return IsBase(t, 5) || IsBase(t, 0xc) && SizeOf(t) <= 16 || IsBase(t, 0xd) && SizeOf(t) <= 16 ||
           IsBase(t, 0xe) && SizeOf(t) <= 16;
}
static __forceinline unsigned TypeBitsOf(Tuple *t) { return *(volatile unsigned *)&t->type.bits; }
static __forceinline tagSYM *SymOf(Tuple *t) { _ReadWriteBarrier(); return t->sym; }
static __forceinline InstrTuple *DefinitionOf(tagSYM *sym) { return *(InstrTuple *volatile *)&sym->definition; }
static __forceinline Tuple *SourceOf(InstrTuple *t) { _ReadWriteBarrier(); return t->src; }
struct SizeField { unsigned short size : 12; unsigned short rest : 4; };     // compared as 16-bit words
static __forceinline bool SameSize(const TupleType &a, const TupleType &b) { return ((SizeField *)&a)->size == ((SizeField *)&b)->size; }

// t is the register that an instruction with this opcode makes.
static __forceinline bool IsMadeBy(Tuple *t, unsigned long opcode)
{
    if (!((RegTuple *)t)->reg)
        return false;
    tagSYM *sym = t->sym;
    return sym->kind == 3 && DefinitionOf(sym) && DefinitionOf(sym)->opcode == opcode;
}

static __forceinline void Retype(Tuple **leafPtr, TupleType type)
{
    if (Leaf(leafPtr)->operandFlags & 0x40)
        *leafPtr = Tuple::Copy(*leafPtr, POOL_0);
    Leaf(leafPtr)->type = type;
    if (IsKind(Leaf(leafPtr), 6))
        Leaf(leafPtr)->sym = SymMakeEquiv(Leaf(leafPtr)->sym, type, type.Size(), 0);
}

static __forceinline InstrTuple *Convert(TupleType type, Tuple *leaf, Tuple *where)
{
    return (InstrTuple *)Tuple::MakeTmpUnary(0x514, type, leaf, Tuple::InsertListAfter, where);
}

// Tuple::MakeTmpUnary, inlined.
static __forceinline InstrTuple *ConvertInline(TupleType type, Tuple *leaf, Tuple *where)
{
    tagSYM *sym = SymMakeTmpReg(type);
    RegTuple *dst = RegTuple::Make();
    dst->opcode = MapOpcode(0x4fb);
    dst->sym = sym;
    dst->reg = sym;
    dst->type = type;
    InstrTuple *t = (InstrTuple *)Tuple::MakeUnary(0x514, type, dst, leaf, Tuple::InsertListAfter, where);
    dst->sym->definition = t;
    return t;
}

// @ 0x10149ae0 open 83% regalloc: every branch and call of the original is here. Left: the original keeps `type` in esi and a copy in edi, 1 in edx, and the leaf, `where`, the result, 0xfff and the base type of `type` in the frame (0x1c bytes); ours keeps the base type and the leaf in registers. Its nine stores of 0xfff to the frame and seven `and ax, [frame]` are that constant without a register. Tried: guessed counts, priorities and registers by random search (750 builds) with frame align on: still about 315 instructions differ
Tuple *RdrAddCvts(Tuple **leafPtr, TupleType type, Tuple **where)
{
    Tuple *result = 0;

    if (IsKind(Leaf(leafPtr), 0x180)) {
        result = const_cvt(Leaf(leafPtr), type, 0);
        if (result) {
            *leafPtr = result;
            return 0;
        }
    }

    if (IsVolatile(Leaf(leafPtr))) {
        Tuple *t = Leaf(leafPtr);
        if (t->type.IsMultiByte()) {
            if (SizeOf(t) > 0) {
                result = Tuple::MakeTmpMbUnary(0x527, Leaf(leafPtr)->type, *leafPtr, Tuple::MakeIntConst(g_103ea4b4, SizeOf(t)),
                                               Tuple::InsertListAfter, *where);
                *where = result;
                *leafPtr = ((InstrTuple *)result)->dst;
            }
        } else {
            result = Tuple::MakeTmpUnary(0x511, t->type, t, Tuple::InsertListAfter, *where);
            *where = result;
            *leafPtr = ((InstrTuple *)result)->dst;
        }
    }

    Tuple *leaf = Leaf(leafPtr);
    if (type.bits == TypeBitsOf(leaf))
        return 0;

    if (type.IsMultiByte() || leaf->type.IsMultiByte()) {
        Retype(leafPtr, type);
        return 0;
    }

    if (type.IsFloat()) {
        if (IsFloat(leaf)) {
            if (SameSize(leaf->type, type)) {
                leaf->type = type;
                return result;
            }
            result = Convert(type, leaf, *where);
            *where = result;
            *leafPtr = ((InstrTuple *)result)->dst;
            return result;
        }
        if (SizeOf(leaf) < 4) {
            result = Convert(g_103ea4bc, leaf, *where);
            *where = result;
            *leafPtr = ((InstrTuple *)result)->dst;
        }
        *where = Convert(type, *leafPtr, *where);
        *leafPtr = ((InstrTuple *)*where)->dst;
        return result ? result : *where;
    }

    if (IsBase(leaf, 5)) {
        result = Convert(type, leaf, *where);
        *where = result;
        Tuple *t = *leafPtr;
        if (t->kind == 1 && IsMadeBy(t, 0x517) && !(State()->module->field_388 & 4)) {
            InstrTuple *definition = DefinitionOf(SymOf(t));
            Tuple::ReplaceSrc(result, ((InstrTuple *)result)->src, definition->src);
            Tuple::Unlink(definition);
            Tuple::Free(definition);
        }
        *leafPtr = ((InstrTuple *)result)->dst;
        return result;
    }

    // The leaf is itself the result of a conversion: convert from what that one started with.
    if (leaf->kind == 1) {
        Tuple *t = *leafPtr;
        if (IsMadeBy(t, 0x514)) {
            InstrTuple *definition = DefinitionOf(SymOf(t));
            Tuple *src;
            unsigned short size = type.Size();
            if (size <= SizeOf(t) && (src = SourceOf(definition), size <= SizeOf(src)) && IsInteger(src) &&
                SizeOf(src) <= 8) {
                Tuple *before = (*where)->prev;
                if (!(leaf->operandFlags & 0x40))
                    Tuple::Free(leaf);
                *leafPtr = Tuple::Copy(SourceOf(definition), POOL_0);
                Leaf(leafPtr)->operandFlags &= ~0x40;
                Tuple::Unlink(definition);
                if (*where == definition)
                    *where = before;
                SymFree(definition->dst->sym->base);
                Tuple::Free(definition);
            } else {
                src = SourceOf(definition);
                if (src->type.Size() <= leaf->type.Size() &&
                    !(IsBase(leaf, 2) && IsBase(src, 1)) &&
                    !(IsInteger(leaf) && IsBase(src, 5)) &&
                    !(State()->wvm && SameSize(src->type, leaf->type) && SizeOf(leaf) < 8 &&
                      IsBase(leaf, 1) != IsBase(src, 1))) {
                    if (!(leaf->operandFlags & 0x40)) {
                        Tuple::Free(leaf);
                        *leafPtr = definition->dst;
                    }
                    SymFree(Leaf(leafPtr)->sym->base);
                    Leaf(leafPtr)->sym = SymMakeTmpReg(type);
                    SymSetSyDef(Leaf(leafPtr)->sym, definition);
                    ((RegTuple *)Leaf(leafPtr))->reg = Leaf(leafPtr)->sym;
                    Leaf(leafPtr)->type = type;
                    definition->type = type;
                    definition->dst->type = type;
                    return result;
                }
            }
        }
    }

    unsigned short size = type.Size();
    if (size <= SizeOf(Leaf(leafPtr)) &&
        !(size < SizeOf(Leaf(leafPtr)) && (SizeOf(Leaf(leafPtr)) > 8 || MdmPutShorteningConverts())) &&
        !(State()->wvm && size < 8 && size == SizeOf(Leaf(leafPtr)) &&
          IsBase(type, 1) != IsBase(Leaf(leafPtr), 1))) {
        Retype(leafPtr, type);
        return result;
    }

    if (size > 8 && SizeOf(Leaf(leafPtr)) < 8) {
        result = RdrAddCvts(leafPtr, g_103ea4bc, where);
    } else if (State()->wvm && SizeOf(Leaf(leafPtr)) > 4 && size < 4) {
        if (IsBase(Leaf(leafPtr), 1))
            result = RdrAddCvts(leafPtr, g_103ea4bc, where);
        else
            result = RdrAddCvts(leafPtr, g_103ea4b4, where);
    }
    *where = ConvertInline(type, *leafPtr, *where);
    *leafPtr = ((InstrTuple *)*where)->dst;
    return result ? result : *where;
}
