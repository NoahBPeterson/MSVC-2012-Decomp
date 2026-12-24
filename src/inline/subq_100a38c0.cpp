// build: ltcg
// CleanupInlinee (inline.obj): goes over the instructions of a function that is about to replace a call to it. They get
// the call's line, a return becomes an assignment to the call's result, and the markers of the function go away.

struct tagPROBEINFO;
struct tagTUPLELIST;
struct tagSYMBOL;
struct tagSYM;
struct tagFUNC;
class Tuple;

enum TyBaseType { TYB_INT = 1 };
enum TyFEAlign { TYF_1 = 1 };

class TupleType {
public:
    union {
        unsigned bits;                              // 0..11: the size, 12..16: the base type
        struct {
            unsigned sizeAndBase : 17;
            unsigned rest : 15;
        };
    };
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    __forceinline bool IsAggregate() const { unsigned base = BaseType(); return base == 6 || base == 7; }
    // An aggregate as large as a register or a pair of them.
    __forceinline bool IsSmallAggregate() const
    {
        return IsAggregate() && Size() != 0 && Size() <= 8 && (Size() & (Size() - 1)) == 0;
    }
    static __forceinline TupleType Make(TyBaseType base, unsigned short size)
    {
        TupleType type;
        type.Init(base, size, TYF_1);
        return TupleType(type);                     // copied once more in the original, too
    }
    static bool EquivType(const TupleType &a, const TupleType &b);
    int IsCompatibleWith(TupleType other) const;

private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple {
public:
    typedef void (*Insert)(Tuple *, Tuple *);

    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    void *block;                                    // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    union { tagSYM *sym; unsigned short isInlined; };       // 0x24
#pragma pack(push, 4)
    union {
        __int64 value;                              // 0x28: of a constant
        tagPROBEINFO *probe;                        // 0x28: of an instruction
    };
#pragma pack(pop)
    Tuple *src;                                     // 0x30
    union { Tuple *dst; tagFUNC *function; };       // 0x34
    int field_38;
    Tuple *list;                                    // 0x3c
    unsigned char field_40[3];
    unsigned char isEncoded : 1;                    // 0x43: of a block's start, whether `id` names the scope as well
    unsigned long id;                               // 0x44

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void MoveBefore(Tuple *t, Tuple *where);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where);
    static Tuple *MakeMbUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Tuple *size, Insert insert,
                              Tuple *where);
    static Tuple *MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *c,
                                Tuple *d, unsigned short number, Insert insert, Tuple *where);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeExcept(unsigned long opcode, TupleType type);
    static Tuple *MakeLabel(tagSYMBOL *symbol);
    static void Remove(Tuple *t, int);
    static void Free(Tuple *t);
    static Tuple *FindPrevLabelOrInstrBB(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *label, int);
    static Tuple *AppendSrc(Tuple *t, Tuple *leaf);
    static Tuple *AppendDst(Tuple *t, Tuple *leaf);
};

struct tagMOD;
class IdScopeManager {
public:
    unsigned long EncodeIdCrossScope(tagMOD *module, bool, unsigned long id);
};

struct tagMOD {
    char field_0[0x2c8];
    IdScopeManager *idScopes;                       // 0x2c8
    char field_2cc[0x394 - 0x2cc];
    unsigned flags;                                 // 0x394: 0x1000 when it has line numbers
};

struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;                                 // 0x08
};

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08
    char field_9[0x18 - 9];
    Tuple *definition;                              // 0x18
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
    Tuple *last;                                    // 0x20
};

struct FlowGraph {
    tagBLOCK *first;                                // 0x00
    tagBLOCK *last;                                 // 0x04
};

struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    int field_4;
    FlowGraph *graph;                               // 0x08
};

struct DpContext {
    char field_0[0x5c];
    unsigned flags;                                 // 0x5c: 0x8000000 while a stub is processed
};

struct ThreadState {
    char field_0[0xdcbc];
    unsigned line;                                  // 0xdcbc: for the instructions made from now on
    unsigned savedLine;                             // 0xdcc0
    char field_dcc4[0xdccc - 0xdcc4];
    tagFUNC *function;                              // 0xdccc
    char field_dcd0[0xdcf4 - 0xdcd0];
    int optimizing;                                 // 0xdcf4
    char field_dcf8[0xdd24 - 0xdcf8];
    DpContext *dpContext;                           // 0xdd24
    char field_dd28[0xeae0 - 0xdd28];
    int instructionCount;                           // 0xeae0
    char field_eae4[0x1073c - 0xeae4];
    int pogoPhase;                                  // 0x1073c: 2 when a profile is used
    char field_10740[0x10770 - 0x10740];
    int field_10770;                                // 0x10770
    char field_10774[0x123f4 - 0x10774];
    int field_123f4;                                // 0x123f4
};
__declspec(thread) ThreadState tls_0;

