// Makes a new induction variable for an expression, set before the loop and updated after each update of the old one.
#include "symbol.h"
#include "tuple.h"
#include "bitvector.h"
#include "context.h"
struct tagBLOCK;
struct tagPROBEINFO;
struct tagGOPTLIST {
    tagGOPTLIST *next;
    Tuple *item;
};
// The expression a variable stands for.
struct tagHSH {
    int field_0;
    unsigned long opcode;           // 0x04
    TupleType type;                 // 0x08
    Tuple *src;                     // 0x0c
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4[6];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *inner;                 // 0x04
    int field_8;
    tagBLOCK *preheader;            // 0x0c
    tagBLOCK *body;                 // 0x10
    tagBLOCK *head;                 // 0x14
    tagBLOCK *tail;                 // 0x18
    int field_1c[3];
    Tuple *count;                   // 0x28
    int field_2c;
    int hasCount;                   // 0x30
};

struct tagFUNC;
Tuple *LoptGenExpression(TupleType type, Tuple *t, Tuple *where, unsigned char flag);
void LoptOptimizeLandingPadRange(Tuple *first, Tuple *last, tagLOOP *loop, tagFUNC *func);
void LoptAddCandidate(Tuple *t);
tagGOPTLIST *GoptListPush(tagGOPTLIST *list, void *item);
// @ 0x101a6480 forced conv ?Free@Tuple@@SIXPAV1@@Z dead=0
Tuple *LoptRegenIV(Tuple *iv, TupleType type, Tuple *step, unsigned long opcode, tagSYM *old, int reuse, tagLOOP *loop,
    tagFUNC *func)
{
    Tuple *candidate = 0;
    tagSYM *sym = iv->sym;
    Tuple *begin = Tuple::MakeBlock();
    Tuple::InsertBefore(tlsContext.initializerPlace, begin);
    Tuple *value = LoptGenExpression(type, iv, tlsContext.initializerPlace, 0);
    Tuple::MakeUnary(0x510, type, iv, value, Tuple::InsertBefore, tlsContext.initializerPlace);
    Tuple *end = Tuple::MakeBlock();
    Tuple::InsertBefore(tlsContext.initializerPlace, end);
    LoptOptimizeLandingPadRange(begin, end, loop, func);
    if (reuse) {
        Tuple *last = end->prev;
        if (last->opcode == 0x510) {
            candidate = last;
            LoptAddCandidate(last);
            iv = last->dst;
        }
    }
    Tuple::Unlink(begin);
    Tuple::Free(begin);
    Tuple::Unlink(end);
    Tuple::Free(end);
    for (tagGOPTLIST *use = old->uses_5c; use; use = use->next) {
        Tuple *update = Tuple::MakeTmpBinary(opcode, type, iv, step, Tuple::InsertAfter, use->item);
        update->cseState = 4;
        sym->folded = GoptListPush(sym->folded, update);
        Tuple *copy = Tuple::MakeUnary(0x510, type, iv, update->dst, Tuple::InsertAfter, update);
        copy->cseState = 4;
        sym->uses_5c = GoptListPush(sym->uses_5c, copy);
    }
    return candidate;
}
