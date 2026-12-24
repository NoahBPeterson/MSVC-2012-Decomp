// Inserts all the checks of a function and marks its unsafe locals (the first pass).
// build: ltcg
#define TLS_START 0xd0
#define TLS_STATE tls_d0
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
    if (t->opcode == 0x579 && *(int *)((char *)((tagSYM *)t->field_38[1])->symbol + 0x34) != 0)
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
    TLS_STATE.field_b958 = 0;
    TLS_STATE.hasGuards = 0;
    TLS_STATE.field_b97c = 0;
    if (ShouldNotInstrument(fn)) {
        TLS_STATE.secondPass = 0;
        TLS_STATE.unsafe.Clear();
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
    if (TLS_STATE.field_1073c == 2) {
        TLS_STATE.field_1074c = 0;
        TLS_STATE.field_10760 = 1;
    }
    if (TLS_STATE.enabled && !FWvmSafe.value) {
        FgBuildFlowGraph(fn, 0);
        FgLoopRecog(fn, 0);
    }
}
