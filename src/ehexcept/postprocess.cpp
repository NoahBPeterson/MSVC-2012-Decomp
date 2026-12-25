// postprocess_CxxEH (ehexcept.obj): the pass over a function's tuples after the C++ exception constructs are known.
// It joins neighbouring destructor actions, puts labels and scope exits around the try, catch and finally regions, and
// moves the code that follows a return from a catch in front of the end of the try.
// build: ltcg
#include "accessors.h"

CHECKED_READ(line)
CHECKED_READ(source)
CHECKED_READ(except)

class Tuple;
struct tagFUNC;
struct tagSYMBOL;
struct tagSOURCEHASH;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x35];
    unsigned char storage;      // 35
    char field_36;
    Tuple *label;               // 37
};
struct CompilandInfo {
    char field_0[0xb2];
    struct SourceInfo { int field_0, field_4; } *source;    // b2
};
#pragma pack(pop)
struct tagSYM {
    char field_0[8];
    unsigned char kind;         // 08
};
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct _eh_info {
    _eh_info *hashNext, *next, *stackNext, *original;
    unsigned kind : 8;          // 10
    unsigned field_10_8 : 24;
    int state, previousState;
    Tuple *tuples;              // 1c
};
struct _eh_list {
    _eh_list *next, *prev, *tail;
    _eh_info *info;
};
struct _catch_info {
    char field_0[0x10];
    tagSYMBOL *label;           // 10
    int field_14;
    Tuple *end;                 // 18
    int field_1c;
    Tuple *scopeExit;           // 20
};
struct _finally_info {
    int field_0;
    tagSYMBOL *label;           // 04
    Tuple *end;                 // 08
    int field_c;
    Tuple *scopeExit;           // 10
};
struct _eh_try_info {
    _eh_try_info *next;
    _eh_try_info *outer;        // 04
    char field_8[0x18];
    _catch_info *first;         // 20
    _catch_info *last;          // 24
    char field_28[8];
    tagSYMBOL *label;           // 30
    int field_34;
    Tuple *end;                 // 38
    char field_3c[0xc];
    Tuple *scopeExit;           // 48
};
struct DtorAction {
    DtorAction *next;
};
struct ExceptData {
    union { _catch_info *handler; int count; Tuple *action; };      // 00
    union { _eh_info *info; _eh_list *states; };                    // 04
    union { _finally_info *finally; _eh_info *state; };             // 08
    int field_c;
    union { _eh_try_info *tryInfo; DtorAction *actions; };          // 10
    int field_14;
    unsigned char flags;                                            // 18
};
enum { EXCEPT_NO_STACK = 1 };   // the try is not on the stack of open ones

