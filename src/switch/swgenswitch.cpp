// Generates the code of a switch and restores the no-default flag.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return bits & 0xfff; }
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
    Tuple *field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
};
struct casenode_st {
    casenode_st *next;
    casenode_st *prev;
    __int64 low;
    __int64 high;
    Tuple *label;
    int field_1c;
    __int64 field_20;
    __int64 field_28;
    __int64 field_30;
    __int64 field_38;
};
#include "accessors.h"
CHECKED_READ(mode)
struct tagPROBEINFO {
    char field_0[0x1c];
    __int64 *field_1c;
    char field_20[0x10];
    __int64 field_30;
};
struct tagPOGOMODE { int mode; };
int SwNoDefault(casenode_st *node);
long SwTidyCases(casenode_st *node, int merge);
Tuple *SwChooseMethod(casenode_st *node, Tuple *label, long count, Tuple *value, Tuple *t, tagPROBEINFO *probe, __int64 a, __int64 b, int flag);
// @ 0x101655d0 forced 0,5,6/1,2,3,4; frame align on
Tuple *SwGenSwitch(casenode_st *node, Tuple *t)
{
    int saved = tlsContext.noDefault;
    int flag = 0;
    tlsContext.noDefault = SwNoDefault(node);
    long count = SwTidyCases(node, 1);
    Tuple *made;
    if (((tagPOGOMODE &)tlsContext.profileMode).mode == 2) {
        tagPROBEINFO *probe = t->next->probe;
        probe->field_30 += node->field_38;
        if (Read_mode(&((tagPOGOMODE &)tlsContext.profileMode)) == 2 && node->field_28) {
            node->field_28 = 0;
            flag = 1;
        }
        made = SwChooseMethod(node->next, node->label, count, t->dst, t, probe, probe->field_30, *probe->field_1c, flag);
    } else
        made = SwChooseMethod(node->next, node->label, count, t->dst, t, 0, 0, 0, flag);
    tlsContext.noDefault = saved;
    return made;
}
