// Which calls of a function could be inlined, noted by call site for the profile's inlining decisions.
struct tagFUNC;
struct tagBV;
struct tagCALLGRAPHNODE;
class Tuple;

#pragma pack(push, 1)
// What the profile says about one function.
struct PgdInfo {
    char field_0[0x18];
    unsigned symbolCount;                               // 0x18, the number of call sites
    tagBV *notInlinable;                                // 0x1c, sites whose call cannot be inlined
    tagBV *inCold;                                      // 0x20, sites in a block with field_be set
    tagBV *inRegion;                                    // 0x24, sites inside a region
    tagBV *inTry;                                       // 0x28
    char field_2c[0x6c - 0x2c];
    unsigned short flags;                               // 0x6c
};
struct tagCALLGRAPHNODE {
    char field_0[0x9e];
    PgdInfo *info;                                      // 0x9e
    char field_a2[0xb3 - 0xa2];
    unsigned field_b3_0 : 1;                            // 0xb3
    unsigned field_b3_1 : 31;
};
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                                 // 0x34
    char field_35[0x3b - 0x35];
    unsigned field_3b_0 : 15;                           // 0x3b
    unsigned isDefined : 1;
    unsigned field_3b_16 : 16;
    char field_3f[0x58 - 0x3f];
    tagCALLGRAPHNODE *node;                             // 0x58
    char field_5c[0xae - 0x5c];
    unsigned flags;                                     // 0xae
};
#pragma pack(pop)

struct tagPROBEINFO {
    char field_0[0x10];
    unsigned site;                                      // 0x10, the number of the call site, from 1
};
struct Region {
    char field_0[0x20];
    Tuple *first;                                       // 0x20
};
struct RegionLabel {
    Tuple *label;                                       // 0x00
    char field_4[0xc];
    Region *region;                                     // 0x10
};
class Tuple {
public:
    int field_0;
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    char field_d[0x28 - 0xd];
    tagPROBEINFO *probe;                                // 0x28
    char field_2c[0x3c - 0x2c];
    RegionLabel *region;                                // 0x3c
    static tagSYMBOL *GetCallFeSym(Tuple *);
};
struct tagBLOCK {
    tagBLOCK *next;                                     // 0x00
    char field_4[0x1c - 4];
    Tuple *first;                                       // 0x1c
    Tuple *last;                                        // 0x20
    char field_24[0xbe - 0x24];
    short field_be;                                     // 0xbe
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    tagSYMBOL *symbol;                                  // 0x00
    int field_4;
    tagFLOWGRAPH *graph;                                // 0x08
    char field_c[0xe4 - 0xc];
    unsigned flags;                                     // 0xe4
};

enum tagMEMPOOL { MP_POGO = 0x14 };
enum LG_OPTIONS { LG_NONE };
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

void FgBuildFlowGraphMinimal(tagFUNC *, bool);
int FgNumberBlocksHelper(tagFLOWGRAPH *, tagSYMBOL *, int);
int FgNumberArcs(tagFUNC *);
void FgFindDominatorsGraph(tagFLOWGRAPH *);
void LgBuildLoopGraphMinimal(tagFUNC *, LG_OPTIONS);
int InlSetParentFlags(int, int, int, int, int, int);
int InlCallTupleIsCandidate(Tuple *, tagFUNC *, int, int, int);
Tuple *GetCandidateInsertionPoint(Tuple *, tagFUNC *, int *);
int InlCheckInlineeAttribs(tagFUNC *, tagSYMBOL *, int, int, int, int);
int InlCheckInlineeAttribsPostCanon(tagFUNC *, Tuple *, int, int);
int InlBadCandidate(tagCALLGRAPHNODE *, Tuple *, int, tagFUNC *);
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvSetBit(tagBV *, unsigned long);

// The assertion after the read keeps the bit apart from its test.
static __forceinline unsigned IsDefined(tagSYMBOL *s)
{
    unsigned v = s->isDefined;
    __assume(s != 0);
    return v;
}

static __forceinline int IsCold(tagBLOCK *b)
{
    int cold = b->field_be != 0;
    return cold;
}

// @ 0x10217a30 forced conv ?FgBuildFlowGraphMinimal@@YIXPAUtagFUNC@@_N@Z dead=1; conv ?InlCheckInlineeAttribs@@YIHPAUtagFUNC@@PAUtagSYMBOL@@HHHH@Z dead=0; shrinkwrap off; reg _block$1 esi
void PogoPrepAnalyzeCallSites(tagFUNC *func)
{
    int regions = 0;
    int tries = 0;
    NoCodeGenPass.value = 0;
    FgBuildFlowGraphMinimal(func, false);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    FgNumberArcs(func);
    FgFindDominatorsGraph(func->graph);
    LgBuildLoopGraphMinimal(func, LG_NONE);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    tagCALLGRAPHNODE *node = func->symbol->node;
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->kind == 0xe) {
                unsigned site = t->probe->site;
                if (!site || site > node->info->symbolCount)
                    continue;
                tagSYMBOL *symbol = Tuple::GetCallFeSym(t);
                if (!symbol || symbol->kind != 4 || !IsDefined(symbol) || symbol->flags & 0x80)
                    continue;
                tagCALLGRAPHNODE *callee = symbol->node;
                int inCold = IsCold(block);
                unsigned flags = func->flags;
                int parent = InlSetParentFlags(0, 0, flags >> 2 & 1, inCold, regions, tries);
                int hoisted;
                unsigned attributes;
                if (InlCallTupleIsCandidate(t, func, flags >> 26 & 1, 0, 0)
                    && GetCandidateInsertionPoint(t, func, &hoisted)
                    && InlCheckInlineeAttribs(0, symbol, callee->field_b3_0, hoisted, (attributes = callee->info->flags) & 1, parent)
                    && InlCheckInlineeAttribsPostCanon(func, t, attributes >> 2 & 1, attributes >> 3 & 1)
                    && !InlBadCandidate(symbol->node, t, IsCold(block), 0)) {
                    if (block->field_be) {
                        if (!node->info->inCold)
                            node->info->inCold = FbvCreate(MP_POGO, node->info->symbolCount);
                        FbvSetBit(node->info->inCold, site - 1);
                    }
                    if (regions) {
                        if (!node->info->inRegion)
                            node->info->inRegion = FbvCreate(MP_POGO, node->info->symbolCount);
                        FbvSetBit(node->info->inRegion, site - 1);
                    }
                    if (tries) {
                        if (!node->info->inTry)
                            node->info->inTry = FbvCreate(MP_POGO, node->info->symbolCount);
                        FbvSetBit(node->info->inTry, site - 1);
                    }
                } else {
                    FbvSetBit(node->info->notInlinable, site - 1);
                }
            } else if (t->kind == 0x14) {
                switch (t->opcode) {
                case 0x570:
                case 0x575:
                case 0x57f:
                    regions--;
                    if (t->opcode == 0x570)
                        tries--;
                    break;
                case 0x57e:
                    if (t->region->label != t->region->region->first)
                        break;
                    // fall through
                case 0x56f:
                case 0x573:
                    regions++;
                    if (t->opcode == 0x56f)
                        tries++;
                    break;
                }
            }
        }
    }
    NoCodeGenPass.value = 1;
}
