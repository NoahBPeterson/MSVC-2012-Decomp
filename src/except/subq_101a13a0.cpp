// build: ltcg
// process_SEH (except.obj): turns the __try, __except and __finally marks of a function into labels, scope tuples and
// edges, and finds the branches and returns that leave a __try early.
#include "seh_b217.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

extern TupleType g_103fa554;            // the pointer-sized integer type

struct ScopeEntry {
    tagSEHINFO *info;
    ScopeEntry *next;
};

struct tagMOD {
    char pad_0[0x388];
    unsigned char flags_388;            // 4: jumps into a __try are allowed
};

// The thread's compiler state.
struct ThreadState {
    char pad_0[0x850];
    tagMOD *module;                     // 0x850
    char pad_854[0xdbe8 - 0x854];
    Tuple *functionEnd;                 // 0xdbe8: the label that ends the function
    ScopeEntry *scopes;                 // 0xdbec: the open trys
    ScopeEntry *freeScopes;             // 0xdbf0
    tagSEHINFO *tries;                  // 0xdbf4: every try of the function
    char pad_dbf8[0xdcb0 - 0xdbf8];
    int line;                           // 0xdcb0
    char pad_dcb4[0xdcbc - 0xdcb4];
    unsigned long lineOffset;           // 0xdcbc
    char pad_dcc0[0xdd48 - 0xdcc0];
    int outerLevel;                     // 0xdd48: the level outside every __try
    char pad_dd4c[0x123f4 - 0xdd4c];
    int managedHandlers;                // 0x123f4
};
__declspec(thread) ThreadState tls_0;

void except_push(tagSEHINFO *info);
tagSEHINFO *find_ti(tagSEHINFO *tries, int level);
Tuple *out_of_scope(tagFUNC *func, Tuple *t, int level, Tuple *label);
Tuple *ExceptMakeScopeExit(TupleInsert insert, Tuple *where, Tuple *label);
Tuple *RgnMakeReturnStubForLocalUnwind(Tuple *unwind, Tuple *t, Tuple *next);
Tuple *EhgMakeEHRetVar(Tuple *t);
Tuple *SduTreeTop(Tuple *t);

enum {
    OP_ASSIGN = 0x510, OP_COPY_ARGUMENT = 0x525, OP_LEAVE = 0x547, OP_FINALLY_RETURN = 0x54a, OP_HANDLER_EDGE = 0x54d,
    OP_TRY = 0x56d, OP_TRY_END = 0x56e, OP_FINALLY = 0x56f, OP_FINALLY_END = 0x570, OP_EXCEPT = 0x571,
    OP_EXCEPT_END = 0x572, OP_FILTER = 0x573, OP_HANDLER = 0x574, OP_FILTER_END = 0x575
};
enum { KIND_RETURN = 0xf, KIND_BRANCH = 0x11, KIND_INTRINSIC = 0x12, KIND_EXCEPT = 0x14 };
enum { ABNORMAL_TERMINATION = 0xd7, EXCEPTION_CODE = 0xd9, EXCEPTION_INFO = 0xda };

static __forceinline int Larger(int a, int b) { return a > b ? a : b; }

static __forceinline void PopScope()
{
    ScopeEntry *entry = tls_0.scopes;
    ScopeEntry *next = entry->next;
    entry->next = tls_0.freeScopes;
    tls_0.freeScopes = tls_0.scopes;
    tls_0.scopes = next;
}

// Marks a label that is reached from outside the function's own code.
static __forceinline void MarkHandlerLabel(tagSYMBOL *&label, tagSEHINFO *info)
{
    Tuple::MakeLabel(label);
    label->kind = 0x53;
    label->flags_47 |= 1;
    label->level = info->level;
}

static __forceinline Tuple *AddExcept(unsigned long opcode, Tuple *where, tagSEHINFO *info)
{
    Tuple *mark = Tuple::MakeExcept(opcode, g_103fa554);
    Tuple::InsertBefore(where, mark);
    mark->info = info;
    return mark;
}

