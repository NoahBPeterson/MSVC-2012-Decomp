// Functions still open; notes record what differs.
// The structures are declared here with the names pogolayoutaffinity.cpp uses (the shared header names the fields
// of a component by offset only).
struct tagPOGOCOMP;

// A weighted edge between two components.
struct tagCOMPARC {
    tagPOGOCOMP *component[2];      // 0x00
    __int64 weight;                 // 0x08
    tagCOMPARC *next[2];            // 0x10
    tagCOMPARC *prev[2];            // 0x18
};

// A group of functions that are laid out together, or one function of such a group.
struct tagPOGOCOMP {
    tagPOGOCOMP *members;           // 0x00
    int position;                   // 0x04
    int size;                       // 0x08
    tagCOMPARC *arcs;               // 0x0c
    tagPOGOCOMP *next;              // 0x10
    tagPOGOCOMP *group;             // 0x14
    unsigned short isMember : 1;    // 0x18
    unsigned short isGroup : 1;
    unsigned short field_18_2 : 14;
};

// @ 0x10212280 open other: large component-merge routine; several nested arc walks with register-pressure differences
tagPOGOCOMP *__fastcall PogoLayoutCombineComponents(tagPOGOCOMP **a, tagPOGOCOMP *b, tagPOGOCOMP *c)
{
    return *a;
}

struct tagCALLGRAPHNODE;

class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    T value;
};

extern AccessControlled<unsigned long, ValidateNoWorkerWrite> PogoPrepNodeCount;
extern tagCALLGRAPHNODE **g_103fa260;   // the nodes, PogoPrepNodeCount of them

tagPOGOCOMP *__fastcall PogoLayoutGetComponent(tagCALLGRAPHNODE *node);
tagPOGOCOMP *__fastcall PogoLayoutInsertComponent(tagPOGOCOMP *comp, tagPOGOCOMP *at, tagPOGOCOMP *head, int after);

// The weight of a component's heaviest arc: its arcs are kept heaviest first.
#define COMP_WEIGHT(c) ((c)->arcs ? (c)->arcs->weight : 0)

// Builds the list of the components of all nodes, heaviest first, and counts those that have an arc.
// @ 0x102128a0 forced speed off; shrinkwrap off; counts entry=0 bi@33.0=0:0:0 bi@45.0=0:0:0 fill; reg _head$1 edx; reg t215 eax; reg t218 eax
tagPOGOCOMP *__fastcall PogoLayoutInsertComponents(unsigned long *count)
{
    unsigned long n = PogoPrepNodeCount.value;
    if (!n)
        return 0;
    tagPOGOCOMP *at = PogoLayoutGetComponent(g_103fa260[0]);
    tagPOGOCOMP *head = at;
    __int64 w = COMP_WEIGHT(at);
    *count = 1;
    for (unsigned long i = 1; i < n; i++) {
        tagPOGOCOMP *comp = PogoLayoutGetComponent(g_103fa260[i]);
        __int64 cw = COMP_WEIGHT(comp);
        if (cw)
            ++*count;
        // From the last component placed, walk to the place of the new one.
        if (cw > w) {
            while ((at = at->group) != 0) {
                w = at->arcs->weight;
                if (cw <= w)
                    break;
            }
        } else if (cw < w) {
            while (at->next) {
                at = at->next;
                w = COMP_WEIGHT(at);
                if (cw >= w)
                    break;
            }
        }
        head = PogoLayoutInsertComponent(comp, at, head, cw < w);
        at = comp;
        w = cw;
    }
    return head;
}

enum PPAFF { PPAFF_NONE = 0, PPAFF_ONE = 1, PPAFF_TWO = 2 };

// For every arc from a member of a to a member of b, adds the arc's weight divided by the distance of the two
// members under each of four ways of joining a and b (the first two exchange places when the last argument is set).
// @ 0x10212500 forced speed off; counts entry=0 fill; swap 9
void __fastcall PogoLayoutComputeAffinity(tagPOGOCOMP *a, tagPOGOCOMP *b, __int64 * const out, int swapped)
{
    tagPOGOCOMP *m = a->members;
    do {
        tagCOMPARC *next;
        for (tagCOMPARC *arc = m->arcs; arc; arc = next) {
            tagPOGOCOMP *o = arc->component[0];
            if (o == m) {
                o = arc->component[1];
                next = arc->next[0];
            } else {
                next = arc->next[1];
            }
            if (o->isGroup || o->group != b)
                continue;
            out[2] += arc->weight / (o->position + m->position - 1);
            out[3] += arc->weight / (a->size - m->position + b->size - o->position + 1);
            out[!swapped] += arc->weight / (b->size - o->position + m->position);
            out[swapped != 0] += arc->weight / (a->size + (o->position - m->position));
        }
    } while ((m = m->next) != 0);
}

struct tagPOGODATASET;
