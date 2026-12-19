// Builds the arc index array for a function and weights its flow graph.
struct tagARC {
    tagARC *next;      // 0x00
    char pad_04[0x20];
    int id;            // 0x24
};

struct tagBLOCK {
    tagBLOCK *next;    // 0x00
    char pad_04[0x08];
    tagARC *arcs;      // 0x0c
};

struct tagBLOCKLIST {
    tagBLOCK *head;    // 0x00
};

struct tagFUNC {
    char pad_00[0x08];
    tagBLOCKLIST *blocks; // 0x08
};

int __fastcall FgNumberArcs(tagFUNC *func);
void *__fastcall getmem(int pool, int size);
void __fastcall freemem(int pool, void *p);
void __fastcall FgWeightGraph(tagFUNC *func, tagARC **arcs, int flag);

// @ 0x10181290 open 88% frame: whole body; original reserves a dead push ecx/pop ecx frame slot and passes arcs in edi under LTCG instead of edx
void __fastcall FgWeightFlowGraph(tagFUNC *func)
{
    int count = FgNumberArcs(func);
    tagARC **arcs = (tagARC **)getmem(6, count * 4);
    for (tagBLOCK *b = func->blocks->head; b; b = b->next) {
        for (tagARC *a = b->arcs; a; a = a->next)
            arcs[a->id] = a;
    }
    FgWeightGraph(func, arcs, 0);
    freemem(6, arcs);
}
