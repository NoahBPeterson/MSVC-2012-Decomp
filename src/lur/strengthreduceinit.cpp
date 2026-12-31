// build: ltcg /Ob1
// Computes the first value of a strength-reduced induction variable in front of the loop.
#include "tuple.h"
#include "context.h"
enum SR_Action { SR_None = 0 };
enum TyBaseType { TY_INT = 1 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
struct tagSYM;
struct tagBLOCK;
struct tagLOOP;
struct tagBV;

struct tagSYM {
    char field_0[8];
    unsigned char kind;
};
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
    SbvSetBit(tlsContext.tls_f2dc, iv->defNo);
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
        result->src->defFlags = 0;
    } else {
        Tuple *one = Tuple::MakeTmpUnary(0x50d, type, Tuple::MakeIntConst(type, 1), Tuple::InsertAfter, where);
        one->blk = block;
        one->dst->set_ssa_DefNo(++tlsContext.lastDefinition);
        one->dst->defFlags = 2;
        one->dst->prev = one;
        Tuple *value = leaf;
        if (!g_103e7fc0.IsCompatibleWith(leaf->type)) {
            Tuple *convert = Tuple::MakeTmpUnary(0x514, g_103e7fc0, leaf, Tuple::InsertBefore, one);
            convert->blk = block;
            convert->src->prev = leaf;
            convert->src->defFlags = 0;
            convert->dst->set_ssa_DefNo(++tlsContext.lastDefinition);
            convert->dst->defFlags = 2;
            convert->dst->prev = convert;
            value = convert->dst;
        }
        Tuple *count = Tuple::MakeTmpUnary(0x50d, g_103e7fc0, value, Tuple::InsertAfter, one);
        one->blk = block;
        count->src->prev = value;
        count->src->defFlags = 0;
        count->dst->set_ssa_DefNo(++tlsContext.lastDefinition);
        count->dst->defFlags = 2;
        count->dst->prev = count;
        TupleType copy(type);
        result = Tuple::MakeIntrinsic(0x553, copy, iv, one->dst, count->dst, 0, 0, LurGetRotateOpcode(copy.Size(), 1),
                                      Tuple::InsertAfter, count);
        one->src->prev = one->dst;
        one->src->defFlags = 0;
        count->src->prev = count->dst;
        count->src->defFlags = 0;
    }
    result->blk = block;
    return result;
}