class Tuple {
public:
    void *vtable;
    Tuple *next;                // 04
    unsigned long opcode;       // 08
    unsigned char kind;         // 0c
    unsigned char flags;        // 0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;             // 10
    int field_14;
    Tuple *prev;                // 18
    int field_1c;
    unsigned short line;        // 20
    unsigned short field_22;
    union { tagSYM *sym; tagSYMBOL *symbol; };      // 24
    int field_28;
    tagSYMBOL *label;           // 2c
    Tuple *src;                 // 30
    Tuple *dst;                 // 34
    int field_38;
    ExceptData *except;         // 3c

    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakeLabelRef(Tuple *, int);
    static Tuple *AddToBranchList(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertListAfter(Tuple *, Tuple *);
    static void MoveBefore(Tuple *, Tuple *);
    static void MoveRangeBefore(Tuple *, Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void Unlink(Tuple *);
    static void FreeList(Tuple *);
    static Tuple *FindNextOpcode(Tuple *, unsigned long);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *FindPrevInstr(Tuple *);
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;               // 1c
};
struct BlockList {
    tagBLOCK *first;
};
struct tagFUNC {
    char field_0[8];
    BlockList *blocks;          // 08
    char field_c[0x48 - 0xc];
    int firstLine;              // 48
};
struct TupleList {
    TupleList *next;
    Tuple *tuple;
};
struct tagFILELIST {
    int field_0, field_4;
    unsigned short *name;       // 08
    int field_c;
};

// The thread's state from offset 0x1b0 on: the link of this file alone puts it there.
struct ThreadState {
    char field_1b0[0xdb24 - 0x1b0];
    _eh_try_info *currentTry;   // db24
    char field_db28[0xdb3c - 0xdb28];
    _eh_info *states;           // db3c
    char field_db40[0xdcb0 - 0xdb40];
    unsigned long sourceLine;   // dcb0
    char field_dcb4[0xdcbc - 0xdcb4];
    int line;                   // dcbc
    char field_dcc0[0xdd24 - 0xdcc0];
    CompilandInfo *compiland;   // dd24
    char field_dd28[0x123f4 - 0xdd28];
    int wvm;                    // 123f4
};
extern __declspec(thread) ThreadState tls_1b0;
extern TupleType g_103fa54c;    // the type of an int

char *getmem(unsigned, unsigned);
tagSYMBOL *newlabel();
Tuple *ExceptMakeScopeExit(Tuple::Insert, Tuple *, Tuple *);
_eh_try_info *ehtry_pop();
// As in returnfromcatch.cpp: the caller relies on edx over the call.
__declspec(noinline) int TupIsReturnFromCatch(Tuple *t)
{
    if (!(t->flags & 1))
        return 0;
    if (t->opcode == 0x528)
        return 1;
    if (t->opcode != 0x547)
        return 0;
    Tuple *target = t->src->symbol->label->next;
    while (target->kind == 0x1a)
        target = target->next;
    return target->kind == 0x18;
}
int InDPStubProcessing();
void CleanupEHStates(tagFUNC *);
void MscSetSkipLinenumber(tagFUNC *);
unsigned long LinVirtualToPhysicalExtended(unsigned long, unsigned short **, tagSOURCEHASH **);
unsigned long LinSetFilename(tagFILELIST *);

static __forceinline void LinkBefore(Tuple *where, Tuple *t)
{
    t->prev = where->prev;
    where->prev = t;
    t->next = where;
    t->prev->next = t;
}

static __forceinline unsigned short LineAfter(const Tuple *t)
{
    unsigned short line = t->line;
    __assume(t != 0);
    return line;
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_1b0.line = t->line;
    if (Read_line(t))
        tls_1b0.sourceLine = Read_line(t) + func->firstLine;
}

static __forceinline int IsSymbolOperand(const Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char StorageOf(const tagSYMBOL *symbol)
{
    unsigned char storage = symbol->storage;
    __assume(symbol != 0);
    return storage;
}

// Ends the last catch of the try in front of `t`.
static __forceinline void EndCatch(Tuple *t, _eh_try_info *region, _catch_info *&last)
{
    Tuple *end = Tuple::MakeExcept(0x589, g_103fa54c);
    end->except = (ExceptData *)getmem(0, sizeof(ExceptData));
    end->except->info = t->except->info;
    end->except->handler = last;
    end->except->tryInfo = region;
    LinkBefore(t, end);
}

static __forceinline Tuple *NewLabelAfter(Tuple *t)
{
    Tuple *label = Tuple::MakeLabel(newlabel());
    Tuple::InsertListAfter(t, label);
    return label;
}

// The label that `t` jumps to when it leaves the catch: the one that follows, the target of the jump that follows, or
// a new one.
static __forceinline Tuple *LabelAfter(Tuple *t, Tuple *p, Tuple *&next)
{
    for (; p; p = p->next) {
        switch (p->kind) {
        case 0x0c: case 0x0d: case 0x0e: case 0x0f: case 0x10:
        case 0x11: case 0x12: case 0x13: case 0x14: case 0x15:
        case 0x1f:
            if (p->opcode != 0x547)
                return NewLabelAfter(t);
        case 0x1a:
            if (p->flags & 1) {
                Tuple *label = p->src->symbol->label;
                Tuple::Remove(p, 0);
                next = t->next;
                return label;
            }
            return p;
        case 0x16:
            if (p->opcode != 0x599)
                return NewLabelAfter(t);
            break;
        default:
            p = 0;
            break;
        }
        if (!p)
            break;
    }
    return NewLabelAfter(t);
}

// The linked Remove discards its second argument.
void Free(void *);
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// Hands out the address, so that c2 knows the state may change with every store through a pointer.
__declspec(noinline) ThreadState *StateOfThread()
{
    return &tls_1b0;
}

// @ 0x10225080 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,35,34,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,52,53,54,55,56,57,58,59,51~,60,61,62,63,64,66,67,68,69,70,71,72,73,74,75,76,65,77,78,79,80,81,82,84,85,86,87,92,88,89,90,91,93,94,83~,96,97,98,95,99,100,101,102,103,104,105,108,109,110,111,112,117,118,106,107,113,114,115,116,119,120,121,122,123,124,125,126,127,128,129,130,131,132,133,134,135,136,137,138,139,140,141,143,144,145,146,147,142,148,149,150; frame align on; conv ?MakeLabelRef@Tuple@@SIPAV1@PAV1@H@Z dead=1; counts entry=0 bi@245.0=0:0:0 bi@305.0=0:0:0 bi@349.0=0:0:0 bi@457.0=0:0:0 bi@465.0=0:0:0 bi@529.0=0:0:0 fill; speed off; reg _src$1 esi; reg _region$1#2 edi; reg _p$1#2 edi; reg _before$1 ecx; reg t1790 edx; reg t1838 edx
void __fastcall postprocess_CxxEH(tagFUNC *func, int phase)
{
    unsigned short line = 0;
    Tuple *next;
    tls_1b0.currentTry = 0;
    for (Tuple *t = func->blocks->first->first; t; t = next) {
        next = t->next;
        tls_1b0.line = t->line;
        if (Read_line(t))
            tls_1b0.sourceLine = Read_line(t) + func->firstLine;
        if (!(t->flags & 1)) {
            if (t->kind == 0x16 && t->opcode == 0x599)
                line = t->line;
            continue;
        }
        switch (t->opcode) {
        case 0x57d: {
            _eh_try_info *region = t->except->tryInfo;
            if (!(t->except->flags & EXCEPT_NO_STACK)) {
                region->outer = tls_1b0.currentTry;
                tls_1b0.currentTry = region;
            }
            region->last = 0;
            break;
        }

        case 0x57e: {
            _eh_try_info *region = t->except->tryInfo;
            _catch_info *handler = t->except->handler;
            if (handler == region->first) {
                unsigned short last = LineAfter(t) == line ? Tuple::FindPrevInstr(t)->line : line;
                Tuple *branch = Tuple::MakeBranch(0x547, 0, region->label->label, 0, 0, Tuple::InsertBefore, t);
                branch->line = last;
                t = branch->next;
                if (tls_1b0.wvm) {
                    region->end = Tuple::MakeLabel(newlabel());
                    LinkBefore(t, region->end);
                    region->scopeExit = ExceptMakeScopeExit(Tuple::InsertBefore, t, region->label->label);
                }
            } else if (tls_1b0.wvm) {
                region->last->end = Tuple::MakeLabel(newlabel());
                LinkBefore(t, region->last->end);
                EndCatch(t, region, region->last);
                region->last->scopeExit = ExceptMakeScopeExit(Tuple::InsertBefore, t, region->label->label);
            }
            LinkBefore(t, Tuple::MakeLabel(handler->label));
            region->last = handler;
            break;
        }

        case 0x57f: {
            _eh_try_info *region = t->except->tryInfo;
            if (tls_1b0.wvm) {
                _catch_info *last = region->last;
                if (last) {
                    Tuple *label = Tuple::MakeLabel(newlabel());
                    last->end = label;
                    LinkBefore(t, label);
                    EndCatch(t, region, last);
                    last->scopeExit = ExceptMakeScopeExit(Tuple::InsertBefore, t, region->label->label);
                }
            }
            for (next = t->next; next; next = next->next)
                if ((next->flags & 1) || (next->kind == 0x16 && next->opcode == 0x597) || next->kind == 0x18 ||
                    (next->kind == 0x1a && !StorageOf(next->label)))
                    break;
            // The end of the try and the label after it go in front of `next`.
            Tuple::Unlink(t);
            Tuple *label = region->label->label;
            label->prev = next->prev;
            label->prev->next = label;
            t->prev = label;
            label->next = t;
            t->next = next;
            next->prev = t;
            if (!(t->except->flags & EXCEPT_NO_STACK))
                ehtry_pop();
            break;
        }

        case 0x586:
        case 0x58b: {
            _eh_try_info *region = t->except->tryInfo;
            _finally_info *finally = t->except->finally;
            Tuple *label = Tuple::MakeLabel(newlabel());
            region->end = label;
            LinkBefore(t, label);
            region->scopeExit = ExceptMakeScopeExit(Tuple::InsertBefore, t, finally->label->label);
            LinkBefore(t, finally->label->label);
            break;
        }

        case 0x587:
        case 0x58c: {
            _eh_try_info *region = t->except->tryInfo;
            _finally_info *finally = t->except->finally;
            Tuple *label = Tuple::MakeLabel(newlabel());
            finally->end = label;
            LinkBefore(t, label);
            finally->scopeExit = ExceptMakeScopeExit(Tuple::InsertAfter, t, region->label->label);
            break;
        }

        case 0x57b: {
            // Joins the destructor actions that follow at once and belong to the same state.
            Tuple *end = t->next;
            while (end->opcode != 0x57c)
                end = end->next;
            Tuple *after;
            for (Tuple *p = end->next; p; p = after) {
                after = p->next;
                if ((p->flags & 1) && p->opcode == 0x57b) {
                    ExceptData *data = t->except;
                    if (data->state != Read_except(p)->state)
                        break;
                    data->count += Read_except(p)->count;
                    DtorAction *action = t->except->actions;
                    while (DtorAction *following = action->next)
                        action = following;
                    action->next = Read_except(p)->actions;
                    _eh_list *tail = t->except->states->tail;
                    tail->next = Read_except(p)->states;
                    Read_except(p)->states->prev = tail;
                    t->except->states->tail = Read_except(p)->states->tail;
                    Tuple::Remove(end, 0);
                    while (after->opcode != 0x57c)
                        after = after->next;
                    end = after;
                    end->except->action = t;
                    after = end->next;
                    next = after;
                    Tuple::Remove(p, 0);
                } else if (p->kind != 0x16 || p->opcode != 0x599) {
                    break;
                }
            }
            break;
        }

        case 0x548:
        case 0x54f: {
            _eh_try_info *region = tls_1b0.currentTry;
            if (t->opcode == 0x548)
                while (!region->last)
                    region = region->outer;
            Tuple *src = t->src;
            if (!IsSymbolOperand(src) || src->sym->kind != 3)
                break;

            Tuple *first = t->next;
            int depth = 0;
            Tuple *stop;
            for (stop = first; stop; stop = stop->next) {
                if (stop->opcode == 0x57b)
                    depth++;
                else if (stop->opcode == 0x57c)
                    depth--;
                if (depth == 0 && (TupIsReturnFromCatch(stop) || stop->opcode == 0x547)) {
                    Tuple *endTry = stop;
                    do
                        endTry = Tuple::FindNextOpcode(endTry, 0x57f);
                    while (region != endTry->except->tryInfo);
                    if (stop->opcode != 0x547)
                        stop = Tuple::FindNextInstr(stop);
                    Tuple *where;
                    for (where = endTry->next; where; where = where->next)
                        if ((where->flags & 1) || (where->kind == 0x16 && where->opcode == 0x597) ||
                            (where->kind == 0x16 && where->opcode == 0x598) || where->kind == 0x18 ||
                            (where->kind == 0x1a && !StorageOf(where->label)) ||
                            (where->kind == 0x1a && where == stop->src->symbol->label))
                            break;
                    SetLine(func, where);
                    if (Read_source(tls_1b0.compiland) && Read_source(tls_1b0.compiland)->field_4) {
                        unsigned short *name;
                        tagSOURCEHASH *hash = 0;
                        LinVirtualToPhysicalExtended(tls_1b0.sourceLine, &name, &hash);
                        tagFILELIST file;
                        file.name = name;
                        file.field_c = 0;
                        LinSetFilename(&file);
                    }
                    MscSetSkipLinenumber(func);

                    Tuple *skip = Tuple::MakeLabel(newlabel());
                    Tuple::MakeBranch(0x547, 0, skip, 0, 0, Tuple::InsertBefore, where);
                    LinkBefore(where, skip);
                    Tuple *moved = Tuple::MakeLabel(newlabel());
                    LinkBefore(skip, moved);

                    // Line markers whose scope ends in the moved range stay behind.
                    TupleList *scopes = 0;
                    Tuple *before = t->next;
                    next = before;
                    for (Tuple *p = before; p; p = p->next) {
                        if (p == stop) {
                            for (; scopes; scopes = scopes->next) {
                                if (before != scopes->tuple)
                                    Tuple::MoveBefore(before, scopes->tuple);
                                before = scopes->tuple;
                            }
                            break;
                        }
                        if (p->kind != 0x16)
                            continue;
                        if (p->opcode == 0x598) {
                            TupleList *scope = (TupleList *)getmem(8, sizeof(TupleList));
                            scope->next = scopes;
                            scope->tuple = p;
                            scopes = scope;
                        } else if (p->opcode == 0x599) {
                            if (!scopes) {
                                if (before != p)
                                    Tuple::MoveBefore(before, p);
                            } else {
                                scopes = scopes->next;
                            }
                        }
                    }
                    Tuple::MoveRangeBefore(skip, next, stop);
                    Tuple::MakeBranch(0x547, 0, moved, 0, 0, Tuple::InsertAfter, t);
                    first = t->next;
                    next = first;
                    break;
                }
            }

            Tuple *label = LabelAfter(t, first, next);
            Tuple::AddToBranchList(label, t);
            Tuple::ReplaceSrc(t, t->src, Tuple::MakeLabelRef(label, 0));
            break;
        }
        }
    }

    for (_eh_info *info = tls_1b0.states; info; info = info->next) {
        if (info->tuples && info->kind != 6 && info->kind != 7) {
            Tuple::FreeList(info->tuples);
            info->tuples = 0;
        }
    }
    if (InDPStubProcessing())
        CleanupEHStates(func);
}
