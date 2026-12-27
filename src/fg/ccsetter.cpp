// build: /Zc:wchar_t-
// Interference between an instruction and the nodes of a condition-code setter.
#include "tuple.h"

struct tagDAGNODE {
    char pad_0[0x1c];
    Tuple *atom;
};
struct tagSYM {
    char pad_0[0xc];
    tagSYM *base;
    char pad_10[8];
    int def;
    char pad_1c[0x48];
};

extern __declspec(thread) tagSYM *tls_113f4;
Tuple *__fastcall ItfDefInRange(Tuple *, Tuple *, Tuple *);
Tuple *__fastcall ItfUseOrDefInRange(Tuple *, Tuple *, Tuple *);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);

// @ 0x1016c070 forced 0,3,5,8,9,6,7,11,12,13,14,15,16,34,17,18,32,33,28,30,35,36,37,38,19,10,20,21,22,23,24,25,26,27,29,31,4/1,2
unsigned char __fastcall FgTupInterferesWithCCSetter(tagDAGNODE *a, tagDAGNODE *b, Tuple *t)
{
    if (!a)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\fg.c", 0xd33);
    if (!b)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\fg.c", 0xd34);
    Tuple *first = a->atom;
    for (Tuple *p = first->src; p; p = p->next)
        if (ItfDefInRange(t, t, p))
            return 1;
    for (Tuple *p = t->src; p; p = p->next)
        if (ItfDefInRange(first, first, p))
            return 1;

    tagDAGNODE *nodes[2] = { a, b };
    for (int i = 0; i < 2; ++i) {
        unsigned char overwritten = 0;
        Tuple *atom = nodes[i]->atom;
        for (Tuple *p = atom->dst; p; p = p->next) {
            // Fetch the condition-code register only for register operands.
            // Keep that same symbol through the range query and forward scan.
            tagSYM *reg;
            if (p->kind == KIND_REG && p->reg->base == (reg = &tls_113f4[353])) {
                if (p->sym->def)
                    return 1;
                if (ItfUseOrDefInRange(t, t, p)) {
                    for (Tuple *q = atom->next; q && q->kind != KIND_LABEL; q = q->next) {
                        if (!(q->flags & TUPLE_IS_INSTR))
                            continue;
                        if (Tuple::FindSrcRegInterf(q, reg))
                            return 1;
                        if (Tuple::FindDstRegInterf(q, reg)) {
                            overwritten = 1;
                            break;
                        }
                    }
                    if (overwritten)
                        break;
                }
            } else if (ItfUseOrDefInRange(t, t, p)) {
                return 1;
            }
        }
    }
    return 0;
}
