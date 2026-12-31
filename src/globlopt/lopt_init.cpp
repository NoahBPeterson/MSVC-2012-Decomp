// Prepares a loop for the loop optimiser: clears its marks, and writes negations and subtractions from a constant as
// multiplications by -1, which the induction variables' arithmetic understands (globlopt.obj).
#include "tuple.h"
#include "context.h"
typedef __int64 int64;

enum TyBaseType { TY_BASE_UNSIGNED = 2 };
enum TyFEAlign { TY_FE_ALIGN_DEFAULT = 0xfff };


struct tagSYM;


struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    unsigned char field_4[0x1c - 4];
    Tuple *first;                   // 0x1c: the label
    Tuple *last;                    // 0x20
};

struct tagLOOP {
    unsigned char field_0[0x14];
    tagBLOCK *first;                // 0x14
    tagBLOCK *last;                 // 0x18
    unsigned char field_1c[0x28 - 0x1c];
    Tuple *count;                   // 0x28
    Tuple *compare;                 // 0x2c
    void *field_30;                 // 0x30
};

void GoptListInit();
void LoptCalcInit();
void LoptScratchInit();
unsigned char LoptIsRegionConstant(Tuple *t);
unsigned long MapOpcode(unsigned long opcode);
tagSYM *HshEnterAssign(Tuple *t, unsigned char);

// @ 0x1015bbf0 forced 0,1,2,3,4,5,7,12,20,21,22,23,13,14,19,15,16,17,18,8,9,10,6,11; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; reg t466 ecx
void LoptInit(tagLOOP *loop)
{
    tlsContext.tls_dde0 = 1;
    GoptListInit();
    for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
        Tuple *end = block->last;
        for (Tuple *t = block->first->next, *next; t != end; t = next) {
            next = t->next;
            t->flags &= ~0x44;
            if (t->useKind == 7 || t->useKind == 8 || t->useKind == 10 || t->useKind == 11)
                t->useKind = 0;
            if (t->opcode_u32 == 0x516 && (t->type.bits & 0x1f000) == 0x1000 && !Tuple::QuerySideEffectHelper(t, 1)) {
                Tuple *product = Tuple::MakeHshBinary(0x52e, t->type, t->src, Tuple::MakeIntConst(t->type, -1),
                                                      Tuple::InsertBefore, t);
                product->line = t->line;
                Tuple::ReplaceSrc(t, t->src, product->dst);
                t->opcode_u32 = MapOpcode(0x510);
                HshEnterAssign(t, 1);
            } else if (t->opcode_u32 == 0x52d && (t->type.bits & 0x1f000) == 0x1000 && LoptIsRegionConstant(t->src)
                       && !LoptIsRegionConstant(t->src->next) && !Tuple::QuerySideEffectHelper(t, 1)) {
                Tuple *product = Tuple::MakeHshBinary(0x52e, t->type, t->src->next, Tuple::MakeIntConst(t->type, -1),
                                                      Tuple::InsertBefore, t);
                unsigned line = t->line;    // a wider local: the original widens this one (movzx) and not the others
                product->line = (unsigned short)line;
                Tuple *sum = Tuple::MakeHshBinary(0x52c, t->type, product->dst, t->src, Tuple::InsertBefore, t);
                sum->line = t->line;
                Tuple::ReplaceSrc(t, t->src, sum->dst);
                Tuple::RemoveSrc(t, t->src->next);
                t->opcode_u32 = MapOpcode(0x510);
                HshEnterAssign(t, 1);
            }
        }
    }
    loop->count = 0;
    loop->compare = 0;
    loop->field_30 = 0;
    tlsContext.finalCtl = 0;
    tlsContext.tls_de00 = TupleType(TY_BASE_UNSIGNED, 8, TY_FE_ALIGN_DEFAULT).bits;
    LoptCalcInit();
    LoptScratchInit();
}
