// The main driver of the function inliner: remove the first placeholder pragma when inlining is off, else compute
// the function's inline budget, run DoInline, update floating-point and PGO state, and clear symbol marks.
#include "tuple.h"
#include "context.h"
#include "mainmod.h"

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered;
extern AccessControlled<int, ValidateNoWorkerWrite> InlineLog;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoDiagnose;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNtoskrnl;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoKmode;

extern "C" __declspec(dllimport) int __cdecl printf(const char *, ...);

enum tagMEMPOOL { MP_8 = 8 };
void freemem(tagMEMPOOL);

class BottomUpInformation {
public:
    void set_hasNoFloat(bool value);
};

struct CallGraphNode {
    char pad_0[0x50];
    BottomUpInformation bui;                        // 0x50
};

struct tagSYMBOL {
    int field_0;
    const char *name;                               // 0x4
    char pad_8[0x50];
    CallGraphNode *node;                            // 0x58
    int field_5c;
    unsigned short inlineSize;                      // 0x60
};

struct BlockHead {
    char pad_0[0x1c];
    Tuple *firstTuple;                              // 0x1c
    Tuple *lastTuple;                               // 0x20
};

struct FlowGraph {
    BlockHead *firstBlock;                          // 0x0
    BlockHead *lastBlock;                           // 0x4
};

struct tagFUNC {
    tagSYMBOL *sym;                                 // 0x0
    int field_4;
    FlowGraph *flowGraph;                           // 0x8
    char pad_c[0x48 - 0xc];
    int field_48;                                   // 0x48
    char pad_4c[0x70 - 0x4c];
    int field_70;                                   // 0x70
    char pad_74[0xe4 - 0x74];
    unsigned flags_lo : 7;                          // 0xe4
    unsigned hasNoFloat : 1;
};

struct Symbol {
    char pad_0[8];
    unsigned char kind;                             // 0x8
    unsigned char flags_9;                          // 0x9
    char pad_a[0x44 - 0xa];
    unsigned field_44;                              // 0x44
    char pad_48[0x64 - 0x48];
};

struct SymBlock {
    SymBlock *next;                                 // 0x0
    char *end;                                      // 0x4
    char pad_8[4];
    Symbol symbols[1];                              // 0xc
};

struct tagBESYMTAB {
    char pad_0[0x10];
    SymBlock *blocks;                               // 0x10
};

struct tagINL_WARNING;

int InDPStubProcessing();
long DoInline(tagFUNC *, int, long, int, unsigned __int64);
void PogoRemoveProbes(tagFUNC *);
char *und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);
void InlEmitAllWarnings();

// @ 0x100969c0 forced 0,4,21,22,23,42,43,46,45,1,3,5,6,7,8,10,12,14,26,29,30,31,16,17,18,19,20,32,33,2,34,35,36,37,38,9,44,11/13,15,24,39,25,27,40,41,28; counts entry=1000 fill; speed off; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; cse L32#9 off; cse L32#10 off; cse L41#4 off
void Inline(tagFUNC *func)
{
    if (MSILLowered.value)
        return;

    if (!MainMod.field_34c && !InDPStubProcessing()) {
        FlowGraph *fg = func->flowGraph;
        Tuple *end = fg->lastBlock->lastTuple;
        for (Tuple *t = fg->firstBlock->firstTuple->next; t != end; ) {
            Tuple *next = t->next;
            if (t->kind == 0x16 && t->opcode == 0x59a) {
                Tuple::Remove(t, 0);
                break;
            }
            t = next;
        }
        tlsContext.tls_108c0 = 0;
        return;
    }

    tlsContext.tls_ebb8 = 0;
    freemem(MP_8);

    for (SymBlock *b = tlsContext.symtab->blocks; b; b = b->next) {
        for (Symbol *s = b->symbols; (char *)s < b->end; s = (Symbol *)((char *)s + sizeof(Symbol))) {
            if (s->kind != 0x10)
                s->field_44 = 0;
        }
    }

    tlsContext.inlineSize = func->sym->inlineSize;
    tlsContext.instrCount = -1;
    long budget = (2 * tlsContext.inlineSize > 1000) ? (2 * tlsContext.inlineSize) : 1000;
    if (budget >= 35000)
        budget = 35000;

    tlsContext.compilingInlinee = 1;
    tlsContext.baseDepth = 0;
    tlsContext.pogoEdited = 0;
    tlsContext.warningFree = 0;
    tlsContext.warningHead = 0;
    tlsContext.warningTail = &tlsContext.warningHead;

    if (InlineLog.value)
        printf("\nInlinee for function %s \n", func->sym->name);

    long inlined = DoInline(func, 1, budget, 0, 100000000ULL);

    CallGraphNode *node = func->sym->node;
    __assume(node != 0);                        // keeps the node's address apart from the member's offset
    node->bui.set_hasNoFloat(func->hasNoFloat);

    if (tlsContext.pogoEdited) {
        PogoRemoveProbes(func);
        if (FPogoDiagnose.value)
            printf("Former C4951: '%s' has been edited since profile data was collected, function profile data not used.\n",
                   func->sym->name);
        PogoPrint(0x7f, "ERR:\t%s has been edited; Pogo disabled\n", und_name_aux(func->sym, 0, 1));
        tlsContext.pogoEdited = 0;
    }

    if (tlsContext.profileMode == 2 && (FPogoNtoskrnl.value || FPogoKmode.value))
        func->field_70 = 0;

    InlEmitAllWarnings();
    tlsContext.compilingInlinee = 0;
    freemem(MP_8);
    tlsContext.tls_dcb8 = func->field_48;

    if (inlined > 0 || tlsContext.optimizing) {
        for (SymBlock *b = tlsContext.symtab->blocks; b; b = b->next) {
            for (Symbol *s = b->symbols; (char *)s < b->end; s = (Symbol *)((char *)s + sizeof(Symbol))) {
                if (s->kind != 0x10)
                    s->flags_9 &= ~2;
            }
        }
    }

    tlsContext.line = 0;
    tlsContext.tls_108c0 = 0;
}
