// Whether the loop's induction variable may wrap around before the loop ends.
#include "tuple.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagBLOCK;
struct tagLOOP;
struct tagSYMLINK { char field_0[0x10]; int field_10; };
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    unsigned char bits9;
    unsigned char bitsA;
    unsigned char field_b;
    tagSYMLINK *owner;
    char field_10[8];
    Tuple *def;
    char field_1c[4];
    int number;
    char field_24[0x16];
    unsigned short flags;
    char field_3c[8];
    unsigned char bits44;
};
struct tagTUPLIST { Tuple *instr; char field_4[0x10]; tagTUPLIST *next; };
struct LURINFO {
    char field_0[0x10];
    int peeled;
    int unrolled;
    char field_18[0x20];
    Tuple *first;
    int field_3c;
    Tuple *limit;
    Tuple *step;
    Tuple *induction;
    Tuple *increment;
    char field_50[0xc];
    tagTUPLIST *modified;
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first;
    Tuple *last;
    char field_24[0x88];
    tagLOOP *loop;
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *inner;
    tagLOOP *outer;
    char field_c[8];
    tagBLOCK *head;
    tagBLOCK *tail;
    char field_1c[0x24];
    LURINFO *lur;
    tagTUPLIST *ivs;
    char field_48[4];
    int flags;
};

struct tagREF { int field_0; tagREF *next; int field_8; int field_c; Tuple *instr; };
bool LurIVMayOverflow(tagLOOP *, unsigned char, Tuple *, Tuple *, Tuple *);
int LurLinearTest(tagLOOP *, Tuple *, __int64 *);
// @ 0x1004a470 forced 0,1,11,2,3,4,5,6,7,8,10,9; frame align pad; reg _overflows$1 bh; prio _condition$1 first; reg t240 eax
bool LurIVMayOverflow(tagLOOP *loop, Tuple *iv)
{
    if ((iv->type.bits & 0x1f000) == 0x1000)
        return false;
    bool overflows = true;
    Tuple *branch = Tuple::FindPrev(loop->tail->last, 0x11);
    tagREF *ref = (tagREF *)branch->field_3c;
    if (ref && !ref->next) {
        unsigned char condition = branch->condition & 0x1f;
        if (!loop->lur) {
            __int64 step;
            LurLinearTest(loop, ref->instr, &step);
        }
        if (loop->lur && (!Tuple::CmpLeafs(iv, loop->lur->induction) || !Tuple::CmpLeafs(iv, loop->lur->increment->dst)))
            overflows = LurIVMayOverflow(loop, condition, loop->lur->first, loop->lur->limit, loop->lur->step);
    }
    return overflows;
}
