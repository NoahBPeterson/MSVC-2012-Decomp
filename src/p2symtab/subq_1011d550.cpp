// consider_initializer: for a symbol whose initializer is being emitted, follow the symbols it
// refers to (records of kinds 2 / 0x12 / 0x14 / 0x1a) and under managed code replace a function
// reference by its descriptor symbol.
#include "fesymbol.h"
#include "callgraph.h"
#include "context.h"
struct tagMOD;
struct tagCALLGRAPHEDGE;

struct Record {
    int kind;
    Record *next;
    unsigned long key;
};

struct initil {
    int kind;
    Record *first;
};

#pragma pack(push, 1)
#pragma pack(pop)

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;     // 0x00
    char field_4[8];
    tagCALLGRAPHNODE *callee;   // 0x0c
};


struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned flags_398;         // 0x398
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;

tagSYMBOL *symlook(unsigned long, tagMOD *);
int to_be_emitted(tagSYMBOL *);
tagSYMBOL *get_nonimport(tagSYMBOL *);
tagSYMBOL *WvmLoGetFuncDescrSym(tagSYMBOL *, unsigned char);
class MTDependencyGraph {
public:
    void MarkForInstantiation(tagSYMBOL *);     // does not read this: the original passes none
};

// Bits read through accessors that assert the pointer after the read: the original extracts each one.
#define BIT_READ(type, bit) \
    static __forceinline type Bit_##bit(tagSYMBOL *s) { type v = s->bit; __assume(s != 0); return v; }
BIT_READ(unsigned char, bit36_1)
BIT_READ(unsigned char, bit36_2)
BIT_READ(unsigned, flag_a)
BIT_READ(unsigned, flag_f)
BIT_READ(unsigned, flag_11)
BIT_READ(unsigned, flag_14)
static __forceinline unsigned KindOf(tagSYMBOL *sym)
{
    unsigned kind = sym->kind;
    __assume(kind <= 0x20);
    return kind;
}
void CgMarkInstantiateAndPropagate(tagSYMBOL *sym, int propagate);

static __forceinline void CgMarkInstantiateAndPropagateHere(tagSYMBOL *sym, int propagate)
{
    if (!Bit_flag_f(sym) || Bit_flag_a(sym) || (sym->instantiationFlags_u & 0x20))
        return;
    if (Ltcg.value && !propagate) {
        if (sym->field_54 && Bit_flag_11(sym))
            ((MTDependencyGraph *)0)->MarkForInstantiation(sym);
        return;
    }
    ((MTDependencyGraph *)0)->MarkForInstantiation(sym);
    if (CGnodes.value && sym->node) {
        for (tagCALLGRAPHEDGE *e = sym->node->callees; e; e = e->next) {
            tagSYMBOL *target = e->callee->symbol;
            if (!target->flag_a && !(target->instantiationFlags_u & 0x20))
                CgMarkInstantiateAndPropagate(target, 0);
        }
    }
}

// @ 0x1011d550 forced 0,1,2,38,3,4,5,6,37,7,16,17,18,20,36,39,8,9,10,11,12,13,14,15,21,22,23,24,28/19,25,26,27,29,30,31,32,33,34,35; conv ?MarkForInstantiation@MTDependencyGraph@@QAEXPAUtagSYMBOL@@@Z dead=0; frame align pad; reg t417 ecx
void __fastcall consider_initializer(tagSYMBOL *s, tagMOD *mod)
{
    if (Bit_bit36_1(s))
        return;
    if (Bit_bit36_2(s))
        return;
    initil *init = s->initializer;
    int is19 = init->kind == 0x19;
    for (Record *p = init->first; p; p = p->next) {
        if (p->kind == 0x12 || p->kind == 2 || p->kind == 0x1a || p->kind == 0x14) {
            tagSYMBOL *sym = symlook(p->key, mod);
            if (sym->kind == 4) {
                if (!is19 && p->kind != 0x1a && (((tagGLOBALSTATE *)tlsContext.module)->flags_398 & 2) && p->kind != 0x14) {
                    if (((unsigned char &)((tagGLOBALSTATE *)tlsContext.module)->flags_398 & 1) || (!Bit_flag_11(sym) && !Bit_flag_14(sym))) {
                        sym = WvmLoGetFuncDescrSym(sym, 1);
                        p->key = sym->hash;
                    }
                }
            }
            unsigned kind = KindOf(sym);
            if ((kind == 4 || kind == 1) && Bit_flag_a(sym))
                sym = get_nonimport(sym);
            to_be_emitted(sym);
            if (sym->kind == 4)
                CgMarkInstantiateAndPropagateHere(sym, 0);
        }
    }
}
