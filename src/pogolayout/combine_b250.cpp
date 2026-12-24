// build: ltcg /Ob1
// Joining two components of the layout graph into one.
struct tagPOGOCOMP;

// A weighted edge between two components.
struct tagCOMPARC {
    tagPOGOCOMP *component[2];                                  // 0x00
    __int64 weight;                                             // 0x08
    tagCOMPARC *next[2];                                        // 0x10
    tagCOMPARC *prev[2];                                        // 0x18
};

// A group of functions that are laid out together, or one function of such a group.
struct tagPOGOCOMP {
    tagPOGOCOMP *members;                                       // 0x00
    union { tagPOGOCOMP *last; int position; };                 // 0x04
    int size;                                                   // 0x08
    tagCOMPARC *arcs;                                           // 0x0c
    tagPOGOCOMP *next;                                          // 0x10
    tagPOGOCOMP *group;                                         // 0x14
    unsigned short isMember : 1;                                // 0x18
    unsigned short isGroup : 1;
    unsigned short field_18_2 : 14;
};

// How to join two groups.
enum PPAFF { PPAFF_APPEND, PPAFF_PREPEND, PPAFF_REVERSE_FIRST, PPAFF_REVERSE_SECOND };
enum CARC_ENUM { CARC_FIRST, CARC_SECOND };

char *getmem(unsigned pool, unsigned size);
void PogoLayoutAddComponentArc(tagPOGOCOMP *comp, tagPOGOCOMP *other, __int64 amount);
PPAFF PogoLayoutAffinity(tagPOGOCOMP *a, tagPOGOCOMP *b);
tagPOGOCOMP *PogoLayoutResortComp(tagPOGOCOMP *comp, tagPOGOCOMP *tail);
void PogoLayoutFreeArc(tagCOMPARC *arc);

// The link sees that these two keep the arc in ecx. They are marked in graph.cpp.
void PogoLayoutUnlinkArcFromComp(tagCOMPARC *arc, CARC_ENUM which)
{
    tagPOGOCOMP *first = arc->component[0], *second = arc->component[1];
    tagCOMPARC *next = arc->next[which], *prev = arc->prev[which];
    arc->next[which] = arc->prev[which] = 0;
    if (prev) {
        if (prev->component[0] == first || prev->component[0] == second)
            prev->next[0] = next;
        else
            prev->next[1] = next;
    } else {
        arc->component[which]->arcs = next;
    }
    if (next) {
        if (next->component[0] == first || next->component[0] == second)
            next->prev[0] = prev;
        else
            next->prev[1] = prev;
    }
}

void PogoLayoutUnlinkArc(tagCOMPARC *arc)
{
    PogoLayoutUnlinkArcFromComp(arc, CARC_FIRST);
    PogoLayoutUnlinkArcFromComp(arc, CARC_SECOND);
}

// Turns the order of a group's members round.
static __forceinline void ReverseMembers(tagPOGOCOMP *group)
{
    int position = group->size;
    tagPOGOCOMP *member = group->members;
    tagPOGOCOMP *before = 0;
    do {
        tagPOGOCOMP *next = member->next;
        member->position = position--;
        member->next = before;
        before = member;
        member = next;
    } while (member);
    tagPOGOCOMP *first = group->members;
    group->members = group->last;
    group->last = first;
}

// Joins the components a and b, whose common arc is the heaviest one of a: into a new group when neither is one yet.
// The arcs inside the result go, and those of b become the result's.
// @ 0x10212280 forced frame align pad; reg _group$1 ecx; prio _end$1 first; reg _end$1 ecx
tagPOGOCOMP *PogoLayoutCombineComponents(tagPOGOCOMP **tail, tagPOGOCOMP *a, tagPOGOCOMP *b)
{
    tagPOGOCOMP *group;
    tagCOMPARC *heaviest = a->arcs;
    PogoLayoutUnlinkArc(heaviest);
    PogoLayoutFreeArc(heaviest);
    if (!a->isGroup && !b->isGroup) {
        group = (tagPOGOCOMP *)getmem(8, sizeof(tagPOGOCOMP));
        group->members = a;
        group->last = b;
        group->isGroup = 1;
        a->next = b;
        a->group = group;
        b->group = group;
        a->isMember = 1;
        b->isMember = 1;
        a->position = 1;
        b->position = 2;
        group->size = 2;
        for (tagCOMPARC *arc = a->arcs; arc;) {
            if (arc->component[0] == a) {
                PogoLayoutAddComponentArc(group, arc->component[1], arc->weight);
                arc = arc->next[0];
            } else {
                PogoLayoutAddComponentArc(group, arc->component[0], arc->weight);
                arc = arc->next[1];
            }
        }
    } else {
        if (!a->isGroup) {
            tagPOGOCOMP *t = b;
            b = a;
            a = t;
        }
        PPAFF how = PogoLayoutAffinity(a, b);
        if (!b->isGroup) {
            if (how != PPAFF_APPEND) {
                tagPOGOCOMP *member = a->members;
                b->next = member;
                a->size++;
                a->members = b;
                int position = 2;
                do {
                    member->position = position++;
                    member = member->next;
                } while (member);
            } else {
                a->last->next = b;
                a->size++;
                a->last = b;
                b->position = a->size;
            }
            b->isMember = 1;
            b->group = a;
        } else {
            switch (how) {
            case PPAFF_REVERSE_SECOND:
                ReverseMembers(b);
                break;
            case PPAFF_REVERSE_FIRST:
                ReverseMembers(a);
                break;
            case PPAFF_PREPEND: {
                tagPOGOCOMP *t = b;
                b = a;
                a = t;
                break;
            }
            }
            a->last->next = b->members;
            a->last = b->last;
            int position = a->size;
            tagPOGOCOMP *member = b->members;
            do {
                member->position = ++position;
                member->group = a;
                member = member->next;
            } while (member);
            a->size = position;
        }
        group = a;
    }

    tagCOMPARC *inner, *nextInner;
    for (inner = nextInner = a->arcs; nextInner; inner = nextInner) {
        tagPOGOCOMP *other = inner->component[1];
        if (other == a) {
            nextInner = inner->next[1];
            other = inner->component[0];
        } else {
            nextInner = inner->next[0];
        }
        if (other == a || other == b || (other->isMember && other->group == group)) {
            PogoLayoutUnlinkArc(inner);
            PogoLayoutFreeArc(inner);
        }
    }
    tagCOMPARC *old, *nextOld;
    for (old = nextOld = b->arcs; nextOld; old = nextOld) {
        tagPOGOCOMP *end = old->component[1];
        if (end == b) {
            nextOld = old->next[1];
            end = old->component[0];
        } else {
            nextOld = old->next[0];
        }
        if (end == a || end == b || (end->isMember && end->group == group)) {
            PogoLayoutUnlinkArc(old);
            PogoLayoutFreeArc(old);
        }
    }
    tagCOMPARC *moved, *nextMoved;
    for (moved = nextMoved = b->arcs; nextMoved; moved = nextMoved) {
        tagPOGOCOMP *other = moved->component[1];
        if (other == b) {
            nextMoved = moved->next[1];
            other = moved->component[0];
        } else {
            nextMoved = moved->next[0];
        }
        if (other->isMember)
            other = other->group;
        __int64 weight = moved->weight;
        if (b->isGroup) {
            PogoLayoutUnlinkArc(moved);
            PogoLayoutFreeArc(moved);
        }
        PogoLayoutAddComponentArc(group, other, weight);
        *tail = PogoLayoutResortComp(other, *tail);
    }
    return group;
}
