// Insert call-site references and definitions for tracked globals.
// With a kill tree, emit a reference alone when the call can only read.
#include "tuple.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(summary)

struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

struct tagSSRTREE;
class BottomUpInformation {
public:
    bool get_ipNoUnknownRefs();
    bool get_ipNoUnknownKills();
    tagSSRTREE *get_ipRefdGlobs();
    tagSSRTREE *get_ipKilledGlobs();
};
struct CallSummary {
    char pad_0[0x50];
    BottomUpInformation info;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x34];
    unsigned char kind;
    char pad_35[6];
    unsigned attrs;
    char pad_3f[25];
    CallSummary *summary;
};
#pragma pack(pop)
struct tagSYM {
    unsigned field_0;
    tagSYMBOL *fe;
};
struct GlobalNode {
    GlobalNode *next;
    tagSYM *sym;
};
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct GlobalGraph {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char pad_0[8];
    GlobalGraph *flow;
};
int WpaTupIsNoAliasCall(Tuple *);
int SsrTreeFindSymInTree(tagSSRTREE *, tagSYMBOL *);
void CreateDummyGlobalRef(tagSYM *, Tuple *);
void CreateDummyGlobalDef(tagSYM *, Tuple *);

// @ 0x10051fc0 forced 0,34,1,2,3,4,31,32,33,5,6,7,8,9,10,11,13,14,15,16,17,18,19,20,21,27,28,29,30,12~/22,23,24,25,26; reg _sym$1 eax
void InsertGlobalDummyDefs(tagFUNC *func)
{
    if (!tlsContext.tls_ebe4)
        return;
    Tuple *end = func->flow->last->last;
    Tuple *next;
    for (Tuple *t = func->flow->first->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR) || t->kind != 0xe)
            continue;
        tagSYMBOL *fe = Tuple::GetCallFeSym(t);
        int useSummary = CGnodes.value && !tlsContext.tls_dd00 && fe &&
                         fe != tlsContext.funcSymbol && fe->kind == 4 && (fe->attrs & 0x8000);
        if (!useSummary && WpaTupIsNoAliasCall(t))
            continue;

        tagSSRTREE *refs = 0;
        if (useSummary && !Read_summary(fe)->info.get_ipNoUnknownRefs())
            refs = Read_summary(fe)->info.get_ipRefdGlobs();
        tagSSRTREE *kills = 0;
        if (useSummary && !Read_summary(fe)->info.get_ipNoUnknownKills())
            kills = Read_summary(fe)->info.get_ipKilledGlobs();

        for (GlobalNode *g = tlsContext.tls_ebe4; g; g = g->next) {
            tagSYM *sym = g->sym;
            tagSYMBOL *global = sym->fe;
            if (kills) {
                if (!SsrTreeFindSymInTree(kills, global)) {
                    if (!refs || SsrTreeFindSymInTree(refs, global))
                        CreateDummyGlobalRef(g->sym, t);
                    continue;
                }
                sym = g->sym;
            }
            CreateDummyGlobalRef(sym, t);
            CreateDummyGlobalDef(g->sym, t);
        }
    }
}
