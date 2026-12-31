#include "tuple.h"
#include "accessors.h"
CHECKED_READ(field_2c)
CHECKED_READ(info)
CHECKED_READ(sym)
// Whether the arm of a conditional expression on top of the reader stack is the null a no-return call leaves, and drops it if so.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagTUPSTACK {
    tagTUPSTACK *next;
    Tuple *head;
    Tuple *tail;
    int field_c;
    Tuple *list;
    tagTUPSTACK *prelist;
    tagTUPSTACK *postlist;
};
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
static __forceinline int Bit(unsigned flags, int at)
{
    int found = flags >> at & 1;
    if (found)
        found = 1;
    return found;
}
class BottomUpInformation { public: bool get_ipIsNoReturn(); };
struct tagFUNCINFO { char field_0[0x50]; BottomUpInformation bui; };
extern TupleType g_103ea4b8;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline bool IsNegative(signed char value)
{
    _ReadWriteBarrier();
    return value < 0;
}
static __forceinline tagSYMBOL *SymbolOf(Tuple *leaf)
{
    _ReadWriteBarrier();
    return (tagSYMBOL *)leaf->sym;
}
// @ 0x10113870 forced 0,4,5,6,7,9,23,24,1,2,10,8,14,15,16,17,18,19,20~/21,22,3,11,12,13
int RdrQOpArmShouldBeNull(tagTUPSTACK *s)
{
    Tuple *t = s->tail;
    if (t->flags & 1) {
        int isVoid = TupleType::EquivType(t->type, g_103ea4b8);
        if (isVoid || t->opcode == 0x58d)
            return 1;
    }
    if (t->kind != 7 || (Read_field_2c(t) | t->field_28))
        return 0;
    Tuple *call = t->prev;
    int elsewhere;
    if (call && call->kind == 0xe)
        elsewhere = 0;
    else {
        if (!s->prelist)
            return 0;
        tagTUPSTACK *p = s->prelist->next;
        if (!p)
            return 0;
        call = p->tail;
        if (!call || call->kind != 0xe)
            return 0;
        elsewhere = 1;
    }
    Tuple *target = call->src;
    if (target->kind != 4)
        return 0;
    tagSYMBOL *sym = (tagSYMBOL *)target->sym;
    if (!(sym->flags & 0x80) && !(sym->storage == 4 && Bit(sym->bits, 15) && Read_info(SymbolOf(target))->bui.get_ipIsNoReturn())
        && !IsNegative(call->field_40))
        return 0;
    if (elsewhere)
        call = s->tail->prev;
    Tuple::Free(s->tail);
    s->tail = call;
    call->next = 0;
    return 1;
}
