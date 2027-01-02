#pragma once
#include "callgraphnode.h"
#include "fesymbol.h"
#include "access.h"

struct tagBV;
struct tagCALLGRAPHNODE;
struct tagRICHTYPE;
struct Parameter {
    int kind;
    tagRICHTYPE *type;
    Parameter *next;
};
#pragma pack(push, 1)
struct Signature {
    char field_0[9];
    Parameter *parameters;
    int field_d;
};
struct tagRICHTYPE {
    unsigned long id;
    char field_4[12];
    Signature *signature;
};
struct tagVirtualCalleeMapEntry {
    char field_0[12];
    tagSYMBOL *callee, *alternate;
    unsigned flags;
};
struct CallGraphInfo {
    char field_0[12];
    tagBV *invading;
};
#pragma pack(pop)

namespace TypeSystem {
class Builder {
public:
    tagSYMBOL *LookUpSymbol(unsigned long);
    void DestroyTypes();
};
extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
int DoTypeOptimizations();
void ComputeTypeDerivedSizes();
int IsPointerToPointerToVoid(tagRICHTYPE *);
}
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e728c;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e729c;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e72a0;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e72a4;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7290;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> g_103e7294;
enum tagMEMPOOL { GraphPool = 8, AnalysisPool = 18, Pool39 = 39, Pool42 = 42 };
void SbvOr(tagBV *, tagBV *);
