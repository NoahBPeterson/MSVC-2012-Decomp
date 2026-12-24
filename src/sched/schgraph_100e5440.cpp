// The core list scheduler: fill the graph, then repeatedly select a group of
// independent instructions, link them into the output list and age the units.
struct tagDAGNODE;

struct tagDAGEDGE {
    tagDAGEDGE *field_0;
    tagDAGEDGE *next;
    tagDAGNODE *node;
    tagDAGNODE *field_c;
    int field_10;
    unsigned short field_14;
};

struct Tuple {
    void *vtable;
    Tuple *next;
    int opcode;                 // 8
    unsigned char kind;         // c
    unsigned char flags;        // d
    unsigned char field_e;
    unsigned char condition;
    int type;                   // 10
    int field_14;
    Tuple *prev;                // 18
};

struct tagDAGNODE {
    int field_0;
    tagDAGNODE *field_4;        // 4, links the nodes of the graph
    tagDAGEDGE *successors;     // 8
    tagDAGEDGE *predecessors;   // c
    tagDAGNODE *field_10;       // 10
    unsigned short field_14;
    unsigned short field_16;
    int field_18;
    Tuple *atom;                // 1c
    int field_20;
    unsigned short count_a;     // 24, unsatisfied dependences
    unsigned short field_26;
    unsigned short count_b;     // 28
    unsigned short field_2a;
    int heuristic;              // 2c
    int priority;               // 30
    unsigned position;          // 34
    int field_38;
    unsigned char field_3c;     // 3c, time charged to the unit
    unsigned char field_3d;
    unsigned short func_unit;   // 3e
    unsigned char field_40;     // 40, scheduler flags
};

struct tagDAGGRAPH {
    tagDAGNODE *first;
    tagDAGNODE *last;
};

struct FuncUnit {
    short field_0;
    short field_2;
    int field_4;
    int avail;                  // 8: cycles until the unit is free
};

struct SchedTls {
    char field_0[0x848];
    char *targetInfo;           // 0x848 (tls_850)
    char field_84c[0x11414 - 0x84c];
    Tuple *scheduledTail;       // 0x11414 (tls_1141c)
    tagDAGNODE *readyHead;      // 0x11418 (tls_11420)
    tagDAGNODE *readyTail;      // 0x1141c (tls_11424)
    int readyCount;             // 0x11420 (tls_11428)
    tagDAGNODE *selected[4];    // 0x11424 (tls_1142c)
    tagDAGNODE *first;          // 0x11434 (tls_1143c)
    tagDAGNODE *last;           // 0x11438 (tls_11440)
    int issued;                 // 0x1143c (tls_11444)
    int field_11440;            // 0x11440 (tls_11448)
    int cycle;                  // 0x11444 (tls_1144c)
    int beforeRegalloc;         // 0x11448 (tls_11450)
    tagDAGNODE *lastIssued;     // 0x1144c (tls_11454)
    char field_11450[0x11bf8 - 0x11450];
    FuncUnit units[5];          // 0x11bf8 (tls_11c00; avail at tls_11c08)
    short issueWidth;           // 0x11c34
    short field_11c36;
    short unitCount;            // 0x11c38 (tls_11c40)
};

extern __declspec(thread) SchedTls tls_8;

void __fastcall SchmdResetFuncUnit();
void __fastcall SchAddToReadyList(tagDAGNODE *node);
int __fastcall SchSelectInstrs(unsigned);
int __fastcall SchmdDagThroughput(tagDAGNODE *node);

// The scheduler tests the head against null, then reloads it for the
// sentinel check. A separate TLS read keeps those operations distinct.
static __forceinline tagDAGNODE *ReadyHead()
{
    SchedTls *st = &tls_8;
    return st->readyHead;
}

// @ 0x100e5440 forced 0,1,5,6,7,2,20,21,3,8,9,10,18,19,11,12,13,14,22,25,26,16,17~,27,28,29,30,31,4,15/23,24; counts entry=100000 fill L23#1=999/1; speed off; reg _n ebx
void __fastcall SchSchedGraph(tagDAGGRAPH *g)
{
    tls_8.issued = 0;
    tls_8.field_11440 = 0;
    tls_8.first = g->first;
    tls_8.last = g->last;
    tls_8.lastIssued = 0;
    SchmdResetFuncUnit();
    tls_8.readyTail = 0;
    tls_8.readyHead = 0;
    tls_8.readyCount = 0;
    tls_8.first->field_40 |= 0x10;

    // Nodes that only depend on the graph's artificial start node are ready.
    for (tagDAGEDGE *e = tls_8.first->predecessors; e; e = e->field_0) {
        --e->field_c->count_a;
        if (e->field_c->count_a == e->field_c->count_b)
            SchAddToReadyList(e->field_c);
    }

    tls_8.cycle = 0;
    while (tls_8.readyHead && ReadyHead() != tls_8.last) {
        int n = SchSelectInstrs(tls_8.cycle);
        if (n > 1 && n < 4) {
            for (int i = 0; i < n; ++i) {
                SchedTls *st = &tls_8;
                __assume(st != 0);
                st->selected[i]->atom->flags &= ~4;
            }
        }
        for (int i = 0; i < n; ++i) {
            SchedTls *st = &tls_8;
            tagDAGNODE *node = st->selected[i];
            Tuple *atom = node->atom;
            st->scheduledTail->next = atom;
            atom->prev = st->scheduledTail;
            tls_8.scheduledTail = atom;
            ++tls_8.issued;

            if ((unsigned)node->atom->opcode < 0x4f5 && (unsigned)node->atom->opcode > 0) {
                int unit = node->func_unit;
                if (st->targetInfo[0x398] & 0x40) {
                    int tp = SchmdDagThroughput(node);
                    if (tp > st->units[unit].avail)
                        st->units[unit].avail = tp;
                } else {
                    if (st->units[unit].avail < 0)
                        st->units[unit].avail = 0;
                    st->units[unit].avail += node->field_3c;
                }
            }
        }
        ++tls_8.cycle;
        for (int u = 0; u < tls_8.unitCount; ++u) {
            SchedTls *st = &tls_8;
            --st->units[u].avail;
        }
    }
}
