// Do two question tuples store to the same place?
#include "vect.h"

extern __declspec(thread) unsigned char tls_f5d5;     // dependence graph available
bool __fastcall VECT_SameArrayBaseAndSubscripts(Subscript *a, Subscript *b);

// @ 0x101a91d0 layout
bool __fastcall MscQuestionMatchLhs(Tuple *a, Tuple *b)
{
    Tuple *da = a->dst;
    Tuple *db = b->dst;
    if (!Tuple::CmpLeafs(da, db))
        return true;
    if (!tls_f5d5)
        return false;
    // field_14 of a tuple is the vectoriser's subscript record
    if (da->kind == 6 && db->kind == 6 && a->field_14 && b->field_14 &&
        VECT_SameArrayBaseAndSubscripts((Subscript *)a->field_14, (Subscript *)b->field_14))
        return true;
    return false;
}
