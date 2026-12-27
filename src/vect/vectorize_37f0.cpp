// Runs the vectorizer over a function: rebuilds the loop graph, builds the dependence graph and walks the loops with each transformation.
#include <string.h>
#include "context.h"
struct tagSYM;
struct tagBLOCK;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; unsigned char size; unsigned marks; };
    union { __int64 value; struct { union { int field_28; tagSYM *reg; }; union { int field_2c; tagSYM *indirect; }; }; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void Remove(Tuple *, int);
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    const char *name;
    char field_8[0xaa];
    struct tagINLINE *inlined;      // 0xb2
};
struct tagINLINE {
    int field_0;
    int field_4;
};
#pragma pack(pop)
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x14];
    unsigned flags;
    Tuple *start;
    Tuple *end;
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagGRAPH *graph;
    int field_c;
    Tuple *loops;
};
struct tagMOD {
    char field_0[0x398];
    unsigned flags;
};
class VectorizerDiagnosticManager {
public:
    static VectorizerDiagnosticManager *Init();
};
class DataDependence {
public:
    static bool DD_BuildGraph(tagFUNC *);
    static void DD_BuildSCC(tagFUNC *);
};
void VNF_Init(tagFUNC *);
void VNF_InitStmtForm(tagFUNC *);
void VNF_ConstructDoLoopGraph(tagFUNC *, unsigned char);
void VNF_WalkLoopsHelper(tagFUNC *, Tuple *, Tuple *(*)(tagFUNC *, Tuple *));
Tuple *VNF_TransformToTuple(tagFUNC *, Tuple *);
Tuple *sub_10164b10(tagFUNC *, Tuple *);
Tuple *sub_10161e90(tagFUNC *, Tuple *);
Tuple *sub_10163a80(tagFUNC *, Tuple *);
Tuple *sub_10163b40(tagFUNC *, Tuple *);
Tuple *sub_10163be0(tagFUNC *, Tuple *);
void sub_10165270(tagFUNC *, Tuple *, int);
void sub_101e8880(tagFUNC *);
void VNF_RepairDoLoops(tagFUNC *);
void LurClearVisited(tagFUNC *);
void GoptRebuildFlowGraph(tagFUNC *, unsigned char);
// @ 0x101637f0 forced 0,3,10,21,22,11,20,12,13,14,15,16,17,18,19,23,25,26,28,29,27,4,5,7,6/1,2,30,8,9,24; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad
void Vectorize(tagFUNC *func)
{
    VectorizerDiagnosticManager::Init();
    tlsContext.tls_f5b5 = false;
    if (func->sym->inlined && func->sym->inlined->field_4 && strstr(func->sym->name, "par"))
        return;
    VNF_Init(func);
    if (func->loops) {
        int failed;
        LurClearVisited(func);
        if (DataDependence::DD_BuildGraph(func)) {
            DataDependence::DD_BuildSCC(func);
            VNF_WalkLoopsHelper(func, func->loops, sub_10164b10);
            VNF_WalkLoopsHelper(func, func->loops, sub_10161e90);
            LurClearVisited(func);
            sub_10165270(func, func->loops, 0x80);
            VNF_WalkLoopsHelper(func, func->loops, sub_10163a80);
            VNF_WalkLoopsHelper(func, func->loops, sub_10163b40);
            VNF_WalkLoopsHelper(func, func->loops, sub_10163be0);
            VNF_InitStmtForm(func);
            VNF_ConstructDoLoopGraph(func, 1);
            failed = 0;
        } else
            failed = 1;
        ((unsigned char &)tlsContext.tls_f5d4) = failed;
        if (tlsContext.module->flags & 0x400000) {
            sub_101e8880(func);
            if (tlsContext.tls_f5b6)
                VNF_RepairDoLoops(func);
        }
    }
    VNF_ConstructDoLoopGraph(func, 1);
    VNF_WalkLoopsHelper(func, func->loops, VNF_TransformToTuple);
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        block->flags &= ~4;
        for (Tuple *t = block->start->next; t != block->end; t = t->next) {
            if (t->flags & 1) {
                Tuple *leaf = t->dst;
                t->field_2c = 0;
                t->field_14 = 0;
                t->size = 0;
                int lists = 0;
                for (; leaf || lists++ == 0 && (leaf = t->src); leaf = leaf->next)
                    leaf->prev = 0;
            }
        }
    }
    tlsContext.tls_f5d5 = false;
    if (tlsContext.profileMode == 2) {
        tlsContext.rebuilding = 0;
        tlsContext.flakyCounts = 1;
    }
    Tuple *end = func->graph->last->end;
    for (Tuple *t = func->graph->first->start->next; t != end;) {
        Tuple *next = t->next;
        if (t->opcode == 0x529)
            Tuple::Remove(t, 0);
        t = next;
    }
    GoptRebuildFlowGraph(func, 0);
}