int IsDPDebugCodegen();
int IsDPWrappedIntrinsic(Tuple *t);
int WrnUpdateMarklist(tagTUPLELIST **list, Tuple *t, Tuple *other);
Tuple *SduRemoveNoEffect(Tuple *t, int);
Tuple *RdrAddCvts(Tuple **leaf, TupleType type, Tuple **where);
int AsmReachesExit(Tuple *t);
tagSYMBOL *newlabel();
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
extern TupleType g_103e7a80, g_103e7a84, g_103e7a88, g_103e7a8c, g_103e7a90;

// The bodies of two callees. The original was compiled by the linker, which had seen which registers they leave alone.
// Is a stub for a data-parallel region being compiled? As in src/p2dpc/stubprocessing.cpp.
__declspec(noinline) int InDPStubProcessing()
{
    DpContext *context = tls_0.dpContext;
    if (context && (context->flags & 0x8000000))
        return 1;
    return 0;
}

// A stand-in for src/fgopt/equivtype.cpp, which compares the whole word: the same answer from the two parts of it. This
// one uses ecx, and the caller of the original does not rely on ecx after the call.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.sizeAndBase == b.sizeAndBase && a.rest == b.rest;
}

enum { KIND_CONST = 7, KIND_BLOCKSTART = 0x11, KIND_BRANCH = 0x14, KIND_PRAGMA = 0x16, KIND_LABEL = 0x1a };

enum {
    OP_LEA = 0x4fc, OP_SYM = 0x4fd, OP_ASSIGN = 0x510, OP_MBASSIGN = 0x525, OP_RETURN = 0x528,
    OP_ADD = 0x52c, OP_SUB = 0x52d, OP_MUL = 0x52e, OP_DIV = 0x534,
    OP_BLOCK = 0x545, OP_EXITGOTO = 0x54e, OP_ASM = 0x555, OP_EXCEPT = 0x577, OP_REGION = 0x579, OP_NOP = 0x58f,
    OP_SCOPESTART = 0x598, OP_SCOPEEND = 0x599, OP_TRYSTART = 0x5a3, OP_TRYEND = 0x5a4,
};

// The readers below go through a local and an __assume: the original keeps these reads apart from the other reads
// of the same member.
static __forceinline int IsSymbolReference(Tuple *t)
{
    int result = (1 << t->kind) & 6;
    __assume(t != 0);
    return result;
}

static __forceinline bool IsConst(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind == KIND_CONST;
}

static __forceinline unsigned short LineOf(Tuple *t)
{
    unsigned short line = t->line;
    __assume(t != 0);
    return line;
}

static __forceinline Tuple *DefinitionOf(Tuple *t)
{
    Tuple **definition = &t->sym->definition;
    __assume(definition != 0);
    return *definition;
}

static __forceinline Tuple *Next(Tuple *t)
{
    Tuple **next = &t->next;
    __assume(next != 0);
    return *next;
}

static __forceinline Tuple *Prev(Tuple *t)
{
    Tuple *prev = t->prev;
    __assume(t != 0);
    return prev;
}

// Whether an instruction of the inlined function will not be there in the end: x + 0, x - 0, x * 1, x / 1.
static __forceinline bool DoesNothing(Tuple *t)
{
    unsigned long opcode = t->opcode;
    switch (opcode) {
    case 0x52c: case 0x52d: case 0x52e: case 0x530: case 0x531: case 0x532: case 0x533: case 0x534: case 0x535:
    case 0x536: case 0x537: case 0x538: case 0x53d: case 0x53f: case 0x540: case 0x541: case 0x542: case 0x543:
    case 0x544: {
        Tuple *src = t->src;
        bool firstIsZero = src && IsConst(src) && src->value == 0;
        bool firstIsOne = src && IsConst(src) && src->value == 1;
        bool secondIsZero = Next(src) && IsConst(Next(src)) && Next(src)->value == 0;
        bool secondIsOne = Next(src) && IsConst(Next(src)) && Next(src)->value == 1;
        // Read again here: with `opcode` the compiler sees that at most one of the four tests can be true.
        bool addsZero = t->opcode == OP_ADD && (firstIsZero || secondIsZero);
        bool subtractsZero = t->opcode == OP_SUB && secondIsZero;
        bool timesOne = t->opcode == OP_MUL && (firstIsOne || secondIsOne);
        bool overOne = t->opcode == OP_DIV && secondIsOne;
        return addsZero || subtractsZero || timesOne || overOne;
    }
    }
    return false;
}

