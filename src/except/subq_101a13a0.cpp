// process_SEH (except.obj): turns the __try, __except and __finally marks of a function into labels, scope tuples and
// edges, and finds the branches and returns that leave a __try early.
#include "seh_b217.h"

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
extern __declspec(thread) ThreadState tls_0;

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
static __forceinline void MarkHandlerLabel(tagSYMBOL *&label, int level)
{
    Tuple::MakeLabel(label);
    label->kind = 0x53;
    label->flags_47 |= 1;
    label->level = level;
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
    unsigned long opcode = t->opcode;
    return t->kind == KIND_BRANCH && !t->info && opcode != OP_HANDLER_EDGE
        && (opcode <= 0x5bb || opcode >= 0x71d || opcode == 0x627 || opcode == 0x63f || opcode == 0x6ae
            || opcode == 0x6af);
}

static __forceinline int IsBlock(TupleType type)
{
    return type.BaseType() == 6 || type.BaseType() == 7;
}

// A structure of 1, 2, 4 or 8 bytes is returned in registers.
static __forceinline int FitsRegister(TupleType type)
{
    if (!IsBlock(type))
        return 0;
    unsigned short size = type.bits & 0xfff;
    return size && size <= 8 && !(size & (size - 1)) && !tls_0.managedHandlers;
}

// @ 0x101a13a0 open 89% regalloc: with `frame align on` nearly all instructions are there; the original keeps the constants 1 and 8 in registers or on the stack, and tests for a user branch with two comparisons instead of one range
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
        case KIND_BRANCH:
            if (t->flags & 8)
                break;
            if (tls_0.module->flags_388 & 4) {
                // A jump into a __try goes to a new label at the start of the __try's body.
                int level = current_try() ? current_try()->level : tls_0.outerLevel;
                int targetLevel = t->src->sym->level;
                if (level > targetLevel) {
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
        case KIND_INTRINSIC:
            switch (t->intrinsic) {
            case ABNORMAL_TERMINATION: {
                tagSEHINFO *owner = info;
                while (owner && !(owner->flags & 8))
                    owner = find_ti(tls_0.tries, Larger(owner->parent2, owner->parent));
                owner->reasons |= 8;
                owner->flags |= 1;
                break;
            }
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
            case EXCEPTION_INFO:
                info->reasons |= 0x10;
                info->flags |= 1;
                break;
            }
            break;
        case KIND_EXCEPT:
            switch (t->opcode) {
            case OP_TRY:
                info = t->info;
                except_push(info);
                info->state = OP_TRY;
                info->start = t;
                if (info->handler == 1) {
                    info->filterLabel = newlabel();
                    MarkHandlerLabel(info->filterLabel, info->level);
                }
                info->handlerLabel = newlabel();
                MarkHandlerLabel(info->handlerLabel, info->level);
                if (tls_0.managedHandlers) {
                    info->managedHandler = Tuple::MakeLabel(newlabel());
                    info->managedHandler->symbol->level = info->level;
                    info->managedEnd = Tuple::MakeLabel(newlabel());
                    info->managedEnd->symbol->level = info->level;
                }
                info->exitLabel = newlabel();
                MarkHandlerLabel(info->exitLabel, info->level);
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
                    Tuple *mark = AddExcept(OP_FINALLY_END, t, info);
                    if (tls_0.managedHandlers)
                        info->handlerExit = ExceptMakeScopeExit(Tuple::InsertAfter, mark, info->endLabel->label);
                    if (!tls_0.managedHandlers) {
                        Tuple *branch = Tuple::MakeBranch(OP_FINALLY_RETURN, 0,
                                                          Tuple::FindPrevLabelOrInstrBB(func->graph->last->last), 0, 0,
                                                          Tuple::InsertBefore, mark);
                        for (SehLeave *leave = info->leaves; leave; leave = leave->next)
                            Tuple::MakeBranch(OP_HANDLER_EDGE, 0, leave->target->label, 0, 0, Tuple::InsertBefore,
                                              branch);
                        info->leaveBranch = branch;
                    }
                } else {
                    if (tls_0.managedHandlers)
                        Tuple::InsertBefore(t, info->managedEnd);
                    Tuple *mark = AddExcept(OP_EXCEPT_END, t, info);
                    if (tls_0.managedHandlers)
                        info->handlerExit = ExceptMakeScopeExit(Tuple::InsertAfter, mark, info->endLabel->label);
                }
                Tuple::InsertBefore(t, info->endLabel->label);
                PopScope();
                Tuple::Remove(t, 0);
                info->flags &= ~8;
                break;
            }
            break;
        case KIND_RETURN:
            if (tls_0.managedHandlers) {
                Tuple *unwind = out_of_scope(func, t, tls_0.outerLevel, tls_0.functionEnd);
                if (unwind) {
                    // The value is kept in a variable while the unwinding runs.
                    Tuple *value = EhgMakeEHRetVar(t);
                    Tuple *where = SduTreeTop(unwind);
                    if (!IsBlock(t->type) || FitsRegister(t->type))
                        Tuple::MakeUnary(OP_ASSIGN, t->type, value, t->src, Tuple::InsertAfter, where);
                    else
                        Tuple::MakeMbUnary(OP_COPY_ARGUMENT, t->type, value, t->src,
                                           Tuple::MakeIntConst(g_103fa554, (unsigned short)(t->type.bits & 0xfff)),
                                           Tuple::InsertAfter, where);
                    Tuple::ReplaceSrc(t, t->src, value);
                    Tuple *after = Tuple::FindNextLabelOrInstrBB(next->prev);
                    if (after) {
                        next = after;
                        if (after->opcode == OP_LEAVE)
                            next = after->next;
                    }
                }
            } else {
                Tuple *unwind = out_of_scope(func, t, tls_0.outerLevel, tls_0.functionEnd);
                if (unwind)
                    next = RgnMakeReturnStubForLocalUnwind(unwind, t, next);
            }
            break;
        }
    }
}
