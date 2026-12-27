// build: /Zc:wchar_t-
// cg.obj: numbers the call-graph nodes and groups cycles into SCCs (Tarjan).
struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE;
struct tagSYMBOL;

struct tagCGNLIST {
    tagCALLGRAPHNODE **nodes;
    long top;
    unsigned long capacity;
};

struct tagCGNSCC {
    tagCGNLIST nodes;
    tagCGNSCC *next;
};

struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *next;                 // 0
    tagCALLGRAPHEDGE *callerNext;           // 4
    tagCALLGRAPHNODE *caller;               // 8
    tagCALLGRAPHNODE *callee;               // 0xc
    void *callSites;                       // 0x10
    unsigned char field_14;                // 0x14
};

struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;                 // 0
    tagSYMBOL *symbol;                     // 4
    char field_8[4];
    tagCALLGRAPHEDGE *callees;              // 0xc
    tagCALLGRAPHEDGE *callers;              // 0x10
    char field_14[0x38];
    tagCGNSCC *field_4c;                    // 0x4c
    char field_50[0x3c];
    union {
        unsigned field_8c;                  // 0x8c
        struct {
            unsigned index : 31;
            unsigned field_8c_31 : 1;
        };
    };
    union {
        unsigned field_90;                  // 0x90
        struct {
            unsigned low : 31;
            unsigned down : 1;
        };
    };
    unsigned short field_94;                // 0x94
    char field_96[0x66];
    union {
        unsigned flags_fc;                  // 0xfc
        struct {
            unsigned field_fc_0 : 2;
            unsigned sccState : 2;
            unsigned field_fc_4 : 28;
        };
    };
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e5f50;
extern __declspec(noreturn) void __fastcall assert(const unsigned short *msg, int line);
void CgNodeStackPush(tagCGNLIST *stack, tagCALLGRAPHNODE *node);
tagCGNSCC *CgAddNewCgnScc();

// @ 0x1013ae30 forced 0,2,14,3,4,6,7,13,15,19,20,21,5,8,9,11,12,10,16,17,18/1
void __fastcall CgIdentifySccNode(tagCALLGRAPHNODE *node, tagCGNLIST *stack)
{
    const unsigned mask = 0x7fffffff;
    node->flags_fc = (node->flags_fc & ~4u) | 8u;
    node->index = g_103e5f50.value;
    node->low = mask;
    if (++g_103e5f50.value >= mask)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\cg.c", 0x50f);
    node->field_8c_31 = 0;
    node->down = 0;
    node->field_4c = 0;
    node->field_94 = 0;
    CgNodeStackPush(stack, node);
    for (tagCALLGRAPHEDGE *edge = node->callees; edge; edge = edge->next) {
        if (edge->field_14 & 1)
            continue;
        edge->field_14 &= ~0x10;
        if (edge->callee->sccState == 0)
            CgIdentifySccNode(edge->callee, stack);
        if (edge->callee->sccState == 1) {
            edge->field_14 |= 0x10;
            node->down = 1;
            tagCALLGRAPHNODE *callee = edge->callee;
            if (callee->field_4c) {
                callee->field_8c_31 = 1;
                callee->field_94++;
            }
        } else {
            if (node->low > edge->callee->index)
                node->low = edge->callee->index;
            if (node->low > edge->callee->low)
                node->low = edge->callee->low;
        }
    }
    if (node->index == node->low) {
        tagCGNSCC *scc = CgAddNewCgnScc();
        tagCALLGRAPHNODE *n;
        do {
            n = stack->nodes[stack->top--];
            n->flags_fc = (n->flags_fc & ~8u) | 4u;
            CgNodeStackPush(&scc->nodes, n);
            n->field_4c = scc;
        } while (n != node);
    } else if (node->index < node->low) {
        tagCALLGRAPHNODE *n = stack->nodes[stack->top--];
        n->flags_fc = (n->flags_fc & ~8u) | 4u;
    }
}