// The branches out of a __try that count: the others are made by the compiler.
static __forceinline int IsUserBranch(Tuple *t)
{
    if (t->kind != KIND_BRANCH || t->info)
        return 0;
    unsigned long opcode = t->opcode;
    if (opcode == OP_HANDLER_EDGE)
        return 0;
    if (opcode <= 0x5bb)
        return 1;
    _ReadWriteBarrier();                // keeps the two bounds apart
    return opcode >= 0x71d || opcode == 0x627 || opcode == 0x63f || opcode == 0x6ae || opcode == 0x6af;
}

static __forceinline unsigned short Size(const TupleType &type) { return type.bits & 0xfff; }

static __forceinline int IsBlock(const TupleType &type)
{
    return type.BaseType() == 6 || type.BaseType() == 7;
}

// A structure of 1, 2, 4 or 8 bytes is returned in registers.
static __forceinline int FitsRegister(const TupleType &type)
{
    if (!IsBlock(type))
        return 0;
    return Size(type) && Size(type) <= 8 && !(Size(type) & (Size(type) - 1)) && !tls_0.managedHandlers;
}

// The address of the block is known elsewhere, as in the original: stores through other pointers may change it.
__declspec(noinline) void Keep(ThreadState *) {}
void KeepState() { Keep(&tls_0); }
static __forceinline ThreadState *State() { ThreadState *state = &tls_0; __assume(state != 0); return state; }

// Here for the link: it sees which registers the call leaves alone.
__declspec(noinline) Tuple *Tuple::FindPrevLabelOrInstrBB(Tuple *t)
{
    for (t = t->prev; t; t = t->prev) {
        if (t->flags & 1)
            return t;
        if (t->kind == 0x18)
            break;
        if (t->kind == 0x1a)
            return t;
    }
    return 0;
}

