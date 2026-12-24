// The element type that a loop's statements agree on.
// build: ltcg
#include "loopinfo.h"

enum LUR_ANALYSIS_RESULT { LUR_RESULT_0 };
class VectorizerDiagnosticManager {
public:
    void QueueVectorizationDiagnostic(Tuple *loop, LUR_ANALYSIS_RESULT why);
};

struct ThreadState {
    char field_30[0xf5b0 - 0x30];
    VectorizerDiagnosticManager *diagnostics;       // 0xf5b0
};
extern __declspec(thread) ThreadState tls_30;

extern TupleType g_103f38a4;

// The wider of two types; `b` may be unset.
// @ 0x10162250 forced 0,2,4,1,3; order 1 6 < 5
__declspec(noinline) TupleType __fastcall sub_10162250(TupleType a, TupleType b)
{
    TupleType result = b;
    if (b.bits == g_103f38b8.bits)
        result.bits = a.bits;
    else if ((a.bits & 0xfff) > (b.bits & 0xfff))
        result.bits = a.bits;
    return result;
}

__declspec(noinline) bool __fastcall VECT_IsMemoryOperation(Tuple *t)
{
    if (t->opcode == 0x512)
        return true;
    if (t->opcode == 0x510 && t->dst->kind == 6)
        return true;
    return false;
}

__declspec(noinline) bool __fastcall VECT_IsAddressInstruction(Tuple *t)
{
    if (VECT_IsMemoryOperation(t))
        return false;
    if (t->field_14)
        return true;
    return false;
}

READ_THEN_CHECK(StrideOf, stride)

static __forceinline bool Reject(Tuple *loop, int why)
{
    tls_30.diagnostics->QueueVectorizationDiagnostic(loop, (LUR_ANALYSIS_RESULT)why);
    return false;
}

// @ 0x10161ab0 forced 0,1,2,3,4,5,6,7,22,23,24,26,27,29,30,31,35,36,37,38,43,8,12,13,14,15,16,17,18,21,9,11,25,10,32,19,20,40,41,42,34,33,39/28; frame align pad; cse L5#2 off
bool __fastcall sub_10161ab0(Tuple *loop)
{
    TupleType type = g_103f38b8;
    InfoOf(loop)->type.bits = type.bits;
    LoopInfo *info = InfoOf(loop);
    if (KindOf(StrideOf(info)) != 7 || info->stride->field_28 != 1 || info->stride->field_2c != 0)
        return Reject(loop, 0x4c);
    tagBLOCK *end = BlockOf(info->last);
    for (tagBLOCK *block = BlockOf(info->first); block != end; block = NextLoopBlock(block)) {
        TupleType blockType = g_103f38b8;
        for (Tuple *t = block->start->next; t != block->end; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR && !VECT_IsAddressInstruction(t)) {
                TupleType next = g_103f38b8;
                if (t->opcode == 0x510 && IsSymbolLeaf(t->dst) && t->dst->sym->def)
                    return Reject(loop, 0x55);
                switch (t->opcode) {
                case 0x50d:
                case 0x517:
                case 0x529:
                case 0x545:
                    break;
                case 0x514:
                    next.bits = sub_10162250(t->src->type, t->type).bits;
                    break;
                case 0x53d:
                    next.bits = t->src->type.bits;
                    break;
                default:
                    next.bits = t->type.bits;
                    break;
                }
                blockType.bits = sub_10162250(next, blockType).bits;
            }
        }
        if (blockType.bits != g_103f38b8.bits) {
            if (type.bits == g_103f38b8.bits)
                type.bits = blockType.bits;
            else if ((blockType.bits ^ type.bits) & 0xfff)
                return Reject(loop, 0x4f);
        }
    }
    InfoOf(loop)->type.bits = type.bits;
    if (type.bits == g_103f38b8.bits || type.bits == g_103f38a4.bits)
        return Reject(loop, 0x51);
    return true;
}
