// Vectorises one loop: the preparing passes, the run-time checks, a scalar copy of the loop, and the new body.
// build: ltcg
#include "loopinfo.h"

struct tagFUNC;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
enum ISA_AVAILABILITY { ISA_NONE };
enum LUR_ANALYSIS_RESULT { LUR_VECTORIZED = 0, LUR_RESULT_41 = 0x41, LUR_RESULT_4e = 0x4e };
class VectorizerDiagnosticManager {
public:
    void QueueVectorizationDiagnostic(Tuple *loop, LUR_ANALYSIS_RESULT why);
};

// It starts at 0x130, where the file's own /LTCG link puts it.
struct ThreadState {
    char field_130[0xf5b0 - 0x130];
    VectorizerDiagnosticManager *diagnostics;       // 0xf5b0
    char field_f5b4[0xf5d7 - 0xf5b4];
    unsigned char usesRuntimeChecks;                         // 0xf5d7
};
extern __declspec(thread) ThreadState tls_130;

struct DDReferenceList {        // std::list of pairs, as dd.cpp has it
    void *head;
    unsigned count;
    int Any() const { int any = count != 0; __assume(any < 2); return any; }
    bool empty() const { return count == 0; }   // counted again at each test
};
struct DDRuntimeChecks {
    DDReferenceList *references;
    void *tuplePairs;
    void *coefficients;
    DDRuntimeChecks();
};
class DataDependence {
public:
    static bool DD_RuntimeChecks(Tuple *loop, DDRuntimeChecks *checks);
    static bool DD_AppendRuntimeChecks(tagFUNC *func, Tuple *loop, Tuple *where, DDRuntimeChecks *checks);
};

void __fastcall sub_10161d50(tagFUNC *func, Tuple *loop);
void __fastcall sub_10161c80(Tuple *loop, int width, ISA_AVAILABILITY &isa);
bool __fastcall sub_10161ab0(Tuple *loop);
void __fastcall sub_101619b0(Tuple *loop, int width);
bool __fastcall VECT_LoopIsGoodCandidate(Tuple *loop, int width);
Tuple *__fastcall sub_101a6a10(tagFUNC *func, Tuple *loop, int count);
void __fastcall sub_101a7350(tagFUNC *func, Tuple *loop, int width);
void __fastcall VECT_DistributeInner(tagFUNC *func, Tuple *loop, int width);
void __fastcall VECT_SimplifyLoopBodyIf(tagFUNC *func, Tuple *loop, Tuple *upper, Tuple *original);
void __fastcall VECT_ScalarPromote_BeforeCommit(tagFUNC *func, Tuple *loop, int width, ISA_AVAILABILITY &isa);
bool __fastcall sub_101e8af0(tagFUNC *func, Tuple *loop, int width, ISA_AVAILABILITY &isa, bool &flag);
void __fastcall sub_10173f50(tagFUNC *func, Tuple *loop, int width, ISA_AVAILABILITY isa);
void __fastcall sub_1016e2e0(tagFUNC *func, Tuple *loop, Tuple *original);
bool __fastcall VECT_IsaRuntimeChecks(tagFUNC *func, Tuple *loop, Tuple *where, ISA_AVAILABILITY isa);

static __forceinline Tuple *Sibling(Tuple *loop) { return InfoOf(loop)->sibling; }

static __forceinline void Report(Tuple *loop, LUR_ANALYSIS_RESULT why)
{
    tls_130.diagnostics->QueueVectorizationDiagnostic(loop, why);
}

static __forceinline void MarkVectorized(Tuple *loop)
{
    InfoOf(loop)->vectorized = 1;
    InfoOf(loop)->field_c0 = 1;
}

