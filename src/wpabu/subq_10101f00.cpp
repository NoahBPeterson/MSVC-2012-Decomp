// @ 0x10101f00 forced 0,3,4,5,12,26,27,6,7,8,9,10,11,1,2,13,17,18,19,20,21,14/15,16,22,23,24,25; shrinkwrap off; reg t311 eax; reg t312 eax; slot function -12; slot tv319 -4; slot _node$1 -8; slot $T3420 -4; slot $T3441 -12; slot _mask -12
// WpaReturnIsRestrict from wpabu.obj: whether the value a return tuple returns is restrict.
#include "tuple.h"

struct tagCALLGRAPHNODE;
struct tagFUNC { tagSYMBOL *symbol; };

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;             // 0x20
    char field_24[0x10];
    unsigned char kind;         // 0x34
    char field_35[0x23];
    tagCALLGRAPHNODE *entry;    // 0x58
};
#pragma pack(pop)

struct tagSYMLINK {
    int field_0;
    tagSYMBOL *field_4;
};
// The WPA symbol: kind at 8, the full symbol behind the root link at 0xc.
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;          // 0x04
    unsigned char kind;         // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYMLINK *owner;          // 0x0c
};

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode {};
class FunctionRestrictnessNode : public RestrictnessNode {};
bool IsEnabled();
bool SymbolRestrictnessPending(tagSYMBOL *symbol);
RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *symbol);
void AddRestrictToRestrictDependencyEdge(tagCALLGRAPHNODE *node, RestrictnessNode *dependent,
                                         RestrictnessNode *source);
}

extern __declspec(thread) tagFUNC *tls_dccc;    // the function being compiled

int WpaSymIsRestrict(tagSYM *sym, int user);
int WpaTupIsRestrictCall(Tuple *t);
int WpaCallIsUnvisited(Tuple *call);
Tuple *WpaBUFindDef(Tuple *use, Tuple *operand);
template<int Pool, class T, class A> T *Allocate(A &&a);

using namespace InterProceduralRestrictAnalysis;

// The test keeps its mask in a local, as the original does the `and`.
static __forceinline int IsMemRef(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline RestrictnessNode *NewReturnNode(tagSYMBOL *function)
{
    return Allocate<45, FunctionRestrictnessNode>(function);
}

// The function being compiled returns something restrict only if `source` is.
static __forceinline void AddReturnDependency(tagCALLGRAPHNODE *node, tagSYMBOL *symbol)
{
    RestrictnessNode *dependent = NewReturnNode(tls_dccc->symbol);
    AddRestrictToRestrictDependencyEdge(node, dependent, GetSymbolRestrictnessNode(symbol));
}

// The function being compiled returns something restrict only if the function it calls does.
static __forceinline void AddCallDependency(tagCALLGRAPHNODE *node, Tuple *call)
{
    tagSYMBOL *function = Tuple::GetCallFeSym(call);
    RestrictnessNode *source = Allocate<45, FunctionRestrictnessNode>(function);
    function = tls_dccc->symbol;
    AddRestrictToRestrictDependencyEdge(node, Allocate<45, FunctionRestrictnessNode>(function), source);
}

bool __fastcall WpaReturnIsRestrict(Tuple *t)
{
    tagCALLGRAPHNODE *node = tls_dccc->symbol->entry;
    Tuple *leaf = t->src;

    if (leaf->kind == 7 && *(__int64 *)&leaf->field_28 == 0)
        return true;
    if (leaf->kind != 2)
        return false;
    tagSYM *sym = leaf->sym;
    tagSYMBOL *symbol = sym->owner->field_4;
    if (symbol && sym->kind == 4 && WpaSymIsRestrict(sym, 0)) {
        if (IsEnabled() && SymbolRestrictnessPending(symbol))
            AddReturnDependency(node, symbol);
        return true;
    }
    leaf = WpaBUFindDef(t, leaf);
    if (!leaf)
        return false;
    if (leaf->kind == 0xe && WpaCallIsUnvisited(leaf) && IsEnabled()) {
        AddCallDependency(node, leaf);
        return true;
    }
    if (WpaTupIsRestrictCall(leaf))
        return true;
    if (leaf->opcode != 0x510)
        return false;
    Tuple *src = leaf->src;
    if (IsMemRef(src))
        return false;
    if (src->kind != 2)
        return true;
    sym = src->sym;
    symbol = sym->owner->field_4;
    if (!symbol || sym->kind != 4 || !WpaSymIsRestrict(sym, 0) || !IsEnabled())
        return false;
    AddReturnDependency(node, symbol);
    return true;
}
