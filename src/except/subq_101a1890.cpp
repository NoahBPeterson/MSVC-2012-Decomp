// SehAddOptConstraints (except.obj): adds what the optimiser has to respect around __try: edges to the handlers, and
// variables that a filter or a __finally uses in memory.
#include "accessors.h"
#include "seh_b217.h"

CHECKED_READ(reached)
CHECKED_READ(opcode)

extern TupleType g_103fa554;            // the pointer-sized integer type

struct ScopeEntry {
    tagSEHINFO *info;
    ScopeEntry *next;
};

// The thread's compiler state, and the same block seen from offset 8: some fields are reached through that.
struct ThreadState {
    char pad_0[0xdbec];
    ScopeEntry *scopes;                 // 0xdbec: the open trys
    ScopeEntry *freeScopes;             // 0xdbf0
};
struct ThreadState8 {
    char pad_0[0xdbec];
    tagSEHINFO *tries;                  // tls_dbf4: every try of the function
    char pad_dbf0[0x123ec - 0xdbf0];
    int managedHandlers;                // tls_123f4
};
extern __declspec(thread) ThreadState tls_0;
extern __declspec(thread) ThreadState8 tls_8;

void freemem(tagMEMPOOL pool);
void except_push(tagSEHINFO *info);
tagSEHINFO *find_ti(tagSEHINFO *tries, int level);
int SehGetDestinationLevel(Tuple *from, Tuple *to);
int SehSymIsFilterDef(tagSYM *sym);
void SehLookAssignsInFilter(Tuple *filter);

enum {
    OP_ASSIGN = 0x510, OP_LOAD = 0x511, OP_BLOCK_COPY = 0x527, OP_CALL = 0x52b, OP_GOTO = 0x546, OP_LEAVE = 0x547,
    OP_HANDLER_EDGE = 0x54d, OP_RETURN = 0x54e, OP_TRY = 0x56d, OP_TRY_END = 0x56e, OP_FINALLY = 0x56f,
    OP_FINALLY_END = 0x570, OP_EXCEPT = 0x571, OP_EXCEPT_END = 0x572, OP_FILTER = 0x573, OP_FILTER_END = 0x575,
    OP_SWITCH = 0x578, OP_LABEL = 0x590
};

static __forceinline tagSEHINFO *AllTries()
{
    ThreadState8 *state = &tls_8;
    __assume(state != 0);
    return state->tries;
}

static __forceinline int HasManagedHandlers()
{
    ThreadState8 *state = &tls_8;
    __assume(state != 0);
    return state->managedHandlers;
}

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
static __forceinline void PopScope()
{
    ScopeEntry *next = tls_0.scopes->next;
    _ReadWriteBarrier();                // the original reads the head twice
    tls_0.scopes->next = tls_0.freeScopes;
    tls_0.freeScopes = tls_0.scopes;
    tls_0.scopes = next;
}

// An edge from here to a handler, which the flow graph needs and the code does not.
static __forceinline void AddEdgeAfter(Tuple *t, Tuple *label)
{
    Tuple::MakeBranch(OP_HANDLER_EDGE, 0, label, 0, 0, Tuple::InsertAfter, t);
    t->next->set_region(Tuple::GetRegion(t));
}

static __forceinline void AddEdgeBefore(Tuple *t, Tuple *label)
{
    Tuple::MakeBranch(OP_HANDLER_EDGE, 0, label, 0, 0, Tuple::InsertBefore, t);
    t->prev->set_region(Tuple::GetRegion(t));
}