// The number only tells the two calls apart: each has branch counts of its own.
template<int Place> static __forceinline void EncodeBlockId(Tuple *t, tagMOD *module, tagMOD *scope)
{
    if (scope != module)
        t->id = scope->idScopes->EncodeIdCrossScope(module, false, t->id);
    t->isEncoded = 1;
}

static __forceinline void Unlink(Tuple *t)
{
    t->prev->next = t->next;
    t->next->prev = Prev(t);
}

// The original tests the size for each of the three vector types.
static __forceinline bool IsXmm(const TupleType &type)
{
    return (type.BaseType() == 0xc && type.Size() <= 0x10) || (type.BaseType() == 0xd && type.Size() <= 0x10) ||
           (type.BaseType() == 0xe && type.Size() <= 0x10);
}

// @ 0x100a38c0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,30,31,56,57,24,25,26,27,28,29,32,33,34,35,36,37,38,39,40,65,41,42,43,58,59,44,60,61,62,63,45,46,47,48,49,50,51,52,53,54,55~,66,67,68,69,70,71,72,80,73,74,75,76,64,77,78,79,88,89,144,90,138,139,91,92,93,82,83,94,84,85,86,118,87,108,109,110,111,112,113,97,98,99,100,101,102,103,104,95,96,105,107,114,115,116,117,119,120,122,123,124,125,126,127,128,129,130,131,135,81,121,134,106,132,133/136,137,140,141,142,143,145,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,163,164,165,166,167,168,169,170,171,172,173,174,175,176,177,178,179,180,181,182,183,184,185,186,187,188,189,190,191,192,193,194,195,196,197,198,199,200,201,202,203,204,205,206; frame align on; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; counts entry=45069000 bi@617.0=0:0:0 fill L4#1=42656000/2413000 L13#1=45069000/0 @31=0 @32=45069000 @33=0 @34=1451728000 L19#2=0/1451728000 L21#1=1451728000/0 L23#1=1451728000/0 L25#1=1119736000/331992000 L30#1=1420766000/30962000 L32#1=1389804000/30962000 L34#1=660375000/791353000 L35#1=787977000/3376000 L37#1=787985000/90000 L45#1=1414633000/37095000 L99#1=1414633000/0 L124#1=1078541000/336092000 L155#1=1078102000/439000 @29=45069000 @30=1406659000 L144#1=0/273650000 L25#2=331476000/516000 @213=194000 @214=4896000 @269=2382000 @270=70806000 L127#1=138302000/0 L138#1=273650000/0 L46#1=37095000/0 L53#1=2593000/34502000 L62#1=2234000/359000 L62#2=120000/239000 L67#1=0/0 L85#1=0/2354000 @183=14720000 @184=19782000 L55#1=11239000/8543000 @181=19782000 @182=0 L58#1=34502000/0 L77#4=0/0 L81#1=0/0 L63#3=0/0 L77#3=0/0 L35#2=98000/3278000 L5#1=1221000/1192000 L5#2=1191000/1000 L55#2=8434000/109000 L156#1=439000/0 L158#1=259000/180000 @131=0 @132=90000 L39#1=610000/90000 @129=90000 @130=610000 L39#2=0/90000 L158#2=180000/0 @89=0 @90=516000 L13#2=0/0 L5#3=1000/0 L5#4=0/0 L21#2=0/0 L21#3=0/0 L46#2=0/0 L100#1=0/0 L100#2=0/0 L102#1=0/0 L102#2=0/0 L107#1=0/0 L107#2=0/0 L107#3=0/0 L107#4=0/0 L107#5=0/0 L107#6=0/0 L120#1=0/0 @599=0 @600=0 @597=0 @598=0 @619=0 @620=0 L131#1=0/0 L131#2=0/0 L131#3=0/0 L131#4=0/0 L131#5=0/0 L131#6=0/0 L131#7=0/0 L131#8=0/0 L131#9=0/0 @617=0 @618=0 L156#2=0/0 v@1=2:135348000,4:138302000,5:62442000 vflags@1=2 L26#1=34566000/297426000 L63#1=239000/0 L63#2=0/0 L77#1=2354000/0 L77#2=0/0 L107#7=0/0; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; tailmerge L75,L88 on; prio t2176 148; prio t2164 149; reg t2151#1 ecx; reg t2157#1 eax; reg t2194#1 ecx; reg _call$1#1 eax; reg _call$1#2 eax; reg _resultOpcode$1#1 eax; lines docs/forced/100a38c0.txt
tagPROBEINFO *CleanupInlinee(tagFUNC *inlinee, tagFUNC *func, tagSYM *result, Tuple *call, tagSYM *,
                             tagTUPLELIST **marked)
{
    tagPROBEINFO *probe = 0;
    unsigned long resultOpcode;
    if (result) {
        if (result->storage == 4 || result->storage == 3 || result->storage == 5 || result->storage == 6)
            resultOpcode = OP_LEA;
        else
            resultOpcode = OP_SYM;
    }
    tagMOD *caller = func->symbol->module;
    tagMOD *module = inlinee->symbol->module;
    tagMOD *scope = tls_0.function->symbol->module;
    bool useCallLine = !((caller->flags & 0x1000) && (module->flags & 0x1000));
    int tryDepth = 0;
    bool isWrapped = false;

    for (Tuple *t = inlinee->graph->first->first, *next; t; t = next) {
        next = t->next;
        if (useCallLine && !InDPStubProcessing())
            t->line = LineOf(call);
        if (InDPStubProcessing() && IsDPWrappedIntrinsic(t) && LineOf(t) == 0)
            isWrapped = true;
        if (isWrapped)
            t->line = LineOf(call);
        if ((t->flags & 1) && !(t->kind == KIND_BRANCH && t->opcode == OP_NOP)) {
            if (!DoesNothing(t))
                tls_0.instructionCount++;
        }

        if (t->opcode == OP_TRYSTART)
            tryDepth++;
        else if (t->opcode == OP_TRYEND)
            tryDepth--;
        if (tryDepth == 0) {
            if (t->opcode == OP_BLOCK && !t->isEncoded) {
                EncodeBlockId<1>(t, module, scope);
            } else if (t->opcode == OP_REGION) {
                for (Tuple *inner = t->list->next->function->graph->first->first; inner; inner = inner->next) {
                    if (inner->opcode == OP_BLOCK && !inner->isEncoded)
                        EncodeBlockId<2>(inner, module, scope);
                }
            }
        }

        if (t->opcode == OP_RETURN) {
            if (IsDPDebugCodegen() && LineOf(t) != 0) {
                ThreadState *state = &tls_0;
                state->savedLine = state->line;
                state->line = LineOf(t);
                Tuple::MakeIntrinsic(0x553, g_103e7a84, 0, 0, 0, 0, 0, 0x992, Tuple::InsertBefore, t);
                state->line = state->savedLine;
            }
            if (!result) {
                for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                    if (IsSymbolReference(leaf) && DefinitionOf(leaf))
                        SduRemoveNoEffect(DefinitionOf(leaf), 0);
                }
                if (tls_0.pogoPhase == 2)
                    probe = t->probe;
            } else {
                Tuple *assign;
                if (IsSymbolReference(t->src) && DefinitionOf(t->src)) {
                    if (t->type.IsAggregate() && !(t->type.IsSmallAggregate() && !tls_0.field_123f4)) {
                        assign = Tuple::MakeMbUnary(OP_MBASSIGN, t->type, Tuple::MakeSym(resultOpcode, t->type, result),
                                                    t->src, Tuple::MakeIntConst(g_103e7a80, t->type.Size()),
                                                    Tuple::InsertBefore, t);
                        if (tls_0.pogoPhase) {
                            assign->probe = t->probe;
                            t->probe = 0;
                        }
                    } else {
                        assign = Tuple::MakeUnary(OP_ASSIGN, t->type, Tuple::MakeSym(resultOpcode, t->type, result),
                                                  t->src, Tuple::InsertAfter, DefinitionOf(t->src));
                    }
                } else {
                    if (t->type.IsAggregate() && !(t->type.IsSmallAggregate() && !tls_0.field_123f4) &&
                        tls_0.field_123f4) {
                        assign = Tuple::MakeMbUnary(OP_MBASSIGN, t->type, Tuple::MakeSym(resultOpcode, t->type, result),
                                                    t->src, Tuple::MakeIntConst(g_103e7a80, t->type.Size()),
                                                    Tuple::InsertBefore, t);
                        if (tls_0.pogoPhase) {
                            assign->probe = t->probe;
                            t->probe = 0;
                        }
                    } else if (t->type.IsCompatibleWith(result->type)) {
                        Tuple *dst = Tuple::MakeSym(resultOpcode, t->type, result);
                        assign = Tuple::MakeUnary(OP_ASSIGN, t->type, dst, t->src, Tuple::InsertBefore, t);
                    } else {
                        Tuple *src = t->src;
                        RdrAddCvts(&src, result->type, &t->prev);
                        Tuple *dst = Tuple::MakeSym(resultOpcode, result->type, result);
                        assign = Tuple::MakeUnary(OP_ASSIGN, result->type, dst, src, Tuple::InsertBefore, t);
                    }
                }
                assign->line = t->line;
            }
            WrnUpdateMarklist(marked, t, 0);
            Tuple::Remove(t, 0);
        } else if (t->opcode == OP_ASM) {
            if (result && AsmReachesExit(t)) {
                TupleType type = result->type;
                if (type.BaseType() == 3 || type.BaseType() == 4)
                    type.sizeAndBase = TupleType::Make(TYB_INT, type.Size()).sizeAndBase;

                if (type.Size() > 4 && type.BaseType() != 5 && type.BaseType() != 0xf &&
                    !TupleType::EquivType(type, g_103e7a88) && !TupleType::EquivType(type, g_103e7a8c) &&
                    !TupleType::EquivType(type, g_103e7a90) && !IsXmm(type)) {
                    // The result is in two registers.
                    TupleType half = TupleType::Make((TyBaseType)type.BaseType(), 4);
                    Tuple *low = Tuple::MakeSym(resultOpcode, half, SymMakeEquiv(result, half, 4, 0));
                    Tuple::AppendDst(t, low);
                    Tuple *except = Tuple::MakeExcept(OP_EXCEPT, half);
                    Tuple::InsertAfter(t, except);
                    Tuple::AppendSrc(except, low);
                    Tuple::AppendDst(t, Tuple::MakeSym(resultOpcode, half, SymMakeEquiv(result, half, 4, 4)));
                } else {
                    Tuple::AppendDst(t, Tuple::MakeSym(resultOpcode, type, result));
                }
            }
            if (useCallLine) {
                for (Tuple *line = t->list; line; line = line->next)
                    line->line = call->line;
            }
        } else if (t->kind == KIND_PRAGMA) {
            switch (t->opcode) {
            case OP_SCOPEEND:
                if (IsDPDebugCodegen()) {
                    for (Tuple *prev = t->prev; prev; prev = t->prev) {
                        if (prev->kind != KIND_BLOCKSTART || prev->list || prev->opcode == 0x54d ||
                            !(prev->opcode <= 0x5bb || prev->opcode >= 0x71d || prev->opcode == 0x627 ||
                              prev->opcode == 0x63f || prev->opcode == 0x6ae || prev->opcode == 0x6af))
                            break;
                        Tuple::MoveBefore(prev, t);
                    }
                }
                // fall through
            case OP_SCOPESTART:
                if (IsDPDebugCodegen()) {
                    t->isInlined = 1;
                    break;
                }
                // fall through
            case 0x5a0: case 0x5b0: case 0x5b1: case 0x5b2: case 0x5b3: case 0x5b4: case 0x5b5: case 0x5b8: case 0x5b9:
                if (tls_0.optimizing) {
                    t->isInlined = 1;
                    break;
                }
                // fall through
            default:
                WrnUpdateMarklist(marked, t, 0);
                Unlink(t);
                Tuple::Free(t);
                break;
            }
        } else if (t->opcode == OP_EXITGOTO) {
            if (tls_0.pogoPhase != 2 || !tls_0.field_10770) {
                Tuple *label = Tuple::FindPrevLabelOrInstrBB(func->graph->last->last);
                if (!label || label->kind != KIND_LABEL) {
                    label = Tuple::MakeLabel(newlabel());
                    Tuple::InsertBefore(func->graph->last->last->prev, label);
                }
                Tuple::ReplaceBranchTarget(t, label, 0);
            }
        }
    }
    return probe;
}
