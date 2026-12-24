// Pogo switch optimisation: deciding whether a case starts a run of consecutive values.
// A file of its own: the original calls PogoSwUnlinkCase, which switch.cpp defines and would inline.

// A case in a switch, as a node of a doubly linked list.
struct casenode_st {
    casenode_st *prev;
    casenode_st *next;
    __int64 value;                                  // 0x8: the case value
    int field_10;
    int field_14;
    int field_18;                                   // 0x18: cases of one group share it
    int field_1c;
    __int64 field_20;                               // 0x20
    __int64 count;                                  // 0x28: how often the case was taken
    __int64 field_30;                               // 0x30
    __int64 field_38;                               // 0x38
    int field_40;
    int field_44;
};

struct tagPROBEINFO {
    char field_0[0x20];
    int kind;                                       // 0x20
};

char *__fastcall getmem(unsigned int pool, unsigned int size);
void __fastcall PogoSwUnlinkCase(casenode_st *node);

// @ 0x1021c690 forced frame align pad
casenode_st *__fastcall PogoSwFrequentCase(casenode_st *node, tagPROBEINFO *info, int mode)
{
    if (mode == 0) {
        bool split = true;
        if (info->kind != 2) {
            // Count the neighbours on each side whose values continue the run.
            __int64 below = 1;
            for (casenode_st *p = node->next; p; p = p->next) {
                if (p->field_18 != node->field_18 || p->value != node->value - below)
                    break;
                ++below;
            }
            __int64 above = 1;
            for (casenode_st *p = node->prev; p; p = p->prev) {
                if (p->field_18 != node->field_18 || p->value != node->value + above)
                    break;
                ++above;
            }
            --below;
            --above;
            __int64 total;
            if (below == 0 || above == 0 || (total = below + above) < 3)
                split = false;
        }
        if (split) {
            casenode_st *copy = (casenode_st *)getmem(0, sizeof(casenode_st));
            *copy = *node;
            node->count = 0;
            return copy;
        }
    }
    PogoSwUnlinkCase(node);
    return node;
}
