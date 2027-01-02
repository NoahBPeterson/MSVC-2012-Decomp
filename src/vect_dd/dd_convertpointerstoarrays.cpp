#include "block.h"
#include "accessors.h"
#include "tuple.h"
#include "symbol.h"
CHECKED_READ(kind)
// Turns the pointer references of a loop into array references when the pointer steps like an induction variable.
struct tagFUNC;
struct VectInfo;
struct Subscript;
struct Coefficient {
    Coefficient *next;
    Tuple *iv;
    Tuple *addend;
    int field_c;
    Tuple *factor;
    Tuple *symbol;
    unsigned char field_18;
    unsigned char field_19;
    unsigned char sign;
    unsigned char field_1b;
};
struct Subscript {
    Subscript *next;
    Coefficient *coefficients;
    int field_8;
    int field_c;
    char field_10[0x1c];
    int number;
};
struct VectInfo {
    char field_0[0x20];
    Tuple *iv;
    Tuple *head;
    int field_28;
    Tuple *tail;
    char field_30[9];
    unsigned char compare;
    char field_3a[0x2e];
    int converted;
    Tuple *result;
    char field_70[0x38];
    Coefficient *lower;
    Coefficient *upper;
};
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
static __forceinline bool IsKind(unsigned char kind, int wanted)
{
    return kind == wanted;
}
// Whether the leaf is a variable with a single definition.
static __forceinline bool HasDef(Tuple *leaf)
{
    return In(leaf->kind, 6) && leaf->sym->def;
}
// Whether the leaf is the induction variable of the loop its definition belongs to.
static __forceinline bool IsLoopIv(Tuple *leaf)
{
    return leaf->ud_link && leaf->ud_link->ud_link && IsKind(leaf->ud_link->ud_link->kind, 0x1f)
        && leaf->ud_link == ((VectInfo *)leaf->ud_link->ud_link->field_3c_ptr)->iv;
}
class DataDependence {
    static Tuple *DD_ConvertPointersToArrays(tagFUNC *, Tuple *);
    static bool DD_MarkSecondaryIVCode(tagBLOCK *, Tuple *);
    static void DD_PossiblyConvertPointerToArray(Tuple *, Tuple *, tagBLOCK *, Tuple *, tagBLOCK *);
};
template<class T> static __forceinline Tuple *Read_ud(T *p) { __assume(p != 0); return p->ud_link; }
template<class T> static __forceinline Tuple *Read_last(T *p) { __assume(p != 0); return p->last; }
template<class T> static __forceinline unsigned char Read_kind2(T *p) { __assume(p != 0); return p->kind; }
static __forceinline bool IsLoopKind(unsigned char kind)
{
    unsigned char copy = kind;
    __assume(copy <= 0x7f);
    return copy == 0x1f;
}
// @ 0x101646d0 forced 0,1,25,2,3,4,5,11,17,18,19,21,22,23,24,12,13,14,15,16,6,7,8,9,10/20
Tuple *DataDependence::DD_ConvertPointersToArrays(tagFUNC *, Tuple *loop)
{
    if (!((VectInfo *)loop->field_3c_ptr)->converted) {
        tagBLOCK *header = ((VectInfo *)loop->field_3c_ptr)->head->labelBlock->next;
        if (DD_MarkSecondaryIVCode(header, loop)) {
            tagBLOCK *end = ((VectInfo *)loop->field_3c_ptr)->tail->labelBlock;
            for (tagBLOCK *b = ((VectInfo *)loop->field_3c_ptr)->head->labelBlock; b != end;) {
                for (Tuple *s = b->first->next; s != b->last; s = s->next) {
                    if (s->opcode == 0x512 && Read_kind(s->src) == 6 && In(Read_kind(s->src->src), 6) && !HasDef(s->src->src))
                        DD_PossiblyConvertPointerToArray(s->src, s, b, loop, header);
                    if (s->opcode == 0x510 && Read_kind(s->dst) == 6 && In(Read_kind(s->dst->src), 6) && !HasDef(s->dst->src))
                        DD_PossiblyConvertPointerToArray(s->dst, s, b, loop, header);
                }
                if (IsLoopKind(Read_ud(b->last)->kind))
                    b = b->last->ud_link->next->labelBlock;
                else
                    b = b->next;
            }
        }
    }
    return ((VectInfo *)loop->field_3c_ptr)->result;
}
