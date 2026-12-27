// build: ltcg /Ob1
// Ends the function's last segment with a no-op when it would otherwise end on a label or inside a try region.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagREGION;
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
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    void set_region(tagREGION *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnaryNoDst(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static tagREGION *GetRegion(Tuple *);
};
struct tagREGION {
    int field_0;
    int kind;
};
struct tagFUNC {
    char field_0[0x2c];
    tagREGION *region;
};
// The real body (as in rgn/setregionblock_ltcg.cpp): it leaves ecx, the tuple, alone.
__declspec(noinline) void Tuple::set_region(tagREGION *region)
{
    block = (tagBLOCK *)(tlsContext.managed ? 0 : region);
}
extern TupleType g_103fa80c;
extern TupleType g_103fa814;
// @ 0x10105020 forced 0,1,4,7,2,3,8,9,11,12,13,14,20,5,6,15~,17~/10,16,18,19; frame align on
void MdmEnsureSegNotIllegalEnd(tagFUNC *func, Tuple *t, Tuple *last)
{
    Tuple *label = 0;
    for (; t; t = t->prev) {
        if ((t->flags & 1) && t->opcode != 0x54e && t->opcode != 0x54d)
            break;
        if (t->kind == 0x1a && !label)
            label = t;
    }
    if (t && t->kind == 0xe) {
        Tuple *nop = Tuple::MakeUnaryNoDst(0xfb, g_103fa814, Tuple::MakeIntConst(g_103fa80c, 3), Tuple::InsertAfter, t);
        nop->set_region((tagREGION *)t->block);
        nop->field_2c = t->field_2c;
        t = nop;
    }
    if (t) {
        tagREGION *region = Tuple::GetRegion(t);
        if (!region || region->kind != 3)
            return;
    } else if (!label)
        t = last->prev;
    if (label)
        t = label;
    Tuple *nop = Tuple::MakeUnaryNoDst(0xfb, g_103fa814, Tuple::MakeIntConst(g_103fa80c, 3), Tuple::InsertAfter, t);
    nop->set_region(func->region);
    nop->field_2c = -1;
}
