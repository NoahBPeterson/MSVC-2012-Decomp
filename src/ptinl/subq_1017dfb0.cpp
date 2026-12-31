// PtInlAssertExpr: the assertion "left condition right" as instructions. An equality with a symbol of kind 3 to 6
// becomes a copy; everything else a small list of its own that compares and asserts the result.
#include "tuple.h"
#include "accessors.h"
struct tagBLOCK;
struct tagSYM { int field_0, field_4; unsigned char kind; int Kind() { __assume(this != 0); return kind; } };

extern TupleType g_103ea4a0;    // the type of a condition

CHECKED_READ(kind)

// @ 0x1017dfb0 forced 0,6,7,1,5/2,3,4; conv ?MakeTmpQuestion@Tuple@@SIPAV1@KVTupleType@@PAV1@11EP6IX11@Z1@Z dead=0; frame align on; reg t338 eax
Tuple *PtInlAssertExpr(Tuple *left, Tuple *right, unsigned char condition, tagBLOCK *)
{
    if (condition == 1) {
        if (left->sym->Kind() == 5 || left->sym->Kind() == 3 || left->sym->Kind() == 4 || left->sym->Kind() == 6)
            return Tuple::MakeUnary(0x510, left->type, left, right, 0, 0);
    }
    Tuple *head = Tuple::MakeBlock();
    Tuple *end = Tuple::MakeExcept(0x58e, left->type);
    head->next = end;
    end->prev = head;
    Tuple *compare = Tuple::MakeTmpCompare(0x53d, left->type, left, right, Tuple::InsertBefore, end);
    Tuple *result = Tuple::MakeTmpQuestion(0x53e, g_103ea4a0, compare->dst, Tuple::MakeIntConst(g_103ea4a0, 1),
                                           Tuple::MakeIntConst(g_103ea4a0, 0), condition, Tuple::InsertAfter, compare);
    Tuple::AppendSrc(result->next, result->dst);
    Tuple *assertion = Tuple::MakeExcept(0x58d, g_103ea4a0);
    assertion->list = head;
    return assertion;
}
