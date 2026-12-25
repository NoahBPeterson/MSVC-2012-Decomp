// build: ltcg /O2
// RdrAddCvts (reader.obj): give the tuple *leafPtr the wanted type, with a conversion after *where when one is needed.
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
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    __forceinline unsigned BaseType() const { return bits >> 12 & 0x1f; }
    __forceinline bool IsMultiByte() const { return BaseType() == 6 || BaseType() == 7; }
    __forceinline bool IsInteger() const { return (1 << BaseType() & 0x1e) != 0; }
    bool IsFloat() const;
};

__forceinline bool TupleType::IsFloat() const
{
    return BaseType() == 5 || BaseType() == 0xc && Size() <= 16 || BaseType() == 0xd && Size() <= 16 ||
           BaseType() == 0xe && Size() <= 16;
}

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
    static RegTuple *Make();
    virtual int virtual_function_to_aid_debuggability();
};
__forceinline RegTuple *RegTuple::Make()
{
    return new(POOL_0) RegTuple;
}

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
    char field_854[0xdcd8 - 0x854];
    int putShorteningConverts;      // 0xdcd8
    char field_dcdc[0x123f4 - 0xdcdc];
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
// The real body (0x1019a720). It stores nothing, so what was read before the call is still known behind it.
__declspec(noinline) int MdmPutShorteningConverts()
{
    if (tls_0.state.wvm != 0)
        return 1;
    return tls_0.state.putShorteningConverts;
}
void SymFree(tagSYM *);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagSYM *SymMakeTmpReg(TupleType);
void SymSetSyDef(tagSYM *, Tuple *);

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

static __forceinline ReaderState *State()
{
    ReaderState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}
