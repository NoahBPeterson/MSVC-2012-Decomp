// build: ltcg /Zc:wchar_t-
// Pogo live-data marking and thread layout.
extern "C" unsigned char _interlockedbittestandset(long volatile *, long);
#pragma intrinsic(_interlockedbittestandset)

class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> PogoDataLayout;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

#pragma pack(push, 1)
// A function's node in the call graph.
struct tagCALLGRAPHNODE {
    char pad_0[0x18];
    tagCALLGRAPHNODE *layoutNext;   // +0x18: the next function in the layout
    char pad_1c[0x9e - 0x1c];
    __int64 *counts;                // +0x9e: the entry count
    char pad_a2[0xfc - 0xa2];
    unsigned flags;                 // +0xfc
};

struct tagSYMBOL {
    char field_0[0x34];
    unsigned char storage;          // +0x34
    char field_35;
    unsigned char field_36;         // +0x36, bit 1
    void *initializer;              // +0x37
    char field_3b[7];
    long pogoLive;                  // +0x42, bit 0: marked live by PGO
    char field_46[0x58 - 0x46];
    tagCALLGRAPHNODE *cg;           // +0x58
    unsigned char field_5c;         // +0x5c, bit 1
    char field_5d[0xae - 0x5d];
    unsigned field_ae_0 : 5;
    unsigned linkage : 2;           // +0xae, bits 5-6
    unsigned field_ae_7 : 1;        // +0xae, bit 7
};
#pragma pack(pop)

// The symbol behind a memory operand.
struct tagSYMLINK {
    int field_0;
    tagSYMBOL *symbol;              // +4
    unsigned char sclass;           // +8
};

struct tagSYM {
    char field_0[0xc];
    tagSYMLINK *link;               // +0xc
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // +4
    int opcode;                     // +8
    unsigned char kind;             // +0xc
    unsigned char flags;            // +0xd, bit 0: an instruction
    char field_e[0x24 - 0xe];
    tagSYM *sym;                    // +0x24
    char field_28[8];
    Tuple *src;                     // +0x30
    Tuple *dst;                     // +0x34
};

struct tagBLOCK {
    tagBLOCK *next;                 // +0
    char field_4[0x1c - 4];
    Tuple *first;                   // +0x1c
    Tuple *last;                    // +0x20
    char field_24[0xd0 - 0x24];
    __int64 count;                  // +0xd0
};

struct tagFLOWGRAPH {
    tagBLOCK *first;
};

struct tagFUNC {
    tagSYMBOL *symbol;              // +0
    int field_4;
    tagFLOWGRAPH *graph;            // +8
};

// The layout graph: one node for each function, the edges are calls.
struct tagLOGEDGE {
    tagLOGEDGE *next;               // +0: the next edge of the same node
};

struct tagLOGNODE {
    tagLOGNODE *next;               // +0
    int field_4;
    int field_8;
    tagLOGEDGE *edges;              // +0xc
    char field_10[0x1c - 0x10];
    tagSYMBOL *sym;                 // +0x1c
    tagLOGNODE *field_20;           // +0x20: the next node of the segment
    tagLOGNODE *component;          // +0x24
    tagLOGNODE *field_28;           // +0x28: the last node of the segment
    int field_2c;
    __int64 weight;                 // +0x30
};

struct tagLOGGRAPH {
    tagLOGNODE *nodes;              // +0
    char field_4[0x28 - 4];
    unsigned edge_count;            // +0x28
    char field_2c[0x34 - 0x2c];
    tagLOGNODE *first;              // +0x34: the first node of the layout
    unsigned node_count;            // +0x38
};

extern AccessControlled<tagLOGGRAPH *, ValidateNoWorkerWrite> LogGraph;
// volatile: the original reads the graph pointer again at each use.
#define LOG_GRAPH (*(tagLOGGRAPH *volatile *)&LogGraph.value)
extern AccessControlled<int, ValidateNoWorkerWrite> LayoutPageSize;
__declspec(noreturn) void assert(const unsigned short *, int);
extern "C" __declspec(dllimport) void __cdecl qsort(void *, unsigned, unsigned, int (__cdecl *)(const void *, const void *));
int __cdecl LayoutEdgeCompare(const void *, const void *);
int __cdecl LayoutNodeCompare(const void *, const void *);
void LayoutFormSegments(tagLOGEDGE **const edges, int n, int maxDistance, __int64 minWeight);

// In this file so that the link knows it leaves ecx alone (src/p2symtab-accessors/symtab.cpp).
__declspec(noinline) bool SSMarkIsPogoLive(tagSYMBOL *sym)
{
    return !_interlockedbittestandset(&sym->pogoLive, 0);
}

