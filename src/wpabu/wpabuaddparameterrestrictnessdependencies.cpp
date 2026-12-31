// build: /O2
// Connects each pointer parameter of a function that can be restrict to the call graph node of the function.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
#pragma pack(push, 1)
struct tagCALLGRAPHNODE;
struct tagSYMBOL {
    char field_0[0x58];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
struct tagVAR {
    int field_0;
    tagSYMBOL *symbol;
};
struct tagSYM {
    char field_0[0xc];
    tagVAR *owner;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    tagSYMBOL *returnSym;
    tagBLOCK **blocks;
};
namespace InterProceduralRestrictAnalysis {
class RestrictnessNode {
public:
    int field_0;
};
class ParameterRestrictnessNode : public RestrictnessNode {
};
bool IsEnabled();
RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *);
void AddRestrictToRestrictDependencyEdge(tagCALLGRAPHNODE *, RestrictnessNode *, RestrictnessNode *);
}
template<int Pool, class T, class A, class B> T *Allocate(A &&, B &&);
tagSYM *SSGetBESym(tagSYMBOL *);
int WpaSymIsRestrict(tagSYM *, int);
int WpaSymCanBeRestrict(tagSYM *);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *);
static __forceinline void AddParameter(tagFUNC *func, tagCALLGRAPHNODE *node, tagSYMBOL *&parameter, unsigned char number)
{
    using namespace InterProceduralRestrictAnalysis;
    if (IsEnabled()) {
        int index = number;
        tagSYMBOL *symbol = func->symbol;
        ParameterRestrictnessNode *source = Allocate<45, ParameterRestrictnessNode>(symbol, index);
        AddRestrictToRestrictDependencyEdge(node, GetSymbolRestrictnessNode(parameter), source);
    }
}
// @ 0x101ecbf0 forced frame align pad
void WpaBUAddParameterRestrictnessDependencies(tagFUNC *func)
{
    tagCALLGRAPHNODE *node = func->symbol->node;
    unsigned char number;
    if (func->returnSym) {
        if (WpaSymIsRestrict(SSGetBESym(func->returnSym), 0))
            AddParameter(func, node, func->returnSym, 1);
        number = 2;
    } else {
        number = 1;
    }
    Tuple *entry = Tuple::FindNext((*func->blocks)->first, 0x17);
    for (Tuple *formal = (Tuple *)entry->field_2c; formal; formal = formal->next) {
        tagSYM *sym = formal->sym;
        if (WpaSymCanBeRestrict(sym) && !SSGetIsWpaNoRestrict(sym->owner->symbol))
        {
            tagSYMBOL *symbol = formal->sym->owner->symbol;
            AddParameter(func, node, symbol, number);
        }
        number++;
    }
}
