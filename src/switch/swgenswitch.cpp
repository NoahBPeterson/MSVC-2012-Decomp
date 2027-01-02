// Generates the code of a switch and restores the no-default flag.
#include "probeinfo.h"
#include "tuple.h"
#include "context.h"
struct tagPROBEINFO;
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
        probe->value.defaultCount += node->field_38;
        if (Read_mode(&((tagPOGOMODE &)tlsContext.profileMode)) == 2 && node->field_28) {
            node->field_28 = 0;
            flag = 1;
        }
        made = SwChooseMethod(node->next, node->label, count, t->dst, t, probe, probe->value.defaultCount, *probe->value.totals, flag);
    } else
        made = SwChooseMethod(node->next, node->label, count, t->dst, t, 0, 0, 0, flag);
    tlsContext.noDefault = saved;
    return made;
}
