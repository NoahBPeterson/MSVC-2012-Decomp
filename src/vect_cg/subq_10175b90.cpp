// build: ltcg
// VECT_ScalarExpand (vect_cg.obj): replaces the operands of a vectorized loop's instructions that do
// not change in the loop, and the loop's index, by vectors: every operand is set into all elements,
// and the index gets (0, 1, 2, ...) added.
// The original has the copy of a TupleType in line.
#define TUPLETYPE_COPY __forceinline
#include "symbol.h"
#include "block.h"
enum TyBaseType { VectorFloat = 12, VectorDouble, VectorInteger };
enum TyFEAlign { DefaultAlign = 0 };
typedef void (*Insert)(Tuple *, Tuple *);
enum ISA_AVAILABILITY { ISA_NONE };

class VectorOpcodeTable {
public:
    unsigned short match(unsigned long opcode, TupleType type, int width, ISA_AVAILABILITY isa) const;
};
extern const VectorOpcodeTable vectorOpcodeTable;


// The bodies of callees (their own files hold the matches): the whole-program link sees that they keep
// edx, and that the vector type's address is not kept.
__declspec(noinline) bool VECT_IsMemoryOperation(Tuple *t)
{
    if (t->opcode == 0x512)
        return true;
    if (t->opcode == 0x510 && t->dst->kind == 6)
        return true;
    return false;
}

__declspec(noinline) bool VECT_IsAddressInstruction(Tuple *t)
{
    if (VECT_IsMemoryOperation(t))
        return false;
    if (t->field_14)
        return true;
    return false;
}

bool VECT_CgMdUseSetIntrinsic(Tuple *, Tuple *);
extern TupleType g_103f38cc;
__declspec(noinline) TupleType VECT_CgVectorizeType(TupleType type, int width, TupleType *scalar)
{
    int bytes = width / 8;
    TupleType vector, element;
    unsigned bits = type.bits;
    // The types are built in place: assigning a temporary gives other code.
    switch (bits) {
    case 0x1004: case 0x1008: case 0x2004: case 0x2008:
        type.TupleType::TupleType(VectorInteger, bytes);
        vector = type;
        type.TupleType::TupleType(VectorInteger, bits & 0xfff);
        element = type;
        break;
    case 0x1001: case 0x1002: case 0x2001: case 0x2002:
        type.TupleType::TupleType(VectorInteger, bytes);
        vector = type;
        element = g_103f38cc;
        break;
    case 0x5004:
        type.TupleType::TupleType(VectorFloat, bytes);
        vector = type;
        type.TupleType::TupleType(VectorFloat, 4);
        element = type;
        break;
    case 0x5008:
        type.TupleType::TupleType(VectorDouble, bytes);
        vector = type;
        type.TupleType::TupleType(VectorDouble, 8);
        element = type;
        break;
    default:
        __assume(0);
    }
    if (scalar)
        *scalar = element;
    return vector;
}


// Other callers want the element type too.
TupleType VectorizeWithElement(TupleType type, int width, TupleType *scalar)
{
    return VECT_CgVectorizeType(type, width, scalar);
}

static __forceinline unsigned char KindByte(Tuple *t) { unsigned char k = t->kind; __assume(t != 0); return k; }
// Of a loop, its index variable.
static __forceinline Tuple *IndexOf(Tuple *t) { __assume(t != 0); return (Tuple *)t->field_20; }

// Whether a leaf's kind is one of those in `kinds`.
static __forceinline int KindIn(Tuple *leaf, int kinds)
{
    int mask = (1 << KindByte(leaf)) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool HasDef(Tuple *leaf)
{
    return KindIn(leaf, 6) && leaf->sym->def;
}

static __forceinline Tuple *LoopOf(Tuple *t) { return *(Tuple *volatile *)&t->prev; }
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(kind != 0xff); return kind; }
// The loop index `def` belongs to a loop when its previous tuple is that loop.
static __forceinline bool IsIndexOfALoop(Tuple *def)
{
    return def && LoopOf(def) && KindOf(LoopOf(def)) == 0x1f && def == IndexOf(LoopOf(def)->loop);
}

