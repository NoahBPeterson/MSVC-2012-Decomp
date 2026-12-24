// Inserts the calls to a function's wrappers at its entry and at its exits.
// build: ltcg
#define TLS_START 0xe0
#define TLS_STATE tls_e0
#include "bgi_checks_b207.h"
int is_entrypoint_helper(tagSYMBOL *, int);
const char *_GetWrapperName(char *name, const char *prefix);
tagSYMBOL *GetWrapper(const char *name);

// The real body of FirstInstruction (bgi/functions.cpp, 0x101c6c30): the whole-program link knows that it leaves ecx alone.
__declspec(noinline) Tuple *FirstInstruction(tagFUNC *func)
{
    Tuple *t = func->blocks->first->first;
    while (!(t->flags & 1))
        t = t->next;
    return t;
}

// The call passes on the function's own parameters, and an entry point's helper always gets three.
// @ 0x101c71c0 forced frame align pad; reg t323 eax
__declspec(noinline) void InsertEntrypointWrapperCall(tagFUNC *fn, Tuple *callee, Tuple *where)
{
    Tuple *entry = Tuple::FindNext(fn->blocks->first->first, 0x17);
    int count = 0;
    SetLine(fn, where);
    Tuple *call = Tuple::MakeCall(0x545, g_103e79a8, 0, callee, (unsigned char)(fn->symbol->flags & 0x1c), Tuple::InsertBefore, where);
    Tuple *at = call;
    for (Tuple *p = entry->parameters; p; p = p->next) {
        at = Tuple::MakeTmpUnary(0x50d, p->type, Tuple::Copy(p, POOL_0), Tuple::InsertBefore, at);
        Tuple::AppendSrc(call, at->dst);
        count++;
    }
    if (is_entrypoint_helper(fn->symbol, 1)) {
        for (; count < 3; count++) {
            at = Tuple::MakeTmpUnary(0x50d, g_103e79ac, Tuple::MakeIntConst(g_103e79ac, 0), Tuple::InsertBefore, at);
            Tuple::AppendSrc(call, at->dst);
        }
    }
}

// The absolute line is computed from the node's own line here, without the checked read.
static __forceinline void SetLineOf(tagFUNC *fn, Tuple *t)
{
    TLS_STATE.line = Read_line(t);
    if (t->line)
        TLS_STATE.absoluteLine = t->line + fn->baseLine;
}

static __forceinline Tuple *MakeWrapperAddr(tagFUNC *fn, const char *prefix)
{
    char *name = fn->symbol->name;
    return Tuple::MakeCodeAddr(0x505, GetWrapper(_GetWrapperName(name, prefix)));
}

// @ 0x101c7300 forced frame align on
void InsertEntrypointWrapperCalls(tagFUNC *fn, int multiple)
{
    Tuple *enter = MakeWrapperAddr(fn, "_guardES_");
    Tuple *leave = MakeWrapperAddr(fn, "_guardEE_");
    InsertEntrypointWrapperCall(fn, enter, FirstInstruction(fn));
    if (multiple) {
        Tuple *end = fn->blocks->last->last;
        Tuple *next;
        for (Tuple *t = fn->blocks->first->first->next; t != end; t = next) {
            next = t->next;
            if (t->opcode == 0x528) {
                SetLineOf(fn, t);
                InsertEntrypointWrapperCall(fn, Tuple::Copy(leave, POOL_0), t);
            }
        }
    } else {
        Tuple *t = Tuple::FindPrev(fn->blocks->last->last, 0x18);
        SetLineOf(fn, t);
        InsertEntrypointWrapperCall(fn, leave, t);
    }
}
