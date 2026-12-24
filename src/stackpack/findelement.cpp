// build: ltcg /Ot
// Gather the stack symbols referenced by an instruction's source and
// destination lists, including call aliases and profile operands.
#include "tuple.h"

struct tagPAS {
    tagPAS *next;
    tagSYM *sym;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    tagSYM *equiv;
    char field_10[0x28];
    tagPAS *members;
};
struct ProfileOperands {
    char field_0[0x20];
    Tuple *field_20, *field_24, *field_28, *field_2c;
};
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
struct StackState {
    char field_0[0xdcf4 - 8];
    int field_dcf4;
    char field_dcf8[0x1073c - 0xdcf8];
    int profileMode;
};
__declspec(thread) char tls_0[0x10740];
tagPAS *ItfGetPas(unsigned);

class StackPack {
    int field_0;
protected:
    void AddStackElement(tagSYM *, int);
    void FindStackElementInTuple(Tuple *, int);
};

// The link knows these callees: the first two leave edx alone, the third (a stand-in for the body in addelement.cpp)
// does not read its last argument.
#pragma auto_inline(off)
unsigned char Tuple::get_kind() { return kind; }
unsigned long Tuple::get_opcode() { return opcode; }
#pragma auto_inline(on)

__declspec(noinline) void StackPack::AddStackElement(tagSYM *sym, int)
{
    if (sym->members)
        ItfGetPas(field_0 + sym->kind);
}

// @ 0x10091610 forced 0,1,2,8,9,3,4,5,6,7,10,11,12,17,18,13,14,21,24,30,25,22,23,31,15,16,27,28,29~,26,19,20/32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65; counts entry=158872 fill @1=155702 @2=3170 @5=347401 @6=289154 @9=155702 @10=133452 @13=133452 @14=22250 @17=440000 @18=40853 @21=40000 @22=853 @25=20 @26=400000 @29=400000 @30=10 v@1=1:328649,2:6400,4:6400,5:100,6:24600,8:24621,9:71661,10:18422 vflags@1=2 @37=7645 @38=5155 @41=2571 @42=3000 @45=2000 @46=1000 @53=48751 @54=470 @61=373 @62=97 @65=80 @66=30 @69=1 @70=29 @81=18422 @82=0 @89=0 @90=0 @133=0 @134=155702; reg _sym$1#1 ecx
void StackPack::FindStackElementInTuple(Tuple *t, int)
{
    if (t->opcode == 0x577)
        return;
    int pass = 0;
    Tuple *op = t->src;
    for (;;) {
        if (!op) {
            if (pass++)
                break;
            op = t->dst;
            if (!op)
                break;
        }
        StackState *state = (StackState *)(tls_0 + 8);
        if (!state->field_dcf4 || FWvmSafe.value) {
            int opcode = op->opcode;
            if (opcode == 0x4fc || opcode == 0x500)
                op->ud_link = 0;
        }

        switch (op->kind) {
        case 2:
        case 3: {
            tagSYM *sym = op->sym->equiv;
            if (sym->kind == 4 || sym->kind == 3 || sym->kind == 5)
                AddStackElement(sym, 0);
            break;
        }
        case 5:
        case 6: {
            tagSYM *ref = op->indirectSym;
            if (ref) {
                tagSYM *sym = ref->equiv;
                if (sym) {
                    if (sym->kind == 4 || sym->kind == 3 || sym->kind == 5)
                        AddStackElement(sym, 0);
                }
            }
            break;
        }
        case KIND_PAS:
            if (t->get_kind() == 0x15 && t->get_opcode() == 0x555) {
                tagPAS *p = ItfGetPas(op->field_24);
                tagPAS *outer = 0;
                while (p) {
                    tagSYM *sym = p->sym;
                    if (sym->kind == 12) {
                        outer = p;
                        p = sym->members;
                        if (!p) {
                            p = outer->next;
                            continue;
                        }
                        sym = p->sym;
                    }
                    sym = sym->equiv;
                    if (sym->kind == 3 || sym->kind == 4 || sym->kind == 5)
                        AddStackElement(sym, 0);
                    p = p->next;
                    if (!p && outer) {
                        p = outer->next;
                        outer = 0;
                    }
                }
            }
            break;
        }
        op = op->next;
    }

    // The profile subsystem uses a thread-state base eight bytes into TLS.
    StackState *state = (StackState *)(tls_0 + 8);
    __assume(state != 0);
    if (state->profileMode != 1)
        return;

    tagSYM *a, *b;
    if (t->kind == 0x11 && (t->field_3c || (unsigned)t->opcode == 0x54d ||
            ((unsigned)t->opcode > 0x5bb && (unsigned)t->opcode < 0x71d && (unsigned)t->opcode != 0x627 && (unsigned)t->opcode != 0x63f &&
             (unsigned)t->opcode != 0x6ae && (unsigned)t->opcode != 0x6af))) {
        ProfileOperands *profile = (ProfileOperands *)t->reg;
        if (!profile || !profile->field_28)
            return;
        a = profile->field_20->sym;
        b = profile->field_24->sym;
    } else if (t->kind == 0xe) {
        ProfileOperands *profile = (ProfileOperands *)t->reg;
        if (!profile || !profile->field_20)
            return;
        a = profile->field_28->sym;
        b = profile->field_2c->sym;
    } else {
        return;
    }
    if (a) {
        AddStackElement(a, 0);
        AddStackElement(b, 0);
    }
}