void LayoutSetLiveInitData(tagSYMBOL *sym);
char *getmem(unsigned pool, unsigned size);

// @ 0x10213160 forced 0,1,2,3,4,5,6,7,8,9,10,12,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,13,39,11,40; speed off; shrinkwrap off; counts entry=0 bi@29.0=0:0:0 bi@33.0=0:0:0 bi@53.0=0:0:0 fill
void LayoutSetPogoLiveData(tagFUNC *f)
{
    tagSYMBOL *sym = f->symbol;
    tagCALLGRAPHNODE *info = sym->cg;
    int live = 0;
    if (!PogoDataLayout.value)
        return;
    if (sym->field_ae_7)
        live = 1;
    else if (sym->linkage == 1 && (!NoCodeGenPass.value || *info->counts > 0))
        live = 1;
    else if ((info->flags & 0x80000) || !(info->flags & 0x2000))
        live = 1;

    for (tagBLOCK *b = f->graph->first; b; b = b->next) {
        for (Tuple *t = b->first->next; t != b->last; t = t->next) {
            if (!(t->flags & 1) || t->opcode == 0x577)
                continue;
            if (b->count > 0 || live) {
                int pass = 0;
                for (Tuple *o = t->src; o || (pass++ == 0 && (o = t->dst) != 0); o = o->next) {
                    if (o->kind == 2 || o->kind == 3) {
                        tagSYMLINK *link = o->sym->link;
                        tagSYMBOL *s = link->symbol;
                        if (s && s->storage == 1 && !(s->field_36 & 2)
                            && (link->sclass == 7 || link->sclass == 8 || link->sclass == 9)
                            && SSMarkIsPogoLive(s) && s->initializer)
                            LayoutSetLiveInitData(s);
                    }
                }
            }
        }
    }
}

// @ 0x102132a0 forced 0,1,2,3,4,5,6,7,8,9,10,11,14,15,16,17,18,19,20,21,22,23,24,25,26,12,13,27,29,30,31,32,33,34,35,28,36,37; conv ?LayoutFormSegments@@YIXQAPAUtagLOGEDGE@@HH_J@Z dead=3; order 11 7 < 9
int LayoutThreadLayoutNodes(tagCALLGRAPHNODE **out)
{
    tagLOGGRAPH *g = LOG_GRAPH;
    unsigned i = 0;
    if (!g || g->node_count == 0 || g->node_count == 1) {
        *out = 0;
        return 0;
    }
    if (g->edge_count) {
        tagLOGEDGE **edges = (tagLOGEDGE **)getmem(8, g->edge_count * sizeof(tagLOGEDGE *));
        for (tagLOGNODE *n = g->nodes; n; n = n->next)
            for (tagLOGEDGE *e = n->edges; e; e = e->next) {
                edges[i++] = e;
                if (i > g->edge_count)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\layout.c", 0x130);
            }
        qsort(edges, g->edge_count, sizeof(tagLOGEDGE *), LayoutEdgeCompare);
        LayoutFormSegments(edges, g->edge_count, LayoutPageSize.value, 1);
    }
    if (g->node_count > 1) {
        tagLOGNODE **nodes = (tagLOGNODE **)getmem(8, g->node_count * sizeof(tagLOGNODE *));
        i = 0;
        for (tagLOGNODE *n = g->nodes; n; n = n->next) {
            if (n == n->component) {
                nodes[i++] = n;
                for (tagLOGNODE *m = n->field_20; m; m = m->field_20)
                    n->weight += m->weight;
            }
        }
        qsort(nodes, g->node_count, sizeof(tagLOGNODE *), LayoutNodeCompare);
        tagLOGNODE *prev = nodes[0];
        LOG_GRAPH->first = prev;
        for (unsigned j = 1; j < g->node_count; j++) {
            tagLOGNODE *n = nodes[j];
            if (n->weight == 0)
                break;
            prev->field_28->field_20 = n;
            prev = n;
        }
    } else if (LOG_GRAPH->first == 0)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\layout.c", 0x166);

    tagLOGNODE *n = LOG_GRAPH->first;
    tagCALLGRAPHNODE *last = n->sym->cg;
    *out = last;
    int count = 1;
    while (n->field_20) {
        if ((n->sym->field_36 & 2) && (n->sym->field_5c & 2)) {
            n = n->field_20;
            count++;
            last->layoutNext = n->sym->cg;
            last = last->layoutNext;
        } else {
            n = n->field_20;
        }
    }
    return count;
}
