// build: ltcg /Ob1
#include "ssa.h"
#include "symbol.h"
#include "context.h"

struct tagPPSSAWORKLIST {
    Tuple *items[100];
    int visited;
    int count;
};

int PpSsaWLItemIsInList(tagPPSSAWORKLIST *list, Tuple *item);

// A duplicate succeeds even when the work list is full.
int PpSsaWLAddToUnvisitedNoDup(tagPPSSAWORKLIST *list, Tuple *item);

int PpSsaWLAllVisited(tagPPSSAWORKLIST *list);

struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    void *list;
};
extern const unsigned long RegAttrib[];

namespace PpSsaFoldMemOpEqNS {

bool IsLoad(Tuple *);
bool IsMemory(Tuple *);

static __forceinline bool IsPhysReg(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1;
}

static __forceinline bool IsMemoryKind(unsigned char kind)
{
    return kind == 6 || kind == 2;
}

// @ 0x10185ab0 forced 0,4,5,6,7,8,9,10,16,17,1,2,15,3,11,12,13,14; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1
bool IsLoad(Tuple *t)
{
    return MscIsTupCopy(t, 0) && t->dst->kind == 1 && IsMemoryKind(t->src->kind) ||
           (t->opcode == 0x13b || t->opcode == 0x162 || t->opcode == 0x160 || t->opcode == 0x15d ||
            t->opcode == 0x15b || t->opcode == 0x153 || t->opcode == 0x158) &&
               IsPhysReg(t->dst) && IsMemory(t->src);
}

// Only fold a single-use load of the store destination.
bool MatchPatternHelper(Tuple *, Tuple *store, Tuple *&load, Tuple *operand);

bool IsMemory(Tuple *operand);

bool MatchPattern1(Tuple *op, Tuple *store, Tuple *&result);

bool MatchPattern3(Tuple *op, Tuple *store);

}
