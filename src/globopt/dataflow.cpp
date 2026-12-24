// Update the available expressions for a loop. Large loops use a filtered
// copy of the predecessor set on each incoming edge.
#include "flowblocks.h"

struct tagBV {
    void *head;
    unsigned char pool;
};
#pragma pack(push, 4)
struct tagSBVNEXTPOS {
    struct tagSBV *node;
    unsigned __int64 bits;
};
#pragma pack(pop)

struct Expression {
    int field_0;
    unsigned long opcode;
    int field_8;
    Tuple *operands;
};
struct tagSYM {
    char field_0[0x1c];
    Expression *expression;
    unsigned long index;
};
struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *first;
    tagBLOCK *last;
    char field_1c[0x18];
    tagBV *invariant;
    char field_38[0x14];
    unsigned flags;
};
struct State {
    char field_8[0xde50];
    unsigned char conservative;
};
extern __declspec(thread) State tls_8;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> GoptLoopOptimizeThreshold;

enum tagMEMPOOL { LoopPool = 8 };
void GoptBuildConservativeReaching(tagLOOP *);
void GoptCheckLoop(tagLOOP *, tagFUNC *);
void GdfAvailableExpressions(tagBLOCK *, tagBLOCK *);
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
tagSYM *SymKeyToSym(unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvOr(tagBV *, tagBV *);
void SbvFree(tagBV *);

// @ 0x10156380 open 94% frame: 0x20 instead of 0x24, with the extra function argument to GoptCheckLoop and different block placement
void GoptUpdateDataFlow(tagLOOP *loop, tagFUNC *fn)
{
    tagBLOCK *first = loop->first;
    tagBLOCK *last = loop->last;
    bool small = last->number - first->number + 1 <= GoptLoopOptimizeThreshold.value;
    if (tls_8.conservative)
        GoptBuildConservativeReaching(loop);
    GoptCheckLoop(loop, fn);
    if (loop->flags & 1)
        return;
    if (small) {
        GdfAvailableExpressions(first, last);
        return;
    }

    tagBV *selected = BvAllocPbv(LoopPool);
    selected->pool = LoopPool;
    tagBV *invariant = loop->invariant;
    tagSBVNEXTPOS pos;
    for (unsigned long key = SbvNextEx(loop->first->prev->availOut, &pos);
         key != ~0UL; key = SbvNextEx(0, &pos)) {
        Expression *expr = SymKeyToSym(key)->expression;
        if (expr->opcode != 0x510 && !Tuple::IsOpcodeAssertion(expr->opcode))
            continue;
        bool keep = true;
        for (Tuple *op = expr->operands; op; op = op->next) {
            switch (op->kind) {
            case 1:
            case 2:
                if (!SbvTestBit(invariant, op->sym->index))
                    keep = false;
                break;
            case 3:
            case 4:
            case 5:
                break;
            case 6:
                keep = false;
                break;
            case 7:
            case 8:
                break;
            default:
                keep = false;
            }
        }
        if (keep)
            SbvSetBit(selected, key);
    }
    if (selected->head) {
        for (tagARC *arc = loop->first->incoming; arc; arc = arc->nextIn)
            SbvOr(arc->source->availOut, selected);
    }
    SbvFree(selected);
}
