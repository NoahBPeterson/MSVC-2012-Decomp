#include "accessors.h"
CHECKED_READ(blocks)
CHECKED_READ(field_58)
// Reads the tuples of one function and runs the first optimisations on them.
struct tagSYMBOL {
    char field_0[0x58];
    int field_58;
};
struct tagCALLGRAPHNODE;
class MTDependencyGraph {
public:
    void MarkCalleesBottomupSafe(tagSYMBOL *);
};
template<class T, class V> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<MTDependencyGraph *, ValidateNoWorkerWrite> g_MTDependencyGraph;
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    static void RemoveEx(Tuple *);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct tagBLOCKS {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCKS *blocks;
    char field_c[0xd8];
    unsigned field_e4_0 : 29;
    unsigned preLowered : 1;
    unsigned field_e4_30 : 2;
    unsigned field_e8;
};
struct TLSSTATE { char field_0[0xdcec]; int preLowerOpts; };
extern __declspec(thread) TLSSTATE tls_8;
struct TLSBLOCK { char field_0[0xdccc]; tagFUNC *func; };
extern __declspec(thread) TLSBLOCK tls_0;
void ModStartFunction(tagSYMBOL *);
void startproc(tagSYMBOL *);
void PogoFunctionInit(tagSYMBOL *);
void SSMarkIsBottomUpSafe(tagSYMBOL *);
tagFUNC *dop2_GetInitialTuples();
void dop2_InitialOptsAndSetup(tagFUNC *);
int dop2_PreLowerGlobalOpts(tagFUNC *);
void EmitClearEmitList();
// @ 0x10094830 forced 0,3,5,10,12,13,14,22,23,24,25,15,16,17,18,19,20,21,1,2,11/4,6,7,8,9; conv ?MarkCalleesBottomupSafe@MTDependencyGraph@@QAEXPAUtagSYMBOL@@@Z dead=0; prio _lowered$1 first
tagFUNC *ReadFunction(tagSYMBOL *sym)
{
    if (CGnodes.value && Read_field_58(sym)) {
        g_MTDependencyGraph.value->MarkCalleesBottomupSafe(sym);
        SSMarkIsBottomUpSafe(sym);
    }
    ModStartFunction(sym);
    startproc(sym);
    if (PogoMasterFlag.value)
        PogoFunctionInit(sym);
    tagFUNC *func = dop2_GetInitialTuples();
    if (!func) {
        if (!tls_0.func || !(tls_0.func->field_e8 & 0x400000))
            EmitClearEmitList();
        return 0;
    }
    dop2_InitialOptsAndSetup(func);
    int lowered = 0;
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    if (state->preLowerOpts)
        lowered = dop2_PreLowerGlobalOpts(func);
    {
        Tuple *end = Read_blocks(func)->last->last;
        for (Tuple *t = Read_blocks(func)->first->first->next, *next; t != end; t = next) {
            next = t->next;
            if (t->kind == 0x16) {
                int op = t->opcode;
                if (op == 0x5b0 || op == 0x5b1 || op == 0x5b2 || op == 0x5b3 || op == 0x5b4 || op == 0x5b5)
                    Tuple::RemoveEx(t);
            }
        }
    }
    func->preLowered = lowered;
    return func;
}
