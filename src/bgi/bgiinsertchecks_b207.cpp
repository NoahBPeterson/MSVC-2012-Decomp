// Inserts all the checks of a function and marks its unsafe locals (the first pass).
// build: ltcg
#include "bgi_checks_b207.h"
int ShouldNotInstrument(tagFUNC *);
void RecomputeSafety(tagFUNC *);
void AnalyzeIntrinsic(tagFUNC *, Tuple *, Tuple **, Tuple **);
void AnalyzeWrite(tagFUNC *, Tuple *, Tuple *, tagTUPLIST *);
void AnalyzeCall(tagFUNC *, Tuple *);
int HasObjectArg(Tuple *);
unsigned SizeOfArgs(Tuple *);
void ColorUnsafeLocals(tagFUNC *, unsigned __int64, Tuple *, Tuple *, int);
int CFGInsertChecks(tagFUNC *);
void InsertEntrypointWrapperCalls(tagFUNC *, int);
void FgBuildFlowGraph(tagFUNC *, int);
void FgLoopRecog(tagFUNC *, int);

// The real body (bgi/instructionlist.cpp, 0x101c8740): the whole-program link knows that it leaves edx (the tuple) alone.
__declspec(noinline) int IsInstructionList(tagFUNC *, Tuple *t)
{
    int r = 0;
    if (t->opcode == 0x579 && *(int *)((char *)((tagSYM *)t->condition_3c)->symbol + 0x34) != 0)
        r = 1;
    else if (t->kind == 0x15 && t->opcode == 0x555)
        r = 1;
    else if (t->opcode == 0x58d)
        r = 1;
    return r;
}

// @ 0x101c4260 forced conv ?RecomputeSafety@@YIXPAUtagFUNC@@@Z dead=0; conv ?AnalyzeWrite@@YIXPAUtagFUNC@@PAVTuple@@1PAUtagTUPLIST@@@Z dead=3; conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1
void BGIInsertChecks(tagFUNC *fn)
{
    Tuple *address = 0, *size = 0;
    unsigned argumentBytes = 0;
    int multiple = 0;
    tlsContext.tls_b954[1] = 0;
    tlsContext.hasGuards = 0;
    tlsContext.tls_b97c = 0;
    if (ShouldNotInstrument(fn)) {
        tlsContext.tls_b954[0] = 0;
        ((_tag_NSYMLIST &)tlsContext.unsafeLocals).Clear();
        return;
    }
    if (CheckMode() >= 0x8000000 && CheckMode() <= 0x18000000) {
        RecomputeSafety(fn);
        Tuple *end = fn->blocks->last->last;
        Tuple *next;
        for (Tuple *t = fn->blocks->first->first->next; t != end; t = next) {
            next = t->next;
            if (!(t->flags & 1) || IsInstructionList(fn, t))
                continue;
            if (t->kind == 0x12) {
                AnalyzeIntrinsic(fn, t, &address, &size);
                continue;
            }
            if (t->opcode == 0x528)
                multiple = 1;
            for (Tuple *d = t->dst; d; d = d->next)
                AnalyzeWrite(fn, t, d, 0);
            if (t->opcode == 0x545) {
                AnalyzeCall(fn, t);
                if (HasObjectArg(t))
                    argumentBytes += SizeOfArgs(t);
            }
        }
        ColorUnsafeLocals(fn, argumentBytes, address, size, multiple);
    } else
        multiple = CFGInsertChecks(fn);
    if (fn->symbol->field_5c & 0x4000000)
        InsertEntrypointWrapperCalls(fn, multiple);
    if (tlsContext.profileMode == 2) {
        tlsContext.rebuilding = 0;
        tlsContext.flakyCounts = 1;
    }
    if (tlsContext.optimizing && !FWvmSafe.value) {
        FgBuildFlowGraph(fn, 0);
        FgLoopRecog(fn, 0);
    }
}