static __forceinline bool IsScalar(Tuple *leaf, Tuple *t)
{
    if (leaf->kind == 7 || leaf->kind == 8)
        return true;
    Tuple *loop = t->loop;
    if (leaf == IndexOf(loop))
        return true;
    if (!KindIn(leaf, 6))
        return false;
    if (HasDef(leaf))
        return false;
    Tuple *def = leaf->prev;
    return IsIndexOfALoop(def) && IndexOf(loop) == def;
}

// @ 0x10175b90 forced 0,1,4,10,5,6,7,8,13,2,3~,11,14,15,16,25,26,32,33,34,23,24,9,35,36,37,38,39,40,17,27,19,22,20,28,29,30,31,21,18,12; counts entry=1000 fill; speed off; conv ?match@VectorOpcodeTable@@QBEGKVTupleType@@HW4ISA_AVAILABILITY@@@Z dead=0,4; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; conv ?MakeTmpIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@1P6IX11@Z1@Z dead=4; conv ?MakeIntrinsic@Tuple@@SIPAV1@GVTupleType@@PAV1@P6IX11@Z1@Z dead=3; frame align pad; reg _value$1 ecx
void __fastcall VECT_ScalarExpand(Tuple *t, int width, ISA_AVAILABILITY isa)
{
    Tuple *step;
    bool haveStep = false;
    tagBLOCK *end = t->loop->exit->bb;
    tagBLOCK *blk = t->loop->first->bb;

    while (blk != end) {
        for (Tuple *p = blk->marker->next; p != blk->last; p = p->next) {
            if ((p->flags & 1) && !VECT_IsAddressInstruction(p)) {
                Tuple *next;
                for (Tuple *leaf = p->src; leaf; leaf = next) {
                    next = leaf->next;
                    if (!IsScalar(leaf, t))
                        continue;
                    unsigned short op;
                    if (VECT_CgMdUseSetIntrinsic(p, leaf))
                        op = 0x2f6;
                    else
                        op = vectorOpcodeTable.match(0x56b, leaf->type, width, isa);
                    TupleType type = leaf->type;
                    TupleType vector = VECT_CgVectorizeType(type, width, 0);
                    Tuple *scalar = Tuple::MakeTmpUnary(0x50d, type, leaf, Tuple::InsertBefore, p);

                    Tuple *value = Tuple::MakeTmpIntrinsic(op, vector, scalar->dst, Tuple::InsertBefore, p)->dst;
                    if (leaf->kind == 2) {
                        if (!haveStep) {
                            step = Tuple::MakeTmpVar(vector);
                            unsigned short stepOp = vectorOpcodeTable.match(0x56c, leaf->type, width, isa);
                            Tuple *set = Tuple::MakeIntrinsic(stepOp, vector, step, Tuple::InsertBefore, t);
                            int count = width / (int)(type.bits & 0xfff) / 8;
                            for (int i = 0; i < count; ++i) {
                                Tuple *number = Tuple::MakeTmpUnary(0x50d, type, Tuple::MakeIntConst(type, i),
                                                                    Tuple::InsertBefore, set);
                                Tuple::PrependSrc(set, number->dst);
                            }
                        }
                        Tuple *a = Tuple::MakeTmpUnary(0x50d, vector, step, Tuple::InsertBefore, p);
                        Tuple *b = Tuple::MakeTmpUnary(0x50d, vector, value, Tuple::InsertBefore, p);
                        unsigned short addOp = vectorOpcodeTable.match(0x52c, type, width, isa);
                        value = Tuple::MakeTmpIntrinsic(addOp, vector,
                                                        a->dst, b->dst, Tuple::InsertBefore, p)->dst;
                        haveStep = true;
                    }
                    Tuple::ReplaceSrc(p, leaf, value);
                }
            }
        }
        if (blk->last->prev->kind == 0x1f)
            blk = blk->last->prev->next->bb;
        else
            blk = blk->next;
    }
}
