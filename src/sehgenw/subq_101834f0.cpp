// SEH post-processing of a function's EH markers (ComEhPostprocess, sehgenw.obj).
#include "tuple.h"

#include <intrin.h>

struct tagBLOCK;
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;      // +8
    char field_c[0x3c];
    int lineBase;           // +0x48
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;           // +0x1c
    Tuple *last;            // +0x20
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[2];
    tagSYM *base;
    int field_10, field_14;
    Tuple *definition;
    char field_1c[0x1b];
    Tuple *target;          // +0x37
    int state;              // +0x3b
};
#pragma pack(pop)

struct _eh_info;
struct CatchInfo {
    CatchInfo *next;          // +0
    char field_4[8];
    tagSYM *field_c;        // +0xc
    char field_10[4];
    tagSYM *field_14;       // +0x14
    char field_18[8];
    Tuple *scopeExit;       // +0x20
    int field_24;           // +0x24
    int stateHigh;          // +0x28
    int stateLow;           // +0x2c
};
struct _finally_info {
    char field_0[0x10];
    Tuple *scopeExit;       // +0x10
    int stateHigh;          // +0x14
    int stateLow;           // +0x18
};
struct _eh_try_info {
    char field_0[8];
    _eh_info *info;         // +8
    char field_c[4];
    int tryLow;             // +0x10
    int tryHigh;            // +0x14
    char field_18[0x28];    // 0x18..0x40
    _finally_info *finally;     // +0x40
    char field_44[4];
    Tuple *scopeExit;       // +0x48
};
struct _eh_info {
    char field_0[0x10];
    unsigned kindFlags;     // +0x10
    char field_14[4];
    int parentState;        // +0x18
    char field_1c[0x18];
    tagFUNC *funclet;       // +0x34
};
struct tagEXCEPTINFO {
    CatchInfo *f00;           // +0
    _eh_info *f04;            // +4
    _finally_info *f08;         // +8
    void *f0c;              // +0xc
    _eh_try_info *f10;             // +0x10
};
struct TCF {
    void *info;
    int kind;
    TCF *next;
};
struct ModuleState {
    char field_0[0x388];
    unsigned char flags;
};
// The thread state this file reads, at the offsets the code uses (tls_0 is offset 0 of the block).
struct ThreadBlock {
    char field_0[0x850];
    ModuleState *module;            // +0x850
    char field_854[0xdcb0 - 0x854];
    int absLine;                    // +0xdcb0
    char field_dcb4[8];
    int line;                       // +0xdcbc
    char field_dcc0[0xdd48 - 0xdcc0];
    int defaultTryLevel;            // +0xdd48
    char field_dd4c[0x129a4 - 0xdd4c];
    TCF *tcfStack;                  // +0x129a4
    TCF *tcfFree;                   // +0x129a8
};
__declspec(thread) ThreadBlock tls_0;

struct CaseNode {
    int field_0;
    CaseNode *next;         // +4
    char field_8[0x10];
    Tuple *target;          // +0x18

    int TargetState()
    {
        _ReadWriteBarrier();   // the original walks to the state again for each comparison
        return target->indirectSym->state;
    }
};

extern TupleType g_103fa154, g_103fa158;

void ComEhRecalcStates(tagFUNC *);
void TCFpushTry(_eh_try_info *);
void TCFpushCatch(tagEXCEPTINFO *);
void TCFpushFinally(_finally_info *);
_finally_info *TCFinFinally();
_eh_try_info *TCFinTry();
tagEXCEPTINFO *TCFinCatch();
void ExceptInsertScopeExit(Tuple *, Tuple *, Tuple *, Tuple *);
_eh_info *get_ehinfo(int);
void ClearLinenumbers(Tuple *, Tuple *);
enum tagMEMPOOL { Pool0 };
tagSYMBOL *newlabel();
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);

// A 64-bit constant. The original stores the high half on the stack and never reads it, hence the volatile.
struct StateValue {
    int low;
    volatile int high;
};

static __forceinline void SetLine(tagFUNC *f, Tuple *t)
{
    tls_0.line = t->line;
    unsigned short line = t->line;
    if (line)
        tls_0.absLine = (int)line + f->lineBase;
}

static __forceinline Tuple *OuterExit(_eh_try_info *tr)
{
    return tr && tr->finally ? tr->finally->scopeExit : 0;
}

