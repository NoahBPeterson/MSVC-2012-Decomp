// ECGExamineFunc: walk a function's instruction list, count what the extended call graph
// records, and note whether a call/address pattern was seen.
#include "symbol.h"
#include "tuple.h"
#include "fesymbol.h"
#include "func.h"
struct tagSYMBOL;
struct tagFUNCDATA;
struct tagCALLGRAPHNODE;



#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xcf];
    int field_cf;               // 0xcf
    int field_d3;               // 0xd3
    char field_d7[0x25];        // 0xd7..0xfb
    unsigned field_fc_0 : 10;
    unsigned field_fc_10 : 1;    // 0xfc bit 10
    unsigned field_fc_11 : 21;
};
#pragma pack(pop)


#pragma pack(push, 1)
#pragma pack(pop)

struct InstrNode {
    int field_0;
    Tuple *tuple;               // 0x04
};
struct InstrList {
    char field_0[0x1c];
    InstrNode *first;           // 0x1c
    Tuple *last;                // 0x20
};
struct tagFUNCDATA {
    InstrList *field_0;         // 0x00
    InstrList *field_4;         // 0x04
};

int __fastcall MscNumFormalParameters(tagSYMBOL *);

// Whether an instruction counts towards the size of the function: not the ones that make no code.
static __forceinline int IsCounted(Tuple *t)
{
    unsigned long op = t->opcode_u32;
    unsigned char labKind;
    if (op == 0x547) {
        if (!Tuple::HasBranchLabel(t))
            return 1;
        Tuple *lab = t;
        do {
            lab = Tuple::FindNextLabelOrInstr(lab);
            if (!lab)
                return 1;
            labKind = lab->Kind();
        } while (labKind == 0x14);
        // a branch to the very next instruction
        return !(labKind == 0x1a && ((tagSYM *)t->src->sym)->label == lab);
    }
    if (op == 0x514)
        return 0;
    if (op == 0x528) {
        Tuple *lab = Tuple::FindNextLabelOrInstr(t);
        return !(lab && (labKind = lab->Kind()) == 0x11);
    }
    if (op > 0x54c)
        return op > 0x54e && op != 0x58d;
    return 1;
}

// The kind and the bit 15 of a symbol, as the checks read them.
static __forceinline int SymKind(const tagSYMBOL *sym)
{
    int k = sym->kind;
    __assume(k != 0);
    return k;
}
static __forceinline unsigned SymFlag15(const tagSYMBOL *sym)
{
    unsigned f = sym->field_3b_15;
    __assume(f <= 1);
    return f;
}

// @ 0x101875c0 forced 0,1,7,8,9,26,27,28,45,10,11,12,3,2,4,5,6,13,14,19,20,36,37,59,21,15,16,17,18,38,22,23,24,25,33,34,35,43,44,29,30,31,32,41,42,46,47,54/39,48,40,49,50,55,51,52,53,56,57,58~; counts entry=1000 fill; speed off; reg _count$1 ebx; prio _count$1 first; prio _next$1 4; prio _t$1 3; reg _t$1 esi; prio _extra$1 2; reg _extra$1 edi; reg _call$1 edx; reg _next$1 edi; reg t477 eax; reg t482 eax
void __fastcall ECGExamineFunc(tagFUNC *func, tagCALLGRAPHNODE *node)
{
    node->field_d3 = MscNumFormalParameters(func->symbol) + 1;
    int seen = 0;
    int count = 0;
    Tuple *last = ((tagFUNCDATA *)func->flowGraph)->field_4->last;
    Tuple *next;
    for (Tuple *t = ((tagFUNCDATA *)func->flowGraph)->field_0->first->tuple; t != last; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        unsigned char kind = t->kind;
        if (kind != 0x14 && IsCounted(t))
            count++;
        if (kind == 0xe) {
            tagSYMBOL *call = Tuple::GetCallFeSym(t);
            if (call && SymKind(call) == 4 && SymFlag15(call) && (call->field_5c & 0x2000)) {
                int extra = call->node->field_cf - 1;
                if (extra < 0)
                    extra = 0;
                int formals = -1 - MscNumFormalParameters(call);
                __assume(formals != 0); // both only keep the two sums apart
                extra += formals;
                __assume(extra != 0x7fffffff);
                count += extra;
                if (count < 0)
                    count = 0;
            }
        }
        if (seen == 0) {
            if ((t->kind == 0x11 && (t->flags3 != 0 || t->opcode_u32 == 0x54d ||
                                 (t->opcode_u32 > 0x5bb && t->opcode_u32 < 0x71d && t->opcode_u32 != 0x627 &&
                                  t->opcode_u32 != 0x63f && t->opcode_u32 != 0x6ae && t->opcode_u32 != 0x6af))) ||
                t->kind == 0x14 || t->kind == 0x12 || t->kind == 0x13)
                seen = 1;
        }
    }
    node->field_cf = count;
    node->field_fc_10 = seen == 0;
}
