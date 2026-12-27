// build: /O2
// LoLegalize: replace the machine operands of a tuple and run the legalization helpers.
#include "tuple.h"
#include "context.h"

struct tagFUNC {
    char field_0[0xe4];
    unsigned field_e4;          // 0xe4
};
// Which destination and which source of an instruction have to be the same operand, counted from 1.
struct OpeqPair {
    int dst;
    int src;
};
struct LOOPEQS {
    OpeqPair pairs[2];
};

extern const __int64 Opcode_dope[];
#include "operandrules.h"

Tuple *__fastcall LoMdReplaceOperand(Tuple *t, Tuple *op,
                                     Tuple *(__fastcall *replace)(Tuple *, Tuple *, Tuple *));
Tuple *__fastcall LoMdLoadOprToReg(Tuple *t, Tuple *operand);
int __fastcall LoMdGetOpeqPairs(Tuple *t, LOOPEQS *out);
unsigned long __fastcall LoMOVorLEA(Tuple *t);
void __fastcall LoRiscifyIndir(Tuple *instr, Tuple *t, Tuple *from);
void __fastcall LoMdLegalizeSimpleInstr(Tuple *t);
void __fastcall LoMdLegalizeNotSimpleInstr(Tuple *t);
void __fastcall PogoMdLegalize(Tuple *t);

// The source of `t` that is the same leaf as `operand`.
static __forceinline Tuple *FindSameSrc(Tuple *t, Tuple *operand)
{
    for (Tuple *src = t->src; src; src = src->next) {
        if (!Tuple::CmpLeafs(src, operand))
            return src;
    }
    return 0;
}

// @ 0x10145ae0 forced 0,1,2,3,9,10,11,12,19,20,21,23,36,38,41,22,13,14,16,17,18,24,25,27,30,31,32,33,34,35~,4,5,6,7,8,15,26~,28,29/37,39,40; frame align on; speed on; reg t edi; prio t first; reg n ebx; prio n first; reg p esi; prio p first; reg idx ebx; prio idx first; reg src esi; prio src first; reg k eax; reg t471 ecx; reg s29 edx; order 14 2 < 4
void __fastcall LoLegalize(Tuple *t)
{
    unsigned op = t->opcode;
    if (op == 0 || op >= 0x4f5)
        return;
    Tuple *p = t->dst;
    while (p) {
        if (p->kind == 6) {
            LoRiscifyIndir(t, p, FindSameSrc(t, p));
        }
        p = LoMdReplaceOperand(t, p, Tuple::ReplaceDst)->next;
    }
    p = t->src;
    while (p) {
        if (p->kind == 6 || p->kind == 5) {
            if (p->src && p->src->kind != 1)
                p->src = LoMdLoadOprToReg(t, p->src);
            if (p->dst && p->dst->kind != 1)
                p->dst = LoMdLoadOprToReg(t, p->dst);
        }
        p = LoMdReplaceOperand(t, p, Tuple::ReplaceSrc)->next;
    }
    unsigned idx = op * sizeof(OperandRules);        // the bytes need the product in a variable
    if (((const OperandRules *)((const char *)g_10006908 + idx))->kind == 0)
        LoMdLegalizeSimpleInstr(t);
    else
        LoMdLegalizeNotSimpleInstr(t);
    if (Opcode_dope[t->opcode] & 0x40) {
        LOOPEQS eqs;
        int n = LoMdGetOpeqPairs(t, &eqs);
        while (n > 0) {
            int k = eqs.pairs[n - 1].src;
            --n;
            Tuple *src = t->src;
            while (--k > 0)
                src = src->next;
            Tuple *dst = t->dst;
            for (int k = eqs.pairs[n].dst - 1; k > 0; --k)
                dst = dst->next;
            if (Tuple::CmpLeafs(dst, src) != 0) {
                if ((Opcode_dope[t->opcode] & 0x1000) && src == t->src &&
                    Tuple::CmpLeafs(dst, src->next) == 0) {
                    Tuple::SwapSrcs(t);
                    break;
                }
                src = LoMdLoadOprToReg(t, src);
                Tuple *u = Tuple::MakeUnary(LoMOVorLEA(src), dst->type, dst, src,
                                            Tuple::InsertAfter, t);
                Tuple::ReplaceAndUnlinkDst(t, dst, src);
                Tuple::Free(dst);
            }
        }
    }
    if (tlsContext.profileMode != 0 && (tlsContext.func->field_e4 & 0x20000) == 0)
        PogoMdLegalize(t);
}
