// build: ltcg
// PogoInlinePruneBadPICallSites: drop partial-inline data sets of call sites that the profile marks as bad.

struct PbSym;
struct PbNode;
struct PbDataSet;
struct PbEdge;
struct PbBv;

#pragma pack(push, 1)
struct PbDataSet {
    PbDataSet *next;                        // +0
    char pad4[4];
    int key;                                // +8
    char padc[0x34];
    PbBv *field_40;                         // +0x40
};

struct PbPgd {
    char pad0[8];
    PbDataSet *datasets;                    // +8
    char padc[0xc];
    unsigned count;                         // +0x18
    PbBv *entries;                          // +0x1c
    char pad20[0x18];
    PbSym **syms;                           // +0x38
};

struct PbNode {
    PbNode *next;                           // +0
    char pad4[0x54];
    PbNode *sym_node;                       // +0x58 (node of the function a symbol stands for)
    char pad5c[0x42];
    PbPgd *pgd;                             // +0x9e
    char padA2[0x25];
    int field_c7;                           // +0xc7
    char padcb[0x31];
    union {
        unsigned flags;                     // +0xfc
        struct {
            unsigned short flags_lo;        // +0xfc
            unsigned char field_fe;         // +0xfe
        };
    };
};

struct PbSym {
    char pad0[0x58];
    PbNode *node;                           // +0x58
};

struct PbSite {
    char pad0[8];
    int count;                              // +8, -1 once pruned
};
#pragma pack(pop)

struct PbPos { unsigned field_0, field_4, field_8, field_c; PbBv *bv; };

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<PbNode *, ValidateNoWorkerWrite> CGnodes;
extern PbEdge *__fastcall PogoCgFindCallGraphCallee(PbNode *node, PbSym *sym);
extern PbSite *__fastcall PogoCgFindCallGraphCallSite(PbEdge *edge, unsigned id);
// Stand-in for 0x1020xxxx: like the original it only reads ecx, which the whole-program link relies on.
__declspec(noinline) PbDataSet *__fastcall PogoPrepLocateDataSet(PbNode *node, int key)
{
    for (PbDataSet *d = node->pgd->datasets; d; d = d->next) {
        if (d->key == key)
            return d;
    }
    return 0;
}
extern void __fastcall PogoInlineUndoPartialInlineDS(PbNode *node, PbDataSet *ds);
extern void __fastcall SbvFreeList(PbBv *bv);
extern unsigned long __fastcall FbvNextEx(PbBv *bv, PbPos *pos);

// @ 0x102110a0 open 96% layout: rest is block order (original jmps into the node loop at its bottom test; for/while/if spellings all give the inverted loop) plus 4 bytes of frame padding (frame align pad); both need forcing
void __fastcall PogoInlinePruneBadPICallSites()
{
    PbNode *node = CGnodes.value;

    for (;; node = node->next) {
        PbPos pos;
        unsigned i;

        if (!node)
            break;

        if (node->field_fe & 1)
            continue;
        if (!node->pgd->count)
            continue;
        for (i = FbvNextEx(node->pgd->entries, &pos); i != (unsigned)-1; i = FbvNextEx(0, &pos)) {
            PbSym *sym = (int)i >= 0 && i < node->pgd->count ? node->pgd->syms[i] : 0;
            PbEdge *edge;
            PbSite *site;
            PbDataSet *ds;

            if (!sym)
                continue;
            if (!(sym->node->flags & 0x100))
                continue;
            edge = PogoCgFindCallGraphCallee(node, sym);
            if (!edge)
                continue;
            site = PogoCgFindCallGraphCallSite(edge, i + 1);
            if (!site)
                continue;
            if (site->count == -1)
                continue;
            for (ds = node->pgd->datasets; ds; ds = ds->next) {
                PbDataSet *found = PogoPrepLocateDataSet(sym->node, ds->key + site->count);
                if (found) {
                    PogoInlineUndoPartialInlineDS(sym->node, found);
                    SbvFreeList(found->field_40);
                }
            }
            ds = PogoPrepLocateDataSet(sym->node, node->field_c7 + site->count);
            if (ds) {
                PogoInlineUndoPartialInlineDS(sym->node, ds);
                SbvFreeList(ds->field_40);
            }
        }
    }
}
