// DPPrepareForInlining: walks the tuples of a function and removes every inline-call marker (kind 0x12,
// intrinsic 0xb91), after recording the call's two results in the shader state.
#include "tuple.h"

#pragma pack(push, 1)
struct InlineInfo { char pad_00[0x0e]; int field_0e; };         // 0x0e: unaligned dword
struct InlineLink { int field_0; InlineInfo *info; };            // 0x04
struct InlineType { char pad_00[0x37]; InlineLink *link; };     // 0x37: unaligned pointer
#pragma pack(pop)
struct InlineSymRef { int field_0; InlineType *type; };         // 0x04

struct tagSYM {
    char pad_00[4];
    InlineType *type;                   // 0x04
    char pad_08[0x10];
    Tuple *def;                         // 0x18
};

struct FuncList { Tuple *first; };                              // 0x1c in the block record
struct FuncBlock { char pad_00[0x1c]; Tuple *first; };
struct FuncBody { FuncBlock *start; struct FuncEnd *end; };
struct FuncEnd { char pad_00[0x20]; Tuple *tuple; };
struct tagFUNC {
    char pad_00[8];
    FuncBody *body;                     // 0x08
};

struct InlineState {
    char pad_00[4];
    int field_4;
    int field_8;
};

extern "C" InlineState *__fastcall sub_102342d0();
extern "C" int __fastcall sub_10234380(Tuple *, Tuple *, Tuple **);
extern "C" void __fastcall sub_10236600(Tuple *);
void __fastcall Remove(Tuple *t);

static inline unsigned short IntrinOf(Tuple *t) { return t->intrinNum; }
static const unsigned short kInlineIntrin = 0xb91;

// @ 0x1022ca40 open 96% regalloc: next-tuple temp lands in eax (orig ecx) and the 16-bit intrinNum==0xb91 compare is cmp word [mem],cx (orig movzx eax + mov esi,0xb91 + cmp ax,si)
void __fastcall DPPrepareForInlining(tagFUNC *func)
{
    Tuple *end = func->body->end->tuple;
    for (Tuple *t = func->body->start->first->next; t != end;) {
        Tuple *next = t->next;
        t->line = 0;
        if (t->kind == 0x12 && IntrinOf(t) == kInlineIntrin) {
            Tuple *callee = t->src->sym->def->src;
            InlineState *state = sub_102342d0();
            state->field_4 = callee->sym->type->link->info->field_0e;
            state->field_8 = sub_10234380(t, t->src->next, 0);
            sub_10236600(t->src->sym->def);
            sub_10236600(t->src->next->sym->def);
            Remove(t);
        }
        t = next;
    }
}
