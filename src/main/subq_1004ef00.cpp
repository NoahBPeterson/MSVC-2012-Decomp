// @ 0x1004ef00 forced 0,2,4,6,8,10,12,22,23,24,25,26,28,29,30,32,33,35,36,38,39,41,42,44,45,47,48,50,51,53,54,55,56,58,59,60,27,13,15,16,18,19,21,14,17,20/1,3,5,7,9,11,31,34,37,40,43,46,49,52,57; conv ?LiMdFuncInit@@YIXPAUtagFUNC@@@Z dead=0; order 9 2 < 1

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagFUNC;
class Tuple;

extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern __declspec(thread) int tls_dcbc;   // line offset, reset around every pass
extern __declspec(thread) int tls_123f4;  // mode flag: the native-only passes are skipped when set
extern __declspec(thread) int tls_1073c;  // Pogo flag
extern __declspec(thread) int tls_dd44;   // volatile ops converted

// SymbolEmission's flag is a bool that only the main thread may write; reading it is a plain load.
class ValidateNoWorkerWrite;
template <class T, class Validate> class AccessControlled {
public:
    operator T() const { return value; }
private:
    T value;
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;
    Tuple *last;
};
struct tagENTRY {
    tagBLOCK *field_0;
    tagBLOCK *field_4;
};
struct tagSYMBOL {
    char pad_0[0x36];
    unsigned char flags_36;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagENTRY *entry;
};

class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
};

void RefOptimizeLifetimes(tagFUNC *);
void GlobalOptimize(tagFUNC *);
int SymGarbageCollection(tagFUNC *);
void OpeqBitAssigns(tagFUNC *);
void OptFuncExpr(tagFUNC *, int);
void PogoOptimizeValueProbes(tagFUNC *);
int MscInitializerOptsAreAllowed(tagFUNC *);
void MscUpdateSeenDynInitializers(tagFUNC *);
int MscGlobalCtorOpt(tagFUNC *);
void ItfFuncInterf2(tagFUNC *);
void LiMdFuncInit(tagFUNC *);
class SymbolEmission {
public:
    static void EmitSymbols();
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};
void GrgIdentifyCandidates(tagFUNC *);
void Opeq(tagFUNC *);
void SizeOpt(tagFUNC *);
void Mul2Shift(tagFUNC *);
void dop2_InsertProfileProbes(tagFUNC *);
void MscConvertVolatileOps(tagFUNC *);
void AddrModes(tagFUNC *);
unsigned FgDoEarlyLateFlowOptsOnce(tagFUNC *);
void MscBuildQuestion(tagFUNC *);
void RdrConstantVectorInitToIntrin(Tuple *, Tuple **);

static __forceinline Tuple *NextOf(Tuple *t)
{
    Tuple *next = t->next;
    __assume(t != 0);
    return next;
}

// The barriers below keep the line offset's store in front of what follows it, as the original has it.
#define CHK() do { if (AbortInProgress) ExitPass(0x80); tls_dcbc = 0; } while (0)
#define LO0() (tls_dcbc = 0)

int dop2_PreLowerGlobalOpts(tagFUNC *func)
{
    CHK();
    RefOptimizeLifetimes(func);
    LO0();
    CHK();
    GlobalOptimize(func);
    LO0();
    CHK();
    SymGarbageCollection(func);
    LO0();
    CHK();
    OpeqBitAssigns(func);
    LO0();
    CHK();
    OptFuncExpr(func, 2);
    LO0();
    _ReadWriteBarrier();
    if (tls_1073c == 2)
        PogoOptimizeValueProbes(func);
    if (MscInitializerOptsAreAllowed(func)) {
        CHK();
        int folded = MscGlobalCtorOpt(func);
        LO0();
        if (folded) {
            CHK();
            ItfFuncInterf2(func);
            LO0();
            LiMdFuncInit(func);
            if (SymbolEmission::DeferSymbolEmission)
                func->symbol->flags_36 &= 0xfe;
            else
                SymbolEmission::EmitSymbols();
            return 1;
        }
    } else {
        MscUpdateSeenDynInitializers(func);
    }
    if (!tls_123f4) {
        tagBLOCK *lastBlock = func->entry->field_4;
        Tuple *end = lastBlock->last;
        Tuple *next;
        for (Tuple *t = func->entry->field_0->first->next; t != end; t = next) {
            if (!(t->flags & 1)) {
                next = t->next;
                continue;
            }
            next = t->next;
            if (t->opcode == 0x510)
                RdrConstantVectorInitToIntrin(t, &next);
        }
    }
    CHK();
    ItfFuncInterf2(func);
    LO0();
    if (!tls_123f4) {
        CHK();
        GrgIdentifyCandidates(func);
        LO0();
    }
    CHK();
    Opeq(func);
    LO0();
    if (!tls_123f4) {
        CHK();
        SizeOpt(func);
        LO0();
        if (!tls_123f4) {
            CHK();
            Mul2Shift(func);
            LO0();
        }
    }
    dop2_InsertProfileProbes(func);
    CHK();
    MscConvertVolatileOps(func);
    tls_dd44 = 1;
    LO0();
    if (!tls_123f4) {
        CHK();
        AddrModes(func);
        LO0();
    }
    CHK();
    while (FgDoEarlyLateFlowOptsOnce(func))
        ;
    LO0();
    _ReadWriteBarrier();
    if (tls_1073c != 1) {
        CHK();
        MscBuildQuestion(func);
        LO0();
    }
    return 0;
}
