// build: ltcg
// PogoInlinePruneCallSites: mark call sites that the profile database does not know about.
#include <string.h>

// pogocg.h declares the call graph readers as plain __fastcall functions; this pass calls the
// real imports, so the few types it needs are declared here instead.
struct PogoPrunePgd;
struct PogoPruneNode;
struct PogoPruneEdge;
struct PogoPruneSite;
struct PogoPruneSsr;

struct PogoPruneSite {
    PogoPruneSite *next;                    // +0
    char pad4[4];
    int count;                              // +8, -1 once pruned
    unsigned short id;                      // +0xc
};

struct PogoPruneEdge {
    PogoPruneEdge *next;                    // +0
    char pad4[0xc];
    PogoPruneSite *sites;                   // +0x10
};

#pragma pack(push, 1)
struct PogoPrunePgd {
    char pad0[0x18];
    unsigned count;                         // +0x18
    char pad1c[0x1c];
    PogoPruneSsr **callees;                 // +0x38, indexed by callee id - 1
};

struct PogoPruneNode {
    char pad0[0xc];
    PogoPruneEdge *edges;                   // +0xc
    char pad10[0x8e];
    PogoPrunePgd *pgd;                      // +0x9e
    char padA2[0x5a];
    unsigned flags;                         // +0xfc
};

struct PogoPruneSsr {
    char pad0[0x3b];
    unsigned flags_lo : 15;                 // +0x3b
    unsigned has_node : 1;                  // bit 15: function has a call graph node
    unsigned flags_hi : 16;
    char pad3f[0x19];
    PogoPruneNode *node;                    // +0x58
};
#pragma pack(pop)

// Records read out of the profile database call graph stream.
struct PogoPruneNodeRec {
    unsigned id;
};
struct PogoPruneCalleeRec {
    char pad0[4];
    unsigned id;                            // +4
};

extern "C" __declspec(dllimport) PogoPruneNodeRec *__stdcall PogoDbReadCallGraphNode(PogoPruneNodeRec *prev);
extern "C" __declspec(dllimport) PogoPruneCalleeRec *__stdcall PogoDbReadCallGraphCallee(PogoPruneCalleeRec *prev, PogoPruneNodeRec *node);
extern "C" __declspec(dllimport) void __stdcall PogoDbCloseCallGraph();
extern PogoPruneSsr *__fastcall PogoCgMapPogoSymIdToSsr(unsigned long id);
extern PogoPruneEdge *__fastcall PogoCgFindCallGraphCallee(PogoPruneNode *node, PogoPruneSsr *sym);

// Stand-in with the real body (pogocg/callgraph.cpp): it only reads edx, so the caller keeps the id there.
__declspec(noinline) PogoPruneSite *__fastcall PogoCgFindCallGraphCallSite(PogoPruneEdge *edge, unsigned id)
{
    PogoPruneSite *s = edge->sites;
    while (s && s->id != id)
        s = s->next;
    return s;
}
extern void *__fastcall getmem(int pool, int size);

// Bit 15 of the flags read as a bool: the original shifts and masks (shr/and) instead of test.
static bool PogoPruneHasNode(PogoPruneSsr *ssr)
{
    return ssr->has_node;
}

// @ 0x102111c0 open 94% regalloc: rec/cap get esi/edi swapped (original rec esi, cap edi) and the outer loop is entered by jmp to its test with ebx pushed in the prologue (likely profile layout); bool helper gives test cl,1 where the original has and ecx,1; frame 4 bytes short (padding)
void __fastcall PogoInlinePruneCallSites()
{
    unsigned cap = 0;
    PogoPruneCalleeRec **seen;
    PogoPruneNodeRec *rec;
    PogoPruneCalleeRec *cr;
    PogoPruneSsr *ssr;
    PogoPruneNode *node;
    PogoPruneEdge *e;
    PogoPruneSite *s;
    unsigned n;

    rec = PogoDbReadCallGraphNode(0);
    while (rec) {
        ssr = PogoCgMapPogoSymIdToSsr(rec->id);
        if (ssr && PogoPruneHasNode(ssr) && (node = ssr->node) != 0 && !(node->flags & 0x10000)
            && (node->flags & 0x2000) && (n = node->pgd->count) != 0) {

        if (cap < n) {
            cap = n;
            seen = (PogoPruneCalleeRec **)getmem(8, n * 4 + 4);
        } else {
            memset(seen, 0, n * 4 + 4);
        }

        for (cr = PogoDbReadCallGraphCallee(0, rec); cr; cr = PogoDbReadCallGraphCallee(cr, rec)) {
            PogoPruneSsr *callee;
            PogoPruneEdge *edge;
            if (cr->id > node->pgd->count)
                continue;
            callee = (int)(cr->id - 1) >= 0 && cr->id - 1 < node->pgd->count
                ? node->pgd->callees[cr->id - 1] : 0;
            if (!callee)
                continue;
            edge = PogoCgFindCallGraphCallee(node, callee);
            if (!edge)
                continue;
            if (!PogoCgFindCallGraphCallSite(edge, cr->id))
                continue;
            seen[cr->id] = cr;
        }

        for (e = node->edges; e; e = e->next) {
            for (s = e->sites; s; s = s->next) {
                unsigned id = s->id;
                if (id && id <= node->pgd->count && !seen[id])
                    s->count = -1;
            }
        }
        }
        rec = PogoDbReadCallGraphNode(rec);
    }
    PogoDbCloseCallGraph();
}