// @ 0x101652c0 forced 0,3,4,34,1,2,5,6,9,10,13,14,15,17,18,19,20,27,28,29,31,32,33,21,22,23,26,30,7,8,11,12~,24,25~,16; conv ?sub_10161d50@@YIXPAUtagFUNC@@PAVTuple@@@Z dead=0; conv ?sub_101a7350@@YIXPAUtagFUNC@@PAVTuple@@H@Z dead=0,2; conv ?VECT_DistributeInner@@YIXPAUtagFUNC@@PAVTuple@@H@Z dead=2; conv ?VECT_SimplifyLoopBodyIf@@YIXPAUtagFUNC@@PAVTuple@@11@Z dead=0; conv ?VECT_ScalarPromote_BeforeCommit@@YIXPAUtagFUNC@@PAVTuple@@HAAW4ISA_AVAILABILITY@@@Z dead=0; conv ?sub_101e8af0@@YI_NPAUtagFUNC@@PAVTuple@@HAAW4ISA_AVAILABILITY@@AA_N@Z dead=0; conv ?sub_10173f50@@YIXPAUtagFUNC@@PAVTuple@@HW4ISA_AVAILABILITY@@@Z dead=0,3; frame align pad; copyprop L27#7 off; reg byteBits ebx; reg t530 ecx; order 22 2 < 1
void __fastcall sub_101652c0(tagFUNC *func, Tuple *loop, int width)
{
    int byteBits = 8;                   // a variable: the original divides by a register
    ISA_AVAILABILITY isa = ISA_NONE;
    if (InfoOf(loop)->inner) {
        Report(loop, LUR_RESULT_41);
        return;
    }
    Tuple *upper = Tuple::Copy(InfoOf(loop)->upper, MEMPOOL_0);
    sub_10161d50(func, loop);
    sub_10161c80(loop, width, isa);
    if (!sub_10161ab0(loop))
        return;
    sub_101619b0(loop, width);
    if (!VECT_LoopIsGoodCandidate(loop, width))
        return;
    DDRuntimeChecks checks;
    if (!DataDependence::DD_RuntimeChecks(loop, &checks))
        return;
    DDReferenceList *references = checks.references;
    unsigned char &uses = tls_130.usesRuntimeChecks;
    uses |= references->Any();
    _ReadWriteBarrier();
    if (!references->empty() && InfoOf(loop)->field_e4) {
        Report(loop, LUR_RESULT_4e);
        return;
    }
    int count = width / byteBits / (int)(InfoOf(loop)->type.bits & 0xfff);
    switch (count) {
    case 2:
    case 4:
    case 8:
    case 16:
        break;
    case 1:
    default:
        return;
    }
    Tuple *original = sub_101a6a10(func, loop, count);
    InfoOf(original)->field_b2 = 1;
    InfoOf(loop)->field_38 = 0;
    sub_101a7350(func, loop, width);
    VECT_DistributeInner(func, loop, width);
    for (Tuple *l = Sibling(loop); l; l = Sibling(l)) {
        if (InfoOf(l)->field_b2)
            break;
        VECT_SimplifyLoopBodyIf(func, l, upper, original);
    }
    bool any = false;
    bool reported = false;
    for (Tuple *l = loop; l; l = Sibling(l)) {
        if (InfoOf(l)->field_b2)
            break;
        VECT_ScalarPromote_BeforeCommit(func, l, width, isa);
        bool nested = false;
        if (sub_101e8af0(func, l, width, isa, nested)) {
            any = true;
            if (!reported) {
                Report(loop, LUR_VECTORIZED);
                reported = true;
            }
            if (nested) {               // marked in both branches: the original tests `nested` before the stores
                MarkVectorized(l);
                for (Tuple *outer = l; outer; outer = InfoOf(outer)->outer)
                    InfoOf(outer)->field_c1 = 1;
            } else
                MarkVectorized(l);
            sub_10173f50(func, l, width, isa);
        } else
            sub_1016e2e0(func, l, original);
    }
    if (any) {
        Tuple *where = original->prev->prev;
        VECT_IsaRuntimeChecks(func, loop, where, isa);
        DataDependence::DD_AppendRuntimeChecks(func, loop, where, &checks);
        return;
    }
    InfoOf(original)->field_b2 = 0;
    InfoOf(original)->lower = Tuple::Copy(InfoOf(loop)->lower, MEMPOOL_0);
    InfoOf(original)->field_45 = InfoOf(loop)->field_45;
    InfoOf(original)->field_48 = InfoOf(loop)->field_48;
    InfoOf(original)->field_4c = InfoOf(loop)->field_4c;
    InfoOf(original)->field_4d = InfoOf(loop)->field_4d;
    InfoOf(original)->field_4e = InfoOf(loop)->field_4e;
    InfoOf(original)->field_4f = InfoOf(loop)->field_4f;
    InfoOf(original)->field_50 = InfoOf(loop)->field_50;
    for (Tuple *l = loop; l != original; l = Sibling(l))
        InfoOf(l)->field_b4 = 1;
}
