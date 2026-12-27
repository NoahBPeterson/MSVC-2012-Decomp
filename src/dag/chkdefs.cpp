// Checking definitions of a symbol against interfering nodes.
struct tagSYM {
    unsigned typeBits;                   // 0
    char fill_4[8];                      // 4 .. 0xb
    tagSYM *root;                        // 0xc
    char fill_10[0x54];                  // register table stride 0x64
};
struct tagDAGNODE;
struct tagDAGEDGE {
    char fill_0[0x14];                   // 0 .. 0x13
    unsigned short latency;              // 0x14
};
struct tagDAGSYMLIST {
    tagSYM *sym;                         // 0
    tagDAGNODE *node;                    // 4
    tagDAGSYMLIST *next;                 // 8
};
class Tuple {
public:
    char fill_0[0xc];                    // 0 .. 0xb
    unsigned char kind;                  // 0xc
};

extern __declspec(thread) tagDAGSYMLIST *tls_da60;
extern __declspec(thread) tagSYM *tls_113f4;
class TupleType { public: unsigned bits; };
extern TupleType g_103e706c;
extern TupleType g_103e7070;

int __fastcall ItfSymsPartialInterf(tagSYM *a, tagSYM *b);
int __fastcall ItfSymsTotalInterf(tagSYM *a, tagSYM *b);
tagDAGEDGE *__fastcall DagMakeOrUpdateDep(tagDAGNODE *on, tagDAGNODE *node, unsigned mode);
void __fastcall SchmdAdjustRegOutputDepStall(tagSYM *sym, tagDAGEDGE *edge);
void __fastcall SchmdAdjustRegTrueDepStall(tagDAGEDGE *edge, tagSYM *sym, tagSYM *sym2);

enum Dependency { RegFlow = 1, RegOutput = 4, MemFlow = 0x20 };

// @ 0x100e5020 forced 0,16,1,15,2,4,5,6,10,11,14,17,7,8,9,12,13/3; conv ?SchmdAdjustRegOutputDepStall@@YIXPAUtagSYM@@PAUtagDAGEDGE@@@Z dead=0; conv ?SchmdAdjustRegTrueDepStall@@YIXPAUtagDAGEDGE@@PAUtagSYM@@1@Z dead=1
void __fastcall DagChkSymDefs(tagSYM *sym, tagDAGNODE *node, unsigned mode, Tuple *tuple)
{
    for (tagDAGSYMLIST *e = tls_da60; e; e = e->next) {
        if (!ItfSymsPartialInterf(e->sym, sym))
            continue;

        if (mode == RegFlow) {
            tagDAGEDGE *edge = DagMakeOrUpdateDep(e->node, node, RegFlow);
            SchmdAdjustRegTrueDepStall(edge, sym, sym);
        } else if (mode == RegOutput) {
            tagDAGEDGE *edge = DagMakeOrUpdateDep(e->node, node, RegOutput);
            SchmdAdjustRegOutputDepStall(sym, edge);
            if (sym->root == &tls_113f4[353])
                continue;
        } else if (mode == MemFlow) {
            tagDAGEDGE *edge = DagMakeOrUpdateDep(e->node, node, MemFlow);
            edge->latency = 1;
        } else {
            DagMakeOrUpdateDep(e->node, node, mode);
        }

        if (sym->typeBits == g_103e706c.bits || sym->typeBits == g_103e7070.bits) {
            if (tuple->kind == 0x11 || tuple->kind == 0xf)
                return;
        }
        if (ItfSymsTotalInterf(e->sym, sym))
            return;
    }
}
