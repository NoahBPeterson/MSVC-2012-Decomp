// build: /O2
// Adding all control-flow arcs to a flow graph.
#include "tuple.h"

char *__fastcall getmem(unsigned pool, unsigned size);

struct tagBLOCK;
struct tagARC {
    tagARC *nextOut;               // 0x00
    tagARC *nextIn;                // 0x04
    tagBLOCK *source;              // 0x08
    tagBLOCK *destination;         // 0x0c
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    unsigned char field_20;
    char pad_21[3];
    int field_24;
};
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    tagBLOCK *prev;                // 0x04
    tagARC *incoming;              // 0x08
    tagARC *outgoing;              // 0x0c
    char field_10[12];
    Tuple *first;                  // 0x1c
    Tuple *last;                   // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;               // 0x00
    tagBLOCK *last;
    char field_8[8];
    unsigned pool;                 // 0x10
    int field_14;
    unsigned arcSize;              // 0x18
    int field_1c;
    tagARC *freeArcs;              // 0x20
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;           // 0x08
};
#pragma pack(push, 1)
struct LabelInfo {
    char pad_0[0x47];
    unsigned short flags;          // 0x47
};
#pragma pack(pop)
// One use of a label: the tuple that names it.
struct LabelRef {
    int field_0;
    LabelRef *next;                // 0x04
    int field_8;
    int field_c;
    Tuple *user;                   // 0x10
};

struct InliningState {
    char pad_0[0xdd28];
    int inlining;                  // 0xdd28
};
struct GraphState {
    char pad_0[0xdc4c];
    int checked;                   // 0xdc4c
};
extern __declspec(thread) InliningState tls_0;
extern __declspec(thread) GraphState tls_8;

static __forceinline unsigned IsSeparate(LabelInfo *label)
{
    unsigned bit = label->flags >> 1 & 1;
    __assume(bit <= 1);
    return bit;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline void Link(tagARC *arc, tagBLOCK *from, tagBLOCK *to)
{
    arc->nextOut = from->outgoing;
    arc->nextIn = to->incoming;
    arc->source = from;
    arc->destination = to;
    from->outgoing = arc;
    to->incoming = arc;
    arc->field_10 = 0;
    arc->field_20 = 0;
    arc->field_18 = 0;
    arc->field_1c = 0;
    arc->field_24 = -1;
}

// @ 0x101099a0 forced 0,1,38,2,3,4,5,6,7,8,35,9,10,11,12,13,14,15,16,32,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,37~,34~,40,36,33,39/41,42,43,44,45,46,47,48,49,50,51,52,53; counts entry=100000 fill L3#1=1/50 L6#1=60/40 L7#1=1/6 L9#1=95/5 L11#1=90/10 L15#1=1/0 L29#1=90/10 L38#1=40/60 L38#2=1/1 L38#3=1/1 L42#1=40/60 L46#1=90/10 L55#1=1/10 L66#1=85/15 L66#2=50/50 L66#3=99/1 L80#1=20/80 L80#2=20/80 L80#3=1/0 switch@L68=0:3000,2:80000,4:5000,9:5000; frame align pad; reg ref$1 edi; reg added$1 edx; reg arc$1 edx; reg in$1 ecx; prio from$1 last; prio __tls_index$1 last; prio __tls_array$1 last; prio t$1 first; reg t629 eax; reg t630 eax; reg t633 eax; reg t634 eax
void __fastcall FgAddAllArcs(tagFUNC *f)
{
    int falls = 0;                 // the block before runs into this one
    for (tagBLOCK *b = f->graph->first; b; b = b->next) {

        Tuple *first = b->first->next;
        if (first->kind == 0x1a) {
            for (LabelRef *ref = (LabelRef *)first->src; ref; ref = ref->next) {
                Tuple *user = ref->user;
                if (user->kind == 0x1d)
                    user = (Tuple *)user->region;       // an operand: its instruction
                if (user->flags & 2)
                    continue;
                GraphState *state = &tls_8;
                __assume(state != 0);
                if (state->checked) {
                    if (user->opcode == 0x548
                        || user->opcode == 0x54d
                        || user->next == 0
                        || KindOf(user->next) != 0x19)
                        continue;
                    if (user->opcode == 0x54e
                        && user->prev->opcode == 0x5a2)
                        continue;
                }
                // The branch ends its block, so the next tuple starts the following one.
                tagBLOCK *from = ((tagBLOCK *)user->next->field_28)->prev;
                tagFLOWGRAPH *graph = f->graph;
                tagARC *arc = graph->freeArcs;
                if (arc)
                    graph->freeArcs = arc->nextOut;
                else
                    arc = (tagARC *)getmem(graph->pool, graph->arcSize);
                Link(arc, from, b);
            }
            LabelInfo *label = (LabelInfo *)first->field_2c;
            if (falls
                && label
                && IsSeparate(label))
                falls = 0;
        }

        if (falls) {
            tagFLOWGRAPH *flow = f->graph;
            tagBLOCK *before = b->prev;
            tagARC *added = flow->freeArcs;
            if (added)
                flow->freeArcs = added->nextOut;
            else
                added = (tagARC *)getmem(flow->pool, flow->arcSize);
            Link(added, before, b);
        }

        // The arcs were added in front: turn the list round.
        tagARC *reversed = 0;
        for (tagARC *in = b->incoming; in;) {
            tagARC *next = in->nextIn;
            in->nextIn = reversed;
            reversed = in;
            in = next;
        }
        b->incoming = reversed;

        Tuple *t = b->last->prev;
        while ((t->kind == 0x16
                && t->opcode != 0x59f)
               || t->opcode == 0x16a)
            t = t->prev;
        switch (t->kind) {
        case 0xf:
            falls = tls_0.inlining;
            break;
        case 0x11:
            if (t->field_3c == 0
                && t->opcode != 0x54d
                && ((unsigned)t->opcode <= 0x5bb
                    || (unsigned)t->opcode >= 0x71d
                    || t->opcode == 0x627
                    || t->opcode == 0x63f
                    || t->opcode == 0x6ae
                    || t->opcode == 0x6af))
                falls = 0;
            else
                falls = 1;
            break;
        case 0x13:
        case 0x18:
            falls = 0;
            break;
        default:
            falls = 1;
        }
    }
}