// The mask stays in a local: the original has `and`, not `test`.
static __forceinline int KindIn(const Tuple *t, int kinds)
{
    unsigned char kind = t->kind;
    kinds &= 1 << kind;
    return kinds;
}
// By value, with the assertion of the pointer: each use reads the field again (docs/codegen.md).
struct SizeField { unsigned short size : 12; unsigned short rest : 4; };     // compared as 16-bit words
static __forceinline unsigned TypeOf(const Tuple *t) { __assume(t != 0); return t->type.bits; }
static __forceinline unsigned short SizeOf(const Tuple *t) { __assume(t != 0); return t->type.Size(); }
static __forceinline unsigned FlagsOf(const Tuple *t) { __assume(t != 0); return t->operandFlags; }
// By reference: *leafPtr and *where are read again after every store, as in the original.
static __forceinline Tuple *&At(Tuple **p) { return *p; }
static __forceinline bool HasMultiByteType(const Tuple *t)
{
    unsigned base = TypeOf(t) >> 12 & 0x1f;
    return base == 6 || base == 7;
}
static __forceinline unsigned char KindOf(const Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->sym; }
static __forceinline InstrTuple *DefinitionOf(tagSYM *sym) { __assume(sym != 0); return sym->definition; }
static __forceinline Tuple *SourceOf(InstrTuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *DstOf(Tuple *t) { return ((InstrTuple *)t)->dst; }

static __forceinline bool IsVolatile(Tuple *t)
{
    if (KindIn(t, 0x7e))
        return FlagsOf(t) & 0x100;
    if (!(t->flags & 1))
        return 0;
    if (Tuple::HasVolatileSrc(t))
        return 1;
    return Tuple::HasVolatileDst(t);
}

enum { BASE_MASK = 0x1f << 12, BASE_1 = 1 << 12, BASE_2 = 2 << 12, BASE_FLOAT = 5 << 12,
       BASE_C = 0xc << 12, BASE_D = 0xd << 12, BASE_E = 0xe << 12 };
static __forceinline unsigned BaseOf(const Tuple *t) { return TypeOf(t) & BASE_MASK; }
static __forceinline int IsInteger(const Tuple *t) { int mask = 1 << (TypeOf(t) >> 12 & 0x1f) & 0x1e; return mask; }
static __forceinline bool HasFloatType(const Tuple *t)
{
    return BaseOf(t) == BASE_FLOAT || BaseOf(t) == BASE_C && SizeOf(t) <= 16 || BaseOf(t) == BASE_D && SizeOf(t) <= 16 ||
           BaseOf(t) == BASE_E && SizeOf(t) <= 16;
}
static __forceinline bool SameSize(const TupleType &a, const TupleType &b)
{
    return ((SizeField *)&a)->size == ((SizeField *)&b)->size;
}

// t is the register that an instruction with this opcode makes.
template<unsigned long Opcode> static __forceinline bool IsMadeBy(Tuple *t)
{
    return ((RegTuple *)t)->reg && t->sym->kind == 3 && DefinitionOf(t->sym) &&
           DefinitionOf(t->sym)->opcode == Opcode;
}

// Gives the leaf the wanted type without a conversion.
static __forceinline void Retype(Tuple **leafPtr, const TupleType &type)
{
    if ((*leafPtr)->operandFlags & 0x40)
        *leafPtr = Tuple::Copy(*leafPtr, POOL_0);
    At(leafPtr)->type = type;
    if (KindIn(At(leafPtr), 6))
        At(leafPtr)->sym = SymMakeEquiv(SymOf(At(leafPtr)), type, type.Size(), 0);
}

static __forceinline Tuple *Convert(TupleType type, Tuple *leaf, Tuple *where)
{
    return Tuple::MakeTmpUnary(0x514, type, leaf, Tuple::InsertListAfter, where);
}

// Tuple::MakeTmpUnary, inlined.
static __forceinline Tuple *ConvertInline(TupleType type, Tuple *leaf, Tuple *where)
{
    tagSYM *sym = SymMakeTmpReg(type);
    RegTuple *dst = RegTuple::Make();
    dst->opcode = MapOpcode(0x4fb);
    dst->sym = sym;
    dst->reg = sym;
    dst->type = type;
    Tuple *t = Tuple::MakeUnary(0x514, type, dst, leaf, Tuple::InsertListAfter, where);
    dst->sym->definition = (InstrTuple *)t;
    return t;
}

// @ 0x10149ae0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,89,14,15,16,17,18,28,29,30,39,31,32,33,27,34,35,36,37,38,65,66,67,68,69,70,71,72,73,74,19,20,21,22,23,24,25,26,40,41,42,88,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,101,102,77,75,76,123,94,95,96,98,100,99,97,112,78,79,117,118,92,93,121,122,80,43,44,119,120,82,81/83,84,85,86,87,90,91,103,104,105,106,107,108,109,110,111,113,114,115,116,124,125,126,127; frame align on; cse L39#4 off; cse L14#2 off; reg s2647#4 eax; reg s2702#1 eax; reg t2314#1 edx; prio t2314 122; prio t2315 123; prio _size$1#1 124; counts entry=718136 fill L4#1=531833/186303 L6#1=1/186302 L11#1=531765/68 L13#1=0/68 L28#1=25595/506238 L30#1=0/25595 L30#2=25595/0 L38#1=25318/277 L49#1=70/0 L55#1=25284/34 L68#1=19988/5296 L69#1=5275/21 L73#2=11/0 L89#2=21/0 L89#6=21/0 L90#1=16/5 L110#1=15009/10254 L110#2=8248/2006 L110#3=0/2006 L110#4=0/2006 L110#5=10253/1 L110#6=0/1 L110#7=1/0 L114#1=15009/0 L116#1=15009/0 L126#1=0/15079; lines docs/forced/10149ae0.txt
Tuple *RdrAddCvts(Tuple **leafPtr, TupleType type, Tuple **where)
{
    Tuple *result = 0;
    TupleType wanted = type;
    if (KindIn(At(leafPtr), 0x180)) {
        result = const_cvt(At(leafPtr), type, 0);
        if (result) {
            *leafPtr = result;
            return 0;
        }
    }
    if (IsVolatile(At(leafPtr))) {
        Tuple *t = At(leafPtr);
        if (!t->type.IsMultiByte()) {
            result = Tuple::MakeTmpUnary(0x511, t->type, t, Tuple::InsertListAfter, At(where));
            *where = result;
            *leafPtr = DstOf(result);
        } else {
            if (SizeOf(t) > 0) {
                result = Tuple::MakeTmpMbUnary(0x527, At(leafPtr)->type, At(leafPtr),
                                               Tuple::MakeIntConst(g_103ea4b4, SizeOf(At(leafPtr))),
                                               Tuple::InsertListAfter, At(where));
                *where = result;
                *leafPtr = DstOf(result);
            }
        }
    }

    if (type.bits == TypeOf(At(leafPtr)))
        return 0;
    if (type.IsMultiByte() || HasMultiByteType(At(leafPtr))) {
        Retype(leafPtr, type);
        return 0;
    }

    // Both conversions share the end of this block; a case that is finished leaves it with `break`.
    do {
        Tuple *t;
        if (type.IsFloat()) {
            if (HasFloatType(At(leafPtr))) {
                if (SameSize(At(leafPtr)->type, type)) {
                    At(leafPtr)->type = type;
                    break;
                }
                result = Convert(wanted, At(leafPtr), At(where));
                *where = result;
                *leafPtr = DstOf(result);
                break;
            }
            if (SizeOf(At(leafPtr)) < 4) {
                result = Convert(g_103ea4bc, At(leafPtr), At(where));
                *where = result;
                *leafPtr = DstOf(result);
            }
            t = Convert(wanted, At(leafPtr), At(where));
        } else if (BaseOf(At(leafPtr)) == BASE_FLOAT) {
            result = Convert(wanted, At(leafPtr), At(where));
            *where = result;
            if (KindOf(At(leafPtr)) == 1 && IsMadeBy<0x517>(At(leafPtr)) && !(State()->module->field_388 & 4)) {
                InstrTuple *definition = DefinitionOf(SymOf(At(leafPtr)));
                Tuple::ReplaceSrc(result, ((InstrTuple *)result)->src, definition->src);
                Tuple::Unlink(definition);
                Tuple::Free(definition);
            }
            *leafPtr = DstOf(result);
            break;
        } else {
            // The leaf is itself the result of a conversion: convert from what that one started with.
            if (At(leafPtr)->kind == 1) {
                if (IsMadeBy<0x514>(At(leafPtr))) {
                    InstrTuple *definition = DefinitionOf(SymOf(At(leafPtr)));
                    unsigned short size = type.Size();
                    if (size <= SizeOf(At(leafPtr)) && size <= SizeOf(SourceOf(definition)) &&
                        IsInteger(SourceOf(definition)) && SizeOf(SourceOf(definition)) <= 8) {
                        Tuple *before = At(where)->prev;
                        if (!(At(leafPtr)->operandFlags & 0x40))
                            Tuple::Free(At(leafPtr));
                        *leafPtr = Tuple::Copy(SourceOf(definition), POOL_0);
                        At(leafPtr)->operandFlags &= ~0x40;
                        Tuple::Unlink(definition);
                        if (At(where) == definition)
                            *where = before;
                        SymFree(definition->dst->sym->base);
                        Tuple::Free(definition);
                    } else if (SizeOf(At(leafPtr)) >= SizeOf(SourceOf(definition)) &&
                               !(BaseOf(At(leafPtr)) == BASE_2 && BaseOf(SourceOf(definition)) == BASE_1) &&
                               !(IsInteger(At(leafPtr)) && BaseOf(SourceOf(definition)) == BASE_FLOAT) &&
                               !(State()->wvm && SameSize(SourceOf(definition)->type, At(leafPtr)->type) &&
                                 SizeOf(At(leafPtr)) < 8 &&
                                 (BaseOf(At(leafPtr)) == BASE_1) != (BaseOf(SourceOf(definition)) == BASE_1))) {
                        if (!(At(leafPtr)->operandFlags & 0x40)) {
                            Tuple::Free(At(leafPtr));
                            *leafPtr = definition->dst;
                        }
                        SymFree(At(leafPtr)->sym->base);
                        At(leafPtr)->sym = SymMakeTmpReg(type);
                        SymSetSyDef(SymOf(At(leafPtr)), definition);
                        ((RegTuple *)At(leafPtr))->reg = At(leafPtr)->sym;
                        At(leafPtr)->type = type;
                        definition->type = type;
                        definition->dst->type = type;
                        return result;
                    }
                }
            }

            unsigned short size = type.Size();
            if (size <= SizeOf(At(leafPtr)) &&
                !(size < SizeOf(At(leafPtr)) && (SizeOf(At(leafPtr)) > 8 || MdmPutShorteningConverts())) &&
                !(State()->wvm && size == SizeOf(At(leafPtr)) && size < 8 &&
                  ((type.bits & BASE_MASK) == BASE_1) != (BaseOf(At(leafPtr)) == BASE_1))) {
                Retype(leafPtr, type);
                break;
            }
            if (size > 8 && SizeOf(At(leafPtr)) < 8) {
                result = RdrAddCvts(leafPtr, g_103ea4bc, where);
            } else if (State()->wvm && SizeOf(At(leafPtr)) > 4 && size < 4) {
                if (BaseOf(At(leafPtr)) == BASE_1)
                    result = RdrAddCvts(leafPtr, g_103ea4bc, where);
                else
                    result = RdrAddCvts(leafPtr, g_103ea4b4, where);
            }
            t = ConvertInline(wanted, At(leafPtr), At(where));
        }
        *where = t;
        *leafPtr = DstOf(t);
        if (!result)
            result = At(where);
    } while (0);
    return result;
}
