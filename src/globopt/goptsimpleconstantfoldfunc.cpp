// Folds constants in the calls and branches of a function and rebuilds its flow graph when that changed it.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; struct { unsigned char size; unsigned char state; }; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagBLOCK { tagBLOCK *next; char field_4[0x14]; unsigned flags; Tuple *first; Tuple *last; };
struct BlockList { tagBLOCK *head; tagBLOCK *tail; };
struct tagFUNC { char field_0[8]; BlockList *blocks; char field_c[0x3c]; int firstLine; };

Tuple *GoptConstantFold(Tuple *, tagBLOCK *, tagFUNC *);
void GoptRebuildFlowGraph(tagFUNC *, unsigned char);
// @ 0x10061080 forced 0,1,2,3,4,8,9,10,11,12,14,5,6,7,13; frame align pad; reg t227 eax
void GoptSimpleConstantFoldFunc(tagFUNC *func)
{
    tagBLOCK *next;
    for (tagBLOCK *block = func->blocks->head; block; block = next) {
        next = block->next;
        if (!(block->flags & 0x2000000)) {
            Tuple *end = block->last;
            for (Tuple *t = block->first->next; t != end; t = tlsContext.nextTuple) {
                tlsContext.nextTuple = t->next;
                unsigned char kind = t->kind;
                if (kind == 0xc || kind == 0x12 || t->opcode == 0x550 && t->src->kind == 7)
                    GoptConstantFold(t, block, func);
            }
        }
    }
    if (tlsContext.rebuildGraph)
        GoptRebuildFlowGraph(func, 0);
}
