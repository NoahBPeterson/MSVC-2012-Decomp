// build: /O2
// @ 0x100b2c30 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,36,37,38,39,28,29,27,30,31,32,33,34,35/40,41,42,43,44,45; counts entry=100000 fill L8#1=2/100 L12#1=30/70 L20#1=90/10 L23#1=1/0 L23#2=1/1 L36#1=1/9 L36#2=1/100 L36#3=100/1 L43#1=1/0 L43#2=1/1 L47#1=10/90 L47#2=10/90 L47#3=90/10 L49#1=30/70 L49#2=30/70 L50#1=60/40 L70#1=10/90 L70#2=10/90 L70#3=1/0 L70#4=1/1 L70#5=10/90 L70#6=10/90 L73#1=80/20 L74#1=60/40 v@2=2:3,4:3,6:3,8:3,10:3,11:900,12:3; frame align pad; prio cant$1 first; reg cant$1 ebx; codemotion L23#1 off; reg s481 edx; reg t419 ecx; reg t420 ecx; prio t425 2; reg t425 edx; reg s485 ecx
#include "tuple.h"

#pragma pack(push, 1)
struct LabelInfo {
    char pad_0[0x35];
    signed char kind;              // 0x35: 'Z' is a user label
    char pad_36[0x11];
    unsigned short flags;         // 0x47
};
#pragma pack(pop)
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    char field_4[0x18];
    Tuple *first;                  // 0x1c
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;           // 0x08
};

struct LabelState {
    char pad_0[0xdca8];
    int field_dca8;
    char pad_dcac[0x1073c - 0xdcac];
    int profile;                   // 0x1073c
};
extern __declspec(thread) LabelState tls_0;
int __fastcall FgCantCoalesceLabel(Tuple *l);
void __fastcall FgCoalesceLabelGroup(Tuple *first, Tuple *last, Tuple *keep);

static __forceinline LabelInfo *Label(Tuple *t) { return (LabelInfo *)t->field_2c; }
static __forceinline int IsPinned(LabelInfo *label)
{
    int pinned = label->flags & 1;
    __assume(label != 0);
    return pinned;
}

static __forceinline signed char KindOf(LabelInfo *label)
{
    signed char kind = label->kind;
    __assume(label != 0);
    return kind;
}

// Merge runs of adjacent labels into the one worth keeping (user labels first); a second label that must stay
// closes the group before it.
void __fastcall FgCoalesceLabels(tagFUNC *f)
{
    int inRun = 0;
    int pinned;                    // the run holds a label that must stay
    Tuple *first;
    Tuple *keep;                   // the label the run is merged into
    Tuple *last;                   // last label of the run after the first
    Tuple *next;
    for (Tuple *t = f->graph->first->first; t; t = next) {
        next = t->next;
        switch (t->kind) {
        case 0x1a:
            if (!inRun) {
                inRun = 1;
                keep = t;
                first = t;
                last = 0;
                // FgCantCoalesceLabel, inlined here by the profile, and the test for a user label.
                LabelInfo *label = Label(t);
                int special;
                if (IsPinned(label))
                    special = 1;
                else if (tls_0.profile
                         && t->field_38)
                    special = 1;
                else {
                    switch (KindOf(label)) {
                    case 0: case 5: case 6: case 7: case 0xc: case 'Z':
                        special = tls_0.field_dca8;
                        break;
                    default:
                        special = 0;
                    }
                }
                if (special
                    || KindOf(label) == 'Z'
                    || KindOf(label) == 0)
                    pinned = 1;
                else
                    pinned = 0;
            } else {
                int cant = FgCantCoalesceLabel(t);
                if (IsPinned(Label(t))
                    && !IsPinned(Label(keep)))
                    keep = t;
                if (cant
                    || Label(t)->kind == 'Z'
                    || Label(t)->kind == 0) {
                    if (pinned
                        && cant) {
                        if (last)
                            FgCoalesceLabelGroup(first, last, keep);
                        keep = t;
                        first = t;
                        last = 0;
                    } else {
                        pinned = 1;
                        keep = t;
                        last = t;
                    }
                } else
                    last = t;
            }
            break;
        case 0x16:
            if (t->opcode != 0x597
                && t->opcode != 0x59f
                && !(tls_0.profile == 1
                     && t->opcode == 0x595)
                && t->opcode != 0x5b8
                && t->opcode != 0x5b9)
                break;
        default:
            if (inRun) {
                if (last)
                    FgCoalesceLabelGroup(first, last, keep);
                inRun = 0;
            }
        }
    }
}
