// consider_initializer: for a symbol whose initializer is being emitted, follow the symbols it
// refers to (records of kinds 2 / 0x12 / 0x14 / 0x1a) and under managed code replace a function
// reference by its descriptor symbol.
#include "context.h"
struct tagMOD;
struct tagCALLGRAPHNODE;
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
struct tagSYMBOL {
    tagSYMBOL *next;            // 0x00
    char *name;                 // 0x04
    tagMOD *module;             // 0x08
    unsigned field_c;           // 0x0c
    char field_10[0x10];
    unsigned flags;             // 0x20
    char field_24[4];
    unsigned hash;              // 0x28
    char field_2c[8];
    unsigned char kind;         // 0x34
    unsigned char field_35;     // 0x35
    unsigned char bit36_0 : 1;  // 0x36
    unsigned char bit36_1 : 1;
    unsigned char bit36_2 : 1;
    unsigned char bit36_3 : 5;
    union {
        initil *initializer;    // 0x37
        unsigned long aliasKey;
    };
    union {
        unsigned long flags_3b; // 0x3b
        struct {
            unsigned long flag_0 : 10;
            unsigned long flag_a : 1;       // 0x400
            unsigned long flag_b : 4;
            unsigned long flag_f : 1;       // 0x8000
            unsigned long flag_10 : 1;
            unsigned long flag_11 : 1;      // 0x20000
            unsigned long flag_12 : 2;
            unsigned long flag_14 : 1;      // 0x100000
            unsigned long flag_15 : 11;
        };
    };
    char field_3f[0x15];
    unsigned field_54;          // 0x54
    tagCALLGRAPHNODE *node;     // 0x58
    unsigned instantiationFlags; // 0x5c
};
#pragma pack(pop)

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;     // 0x00
    char field_4[8];
    tagCALLGRAPHNODE *callee;   // 0x0c
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;     // 0x00
    tagSYMBOL *symbol;          // 0x04
    int field_8;                // 0x08
    tagCALLGRAPHEDGE *callees;  // 0x0c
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
    if (!Bit_flag_f(sym) || Bit_flag_a(sym) || (sym->instantiationFlags & 0x20))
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
            if (!target->flag_a && !(target->instantiationFlags & 0x20))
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
