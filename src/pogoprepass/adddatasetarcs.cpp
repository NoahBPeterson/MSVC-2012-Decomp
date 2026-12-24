// Gives the counts of a data set to the arcs of the function's flow graph and to the layout's call edges.
class Tuple;
struct tagSYMBOL;
struct tagCALLGRAPHNODE;

struct tagPROBEVALUES {
    unsigned count;                     // +0x00
};
struct tagPROBERECORDS {
    unsigned __int64 *values;           // +0x00
};
struct tagPROBEINFO {
    int field_0[4];
    tagPROBEVALUES *info;               // +0x10
    tagPROBERECORDS *records;           // +0x14, the targets of the indirect calls, each plus 1
    tagPROBERECORDS *hits;              // +0x18
};
#pragma pack(push, 1)
struct tagPOGOFUNCDATA {
    char field_0[0x18];
    int blockCount;                     // +0x18
    char field_1c[0x38 - 0x1c];
    tagSYMBOL **callees;                // +0x38, the callee of each block, or null
};
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    tagPOGOFUNCDATA *pogo;              // +0x9e
};
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                 // +0x34
    char field_35[0x3b - 0x35];
    unsigned attributes;                // +0x3b
    char field_3f[0x58 - 0x3f];
    tagCALLGRAPHNODE *node;             // +0x58
};
#pragma pack(pop)
struct tagPOGODATASET {
    tagPOGODATASET *next;               // +0x00
    tagCALLGRAPHNODE *node;             // +0x04
    int field_8[5];
    __int64 *blocks;                    // +0x1c
    int field_20[5];
    tagPROBEINFO *values;               // +0x34
};
struct tagARC {
    char field_0[0x10];
    int block;                          // +0x10, the number of the block the arc leaves, from 1
    int field_14;
    tagPROBEINFO *probe;                // +0x18
    char field_1c[0x28 - 0x1c];
    __int64 count;                      // +0x28
};
struct tagARCLIST {
    tagARC *arc;                        // +0x00
    int field_4;
    tagARCLIST *next;                   // +0x08
    unsigned char flags;                // +0x0c
};
struct tagBLOCKINFO {
    int field_0;
    tagARCLIST *arcs;                   // +0x04
};
struct tagBLOCK {
    tagBLOCK *next;                     // +0x00
    char field_4[0x24 - 4];
    tagBLOCKINFO *info;                 // +0x24
    char field_28[0xd0 - 0x28];
    __int64 count;                      // +0xd0
};
struct tagFLOWGRAPH {
    tagBLOCK *blocks;                   // +0x00
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlledBase {
public:
    T value;
};
template<class T, class V> class AccessControlled : public AccessControlledBase<T, V> {};
extern AccessControlled<int, ValidateNoWorkerWrite> PogoPagePacker;

char *getmem(unsigned, unsigned);
tagPROBEINFO *PogoAnnotateValueOpFromPool(Tuple *, __int64, unsigned, int);
void PogoPrepMergeValueInfo(tagPROBEINFO *, tagPROBEINFO *);
tagSYMBOL *PogoGetVCallSymbol(unsigned);
void LayoutAddEdge(tagSYMBOL *from, tagSYMBOL *to, __int64 weight, int unused);
void PogoLayoutAddArc(tagSYMBOL *from, tagSYMBOL *to, __int64 weight);

static __forceinline tagPOGOFUNCDATA *PogoOf(tagCALLGRAPHNODE *node) { __assume(node != 0); return node->pogo; }

// Does a function have this block (numbered from 1)? The number minus 1 is computed again for the second test.
static __forceinline bool HasBlock(tagCALLGRAPHNODE *node, int block)
{
    int i = block - 1;
    __assume(i < 0x7fffffff);
    return i >= 0 && (unsigned)(block - 1) < (unsigned)PogoOf(node)->blockCount;
}
// The same with the plain read.
static __forceinline bool HasBlockPlain(tagCALLGRAPHNODE *node, int block)
{
    int i = block - 1;
    __assume(i < 0x7fffffff);
    return i >= 0 && (unsigned)(block - 1) < (unsigned)node->pogo->blockCount;
}

// @ 0x10217710 forced frame align on; conv ?LayoutAddEdge@@YIXPAUtagSYMBOL@@0_JH@Z dead=3; prio callee last
void PogoPrepAddDataSetArcs(tagSYMBOL *sym, tagFLOWGRAPH *fg, tagPOGODATASET *ds)
{
    tagCALLGRAPHNODE *node = sym->node;
    tagPROBEINFO *values;
    unsigned i = 0;
    unsigned total = 0;

    for (tagBLOCK *b = fg->blocks; b; b = b->next) {
        for (tagARCLIST *l = b->info->arcs; l; l = l->next) {
            if (!(l->flags & 1) && l->arc->probe)
                total += l->arc->probe->info->count;
        }
    }
    if (total) {
        values = PogoAnnotateValueOpFromPool(0, 0, 1, 0x14);
        values->records->values = (unsigned __int64 *)getmem(0x14, total * sizeof(__int64));
        values->hits->values = (unsigned __int64 *)getmem(0x14, total * sizeof(__int64));
    } else {
        values = 0;
    }
    for (tagBLOCK *b = fg->blocks; b; b = b->next) {
        __int64 count = b->count;
        for (tagARCLIST *l = b->info->arcs; l; l = l->next) {
            if (l->flags & 1)
                continue;
            tagARC *arc = l->arc;
            int block = arc->block;
            if (arc->probe && values) {
                PogoPrepMergeValueInfo(values, arc->probe);
            } else {
                if (HasBlockPlain(ds->node, block))
                    ds->blocks[block - 1] = count;
                tagSYMBOL *callee = HasBlock(node, block) ? PogoOf(node)->callees[block - 1] : 0;
                if (callee && count) {
                    if (PogoPagePacker.value == 1)
                        LayoutAddEdge(sym, callee, count, 0);
                    else
                        PogoLayoutAddArc(sym, callee, count);
                }
            }
            count -= arc->count;
        }
    }
    ds->values = values;
    if (values) {
        for (; i < values->info->count; ++i) {
            unsigned id = (unsigned)values->records->values[i];
            if (id) {
                tagSYMBOL *target = PogoGetVCallSymbol(id - 1);
                if (target && target->kind == 4 && (target->attributes & 0x8000)) {
                    __int64 hits = values->hits->values[i];
                    if (PogoPagePacker.value == 1)
                        LayoutAddEdge(sym, target, hits, 0);
                    else
                        PogoLayoutAddArc(sym, target, hits);
                }
            }
        }
    }
}
