// Makes DllMain call the profiling runtime when the DLL is unloaded: its counts are written before it is gone.
#include "accessors.h"
#include "access.h"
#include "context.h"
#include "symbol.h"
#include "func.h"
#include "block.h"

static const tagMEMPOOL PoolZero = (tagMEMPOOL)0;

CHECKED_READ(line)

enum { KIND_ENTRY = 0x17, KIND_IS_LEAF = 6 };           // the second is a mask of tuple kinds
enum {
    OP_ASSIGN = 0x510,
    OP_RETURN = 0x528,
    OP_COMPARE = 0x53d,
    OP_CALL = 0x545,
    OP_CBRANCH = 0x546,
    OP_GOTO = 0x547,
    OP_ARGUMENTS_END = 0x598
};
enum { CC_NONE = 0, CC_NOT_EQUAL = 2 };
typedef void (__fastcall *InsertProc)(Tuple *, Tuple *);

struct SymbolOwner {
    char field_0[0x10];
    int isAliased;                                      // 0x10
};
void __fastcall SymSetSyDef(tagSYM *, Tuple *);
tagSYMBOL *__fastcall newlabel();
tagSYMBOL *__fastcall libentry(const char *name, int, unsigned long);
extern TupleType g_103fa1f8;                            // int
extern TupleType g_103fa1fc;                            // void
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNoDllMainCallback;

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}

// The parameters of a function hang on its entry tuple.
static __forceinline Tuple *SecondParameter(Tuple *entry) { return ((Tuple *)entry->field_2c)->next; }

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    State()->line = Read_line(t);
    if (Read_line(t))
        State()->sourceLine = Read_line(t) + func->firstLine;
}
static __forceinline int IsKindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10204690 exact
void __fastcall PogoInsertPogoRTCallFromDllMain(tagFUNC *func)
{
    if (FPogoNoDllMainCallback.value)
        return;
    Tuple *entry = Tuple::FindNext(func->graph->first->first, KIND_ENTRY);
    SetLine(func, entry);
    Tuple *reason = SecondParameter(entry);
    TupleType reasonType = reason->type;
    Tuple *reserved = reason->next;
    TupleType reservedType = reserved->type;
    Tuple *last = Tuple::FindNextOpcode(entry, OP_ARGUMENTS_END);
    Tuple *where = last ? last->next : entry->next;

    // unloading = reason == DLL_PROCESS_DETACH && reserved == 0
    Tuple *copy = Tuple::Copy(reason, PoolZero);
    Tuple *value = Tuple::MakeIntConst(reasonType, 0);
    Tuple *compare = Tuple::MakeTmpCompare(OP_COMPARE, reasonType, copy, value, Tuple::InsertBefore, where);
    Tuple *notUnloading = Tuple::MakeLabel(newlabel());
    Tuple::MakeBranch(OP_CBRANCH, CC_NOT_EQUAL, notUnloading, compare->dst, compare, Tuple::InsertBefore, where);
    copy = Tuple::Copy(reserved, PoolZero);
    value = Tuple::MakeIntConst(reservedType, 0);
    compare = Tuple::MakeTmpCompare(OP_COMPARE, reservedType, copy, value, Tuple::InsertBefore, where);
    Tuple::MakeBranch(OP_CBRANCH, CC_NOT_EQUAL, notUnloading, compare->dst, compare, Tuple::InsertBefore, where);
    Tuple *unloading = Tuple::MakeTmpVar(g_103fa1f8);
    Tuple::MakeUnary(OP_ASSIGN, g_103fa1f8, unloading, Tuple::MakeIntConst(g_103fa1f8, 1), Tuple::InsertBefore, where);
    Tuple *done = Tuple::MakeLabel(newlabel());
    Tuple::MakeBranch(OP_GOTO, CC_NONE, done, 0, 0, Tuple::InsertBefore, where);
    Tuple::InsertBefore(where, notUnloading);
    Tuple::MakeUnary(OP_ASSIGN, g_103fa1f8, Tuple::Copy(unloading, PoolZero), Tuple::MakeIntConst(g_103fa1f8, 0), Tuple::InsertBefore, where);
    Tuple::InsertBefore(where, done);

    // Before each return: if (unloading) PgoRTClientUnload();
    Tuple *next;
    for (Tuple *t = where; t; t = next) {
        next = t->next;
        if (t->opcode != OP_RETURN)
            continue;
        SetLine(func, t);
        copy = Tuple::Copy(unloading, PoolZero);
        value = Tuple::MakeIntConst(g_103fa1f8, 1);
        compare = Tuple::MakeTmpCompare(OP_COMPARE, g_103fa1f8, copy, value, Tuple::InsertBefore, t);
        Tuple *skip = Tuple::MakeLabel(newlabel());
        Tuple::MakeBranch(OP_CBRANCH, CC_NOT_EQUAL, skip, compare->dst, compare, Tuple::InsertBefore, t);
        tagSYMBOL *unload = libentry("PgoRTClientUnload", 0, 0);
        Tuple::MakeCall(OP_CALL, g_103fa1fc, 0, Tuple::MakeUserAddr(unload), 0, Tuple::InsertBefore, t);
        Tuple::InsertBefore(t, skip);
        // The return value now lives across a call: its single definition no longer holds.
        for (Tuple *src = t->src; src; src = src->next)
            if (IsKindIn(src->kind, KIND_IS_LEAF) && src->sym->def) {
                if (!((SymbolOwner *)src->sym->owner)->isAliased)
                    src->sym->def = 0;
                else
                    SymSetSyDef(src->sym, 0);
            }
    }
}
