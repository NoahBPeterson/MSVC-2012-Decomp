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
    __forceinline bool IsAggregate() const { return BaseType() == 6 || BaseType() == 7; }
    // An aggregate as large as a register or a pair of them.
    __forceinline bool IsSmallAggregate() const
    {
        return IsAggregate() && Size() != 0 && Size() <= 8 && (Size() & (Size() - 1)) == 0;
    }
    static __forceinline TupleType Make(TyBaseType base, unsigned short size)
    {
        TupleType type;
        type.Init(base, size, TYF_1);
        return TupleType(type);  // this second copy brings the forced build much closer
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
    static Tuple *MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *dst, Tuple *a, Tuple *b, Tuple *c, Tuple *d,
                                unsigned short number, Insert insert, Tuple *where);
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

struct ThreadState {
    char field_0[0xdcbc];
    unsigned line;                                  // 0xdcbc: for the instructions made from now on
    unsigned savedLine;                             // 0xdcc0
    char field_dcc4[0xdccc - 0xdcc4];
    tagFUNC *function;                              // 0xdccc
    char field_dcd0[0xdcf4 - 0xdcd0];
    int optimizing;                                 // 0xdcf4
    char field_dcf8[0xeae0 - 0xdcf8];
    int instructionCount;                           // 0xeae0
    char field_eae4[0x1073c - 0xeae4];
    int pogoPhase;                                  // 0x1073c: 2 when a profile is used
    char field_10740[0x10770 - 0x10740];
    int field_10770;                                // 0x10770
    char field_10774[0x123f4 - 0x10774];
    int field_123f4;                                // 0x123f4
};
__declspec(thread) ThreadState tls_0;

int InDPStubProcessing();
int IsDPDebugCodegen();
int IsDPWrappedIntrinsic(Tuple *t);
int WrnUpdateMarklist(tagTUPLELIST **list, Tuple *t, Tuple *other);
Tuple *SduRemoveNoEffect(Tuple *t, int);
Tuple *RdrAddCvts(Tuple **leaf, TupleType type, Tuple **where);
int AsmReachesExit(Tuple *t);
tagSYMBOL *newlabel();
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
extern TupleType g_103e7a80, g_103e7a84, g_103e7a88, g_103e7a8c, g_103e7a90;

enum { KIND_CONST = 7, KIND_BLOCKSTART = 0x11, KIND_BRANCH = 0x14, KIND_PRAGMA = 0x16, KIND_LABEL = 0x1a };

enum {
    OP_LEA = 0x4fc, OP_SYM = 0x4fd, OP_ASSIGN = 0x510, OP_MBASSIGN = 0x525, OP_RETURN = 0x528,
    OP_ADD = 0x52c, OP_SUB = 0x52d, OP_MUL = 0x52e, OP_DIV = 0x534,
    OP_BLOCK = 0x545, OP_EXITGOTO = 0x54e, OP_ASM = 0x555, OP_EXCEPT = 0x577, OP_REGION = 0x579, OP_NOP = 0x58f,
    OP_SCOPESTART = 0x598, OP_SCOPEEND = 0x599, OP_TRYSTART = 0x5a3, OP_TRYEND = 0x5a4,
};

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
        bool addsZero = opcode == OP_ADD && (firstIsZero || secondIsZero);
        bool subtractsZero = opcode == OP_SUB && secondIsZero;
        bool timesOne = opcode == OP_MUL && (firstIsOne || secondIsOne);
        bool overOne = opcode == OP_DIV && secondIsOne;
        return addsZero || subtractsZero || timesOne || overOne;
    }
    }
    return false;
}

static __forceinline void EncodeBlockId(Tuple *t, tagMOD *module, tagMOD *scope)
{
    if (scope != module)
        t->id = scope->idScopes->EncodeIdCrossScope(module, false, t->id);
    t->isEncoded = 1;
}

static __forceinline void Unlink(Tuple *t)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
}

