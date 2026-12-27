#pragma once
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
struct tagSYMBOL {
    char field_0[0x28];
    unsigned long id;
    unsigned field_2c;
    tagRICHTYPE *type;
    char field_34[7];
    unsigned flags;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
};
struct CallSite {
    char field_0[12];
    tagSYMBOL *callee, *alternate;
    unsigned flags;
};
struct NodeTypes {
    char field_0[12];
    tagBV *invading;
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;
    char field_8[0x8e];
    NodeTypes *types;
    char field_9a[0x19];
    unsigned char flags;
    char field_b4[0x40];
    unsigned short firstSite, endSite;
    CallSite *sites;
    unsigned char flags_fc;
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
