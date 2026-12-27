// The main driver of the function inliner: remove the first placeholder pragma when inlining is off, else compute
// the function's inline budget, run DoInline, update floating-point and PGO state, and clear symbol marks.
#include "tuple.h"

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
extern unsigned g_103e7714;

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

struct TlsSymRoot {
    char pad_0[0x10];
    SymBlock *blocks;                               // 0x10
};

struct tagINL_WARNING;

struct ThreadState {
    char pad_0[0xdcb8];
    int field_dcb8;                                 // 0xdcb8
    unsigned line;                                  // 0xdcbc
    char pad_dcc0[0xdcf4 - 0xdcc0];
    int optimizing;                                 // 0xdcf4
    char pad_dcf8[0xdd30 - 0xdcf8];
    int inlining;                                   // 0xdd30
    char pad_dd34[0xeadc - 0xdd34];
    int inlineSize;                                 // 0xeadc
    int field_eae0;                                 // 0xeae0
    char pad_eae4[0xeba0 - 0xeae4];
    int field_eba0;                                 // 0xeba0
    int field_eba4;
    tagINL_WARNING *warningHead;                    // 0xeba8
    tagINL_WARNING **warningTail;                   // 0xebac
    tagINL_WARNING *warningFree;                    // 0xebb0
    int pogoEdited;                                 // 0xebb4
    int field_ebb8;                                 // 0xebb8
    char pad_ebbc[0x1073c - 0xebbc];
    int pogoPhase;                                  // 0x1073c
    char pad_10740[0x108c0 - 0x10740];
    int field_108c0;                                // 0x108c0
    char pad_108c4[0x11534 - 0x108c4];
    TlsSymRoot *symTable;                           // 0x11534
};
extern __declspec(thread) ThreadState tls_0;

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

    if (!g_103e7714 && !InDPStubProcessing()) {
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
        tls_0.field_108c0 = 0;
        return;
    }

    tls_0.field_ebb8 = 0;
    freemem(MP_8);

    for (SymBlock *b = tls_0.symTable->blocks; b; b = b->next) {
        for (Symbol *s = b->symbols; (char *)s < b->end; s = (Symbol *)((char *)s + sizeof(Symbol))) {
            if (s->kind != 0x10)
                s->field_44 = 0;
        }
    }

    tls_0.inlineSize = func->sym->inlineSize;
    tls_0.field_eae0 = -1;
    long budget = (2 * tls_0.inlineSize > 1000) ? (2 * tls_0.inlineSize) : 1000;
    if (budget >= 35000)
        budget = 35000;

    tls_0.inlining = 1;
    tls_0.field_eba0 = 0;
    tls_0.pogoEdited = 0;
    tls_0.warningFree = 0;
    tls_0.warningHead = 0;
    tls_0.warningTail = &tls_0.warningHead;

    if (InlineLog.value)
        printf("\nInlinee for function %s \n", func->sym->name);

    long inlined = DoInline(func, 1, budget, 0, 100000000ULL);

    CallGraphNode *node = func->sym->node;
    __assume(node != 0);                        // keeps the node's address apart from the member's offset
    node->bui.set_hasNoFloat(func->hasNoFloat);

    if (tls_0.pogoEdited) {
        PogoRemoveProbes(func);
        if (FPogoDiagnose.value)
            printf("Former C4951: '%s' has been edited since profile data was collected, function profile data not used.\n",
                   func->sym->name);
        PogoPrint(0x7f, "ERR:\t%s has been edited; Pogo disabled\n", und_name_aux(func->sym, 0, 1));
        tls_0.pogoEdited = 0;
    }

    if (tls_0.pogoPhase == 2 && (FPogoNtoskrnl.value || FPogoKmode.value))
        func->field_70 = 0;

    InlEmitAllWarnings();
    tls_0.inlining = 0;
    freemem(MP_8);
    tls_0.field_dcb8 = func->field_48;

    if (inlined > 0 || tls_0.optimizing) {
        for (SymBlock *b = tls_0.symTable->blocks; b; b = b->next) {
            for (Symbol *s = b->symbols; (char *)s < b->end; s = (Symbol *)((char *)s + sizeof(Symbol))) {
                if (s->kind != 0x10)
                    s->flags_9 &= ~2;
            }
        }
    }

    tls_0.line = 0;
    tls_0.field_108c0 = 0;
}
