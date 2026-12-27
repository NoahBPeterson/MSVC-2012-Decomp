// Drops the profile of a function whose counts no longer add up: removes its probes and the tuples they needed.
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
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
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void Remove(Tuple *, int);
};
struct tagARC;
struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *preds;
    tagARC *succs;
    char field_10[0xc];
    Tuple *first;
    Tuple *end;
};
struct tagARC {
    tagARC *nextSucc;
    tagARC *nextPred;
    tagBLOCK *from;
    tagBLOCK *to;
    int field_10;
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNCINFO {
    char field_0[0xfc];
    unsigned flags;
};
struct BottomUpInformation {
};
struct tagINFO {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x18];
    unsigned char flags;
    char field_21[0x13];
    unsigned char storage;
    char field_35[6];
    unsigned bits;
    char field_3f[0x19];
    tagINFO *info;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagFLOWGRAPH *graph;
};
#define IS_CBRANCH_OP(op) \
    ((op) == 0x54d || ((op) > 0x5bb && (op) < 0x71d && (op) != 0x627 && (op) != 0x63f && \
                        (op) != 0x6ae && (op) != 0x6af))
#define IS_CBRANCH(t) ((t)->field_3c || IS_CBRANCH_OP((unsigned long)(t)->opcode))
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> WpaBUPass;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoDiagnose;
int dbprint(const char *, ...);
void PogoExpandValueProbes(tagFUNC *);
void PogoRemoveProbes(tagFUNC *);
void PogoRemoveIllegalTuples(tagFUNC *);
struct tagSEGINFO { char field_0[0x4c]; unsigned char kind; };
static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
// @ 0x1020d1c0 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void PogoFgInconsistencyAbort(tagFUNC *func)
{
    if (!WpaBUPass.value && State()->profileMode == 2)
        PogoExpandValueProbes(func);
    if (tlsContext.profileMode == 2) {
        ((tagFUNCINFO *)func->sym->info)->flags &= ~0x2000;
        if (!NoCodeGenPass.value && FPogoDiagnose.value)
            dbprint("Former C4962 : '%s' : Profile-guided optimizations disabled because optimizations caused profile data to become inconsistent.\n", func->sym->name);
    }
    tlsContext.profileMode = 0;
    PogoRemoveProbes(func);
    PogoRemoveIllegalTuples(func);
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        if (t->kind == 0x16 && t->opcode == 0x5a5) {
            Tuple::Remove(t, 0);
            break;
        }
    }
    if (tlsContext.separated) {
        Tuple *end = func->graph->last->end;
        Tuple *next;
        for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
            next = t->next;
            if (t->opcode == 0x59f && ((tagSEGINFO *)t->field_28)->kind == 0x20) {
                Tuple::Remove(t, 0);
                tlsContext.separated--;
            }
        }
    }
}
