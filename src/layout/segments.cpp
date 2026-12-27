// Forming segments from the sorted edge list.
#include "layout.h"

void LayoutCombineSegment(tagLOGNODE *a, tagLOGNODE *b);

// How far apart two nodes would be if the second one's segment were put behind the first one's.
static __forceinline int Distance(tagLOGNODE *front, tagLOGNODE *back, tagLOGNODE *from, tagLOGNODE *to)
{
    int frontPos = from->field_3c;
    tagLOGNODE *last = front->field_28;
    int backPos = to->field_3c;
    return last->field_3c - back->field_3c + last->field_38 - frontPos + backPos;
}

// The last parameter, the least weight an edge must have, is 1 in every call: the original has the number.
// @ 0x10212e70 forced 0,1,2,3,4,5,6,7,8,11,9,10,12,13,14,15,16,17; reg _i$1 edi; reg _edges$1 ebx; prio _front$1 last; prio _from$1 last; reg _b$1 ecx; reg _back$1 edx; reg _from$1 esi; reg t310 esi; reg t314 esi; reg t313 esi; reg t311 ecx; reg t312 ecx; reg ?g_103fa228@@3PAUtagLOGGRAPH@@A$1 eax; recalcload t313 off; recalcload t314 off; prio t313 last
void LayoutFormSegments(tagLOGEDGE **const edges, int n, int maxDistance, __int64)
{
    for (int i = 0; i < n; i++) {
        tagLOGEDGE *e = edges[i];
        if (!e)
            continue;
        if (e->weight < 1)
            return;
        tagLOGNODE *from = e->from;
        tagLOGNODE *to = e->to;
        tagLOGNODE *a = from->component;
        tagLOGNODE *b = to->component;
        if (a == b) {
            edges[i] = 0;
            continue;
        }
        tagLOGNODE *front;
        tagLOGNODE *back;
        if (Distance(a, b, from, to) >= maxDistance) {
            if (Distance(b, a, to, from) >= maxDistance)
                continue;
            front = to;
            back = a;
        } else {
            front = from;
            back = b;
        }
        LayoutCombineSegment(front->component, back);
        if (LogGraph.value->node_count == 1) {
            LogGraph.value->first_node = front->component;
            edges[i] = 0;
            return;
        }
    }
}
