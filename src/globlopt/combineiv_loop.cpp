// Combining induction variables in a loop (globlopt.obj).
#include "tuple.h"
#include "context.h"

struct tagLOOP;
struct tagGOPTLIST;

struct IVBlock {
    char pad_0[0x1c];
    Tuple *first;                           // 0x1c
    Tuple *last;                            // 0x20
};

struct tagLOOP {
    char pad_0[0x10];
    IVBlock *preheader;                     // 0x10
};

struct IVSym {
    char pad_0[0x20];
    unsigned field_20;                      // 0x20
    char pad_24[0x3c];
    tagGOPTLIST *uses;                      // 0x60
};

struct IVCombineData {
    Tuple *tuple;                           // 0x00
    IVSym *sym;                             // 0x04
    Tuple *field_8;                         // 0x08
    tagBLOCK *block;                        // 0x0c
    unsigned char field_10;                 // 0x10
    unsigned char isLiveOut;                // 0x11
    int useCount;                           // 0x14
    unsigned char field_18;                 // 0x18

    IVCombineData(Tuple *t);
};

tagGOPTLIST *__fastcall LoptFindCandidates(tagLOOP *loop, int kind);
void __fastcall LoptCalcClear();
Tuple *__fastcall LoptGetCandidate();
Tuple *__fastcall LoptGetScratch();
void __fastcall LoptAddCandidate(Tuple *t);
void __fastcall LoptAddScratch(Tuple *t);
int __fastcall GoptListCount(tagGOPTLIST *list);
bool __fastcall LoptCombineInductionVariables(tagLOOP *loop, tagFUNC *func,
                                              IVCombineData &a, IVCombineData &b, bool flag);

// @ 0x1015f1c0 forced 0,31,1,27,28,30,29,2,3,4,5,6,8,10,13,14,15,16,17,18,32,33,34,36,37,35,7,25,24,26,11,12,19,20,22,21,23~,9~; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; tailmerge L45,L54#1 off; prio _b8$1 first; reg _b8$1 ebx; reg t429 eax; prio t430 last; reg _cand1$1 edi; spill _a$1; spill _a$2; spill _changed$1; reg _a$3 al; reg _a$4 al
unsigned char __fastcall LoptCombineInductionVariables(tagLOOP *loop, tagFUNC *func)
{
    tlsContext.tls_ddc0 = 0;
    tlsContext.tls_ddc4 = 0;
    tlsContext.tls_ddc8 = 0;
    tlsContext.tls_ddcc = 0;
    ((int &)tlsContext.tls_ddd0) = -1;
    ((int &)tlsContext.tls_ddd4) = -1;
    unsigned char changed = 0;

    LoptFindCandidates(loop, 4);
    LoptCalcClear();

    for (;;) {
        Tuple *cand1 = LoptGetCandidate();
        if (!cand1)
            break;

        IVCombineData a(cand1);
        a.useCount = GoptListCount(a.sym->uses);

        for (;;) {
            Tuple *cand2 = LoptGetCandidate();
            if (!cand2)
                break;

            IVCombineData b(cand2);
            if (cand1->type.IsCompatibleWith(cand2->type)) {
                Tuple *b8 = b.field_8;
                Tuple *bSrc = b8->src->next;
                if (Tuple::CmpLeafs(a.field_8->src->next, bSrc) == 0 &&
                    a.field_8->opcode == b8->opcode &&
                    a.block == b.block &&
                    !(a.isLiveOut && b.isLiveOut) &&
                    !(a.field_10 && b.field_10)) {
                    if ((a.useCount > b.useCount || a.isLiveOut || a.field_10) &&
                        tlsContext.tls_dd88 != b.sym->field_20) {
                        bool combined = LoptCombineInductionVariables(loop, func, a, b, false);
                        if (a.field_18 || b.field_18) {
                            changed = 1;
                            if (a.field_18)
                                break;
                        }
                        if (combined)
                            continue;
                    } else if (tlsContext.tls_dd88 != a.sym->field_20) {
                        bool combined = LoptCombineInductionVariables(loop, func, b, a, true);
                        if (a.field_18 || b.field_18) {
                            changed = 1;
                            if (a.field_18)
                                break;
                        }
                        if (!combined)
                            LoptAddScratch(cand2);
                        continue;
                    }
                }
            }
            LoptAddScratch(cand2);
        }

        for (Tuple *s = LoptGetScratch(); s; s = LoptGetScratch())
            LoptAddCandidate(s);
    }

    LoptCalcClear();
    IVBlock *pre = loop->preheader;
    Tuple *end = pre->last;
    for (Tuple *cur = pre->first->next, *next; cur != end; cur = next) {
        unsigned char state = *((unsigned char *)cur + 0x25);
        next = cur->next;
        if (state == 9 || state == 0x10)
            Tuple::Remove(cur, 0);
    }
    return changed;
}
