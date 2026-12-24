// build: ltcg /GS
// WvmFinLowerExcept: the last step of lowering managed exception handling. The markers around the handlers become entries
// of the table of clauses, returns inside a clause become jumps to a common return, and what cannot be reached goes.
#include <malloc.h>
#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class Tuple;
struct tagBLOCK;
struct tagEXCEPTINFO;
struct ExceptRecord;
struct tagSEHINFO;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x35];
    unsigned char field_35;             // 0x35
    char field_36;
    Tuple *label;                       // 0x37: of a label, its tuple
    char field_3b[4];
    int refs;                           // 0x3f: of a label, how many use it
    char field_43[4];
    unsigned short flags;               // 0x47
};
#pragma pack(pop)

class Tuple {
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);

    void *vtable;
    Tuple *next;                        // 0x04
    unsigned opcode;                    // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    char field_e[2];
    TupleType type;                     // 0x10
    int field_14;
    Tuple *prev;                        // 0x18
    tagBLOCK *block;                    // 0x1c
    unsigned short line;                // 0x20
    unsigned short field_22;
    union {
        tagSYMBOL *sym;                 // 0x24: of an operand
        struct {
            unsigned char visited;      // 0x24: of a label
            unsigned char visitedAgain; // 0x25: of a label
        };
    };
    int field_28;
    tagSYMBOL *symbol;                  // 0x2c: of a label; of a branch, its exception state
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    int field_38;
    union {
        ExceptRecord *info;             // 0x3c: of a handler's marker
        tagSEHINFO *seh;                // 0x3c: of a marker of a __try
        Tuple *exitLabel;               // 0x3c: of a scope exit
        int level;                      // 0x3c: of a goto out of a scope
        void *scope;                    // 0x3c
    };
    int field_40;
    unsigned short field_44;            // 0x44

    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *FindPrevInstr(Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
    static Tuple *FindPrevLabelOrInstr(Tuple *t);
    static Tuple *FindNextBB(Tuple *t, unsigned char kind);
    static Tuple *FindOrMakeAnAdjacentLabel(Tuple *t);
    static Tuple *CopyUniqueList(Tuple *t, Tuple **p);
    static void Unlink(Tuple *t);
    static void Free(Tuple *t);
    static void Remove(Tuple *t, int how);
    static void RemoveBranch(Tuple *t);
    static void RemoveSwitch(Tuple *t);
    static void RemoveLabel(Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *MakeInstr(unsigned long opcode, TupleType type, Insert insert, Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char condition, Tuple *label, Tuple *test, Tuple *setter,
                             Insert insert, Tuple *where);
    static Tuple *MakeReturn(unsigned long opcode, TupleType type, Tuple *unused, Tuple *source, Insert insert,
                             Tuple *where);
};

enum { TUPLE_IS_INSTR = 1, KIND_BRANCH = 0x11, KIND_LABEL = 0x1a };

struct tagTUPLIST {
    tagTUPLIST *next;
    Tuple *tuple;
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // 0x1c
    Tuple *last;                        // 0x20
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;                // 0x08
    char field_c[0x48 - 0xc];
    int firstLine;                      // 0x48
    char field_4c[0xc8 - 0x4c];
    unsigned field_c8;                  // 0xc8
    char field_cc[0xe4 - 0xcc];
    unsigned flags;                     // 0xe4
};

// What the markers of the clauses point to.
struct FilterInfo {
    char field_0[0x1c];
    Tuple *tryStart;                    // 0x1c
    char field_20[0x34 - 0x20];
    tagFUNC *func;                      // 0x34: the filter, a function of its own
};
struct tagEXCEPTINFO {
    char field_0[0x10];
    tagSYMBOL *start;                   // 0x10
    char field_14[8];
    Tuple *end;                         // 0x1c
    char field_20[4];
    int hasBody;                        // 0x24
    char field_28[8];
    tagFUNC *func;                      // 0x30
};
struct _finally_info {
    int field_0;
    tagSYMBOL *start;                   // 0x04
    int field_8;
    Tuple *end;                         // 0x0c
    Tuple *last;                        // 0x10
};
struct TryExit {
    char field_0[0x10];
    Tuple *target;                      // 0x10
};
struct _eh_try_info {
    char field_0[0x34];
    Tuple *start;                       // 0x34
    char field_38[4];
    Tuple *end;                         // 0x3c
    TryExit *exit;                      // 0x40
};
struct ExceptRecord {
    tagEXCEPTINFO *handler;             // 0x00
    FilterInfo *filter;                 // 0x04
    _finally_info *finallyInfo;         // 0x08
    int field_c;
    _eh_try_info *tryInfo;              // 0x10
};
struct tagSEHINFO {
    int field_0;
    int kind;                           // 0x04
    char field_8[0x14];
    tagSYMBOL *field_1c;                // 0x1c
    char field_20[0x10];
    tagSYMBOL *field_30;                // 0x30
    char field_34[4];
    Tuple *start;                       // 0x38
    char field_3c[4];
    unsigned flags;                     // 0x40
    char field_44[0x18];
    Tuple *target;                      // 0x5c
    char field_60[0x40];
    Tuple *end;                         // 0xa0
};

// An entry of the table of clauses.
struct tagEIT {
    void *scope;                        // 0x00
    Tuple *handler;                     // 0x04
    Tuple *end;                         // 0x08
    int isFilter;                       // 0x0c
    tagEIT *next;                       // 0x10
};

// The clauses that are open (as in sehgenw/catch.cpp).
struct ClauseNode {
    void *info;
    int kind;
    ClauseNode *next;                   // 0x08
};

struct tagMODULE {
    char field_0[0x388];
    unsigned char flags;                // 0x388
};
struct CompilerState {
    char field_8[0x848];
    tagMODULE *module;                  // 0x850 of the thread's block
};
struct ThreadState {
    char field_0[8];
    CompilerState state;                // 0x8
    char field_854[0xdcb0 - 0x854];
    int absoluteLine;                   // 0xdcb0
    char field_dcb4[8];
    int line;                           // 0xdcbc
    char field_dcc0[0x129a4 - 0xdcc0];
    ClauseNode *clauses;                // 0x129a4
    ClauseNode *freeClauses;            // 0x129a8
};
__declspec(thread) ThreadState tls_0;      // the thread's block

extern TupleType g_103f99c4;
extern TupleType g_103fa10c;
extern unsigned short g_103fa134;       // the low half of a TupleType

char *getmem(unsigned pool, unsigned size);
unsigned long MapOpcode(unsigned long opcode);
void MscSetSkipLinenumber(tagFUNC *func);
void WvmEhStatesToTryFaults(tagFUNC *func);
void WvmFinLoEhBranches(Tuple *t);
void WvmEhCreateRetStubs(tagTUPLIST *leaves, tagTUPLIST *returns, tagFUNC *func);
Tuple *SehGetScopeGotoLabel(Tuple *branch, Tuple *label, int level, void (__fastcall *fn)(Tuple *));
void AddEITToEmitList(tagEIT *item);
int TCFinClause();
void TCFpushTry(_eh_try_info *info);
void TCFpushCatch(tagEXCEPTINFO *info);
void TCFpushFinally(_finally_info *info);
void TCFpushSEH(tagSEHINFO *info);

// The next four stand here (as in tuple/search.cpp and tuple/def_lookup.cpp) because the caller below knows which registers
// they leave alone.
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

__declspec(noinline) Tuple *Tuple::FindNextLabelOrInstr(Tuple *t)
{
    for (t = t->next; t; t = t->next)
        if ((t->flags & TUPLE_IS_INSTR) || t->kind == KIND_LABEL)
            return t;
    return 0;
}

__declspec(noinline) void Tuple::Unlink(Tuple *t)
{
    if (t->prev)
        t->prev->next = t->next;
    if (t->next)
        t->next->prev = t->prev;
    t->prev = 0;
    t->next = 0;
}

// The function of a filter, read again at each use.
static __forceinline tagFUNC *FilterOf(ExceptRecord *info)
{
    FilterInfo *filter = info->filter;
    __assume(info != 0);
    tagFUNC *func = filter->func;
    __assume(filter != 0);
    return func;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline unsigned BranchMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char MarkOf(Tuple *label) { return label->visited; }
static __forceinline unsigned char SecondMarkOf(Tuple *label) { return label->visitedAgain; }

static __forceinline CompilerState *State()
{
    CompilerState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// The line of an instruction. The assertion keeps each read a value of its own (docs/codegen.md, Reading fields).
static __forceinline unsigned short LineOf(Tuple *t) { unsigned short line = t->line; __assume(t != 0); return line; }

// New instructions get the line of t.
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_0.line = LineOf(t);
    if (LineOf(t))
        tls_0.absoluteLine = LineOf(t) + func->firstLine;
}

static __forceinline Tuple *TargetOf(Tuple *branch) { return branch->src->sym->label; }

static __forceinline void SetUsed(Tuple *label) { label->symbol->flags |= 1; }

CHECKED_READ(clauses)

static __forceinline void PopClause()
{
    ClauseNode *outer = Read_clauses(&tls_0)->next;
    Read_clauses(&tls_0)->next = tls_0.freeClauses;
    tls_0.freeClauses = tls_0.clauses;
    tls_0.clauses = outer;
}

// The list without its first and its last tuple, the marks of the function it is from.
static __forceinline Tuple *Strip(Tuple *list)
{
    Tuple *first = list->next;
    Tuple::Unlink(list);
    Tuple::Free(list);
    return first;
}

static __forceinline void Drop(Tuple *t)
{
    Tuple::Unlink(t);
    Tuple::Free(t);
}

// The tuple in front of a marker, after which its label goes. A label that is used gets an instruction after it.
static __forceinline Tuple *BeforeMarker(tagFUNC *func, Tuple *t)
{
    Tuple *prev = Tuple::FindPrevLabelOrInstr(t);
    if (prev && prev->kind == KIND_LABEL && prev->symbol->refs > 0) {
        MscSetSkipLinenumber(func);
        prev = Tuple::MakeInstr(0x6c0, g_103f99c4, Tuple::InsertAfter, prev);
        SetLine(func, t);
    }
    if (!prev)
        prev = t->prev;
    return prev;
}

static __forceinline int IsJump(unsigned opcode)
{
    if (opcode == 0x54d)
        return 0;
    if (opcode <= 0x5bb)
        return 1;
    if (opcode >= 0x71d)
        return 1;
    if (opcode == 0x627 || opcode == 0x63f || opcode == 0x6ae || opcode == 0x6af)
        return 1;
    return 0;
}

static __forceinline int IsPlainJump(Tuple *t)
{
    return t->kind == KIND_BRANCH && !t->info && IsJump(t->opcode);
}
// The same, but the original tests these two opcodes first in the last loops.
static __forceinline int IsJumpOn(Tuple *t)
{
    return t->kind == KIND_BRANCH && !t->info && (t->opcode == 0x6ae || t->opcode == 0x627 || IsJump(t->opcode));
}

// target holds a label, the end of a list and the instruction a jump leads to. It has no value at first; the original loads
// it from its unset home in front of the main loop, a slot it shares with end. Past the main loop it is read unset only if
// nothing has set it yet and the first label of a chain of jumps already has its mark.
// @ 0x10181b60 forced 0,128,129,1,2,10,3,4,5,36,37,38,19,24,25,40,41,42,43,44,49,50,51,57,58,59,55,60,47,48,61,62,63,64,199,201,11,12,26,27,28,29,30,119,120,121,122,123,189,190,191,193,194,124,125,126,127,13,14,15,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,195,31,32,33,34,35,207,208,130,131,132,147,148,20,21,22,23,52,53,54,46,56,138,139,45,200,65,66,67,82,88,72,89,90,91,92,185,93,94,95,96,97,210,98,133,134,135,136,137,178,99,100,68,87,69,70,73,74,75,76,80,81,86,71,39,186,187,108,109,6,7,8,9,83,84,85,16,17,18,117,118,77,78,79,174,102,103,104,110,170,203,204,205,206,171,188,149,111,179,166,165,167,168,169,183,146/211,212,213,214,215,216,217,218,219,220,221,222,223,224,192,202,225,226,227,228,229,112,113,140,141,142,172,173,184~,105,106,107,114,115,116,143,144,145,175,176,177,180,181,182,196,197,198,209~,101,230,231,232; lines docs/forced/10181b60.txt
void __fastcall WvmFinLowerExcept(tagFUNC *func)
{
    if ((func->flags & 0xa00000) && !(State()->module->flags & 4))
        WvmEhStatesToTryFaults(func);

    tls_0.freeClauses = 0;
    tls_0.clauses = 0;
    tagTUPLIST *leaves = 0;             // the returns inside a clause
    tagTUPLIST *returns = 0;            // the others
    Tuple *next;
    Tuple *end = func->graph->last->last;
    Tuple *target;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        SetLine(func, t);
        switch (t->opcode) {
        case 0x54d:
            Tuple::RemoveBranch(t);
            break;

        case 0x551: {                   // the exit of a scope
            Tuple *prev = Tuple::FindPrevInstr(t);
            target = Tuple::FindPrevInstr(t);
            if (prev->opcode != 0x587 && prev->opcode != 0x570 && prev->opcode != 0x58c && target->opcode != 0x6ae) {
                Tuple *exit;
                if ((func->flags & 0x4000000) && prev->seh->kind == 2)
                    exit = prev->seh->target;
                else if (prev->opcode == 0x57f && prev->info->tryInfo->exit)
                    exit = target->info->tryInfo->exit->target;
                else
                    exit = t;
                t = Tuple::MakeBranch(0x6ae, 0, exit->exitLabel, 0, 0, Tuple::InsertAfter, t);
                t->field_44 = g_103fa134;
            }
            target = Tuple::FindOrMakeAnAdjacentLabel(t);
            SetUsed(target);
            ExceptRecord *info = prev->info;
            switch (prev->opcode) {
            case 0x56e:
                ((tagSEHINFO *)info)->end = target;
                break;
            case 0x570:
            case 0x572:
                ((tagSEHINFO *)info)->field_30 = target->symbol;
                break;
            case 0x57f:
                info->tryInfo->end = target;
                break;
            case 0x589:
                info->handler->end = target;
                break;
            case 0x587:
                info->finallyInfo->end = target;
                break;
            default:
                info->finallyInfo->end = target;
                break;
            }
            break;
        }

        case 0x56d: {                   // the start of a __try
            tagSEHINFO *info = t->seh;
            Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(BeforeMarker(func, t));
            info->start = label;
            SetUsed(label);
            info->end = 0;
            TCFpushSEH(info);
            break;
        }

        case 0x56f:
        case 0x571: {
            Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(Tuple::FindPrevLabelOrInstr(t));
            t->seh->field_1c = label->symbol;
            SetUsed(label);
            break;
        }

        case 0x570:
        case 0x587:
            Tuple::MakeReturn(0x6ad, g_103f99c4, 0, 0, Tuple::InsertBefore, t);
        case 0x572:
        case 0x589: {
            tagEIT *entry = (tagEIT *)getmem(0, sizeof(tagEIT));
            entry->scope = t->scope;
            entry->next = 0;
            AddEITToEmitList(entry);
            PopClause();
            break;
        }

        case 0x573:
            t->seh->flags |= 4;
            break;

        case 0x575:
            t->seh->flags &= ~4;
            break;

        case 0x578: {                   // a goto out of a scope
            Tuple *branch = Tuple::FindNextBB(t, KIND_BRANCH);
            if (branch->opcode == 0x54c)
                break;
            // Nothing uses what this finds.
            for (Tuple *p = TargetOf(branch)->next; p; p = p->next) {
                if (p->opcode == 0x57f || p->opcode == 0x589 || p->opcode == 0x56e || p->opcode == 0x572)
                    break;
                _ReadWriteBarrier();        // the opcode is read again below
                if (BranchMask(p) && p->opcode != 0x54d)
                    p = TargetOf(p);
            }
            SetLine(func, branch);
            Tuple *label = SehGetScopeGotoLabel(branch, TargetOf(branch), t->level, 0);
            Tuple::MakeBranch(0x6ae, 0, label->symbol->label, 0, 0, Tuple::InsertAfter, branch);
            break;
        }

        case 0x57d: {                   // the start of a try
            _eh_try_info *info = t->info->tryInfo;
            Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(BeforeMarker(func, t));
            info->start = label;
            SetUsed(label);
            TCFpushTry(info);
            break;
        }

        case 0x57e: {                   // the start of a catch
            tagEXCEPTINFO *info = t->info->handler;
            if (info->hasBody) {
                Tuple *list = Strip(info->func->graph->first->first);
                target = list;
                while (Tuple *following = target->next)
                    target = following;
                Drop(target);
                Tuple::InsertListAfter(t->prev, list, 0);
            }
            tagSYMBOL *start = Tuple::FindOrMakeAnAdjacentLabel(Tuple::FindPrevLabelOrInstr(t))->symbol;
            info->start = start;
            start->flags |= 1;
            start->field_35 = 0x56;
            TCFpushCatch((tagEXCEPTINFO *)t->info);
            break;
        }

        case 0x57f:
            PopClause();
            break;

        case 0x586: {                   // the start of a finally
            _finally_info *info = t->info->finallyInfo;
            tagSYMBOL *start = Tuple::FindOrMakeAnAdjacentLabel(Tuple::FindPrevLabelOrInstr(t))->symbol;
            info->start = start;
            start->flags |= 1;
            start->field_35 = 0x56;
            TCFpushFinally(info);
            break;
        }

        case 0x58a: {                   // a filter: its body goes here
            tagEIT *entry = (tagEIT *)getmem(0, sizeof(tagEIT));
            entry->isFilter = 1;
            entry->scope = t->info->filter->tryStart->info->tryInfo->start;
            Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(t);
            entry->end = label;
            Tuple::MakeBranch(0x6ae, 0, label, 0, 0, Tuple::InsertBefore, t);
            Tuple *list = Tuple::CopyUniqueList(t->info->filter->func->graph->first->first, 0);
            if (FilterOf(t->info)->field_c8 > func->field_c8)
                func->field_c8 = FilterOf(t->info)->field_c8;
            list = Strip(list);
            entry->handler = list;
            target = list;
            while (Tuple *following = target->next)
                target = following;
            Drop(target);
            Tuple::InsertListAfter(t, list, 0);
            SetUsed(entry->end);
            SetUsed(entry->handler);
            AddEITToEmitList(entry);
            PopClause();
            break;
        }

        case 0x58b: {
            _finally_info *info = t->info->finallyInfo;
            tagEIT *entry = (tagEIT *)getmem(0, sizeof(tagEIT));
            entry->isFilter = 1;
            Tuple *label = Tuple::FindOrMakeAnAdjacentLabel(info->last);
            entry->end = label;
            entry->scope = t->info;
            entry->scope = t->info->tryInfo->start;
            entry->handler = info->start->label;
            SetUsed(label);
            SetUsed(entry->handler);
            AddEITToEmitList(entry);
            TCFpushFinally(info);
            break;
        }

        case 0x58c:
            Tuple::MakeReturn(0x6ad, g_103f99c4, 0, 0, Tuple::InsertBefore, t);
            PopClause();
            break;

        case 0x621: {                   // a return
            if (TCFinClause()) {
                tagTUPLIST *node = (tagTUPLIST *)_alloca(sizeof(tagTUPLIST));
                node->next = leaves;
                leaves = node;
                node->tuple = t;
            } else {
                tagTUPLIST *node = (tagTUPLIST *)_alloca(sizeof(tagTUPLIST));
                node->next = returns;
                returns = node;
                node->tuple = t;
            }
            break;
        }
        }
    }

    // The markers have done their work.
    end = func->graph->last->last;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        switch (t->opcode) {
        case 0x547:
            WvmFinLoEhBranches(t);
            break;
        case 0x551:
            Tuple::RemoveSwitch(t);
            break;
        case 0x57d:
        case 0x57e:
        case 0x586:
        case 0x58b:
            t->opcode = MapOpcode(0x4f6);
        case 0x54b:
        case 0x54c:
        case 0x54e:
        case 0x56d:
        case 0x56e:
        case 0x56f:
        case 0x570:
        case 0x571:
        case 0x572:
        case 0x573:
        case 0x575:
        case 0x578:
        case 0x579:
        case 0x57f:
        case 0x581:
        case 0x587:
        case 0x589:
        case 0x58c:
            Tuple::Remove(t, 0);
            break;
        case 0x6ae:
            break;
        default:
            if (t->kind == KIND_BRANCH && t->symbol)
                WvmFinLoEhBranches(t);
            break;
        }
    }

    if (leaves)
        WvmEhCreateRetStubs(leaves, returns, func);

    for (Tuple *t = func->graph->first->first; t; t = t->next)
        if (t->kind == KIND_LABEL)
            t->visited = 0;

    // Nothing after a jump, a return or the end of a filter is reached before the next label.
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        Tuple *last;
        if (t->opcode == 0x621) {
            last = t;
        } else if (t->opcode == 0x58a) {
            Tuple *stop = t->next;
            while (stop->opcode != 0x6ad)
                stop = stop->next;
            Tuple *after = Tuple::FindNextLabelOrInstr(stop);
            Tuple::Remove(t, 0);
            t = after;
            if (after->symbol->refs)
                continue;
            last = after;
        } else if (t->opcode == 0x6ae) {
            // Does it end in a loop of jumps?
            Tuple *label = TargetOf(t);
            while (!MarkOf(label)) {
                target = Tuple::FindNextInstr(label);
                if (!target)
                    break;
                label->visited = 1;
                label->visitedAgain = 0;
                if (!IsJumpOn(target))
                    break;
                label = TargetOf(target);
            }
            int cycle = target && IsPlainJump(target);
            label = TargetOf(t);
            while (!SecondMarkOf(label)) {
                target = Tuple::FindNextInstr(label);
                if (!target)
                    break;
                label->visitedAgain = 1;
                label->visited = 0;
                if (IsJumpOn(target))
                    label = TargetOf(target);
            }
            if (!cycle && !target) {    // it leads to the end of the function
                SetLine(func, label);
                last = Tuple::MakeInstr(0x675, g_103fa10c, Tuple::InsertAfter, t);
                t = Tuple::MakeInstr(0x603, g_103fa10c, Tuple::InsertAfter, t);
                Tuple::RemoveBranch(t->prev);
            } else {
                last = t;
            }
        } else {
            continue;
        }

        for (;;) {
            target = Tuple::FindNextLabelOrInstr(last);
            if (!target || target->opcode == 0x58a)
                break;
            if ((target->flags & TUPLE_IS_INSTR) && !(target->opcode == 0x6ae && target->next->opcode == 0x58a)) {
                Tuple::Remove(target, 0);
                continue;
            }
            if (target->kind != KIND_LABEL || target->symbol->refs || (target->symbol->flags & 1))
                break;
            Tuple::RemoveLabel(target);
        }
    }
}
