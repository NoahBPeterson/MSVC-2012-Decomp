// Security and MSIL capability checks in mdmiscw.obj.
#include "fesymbol.h"
#include "callgraph.h"
#include "func.h"
#include "accessors.h"

CHECKED_READ(module)

struct tagCILMETASCOPE {
    void *field_0;
};
struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;                           // +0x2f4
};

#pragma pack(push, 1)
#pragma pack(pop)


// A call: its callee, as a symbol or as the key to look the symbol up with.
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;
    union { tagSYMBOL *callee; unsigned long key; };
    char field_8[2];
    unsigned char isSymbol : 1;                      // +0xa
};

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; operator T() const { return value; } };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

tagSYMBOL *symlook(unsigned long key, tagMOD *module);
tagCALLGRAPHNODE *CgFindNode(tagSYMBOL *sym);
int IMetaHasSecurityCheck(tagCILMETASCOPE *scope, unsigned token);

// Called at both tests, which keeps the second one (the original tests the same bit twice).
static __forceinline unsigned IsManaged(tagSYMBOL *s) { return s->managed; }

// @ 0x101f6e20 exact
int WvmContainsSecurityCheckedCall(tagFUNC *func)
{
    tagSYMBOL *sym = func->symbol;
    if (CGnodes) {
        for (tagCALLGRAPHEDGE *edge = CgFindNode(sym)->callees_14; edge; edge = edge->next) {
            tagSYMBOL *callee;
            if (edge->isSymbol)
                callee = edge->callee;
            else if (edge->key)
                callee = symlook(edge->key, sym->module);
            else
                continue;
            if (callee->kind != 4 || !(callee->flags & 0x200000))
                continue;
            if (IsManaged(callee) && !callee->token_9e)
                continue;
            if (!IsManaged(callee) || IMetaHasSecurityCheck(&Read_module(callee)->scope, callee->token_9e))
                return 1;
        }
    }
    return 0;
}
