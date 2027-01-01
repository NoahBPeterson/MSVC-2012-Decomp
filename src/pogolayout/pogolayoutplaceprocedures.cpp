// Joins components, heaviest arc first, and numbers the functions in the resulting order.
#include "fesymbol.h"
struct tagPOGOCOMP;
struct tagPGOINFO;
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    tagPGOINFO *info;               // 0x9e
    char field_a2[0x1d];
    int order;                      // 0xbf
    char field_c3[0x3b];
    unsigned char flags;            // 0xfe
};
#pragma pack(pop)
// What the profile says about one function.
struct tagPGOINFO {
    __int64 weight;                 // 0x00
    char field_8[0x10];
    unsigned count;                 // 0x18
    char field_1c[0x1c];
    tagSYMBOL **callees;            // 0x38
    tagPOGOCOMP *component;         // 0x3c
    char field_40[0x28];
    int section;                    // 0x68
};
// A weighted edge between two components.
struct tagCOMPARC {
    tagPOGOCOMP *component[2];      // 0x00
    __int64 weight;                 // 0x08
    tagCOMPARC *next[2];            // 0x10
    tagCOMPARC *prev[2];            // 0x18
};
// A group of functions that are laid out together, or one function of such a group.
struct tagPOGOCOMP {
    union { tagPOGOCOMP *members; tagCALLGRAPHNODE *node; };    // 0x00
    union { tagPOGOCOMP *last; int position; };                 // 0x04
    int size;                       // 0x08
    tagCOMPARC *arcs;               // 0x0c
    tagPOGOCOMP *next;              // 0x10
    union { tagPOGOCOMP *prev; tagPOGOCOMP *group; };           // 0x14
    unsigned short isMember : 1;    // 0x18
    unsigned short isGroup : 1;
    unsigned short field_18_2 : 14;
};
tagPOGOCOMP *PogoLayoutInsertComponents(unsigned long *);
tagPOGOCOMP *PogoLayoutCombineComponents(tagPOGOCOMP **, tagPOGOCOMP *, tagPOGOCOMP *);
tagPOGOCOMP *PogoLayoutReinsert(tagPOGOCOMP *, tagPOGOCOMP *);
// @ 0x102129d0 forced frame align pad
void PogoLayoutPlaceProcedures()
{
    unsigned long count;
    tagPOGOCOMP *list = PogoLayoutInsertComponents(&count);
    if (!list)
        return;
    unsigned percent = 0;
    if (list->next) {
    unsigned done = 0;
    do {
        if (done / count != percent)
            percent = done / count;
        done += 100;
        tagCOMPARC *arc = list->arcs;
        if (!arc || !arc->weight)
            break;
        tagPOGOCOMP *next = list->next;
        list->next = 0;
        next->prev = 0;
        tagPOGOCOMP *other = arc->component[1];
        tagPOGOCOMP *rest = next;
        if (list == other)
            other = arc->component[0];
        if (other->isMember)
            other = other->group;
        if (other->prev)
            other->prev->next = other->next;
        else
            rest = next->next;
        if (other->next)
            other->next->prev = other->prev;
        other->next = 0;
        other->prev = 0;
        list = PogoLayoutCombineComponents(&rest, list, other);
        if (rest)
            list = PogoLayoutReinsert(list, rest);
        else
            break;
    } while (list->next);
    }
    int order = 0;
    if (!list->next && !list->isGroup) {
        list->node->order = 1;
        return;
    }
    for (; list; list = list->next) {
        if (list->isGroup) {
            for (tagPOGOCOMP *member = list->members; member; member = member->next)
                member->node->order = ++order;
        } else {
            tagCALLGRAPHNODE *node = list->node;
            if (!node->info->weight)
                node->order = 0;
            else
                node->order = ++order;
        }
    }
}
