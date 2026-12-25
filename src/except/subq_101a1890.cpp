// build: ltcg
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

// The back end's state per thread. Its first two words are not part of what most of the code calls the state.
struct ThreadState {
    char pad_0[0xdbe4];
    ScopeEntry *scopes;                 // 0xdbe4: the open trys
    ScopeEntry *freeScopes;             // 0xdbe8
    tagSEHINFO *tries;                  // 0xdbec: every try of the function
    char pad_dbf0[0x123ec - 0xdbf0];
    int managedHandlers;                // 0x123ec
};
struct ThreadBlock {
    int field_0;
    int field_4;
    ThreadState state;                  // 0x8
};
__declspec(thread) ThreadBlock tls_0;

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

// With its body, for the registers it leaves alone.
__declspec(noinline) tagSEHINFO *current_try()
{
    if (tls_0.state.scopes)
        return tls_0.state.scopes->info;
    return 0;
}

static __forceinline tagSEHINFO *AllTries()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state->tries;
}

static __forceinline int HasManagedHandlers()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state->managedHandlers;
}

static __forceinline void PopScope()
{
    ScopeEntry *next = tls_0.state.scopes->next;
    ScopeEntry *top = tls_0.state.scopes;
    top->next = tls_0.state.freeScopes;
    tls_0.state.freeScopes = tls_0.state.scopes;
    tls_0.state.scopes = next;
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

// @ 0x101a1890 forced 0,4,1,3,2,5,43,45,52,53,58,59,76,77,78,79,95,96,136,137,6,25,26,27,28,29,30,31,32,33,42,34,35,41,7,8,9,10,11,12,13,60,61,75,44~,54,55,57,97,46,51,47,48,50,63,64,65,66,99,100,101,102,103,104,116,117,123,56,81,82,83,84,22,131,133,15,16,21,17,18,19,37,38,39,40,106,109,110,113,114,115,105,118,119,120,132,134,24,135,138,36,62,80/14,20,23,49,67,68,69,70,71,72,73,74,85,86,87,88,89,90,91,92,93,94,98,107,108,111,112,121,130,122,124,125,126,127,128,129; frame align on; reg _src$1#2 ecx; reg _base$1#1 ecx; reg _base$1#2 ecx; cse L46#5 off; cse L55#5 off; reg t1563#1 eax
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
            continue;
        }
        case OP_TRY_END: {
            tagSEHINFO *info = t->info;
            tryDepth--;
            AddEdgeBefore(t, info->handlerLabel->label);
            if (info->handler == 1)
                AddEdgeAfter(t, info->filterLabel->label);
            continue;
        }
        case OP_FINALLY:
            current_try()->flags |= 8;
            inHandler++;
            continue;
        case OP_FINALLY_END:
            current_try()->flags &= ~8;
            inHandler--;
            PopScope();
            continue;
        case OP_EXCEPT:
            current_try()->flags |= 8;
            inExcept++;
            continue;
        case OP_EXCEPT_END:
            current_try()->flags &= ~8;
            inExcept--;
            PopScope();
            continue;
        case OP_FILTER:
            current_try()->flags |= 4;
            inFilter++;
            continue;
        case OP_FILTER_END:
            current_try()->flags &= ~4;
            inFilter--;
            continue;
        case OP_LABEL:
            t->reached = 1;
            continue;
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
                continue;
            }
            break;
        }
        case OP_GOTO:
            label = t->src->sym->label;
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
            continue;
        }
        KeepLoopHandler(t, label, inHandler, finallyDepth);
    }
    __assume(inExcept == 0);            // nothing else reads it, and the original counts it
    freemem((tagMEMPOOL)8);
}