// The parts stand in the order of their rare blocks. The walk goes on from the new mark at the end of a try.
// @ 0x101a13a0 forced 0,1,2,3,4,5,6,7,58,122,123,76,77,92,93,94,95,101,16,121,8,9,10,11,12,13,15,59,60,61,17,19,21,22,23,30,41,43,45,46,47,49,51,53,54,55,56,63,64,68,102,103,48/14,18,20,24,25,26,27,28,29,31,33,32,34,35,36,37,38,39,40,42,44,50,52,57,62,65,66,67,69,70,71,72,73,74,75,78,79,80,81,82,83,84,85,86,87,88,89,90,91,96,97,98,99,100,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,119,120; frame align on; conv ?out_of_scope@@YIPAVTuple@@PAUtagFUNC@@PAV1@H1@Z dead=0; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg t1814#1 ecx; reg t1778#1 ecx; reg s2122#1 eax; reg t1773#1 ecx; reg t1776#1 ecx; reg t1759#1 eax; reg t1800#1 ecx
void process_SEH(tagFUNC *func)
{
    tagSEHINFO *info = 0;
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        tls_0.lineOffset = t->line;
        if (t->line)
            tls_0.line = t->line + func->line;
        switch (t->kind) {
        case KIND_EXCEPT:
            switch (t->opcode) {
            case OP_HANDLER: {
                Tuple::InsertBefore(next, info->exitLabel->label);
                Tuple *mark = AddExcept(OP_FILTER_END, next, info);
                Tuple::MakeBranch(OP_HANDLER_EDGE, 0, tls_0.functionEnd, 0, 0, Tuple::InsertBefore, mark);
                Tuple::InsertBefore(next, info->handlerLabel->label);
                mark = AddExcept(OP_EXCEPT, next, info);
                if (tls_0.managedHandlers)
                    Tuple::MakeBranch(OP_HANDLER_EDGE, 0, info->managedEnd, 0, 0, Tuple::InsertAfter, mark);
                info->flags = (info->flags & ~4) | 8;
                break;
            }
            case OP_FILTER: {
                info = t->info;
                info->flags |= 4;
                info->state = OP_EXCEPT;
                tls_0.lineOffset = Tuple::FindPrevLineOffset(t);
                if (tls_0.managedHandlers)
                    Tuple::InsertBefore(t, info->managedHandler);
                Tuple *mark = AddExcept(OP_TRY_END, t, info);
                if (tls_0.managedHandlers)
                    info->filterExit = ExceptMakeScopeExit(Tuple::InsertAfter, mark, info->endLabel->label);
                else
                    Tuple::MakeBranch(OP_LEAVE, 0, info->endLabel->label, 0, 0, Tuple::InsertBefore, t);
                Tuple::InsertBefore(t, info->filterLabel->label);
                break;
            }
            case OP_FINALLY: {
                info = t->info;
                info->flags |= 8;
                info->state = OP_FINALLY;
                if (tls_0.managedHandlers) {
                    Tuple::InsertBefore(t, info->managedHandler);
                    Tuple::MakeBranch(OP_HANDLER_EDGE, 0, info->managedEnd, 0, 0, Tuple::InsertAfter, t);
                }
                Tuple *mark = AddExcept(OP_TRY_END, t, info);
                if (tls_0.managedHandlers)
                    info->filterExit = ExceptMakeScopeExit(Tuple::InsertAfter, mark, info->handlerLabel->label);
                if (!tls_0.managedHandlers)
                    Tuple::MakeBranch(OP_LEAVE, 0, info->endLabel->label, 0, 0, Tuple::InsertBefore, t);
                Tuple::InsertBefore(t, info->handlerLabel->label);
                break;
            }
            case OP_TRY_END:
                info = t->info;
                if (info->handler == 2) {
                    if (tls_0.managedHandlers)
                        Tuple::InsertBefore(t, info->managedEnd);
                    else
                        Tuple::InsertBefore(t, info->exitLabel->label);
                    next = AddExcept(OP_FINALLY_END, t, info);
                    if (tls_0.managedHandlers)
                        info->handlerExit = ExceptMakeScopeExit(Tuple::InsertAfter, next, info->endLabel->label);
                    if (!tls_0.managedHandlers) {
                        Tuple *last = Tuple::FindPrevLabelOrInstrBB(func->graph->last->last);
                        Tuple *branch = Tuple::MakeBranch(OP_FINALLY_RETURN, 0, last, 0, 0, Tuple::InsertBefore, next);
                        for (SehLeave *leave = info->leaves; leave; leave = leave->next)
                            Tuple::MakeBranch(OP_HANDLER_EDGE, 0, leave->target->label, 0, 0, Tuple::InsertBefore,
                                              branch);
                        info->leaveBranch = branch;
                    }
                } else {
                    if (tls_0.managedHandlers)
                        Tuple::InsertBefore(t, info->managedEnd);
                    next = AddExcept(OP_EXCEPT_END, t, info);
                    if (tls_0.managedHandlers)
                        info->handlerExit = ExceptMakeScopeExit(Tuple::InsertAfter, next, info->endLabel->label);
                }
                Tuple::InsertBefore(t, info->endLabel->label);
                PopScope();
                Tuple::Remove(t, 0);
                info->flags &= ~8;
                break;
            case OP_TRY:
                info = t->info;
                except_push(info);
                info->state = OP_TRY;
                info->start = t;
                switch (info->handler) {
                case 1:
                    info->filterLabel = newlabel();
                    MarkHandlerLabel(info->filterLabel, info);
                    break;
                }
                info->handlerLabel = newlabel();
                MarkHandlerLabel(info->handlerLabel, info);
                if (tls_0.managedHandlers) {
                    info->managedHandler = Tuple::MakeLabel(newlabel());
                    info->managedHandler->symbol->level = info->level;
                    info->managedEnd = Tuple::MakeLabel(newlabel());
                    info->managedEnd->symbol->level = info->level;
                }
                info->exitLabel = newlabel();
                MarkHandlerLabel(info->exitLabel, info);
                if (info->handler == 2) {
                    info->finallyLabel = newlabel();
                    info->finallyLabel->kind = 0x53;
                    info->finallyLabel->flags_47 |= 1;
                    info->finallyLabel->level = info->level;
                    Tuple::MakeLabel(info->finallyLabel);
                }
                info->endLabel = newlabel();
                Tuple::MakeLabel(info->endLabel);
                info->endLabel->level = Larger(info->parent, info->parent2);
                if (info->handler == 2 || tls_0.managedHandlers) {
                    info->endLabel->kind = 0x53;
                    info->endLabel->flags_47 |= 1;
                }
                break;
            }
            break;
        case KIND_INTRINSIC:
            switch (t->intrinsic) {
            case EXCEPTION_INFO:
                info->reasons |= 0x10;
                info->flags |= 1;
                break;
            case EXCEPTION_CODE: {
                tagSEHINFO *owner = info;
                do {
                    if (owner->flags & 0xc)
                        break;
                    owner = find_ti(tls_0.tries, Larger(owner->parent, owner->parent2));
                } while (owner);
                owner->reasons |= (owner->flags & 8) ? 2 : 1;
                owner->flags |= 1;
                break;
            }
            case ABNORMAL_TERMINATION: {
                tagSEHINFO *owner = info;
                while (owner && !(owner->flags & 8))
                    owner = find_ti(tls_0.tries, Larger(owner->parent2, owner->parent));
                owner->reasons |= 8;
                owner->flags |= 1;
                break;
            }
            }
            break;
        case KIND_BRANCH:
            if (t->flags & 8)
                break;
            if (tls_0.module->flags_388 & 4) {
                // A jump into a __try goes to a new label at the start of the __try's body.
                int level = current_try() ? current_try()->level : tls_0.outerLevel;
                int targetLevel = t->src->sym->level;
                if (level > targetLevel) {
                    _ReadWriteBarrier();                // the original reads the label again
                    Tuple *at = t->src->sym->label;
                    do {
                        at = at->next;
                        if (at->opcode == OP_TRY) {
                            if (targetLevel == tls_0.outerLevel)
                                targetLevel = 0;
                            else
                                targetLevel++;
                        } else if (at->flags & 1)
                            break;
                    } while (level != targetLevel);
                    if (level == targetLevel) {
                        tagSYMBOL *symbol = newlabel();
                        Tuple *label = Tuple::MakeLabel(symbol);
                        symbol->level = targetLevel;
                        Tuple::InsertAfter(at, label);
                        Tuple::ReplaceBranchTarget(t, label, 0);
                    }
                }
            }
            if (IsUserBranch(t))
                out_of_scope(func, t, t->src->sym->level, t->src->sym->label);
            break;
        case KIND_RETURN:
            if (!tls_0.managedHandlers) {
                Tuple *unwind = out_of_scope(func, t, tls_0.outerLevel, tls_0.functionEnd);
                if (unwind)
                    next = RgnMakeReturnStubForLocalUnwind(unwind, t, next);
            } else {
                // Through the pointer, so that the compiler does not merge the pushes of the two calls.
                Tuple *unwind = out_of_scope(func, t, tls_0.outerLevel, State()->functionEnd);
                if (unwind) {
                    // The value is kept in a variable while the unwinding runs.
                    Tuple *value = EhgMakeEHRetVar(t);
                    Tuple *where = SduTreeTop(unwind);
                    if (!IsBlock(t->type) || FitsRegister(t->type))
                        Tuple::MakeUnary(OP_ASSIGN, t->type, value, t->src, Tuple::InsertAfter, where);
                    else
                        Tuple::MakeMbUnary(OP_COPY_ARGUMENT, t->type, value, t->src,
                                           Tuple::MakeIntConst(g_103fa554, Size(t->type)),
                                           Tuple::InsertAfter, where);
                    Tuple::ReplaceSrc(t, t->src, value);
                    Tuple *after = Tuple::FindNextLabelOrInstrBB(next->prev);
                    if (after) {
                        next = after;
                        if (after->opcode == OP_LEAVE)
                            next = after->next;
                    }
                }
            }
            break;
        }
    }
}