// @ 0x100a38c0 open 82% regalloc: whole body; the profile (1246 cold bytes) is not found: with the best guessed one, t in edi and next in ebx, about 165 instructions still differ. The original keeps the two multi-byte assignments apart (ours tail-merges them) and tests size <= 0x10 three times from a register, ours from memory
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
    tagMOD *module = inlinee->symbol->module;
    tagMOD *scope = tls_0.function->symbol->module;
    bool useCallLine = !((func->symbol->module->flags & 0x1000) && (inlinee->symbol->module->flags & 0x1000));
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
                EncodeBlockId(t, module, scope);
            } else if (t->opcode == OP_REGION) {
                for (Tuple *inner = t->list->next->function->graph->first->first; inner; inner = inner->next) {
                    if (inner->opcode == OP_BLOCK && !inner->isEncoded)
                        EncodeBlockId(inner, module, scope);
                }
            }
        }

        if (t->opcode == OP_RETURN) {
            if (IsDPDebugCodegen() && LineOf(t) != 0) {
                tls_0.savedLine = tls_0.line;
                tls_0.line = t->line;
                Tuple::MakeIntrinsic(0x553, g_103e7a84, 0, 0, 0, 0, 0, 0x992, Tuple::InsertBefore, t);
                tls_0.line = tls_0.savedLine;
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
                        assign = Tuple::MakeMbUnary(OP_MBASSIGN, t->type, Tuple::MakeSym(resultOpcode, t->type, result), t->src,
                                                    Tuple::MakeIntConst(g_103e7a80, t->type.Size()), Tuple::InsertBefore, t);
                        if (tls_0.pogoPhase) {
                            assign->probe = t->probe;
                            t->probe = 0;
                        }
                    } else {
                        assign = Tuple::MakeUnary(OP_ASSIGN, t->type, Tuple::MakeSym(resultOpcode, t->type, result), t->src,
                                                  Tuple::InsertAfter, DefinitionOf(t->src));
                    }
                } else {
                    if (t->type.IsAggregate() && !(t->type.IsSmallAggregate() && !tls_0.field_123f4) && tls_0.field_123f4) {
                        assign = Tuple::MakeMbUnary(OP_MBASSIGN, t->type, Tuple::MakeSym(resultOpcode, t->type, result), t->src,
                                                    Tuple::MakeIntConst(g_103e7a80, t->type.Size()), Tuple::InsertBefore, t);
                        if (tls_0.pogoPhase) {
                            assign->probe = t->probe;
                            t->probe = 0;
                        }
                    } else if (t->type.IsCompatibleWith(result->type)) {
                        assign = Tuple::MakeUnary(OP_ASSIGN, t->type, Tuple::MakeSym(resultOpcode, t->type, result), t->src,
                                                  Tuple::InsertBefore, t);
                    } else {
                        Tuple *src = t->src;
                        RdrAddCvts(&src, result->type, &t->prev);
                        assign = Tuple::MakeUnary(OP_ASSIGN, result->type, Tuple::MakeSym(resultOpcode, result->type, result),
                                                  src, Tuple::InsertBefore, t);
                    }
                }
                assign->line = t->line;
            }
            WrnUpdateMarklist(marked, t, 0);
            Tuple::Remove(t, 0);
        } else if (t->opcode == OP_ASM) {
            if (result && AsmReachesExit(t)) {
                TupleType type = result->type;
                if (type.BaseType() == 3 || type.BaseType() == 4) {
                    type.sizeAndBase = TupleType::Make(TYB_INT, type.Size()).sizeAndBase;
                }
                unsigned base = type.BaseType();
                unsigned short size = type.Size();
                if (size > 4 && base != 5 && base != 0xf && !TupleType::EquivType(type, g_103e7a88) &&
                    !TupleType::EquivType(type, g_103e7a8c) && !TupleType::EquivType(type, g_103e7a90) &&
                    !(base == 0xc && size <= 0x10) && !(base == 0xd && size <= 0x10) && !(base == 0xe && size <= 0x10)) {
                    // The result is in two registers.
                    TupleType half = TupleType::Make((TyBaseType)base, 4);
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