// @ 0x101834f0 open 94% regalloc: with prio _high$1 last, prio _state$1#2 last, reg _line$1 ecx, reg _n$1 ecx, reg _line$1#2 edx and ftail L30#1 off, what is left besides the block order is where low is stored (the original keeps low in ecx and stores it in each clause, ours stores it once after them), the copy `mov esi, eax` of e in case 0x581 (eax first, then stored and moved; ours loads esi) and the slots that follow. A climb over all single reg, prio, spill and flow lines found nothing more
void ComEhPostprocess(tagFUNC *f)
{
    ComEhRecalcStates(f);
    tls_0.tcfFree = 0;
    tls_0.tcfStack = 0;
    _finally_info *fin = 0;
    tagEXCEPTINFO *cat = 0;
    _eh_try_info *tr = 0;
    Tuple *end = f->blocks[1]->last;
    Tuple *next;
    for (Tuple *t = f->blocks[0]->first->next; t != end; t = next) {
        next = t->next;
        SetLine(f, t);
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        switch (t->opcode) {
        case 0x547:
        case 0x54e:
        case 0x54f:
        case 0x551: {
            int low, high;
            Tuple *scope;
            if (tr) {
                high = tr->tryHigh;
                low = tr->tryLow;
                scope = tr->scopeExit;
            } else if (cat) {
                CatchInfo *c = cat->f00;
                high = c->stateHigh;
                low = c->stateLow;
                scope = c->scopeExit;
            } else if (fin) {
                low = fin->stateLow;
                high = fin->stateHigh;
                scope = fin->scopeExit;
            } else
                break;
            if (t->opcode == 0x551) {
                CaseNode *first = (CaseNode *)t->field_40;
                CaseNode *volatile saved = first;   // the original stores it on the stack and never reads it
                for (CaseNode *c = first; c; c = c->next)
                    if (c->TargetState() > high || c->TargetState() < low)
                        ExceptInsertScopeExit(t, (Tuple *)c, scope, OuterExit(tr));
            } else {
                int state = t->src->sym->state;
                if (state < low || state > high)
                    ExceptInsertScopeExit(t, 0, scope, OuterExit(tr));
            }
            break;
        }
        case 0x57d:
            tr = ((tagEXCEPTINFO *)t->field_3c)->f10;
            cat = 0;
            fin = 0;
            TCFpushTry(tr);
            break;
        case 0x57e:
            cat = (tagEXCEPTINFO *)t->field_3c;
            tr = 0;
            fin = 0;
            TCFpushCatch(cat);
            if (!(tls_0.module->flags & 4)) {
                Tuple *n = t;
                do
                    n = Tuple::FindNextInstr(n);
                while (n->opcode == 0x54d);
                if (n->opcode != 0x588) {
                    Tuple *m = Tuple::MakeExcept(0x588, g_103fa154);
                    SetLine(f, t);
                    Tuple::InsertAfter(t, m);
                    CatchInfo *c = cat->f00;
                    if (c->field_14 && c->field_24 == 0) {
                        Tuple::AppendDst(m, Tuple::MakeUserVar((tagSYMBOL *)c->field_14));
                        m->type = m->dst->type;
                        if (m->type.BaseType() == 7)
                            Tuple::AppendSrc(m, Tuple::MakeUserVar((tagSYMBOL *)((tagEXCEPTINFO *)t->field_3c)->f00->field_c));
                    }
                }
            }
            break;
        case 0x586:
        case 0x58b:
            fin = ((tagEXCEPTINFO *)t->field_3c)->f08;
            cat = 0;
            tr = 0;
            TCFpushFinally(fin);
            break;
        case 0x57f:
        case 0x587:
        case 0x589:
        case 0x58c: {
            TCF *top = tls_0.tcfStack;
            TCF *below = top->next;
            top->next = tls_0.tcfFree;
            tls_0.tcfFree = tls_0.tcfStack;
            tls_0.tcfStack = below;
            fin = TCFinFinally();
            tr = TCFinTry();
            cat = TCFinCatch();
            break;
        }
        case 0x581: {
            if (fin)
                break;
            _eh_info *e;
            if (tr)
                e = tr->info;
            else if (cat)
                e = cat->f04;
            else
                break;
            while (e) {
                Tuple *constant = t->src;
                if (*(__int64 *)&constant->field_28 < -1)
                    break;
                _ReadWriteBarrier();
                StateValue state;
                state.low = constant->field_28;
                state.high = constant->field_2c;
                if (e->parentState < state.low)
                    break;
                if ((e->kindFlags & 0xff) != 6 && (e->kindFlags & 0xff) != 7 && !(e->kindFlags & 0x2000)) {
                    e->kindFlags |= 0x2000;
                    Tuple *label = Tuple::FindPrevLabelOrInstr(Tuple::FindPrevInstr(e->funclet->blocks[1]->last));
                    if (label->kind != KIND_LABEL) {
                        Tuple *made = Tuple::MakeLabel(newlabel());
                        Tuple::InsertAfter(label, made);
                        label = made;
                    }
                    Tuple *test = Tuple::MakeUnaryNoDst(0x5c8, g_103fa158, Tuple::MakeUserVar(newname(2, 1, 1, Pool0, 4, 0)),
                                                        Tuple::InsertBefore, Tuple::FindNextInstr(e->funclet->blocks[0]->first));
                    Tuple::MakeBranch(0x629, 2, label, 0, 0, Tuple::InsertAfter, test);
                    ClearLinenumbers(e->funclet->blocks[0]->first, e->funclet->blocks[1]->last);
                }
                e = e->parentState > -1 ? get_ehinfo(e->parentState) : 0;
            }
            break;
        }
        }
    }
}
