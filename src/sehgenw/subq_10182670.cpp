// build: ltcg /GS
// WvmEhStatesToTryFaults: turn the EH state numbers of the instructions into fault
// try / fault markers.
#include "tuple.h"
#include <intrin.h>
#include <malloc.h>

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
    Tuple *end;
};
struct tagFG {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFG *fg;
    char field_c[0xd8];
    unsigned field_e4;
};
struct EhSymbol {
    char field_0[0x18];
    int state;
};
struct EhTry {
    char field_0[8];
    EhSymbol *symbol;
};
struct EhLink {
    int field_0;
    EhSymbol *handler;
    char field_8[8];
    EhTry *tryInfo;
};
struct SourceState {
    char field_0[0xdcb4];
    int line;
};
struct ThreadBlock {
    char field_0[8];
    SourceState source;
};
__declspec(thread) ThreadBlock tls_0;

void WvmEhRealignClauses(tagFUNC *);
void WvmEhgSetUnknownEhState(tagFUNC *);
void WvmEhgPropagateEhState(tagFUNC *);
Tuple *WvmEhStateChange(Tuple *, int, int);
void WvmPushTCState(int);
void WvmPopTCState();
void WvmSplitTryFault(Tuple *, Tuple *, Tuple *);

// The next three stand here because the original's callers know that they change no register but eax.
__declspec(noinline) Tuple *Tuple::FindNextInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

__declspec(noinline) Tuple *Tuple::FindPrevInstr(Tuple *t)
{
    for (t = t->prev; t; t = t->prev)
        if (t->flags & TUPLE_IS_INSTR)
            return t;
    return 0;
}

__declspec(noinline) int WvmTryEnclosedBy(Tuple *inner, Tuple *outer)
{
    while (inner) {
        if (inner == outer)
            break;
        inner = (Tuple *)inner->field_2c;
    }
    if (!inner)
        return 0;
    return 1;
}

// An instruction to look at again once the states of all instructions are known.
struct LabelNode {
    LabelNode *next;
    Tuple *label;
};

static __forceinline int StateBefore(Tuple *label)
{
    Tuple *p = label;
    do
        p = Tuple::FindPrevInstr(p);
    while (p->opcode == 0x579);
    return p->field_2c;
}

// @ 0x10182670 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,15,16,34,35,36,38,57,18,19,20,21,22,33,27,28,31,32,13,14,17,26,23,24,25,39,40,41,42,43,44,46,47,48,49,53,54,55,56~,37,50,51,52,45/29,30; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg _cur$1 esi
void WvmEhStatesToTryFaults(tagFUNC *f)
{
    LabelNode *list = 0;
    int state = 0;

    WvmEhRealignClauses(f);
    WvmEhgSetUnknownEhState(f);
    if (f->field_e4 & 0x200000)
        WvmEhgPropagateEhState(f);
    int cur = -1;
    Tuple *end = f->fg->last->end;
    Tuple *t = f->fg->first->first->next;
    if (t != end) {
        SourceState *thread = &tls_0.source;
        do {
            Tuple *next = t->next;
            thread->line = 0;
            switch (t->opcode) {
            case 0x590: {
                Tuple *after = Tuple::FindNextInstr(t);
                _ReadWriteBarrier();   // else c2 moves this call behind the next one
                Tuple *before = Tuple::FindPrevInstr(t);
                if (after && before && before->field_2c) {
                    LabelNode *n = (LabelNode *)_alloca(sizeof(LabelNode));
                    n->label = t;
                    n->next = list;
                    list = n;
                }
                break;
            }
            case 0x581:
                Tuple::Remove(t, 0);
                break;
            case 0x54d:
                Tuple::RemoveBranch(t);
                break;
            case 0x57d:
                if (t->field_2c != cur && (f->field_e4 & 0x200000) && t->field_2c != -2) {
                    state = (int)WvmEhStateChange(t, t->field_2c, cur);
                    cur = t->field_2c;
                }
                WvmPushTCState(((EhLink *)t->field_3c)->tryInfo->symbol->state);
                t->field_2c = state;
                break;
            case 0x57e: {
                WvmPushTCState(((EhLink *)t->field_3c)->handler->state);
                t->field_2c = state;
                Tuple *p = Tuple::FindNextInstr(t);
                while (p->opcode == 0x54d)
                    p = Tuple::FindNextInstr(p);
                p->field_2c = state;
                p = Tuple::FindNextInstr(p);
                p->field_2c = state;
                next = p->next;
                break;
            }
            case 0x579:
                t->field_2c = state;
                break;
            default:
                if (t->flags & TUPLE_IS_INSTR) {
                    if (t->field_2c != cur && (f->field_e4 & 0x200000) && t->field_2c != -2) {
                        state = (int)WvmEhStateChange(t, t->field_2c, cur);
                        cur = t->field_2c;
                    }
                    t->field_2c = state;
                    if (t->opcode == 0x57f || t->opcode == 0x589) {
                        WvmPopTCState();
                        t->field_2c = state;
                        Tuple *p = Tuple::FindNextInstr(t);
                        p->field_2c = state;
                        next = p->next;
                    }
                }
                break;
            }
            t = next;
        } while (t != end);
        if (cur != -1) {
            Tuple *last = Tuple::FindPrevLabelOrInstr(f->fg->last->end);
            WvmEhStateChange(last->next, -1, cur);
        }
    }
    int again;
    do {
        again = 0;
        for (LabelNode *l = list; l; l = l->next) {
            Tuple *label = l->label;
            int before = StateBefore(label);
            for (Tuple *ref = label->src; ref && before; ref = ref->next) {
                Tuple *target = *(Tuple **)&ref->type;
                if (target->kind == 0x1d)
                    target = (Tuple *)target->block;
                if (target->opcode == 0x54d || target->opcode == 0x54c)
                    continue;
                if (target->field_2c && WvmTryEnclosedBy((Tuple *)target->field_2c, (Tuple *)before))
                    continue;
                WvmSplitTryFault(label, target, (Tuple *)before);
                again = 1;
                before = StateBefore(label);
            }
        }
    } while (again);
}
