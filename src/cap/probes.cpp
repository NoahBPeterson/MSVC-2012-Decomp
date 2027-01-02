// cap.obj: insert probe calls into a function.
#include "module.h"
#include "fesymbol.h"
#include "bottomup.h"
#include "func.h"
#include "block.h"
#include "accessors.h"
#include "context.h"
#include "tuple.h"

enum tagMEMPOOL;
class Tuple;

struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation bottomUp;                       // 0x50
};
#pragma pack(push, 1)
#pragma pack(pop)

extern TupleType g_103fa348;                            // the type of a pointer
extern TupleType g_103fa34c;                            // the type of the probe intrinsics

Tuple *CapChangeSDSUtoSDMU(Tuple *t);

CHECKED_READ(definition)
CHECKED_READ(dst)
CHECKED_READ(node)
CHECKED_READ(src)
CHECKED_READ(symbol)

// Whether a leaf names a symbol; the mask stays in a local, as c2 keeps the `and`.
static __forceinline int NamesSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Whether a leaf is a symbol with one definition.
static __forceinline int HasDefinition(Tuple *t)
{
    return NamesSymbol(t) && Read_definition(Read_symbol(t));
}

static __forceinline int HasInfo(tagSYMBOL *sym)
{
    int bit = sym->hasInfo;
    return bit;
}

// True for a call of a function that is known never to return.
static __forceinline int NeverReturns(Tuple *call)
{
    Tuple *callee = Read_src(call);
    if (callee->kind == 4 && Read_symbol(callee)) {
        tagSYMBOL *sym = Read_symbol(callee);
        if (sym->flags_u8 & 0x80)
            return 1;
        if (sym->storage == 4 && HasInfo(sym) && Read_node(Read_symbol(callee))->bottomUp.get_ipIsNoReturn())
            return 1;
    }
    return 0;
}

static __forceinline int EndsRun(Tuple *t)
{
    int mask = (1 << t->kind) & 0xa0000;                // kinds 0x11 and 0x13
    return mask || t->kind == 0x1a || t->kind == 0x15 && t->opcode == 0x555 || t->kind == 0x18;
}

// Puts the call-attributed-profiling intrinsics around the calls of a function: 0xba2 with the function and the callee
// before a call, 0xba3 with the function after one that returns.
// @ 0x10223120 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; cse L23#2 off; cse L29#10 off; cse L29#5 off; reg s849 ecx
void CapInsertProbes(tagFUNC *func)
{
    TupleType pointer = g_103fa348;
    if (func->flags_e6 & 1)
        return;
    Tuple *start = 0;                                   // before the first instruction of the run; nothing reads it
    for (Tuple *t = func->graph->head->first; t; t = t->next) {
        if (EndsRun(t)) {
            start = 0;
            continue;
        }
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (!start)
            start = t->prev;
        CContext *state = &tlsContext;
        if (!(state->module->flags_398 & 0x1000) || t->kind != 0xe)
            continue;
        Tuple *callee = t->src;
        if (HasDefinition(callee))
            CapChangeSDSUtoSDMU(Read_definition(Read_symbol(callee)));
        else if (callee->kind == 6 && (!Read_src(callee) || HasDefinition(Read_src(callee))) &&
                 (!Read_dst(callee) || HasDefinition(Read_dst(callee))))
            CapChangeSDSUtoSDMU(Read_definition(Read_symbol(Read_src(callee))));
        Tuple *self = Tuple::MakeCodeAddr(0x505, func->sym);
        Tuple *address = Tuple::Copy(t->src, (tagMEMPOOL)0);
        Tuple *target = Tuple::MakeTmpUnary(0x50d, pointer, address, Tuple::InsertBefore, t);
        Tuple *caller = Tuple::MakeTmpUnary(0x50d, pointer, self, Tuple::InsertBefore, t);
        Tuple::MakeIntrinsic(0x553, g_103fa34c, 0, caller->dst, target->dst, 0, 0, 0xba2, Tuple::InsertBefore, t);
        if (NeverReturns(t))
            continue;
        self = Tuple::MakeCodeAddr(0x505, func->sym);
        Tuple *next = t->next;
        caller = Tuple::MakeTmpUnary(0x50d, pointer, self, Tuple::InsertBefore, next);
        Tuple::MakeIntrinsic(0x553, g_103fa34c, 0, caller->dst, 0, 0, 0, 0xba3, Tuple::InsertBefore, next);
    }
}
