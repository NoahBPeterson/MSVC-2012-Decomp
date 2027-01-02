#include "symbol.h"

enum ISA_AVAILABILITY { ISA_NONE = 0 };
enum TyBaseType { VectorFloat = 12, VectorDouble, VectorInteger };
enum TyFEAlign { DefaultAlign = 0 };
// The vector code's own view of a symbol's owner link; the shared header does not give its members yet.
struct tagSYMLINK {
    char field_0[0x10];
    int field_10;
};
Tuple *__fastcall VECT_CgGetVectorSource(Tuple *);
TupleType __fastcall VECT_CgVectorizeType(TupleType, int, TupleType *);
void __fastcall VECT_CgMdGenErrorTerm(Tuple *, Tuple *, ISA_AVAILABILITY);
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
class VectorOpcodeTable {
public:
    unsigned short match(unsigned long, TupleType, int, ISA_AVAILABILITY) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;

static __forceinline int kindMask(unsigned char kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline const TupleType &typeOf(Tuple *t) { __assume(t != 0); return t->type; }
static __forceinline Tuple *nextOf(Tuple *t) { __assume(t != 0); return t->next; }
static __forceinline tagSYM *symOf(Tuple *t) { __assume(t != 0); return t->sym; }
static __forceinline Tuple *definition(tagSYM *sym) { __assume(sym != 0); return sym->def; }

static __forceinline void setDefinition(tagSYM *sym, Tuple *def)
{
    if (sym->owner->field_10)
        SymSetSyDef(sym, def);
    else
        sym->def = def;
}

static __forceinline bool isVector(const TupleType &type, unsigned kind)
{
    return type.BaseType() == kind && type.Size() <= 16;
}

// Replaces an operation by the vector intrinsic for it: the sources and the result go through temporaries.
// @ 0x10175390 forced 0,1,2,3,4,5,6,7,9,11,13,15,17,18,19,21,22,23,24,25,26,27,28,29,30,31,33,34,35,36,12,16,32/8,10,14,20; conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; conv ?VECT_CgMdGenErrorTerm@@YIXPAVTuple@@0W4ISA_AVAILABILITY@@@Z dead=2; conv ?MakeIntrinsicNoDst@Tuple@@SIPAV1@GVTupleType@@P6IXPAV1@1@Z1@Z dead=2; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg t603 ecx
void __fastcall VECT_GenOpIntrinsic(Tuple *t, int width, ISA_AVAILABILITY isa)
{
    Tuple *first = 0, *second = 0;
    unsigned short number = vectorOpcodeTable.match(t->opcode_u32, t->type, width, isa);
    TupleType type;
    {
        TupleType result = VECT_CgVectorizeType(t->type, width, 0);
        type = result;
    }
    if (t->src) {
        Tuple *source = VECT_CgGetVectorSource(t->src);
        first = Tuple::MakeTmpUnary(0x50d, type, source, Tuple::InsertBefore, t);
        if (nextOf(t->src)) {
            source = VECT_CgGetVectorSource(nextOf(t->src));
            second = Tuple::MakeTmpUnary(0x50d, type, source, Tuple::InsertBefore, t);
        }
    }
    Tuple *instr = Tuple::MakeIntrinsicNoDst(number, type, Tuple::InsertBefore, t);
    Tuple *dst = t->dst;
    bool removed = false;
    if (dst) {
        if (TupleType::EquivType(typeOf(dst), g_103e7370) || TupleType::EquivType(typeOf(dst), g_103e736c) ||
            TupleType::EquivType(typeOf(dst), g_103e7368) || isVector(typeOf(dst), 0xc) ||
            isVector(typeOf(dst), 0xd) || isVector(typeOf(dst), 0xe)) {
            Tuple::UnlinkDst(t, dst);
            Tuple::Remove(t, 0);
            removed = true;
        } else {
            dst = Tuple::MakeTmpReg(type);
            setDefinition(dst->sym, dst);
        }
        Tuple::AppendDst(instr, dst);
        if (kindMask(dst->kind) && definition(symOf(dst)))
            setDefinition(symOf(dst), instr);
    }
    if (first)
        Tuple::AppendSrc(instr, first->dst);
    if (second)
        Tuple::AppendSrc(instr, second->dst);
    int intrinsic = instr->intrinNum;
    switch (intrinsic) {
    case 0x1c1:
    case 0x1c3:
    case 0x81b:
    case 0x81c:
        VECT_CgMdGenErrorTerm(instr, t, isa);
        break;
    // Cases whose code came to nothing: the original still compares with the first two. That it
    // splits the comparisons at 0x81c shows that there are more, but not their numbers: the
    // others here stand in for them.
    case 0x2df:
    case 0x2e5:
    case 0x2f0:
    case 0x820:
    case 0x830:
    case 0x840:
    case 0x850:
        removed = removed;
        break;
    }
    if (!removed)
        t->field_24_bool = true;
}