// Kinds 1 and 2: a register. The mask is kept as a value, as in the original.
static __forceinline int IsRegister(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// What an instruction writes inside a __try has to be there for the handler.
static __forceinline void KeepResults(Tuple *t)
{
    for (Tuple *dst = t->dst; dst; dst = dst->next)
        if (!IsRegister(dst) || dst->sym->storage != 3)
            dst->operandFlags |= 0x2000;
}

static __forceinline int IsBlock(Tuple *leaf)
{
    unsigned base = leaf->type.BaseType();
    return base == 6 || base == 7;
}

static __forceinline int IsSimpleMove(Tuple *t)
{
    return t->opcode == OP_LOAD || t->opcode == OP_BLOCK_COPY || t->opcode == OP_CALL;
}

static __forceinline tagSYM *OperandSym(Tuple *leaf)
{
    switch (leaf->kind) {
    case 2:
        return leaf->sym;
    case 6:
        return leaf->indirectSym;
    }
    return 0;
}

static __forceinline int IsFilterVariable(tagSYM *sym)
{
    return sym && sym->storage != 3 && SehSymIsFilterDef(sym);
}

// A backward jump inside a handler of managed code: the end of the handler gets an edge to the loop.
static __forceinline void KeepLoopHandler(Tuple *t, Tuple *label, int inHandler, int &finallyDepth)
{
    if (Read_reached(label) && HasManagedHandlers() && inHandler) {
        Tuple *end;
        for (end = t->next; finallyDepth > 0 || Read_opcode(end) != OP_FINALLY_END; end = end->next) {
            finallyDepth += Read_opcode(end) == OP_FINALLY;
            finallyDepth -= Read_opcode(end) == OP_FINALLY_END;
        }
        Tuple *after = Tuple::FindOrMakeAnAdjacentLabel(end->prev);
        Tuple::MakeBranch(OP_HANDLER_EDGE, 0, after, 0, 0, Tuple::InsertAfter, label);
        t->prev->set_region(Tuple::GetRegion(t));
        after->reached = 0;
    }
}

// @ 0x101a1890 open 91% regalloc: with frame align on, _inFilter$1 edx, _tryDepth$1 ebx, _src$1 ecx, _base$1 ecx and t1559 eax forced, two things are left besides the block order: the original reloads inFilter at the end of the loop where ours does it before the jumps there, and it has mov ecx, eax for the second load of scopes in PopScope
void SehAddOptConstraints(tagFUNC *func)
{
    int inFilter = 0;
    int tryDepth = 0;
    int inHandler = 0;
    int inExcept = 0;
    int finallyDepth = 0;
    Tuple *source;
    Tuple *label;

    for (Tuple *t = func->graph->first->first; t; t = t->next)
        if (t->opcode == OP_LABEL)
            t->reached = 0;

    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        unsigned long opcode = t->opcode;
        int isJump = 0;
        switch (opcode) {
        case OP_TRY: {
            tagSEHINFO *info = t->info;
            tryDepth++;
            info->flags &= ~0xc;
            except_push(info);
            AddEdgeAfter(t, info->handlerLabel->label);
            if (info->handler == 1) {
                SehLookAssignsInFilter(info->filterLabel->label);
                AddEdgeAfter(t, info->filterLabel->label);
            }
            if (HasManagedHandlers())
                AddEdgeAfter(t, info->managedHandler);
            break;
        }
        case OP_TRY_END: {
            tagSEHINFO *info = t->info;
            tryDepth--;
            AddEdgeBefore(t, info->handlerLabel->label);
            if (info->handler == 1)
                AddEdgeAfter(t, info->filterLabel->label);
            break;
        }
        case OP_FINALLY:
            current_try()->flags |= 8;
            inHandler++;
            break;
        case OP_FINALLY_END:
            current_try()->flags &= ~8;
            inHandler--;
            PopScope();
            break;
        case OP_EXCEPT:
            current_try()->flags |= 8;
            inExcept++;
            break;
        case OP_EXCEPT_END:
            current_try()->flags &= ~8;
            inExcept--;
            PopScope();
            break;
        case OP_FILTER:
            current_try()->flags |= 4;
            inFilter++;
            break;
        case OP_FILTER_END:
            current_try()->flags &= ~4;
            inFilter--;
            break;
        case OP_LABEL:
            t->reached = 1;
            break;
        case OP_SWITCH:
            source = Tuple::FindNextBB(t, 0x11);
            // The label is the one of the branch that ends the block.
        case OP_LEAVE:
        case OP_RETURN: {
            if (opcode != OP_SWITCH)
                source = t;
            label = source->src->sym->label;
            tagSEHINFO *info = current_try();
            if (info) {
                int level = SehGetDestinationLevel(source, t);
                if (info->level != level || Read_reached(label)) {
                    while (info && (info->level > level || (info->level == level && Read_reached(label)))) {
                        if (!(info->flags & 0xc)) {
                            switch (info->handler) {
                            case 1:
                                AddEdgeBefore(t, info->filterLabel->label);
                                break;
                            case 2:
                                AddEdgeBefore(t, info->handlerLabel->label);
                                break;
                            }
                        }
                        info = find_ti(AllTries(), info->parent);
                    }
                }
            }
            if (inFilter) {
                // A loop in a filter gets a way out.
                if (Read_reached(label) || source->opcode == OP_RETURN || source->opcode == 0x54c) {
                    Tuple *after = Tuple::FindOrMakeAnAdjacentLabel(Tuple::FindNextOpcode(t, OP_FILTER_END)->prev);
                    AddEdgeBefore(t, after);
                    after->reached = 0;
                }
                break;
            }
            isJump = 1;
            break;
        }
        case OP_GOTO:
            label = t->src->sym->label;
            isJump = 1;
            break;
        default:
            if ((t->flags & 1) && opcode != OP_CALL) {
                for (Tuple *src = t->src; src; src = src->next) {
                    tagSYM *sym = 0;
                    switch (src->kind) {
                    case 3:
                        sym = src->sym;
                        break;
                    case 5:
                        sym = src->indirectSym;
                        break;
                    }
                    if (sym && sym->storage != 3)
                        sym->field_a |= 0x80;
                }
                if (tryDepth || inFilter) {
                    if (inFilter)
                        KeepResults(t);
                    if (tryDepth)
                        KeepResults(t);
                    for (Tuple *dst = t->dst; dst; dst = dst->next) {
                        if (!IsFilterVariable(OperandSym(dst)))
                            continue;
                        dst->operandFlags |= 0x100;
                        Tuple::Volatilize(t, 0);
                        if (IsSimpleMove(t))
                            continue;
                        Tuple *value = Tuple::MakeTmpReg(dst->type);
                        if (IsBlock(dst))
                            Tuple::MakeMbUnary(OP_BLOCK_COPY, dst->type, Tuple::Copy(dst, (tagMEMPOOL)0), value,
                                               Tuple::MakeIntConst(g_103fa554, (unsigned short)(t->type.bits & 0xfff)),
                                               Tuple::InsertAfter, t);
                        else
                            Tuple::MakeUnary(OP_LOAD, dst->type, Tuple::Copy(dst, (tagMEMPOOL)0), value,
                                             Tuple::InsertAfter, t);
                        dst = Tuple::ReplaceDst(t, dst, value);
                        value->sym->def = t;
                        t = t->next;
                    }
                    Tuple *next;
                    for (Tuple *src = t->src; src; src = next) {
                        next = src->next;
                        Tuple *user = t;
                        if (!IsFilterVariable(OperandSym(src)))
                            continue;
                        src->operandFlags |= 0x100;
                        if (src->operandFlags & 0x80) {
                            user = Tuple::MakeTmpUnary(OP_ASSIGN, src->type, src, Tuple::InsertBefore, t);
                            Tuple::ReplaceSrc(t, src, user->dst);
                        }
                        Tuple::Volatilize(user, 0);
                        if (IsSimpleMove(user))
                            continue;
                        Tuple *value = Tuple::MakeTmpReg(src->type);
                        Tuple *load;
                        if (IsBlock(src))
                            load = Tuple::MakeMbUnary(OP_BLOCK_COPY, src->type, value, Tuple::Copy(src, (tagMEMPOOL)0),
                                                      Tuple::MakeIntConst(g_103fa554,
                                                                          (unsigned short)(user->type.bits & 0xfff)),
                                                      Tuple::InsertBefore, user);
                        else
                            load = Tuple::MakeUnary(OP_LOAD, src->type, value, Tuple::Copy(src, (tagMEMPOOL)0),
                                                    Tuple::InsertBefore, user);
                        Tuple::ReplaceSrc(user, src, value)->sym->def = load;
                    }
                }
            }
            break;
        }
        if (isJump)
            KeepLoopHandler(t, label, inHandler, finallyDepth);
    }
    __assume(inExcept == 0);            // nothing else reads it, and the original counts it
    freemem((tagMEMPOOL)8);
}
