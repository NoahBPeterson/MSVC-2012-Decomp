// build: ltcg
// InlineInlinee (inline.obj): puts the body of a function in the place of a call to it. The actual arguments and the
// returned value are connected with the caller's code, the body's instructions are linked in between a pair of pragmas,
// and what is left of the call and of the function's entry and exit is taken out.
#include "accessors.h"
#include "context.h"

struct tagSYM;
struct tagSYMBOL;
struct tagSYMTAB;
struct tagTUPLELIST;
struct tagCORSIG;
struct tagPROBEINFO;
enum tagMEMPOOL { MEMPOOL_0 = 0 };

class TupleType {
public:
    static bool EquivType(const TupleType &a, const TupleType &b);
    unsigned bits;                                 // bits 0..11: the size, 12..16: the base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
private:
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                                   // 0x4
    int opcode;                                    // 0x8
    unsigned char kind;                            // 0xc
    unsigned char flags;
    unsigned short field_e;
    TupleType type;                                // 0x10
    int field_14;
    Tuple *prev;                                   // 0x18
    unsigned operandFlags;                         // 0x1c
    unsigned short line;                           // 0x20
    unsigned short field_22;
    // 0x24: a leaf's symbol, or an instruction's number
    union { tagSYM *sym; tagSYMBOL *function; unsigned short rangeNumber; };
    // 0x28: of a pragma around an expanded call, of a call
    union { tagSYMBOL *inlinee; tagPROBEINFO *probe; };
    Tuple *parameters;                             // 0x2c: of a function's entry
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34
    int field_38;
    tagTUPLELIST *marked;                          // 0x3c: the tuples a marklist entry stands for, or -1

    __forceinline Tuple(unsigned char k) : kind(k) {}

    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *dst);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Unlink(Tuple *t);
    static void Free(Tuple *t);
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeReg(unsigned long opcode, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeMbUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src, Tuple *size,
                              void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIntrinsic(unsigned long opcode, TupleType type, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short number, void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    // In line in the original: a new pragma behind an instruction, and a list of instructions behind one.
    static Tuple *NewPragma(unsigned long opcode, Tuple *where);
    static void LinkListAfter(Tuple *where, Tuple *list);
private:
    static void *operator new(unsigned size, tagMEMPOOL pool);
};

// A pragma is only as long as the fields up to 0x30.
class PragmaTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    __forceinline PragmaTuple() : Tuple(0x16) {}
};

struct tagTUPLELIST {
    Tuple *tuple;
    tagTUPLELIST *next;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    struct Module *module;                         // 0x8
    char field_c[0x14];
    unsigned flags;                                // 0x20
    int field_24;
    char field_28[0x13];
    unsigned baseType : 5;                         // 0x3b
    unsigned field_3b : 27;
    unsigned char field_3f;
    char field_40[2];
    unsigned char field_42 : 5;
    unsigned char field_42_5 : 1;
    unsigned char field_42_6 : 2;
    char field_43;
    unsigned size;                                 // 0x44: of the variable, or of what the function returns
    char field_48[0xd];
    tagCORSIG *corSig;                             // 0x55
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;                             // 0x4
    unsigned char kind;                            // 0x8: 3 temporary, 4 local, 5 formal
    unsigned char field_9;
    unsigned char field_a;
    union {
        unsigned char field_b;
        struct {
            unsigned char field_b_0 : 2;
            unsigned char field_b_2 : 1;
        };
    };
    tagSYM *base;                                  // 0xc
    tagSYM *nextEquiv;                             // 0x10
    int field_14;
    Tuple *definition;                             // 0x18
    int field_1c;
    int field_20;
    int size;                                      // 0x24
    char field_28[8];
    unsigned char alignment;                       // 0x30: log2 + 1
};

// One formal, and what the call passes for it.
struct tagARGMAP {
    tagARGMAP *next;
    Tuple *assignment;                             // sets the argument's temporary
    tagSYM *formal;
    Tuple *substitute;                             // the expression that replaces the formal, if any
};

static __forceinline CContext *State()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state;
}
extern TupleType g_103e7a80;
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }

CHECKED_READ(prev)
CHECKED_READ(next)
CHECKED_READ(definition)
CHECKED_READ(sym)

int IsDPDebugCodegen();
int WrnUpdateMarklist(tagTUPLELIST **marks, Tuple *old, Tuple *replacement);
unsigned long MapOpcode(unsigned long opcode);
Tuple *MoveExpr(Tuple *t, int);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
void RecordFormalSubstitution(tagSYMBOL *symbol, tagSYM *formal);

// The bits of a leaf's kind or of a type's base type in a set of them, as a mask that is tested.
static __forceinline unsigned KindMask(Tuple *leaf, unsigned kinds)
{
    unsigned mask = (1u << leaf->kind) & kinds;
    __assume(mask <= kinds);
    return mask;
}
static __forceinline unsigned IntegerMask(const TupleType &type)
{
    unsigned mask = (1u << type.BaseType()) & 0x1e;
    __assume(mask <= 0x1e);
    return mask;
}
static __forceinline int Log2(unsigned value)
{
    int log2 = 0;
    while (value >>= 1)
        ++log2;
    return log2;
}

__forceinline Tuple *Tuple::NewPragma(unsigned long opcode, Tuple *where)
{
    Tuple *t = ::new (Tuple::operator new(0x30, MEMPOOL_0)) PragmaTuple;
    t->opcode = MapOpcode(opcode);
    t->line = 0;
    t->next = where->next;
    where->next = t;
    t->prev = where;
    t->next->prev = t;
    return t;
}
__forceinline void Tuple::LinkListAfter(Tuple *where, Tuple *list)
{
    Tuple *next = where->next;
    where->next = list;
    list->prev = where;
    if (next) {
        while (Tuple *t = list->next)
            list = t;
        list->next = next;
        next->prev = list;
    }
}
static __forceinline void RemoveHere(Tuple *t)
{
    Read_prev(t)->next = Read_next(t);
    Read_next(t)->prev = Read_prev(t);
    Tuple::Free(t);
}

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *firstTuple;                             // 0x1c
    Tuple *lastTuple;                              // 0x20
};
struct FlowGraph {
    tagBLOCK *firstBlock;
    tagBLOCK *lastBlock;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    FlowGraph *flowGraph;                          // 0x8
    char field_c[0xc];
    tagSYMTAB *symbolTable;                        // 0x18
    char field_1c[0x2c];
    int firstLine;                                 // 0x48
    char field_4c[0x24];
    int field_70;
    char field_74[0x70];
    unsigned flags;                                // 0xe4
};

template<class T, class V> class AccessControlled {
public:
    T value;
};
class ValidateNoWorkerWrite {};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoNtoskrnl;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoKmode;
extern TupleType g_103e7a84;

class RefCounting {
public:
    static Tuple *TryCreateRefInstrFromCall(Tuple *call, tagSYMBOL *function, Tuple **where);
    static void CompleteRefInstrFromInliner(Tuple *refInstr, Tuple *call, Tuple *begin, Tuple *end, Tuple *value,
                                            tagARGMAP *map);
};

void InlCreateWarning(unsigned level, int number, tagSYMBOL *function);
void MergeSymTab(tagSYMTAB *to, tagSYMTAB *from);
Tuple *CreateOpInlineArg(Tuple *call, tagTUPLELIST **marks);
void InlFixLDOBJ(Tuple *call, tagTUPLELIST **marks);
tagARGMAP *BuildArgMap(tagFUNC *inlinee, Tuple *entry, Tuple *call);
int IsDPDebugInfoGenerationEnabled();
void RewriteFormals(Tuple *first);
void WvmFixLocalCorSigs(tagFUNC *caller, tagFUNC *inlinee);
int CanMoveReturnExpr(Tuple *returnTuple, Tuple *where, Tuple *call);
tagSYM *UseCallDst(Tuple *call, Tuple **where, Tuple *entry, tagTUPLELIST **marks);
TupleType p2type(unsigned type, unsigned long size, unsigned short, unsigned short);
int MscHasStructParam(int flags, TupleType type, unsigned long size);
int iltype(TupleType type);
tagSYMBOL *newname(unsigned type, long size, unsigned short, tagMEMPOOL, int storage, unsigned long flags);
tagSYMBOL *newname_mustalign(unsigned type, long size, unsigned short, tagMEMPOOL, int storage, unsigned long flags,
                             unsigned char log2);
tagCORSIG *WvmGetNontrivialRetTypeFromSig(tagSYMBOL *function);
tagSYM *SymMakeUserVar(tagSYMBOL *symbol);
tagPROBEINFO *CleanupInlinee(tagFUNC *inlinee, tagFUNC *caller, tagSYM *result, Tuple *call, tagSYM *,
                             tagTUPLELIST **marks);
void PropagateFlags(tagFUNC *caller, tagFUNC *inlinee);
int CanAvoidTempCopy(Tuple *call, Tuple *value);
Tuple *SubstituteReturnExpr(Tuple *call, Tuple *&value);
void MoveBlkends(Tuple *entry, Tuple *where, tagFUNC *);
Tuple *RdrAddCvts(Tuple **value, TupleType type, Tuple **where);
void SymSetSyDef(tagSYM *sym, Tuple *definition);
void DebugProcessInlineFunctionExit(Tuple *t);

// A stand-in for the body in this object (0x100bb180); it shows the link that the callee only writes through
// returnTuple and does not keep the address of the caller's local.
__declspec(noinline) int ExamineInlinee(Tuple *entry, tagARGMAP *map, Tuple **returnTuple)
{
    *returnTuple = entry->prev;
    for (; map; map = map->next)
        if (map->substitute)
            MoveExpr(map->substitute, 0);
    return (*returnTuple)->src != 0;
}

// A stand-in for the body in src/inline/actuals.cpp; it writes through result as that one does and does not keep the
// address of the caller's local.
__declspec(noinline) Tuple *ActualsToFormals(Tuple *call, tagARGMAP *map, Tuple *where, Tuple *end, tagSYM **result, int,
                                             tagTUPLELIST **marks)
{
    *result = 0;
    for (; map; map = map->next) {
        WrnUpdateMarklist(marks, call, end);
        Tuple::InsertAfter(where, map->assignment);
        where = map->assignment;
    }
    return where;
}

// The original's callers count on edx being left alone (src/mdmisc/matches.cpp has the matching text).
__declspec(noinline) int MdmPutShorteningConverts()
{
    if (tlsContext.managed != 0)
        return 1;
    return tlsContext.putShorteningConverts;
}

// These read only: what was loaded before a call of theirs is still good after it.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

CHECKED_READ(func)

static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t->flags & 1);
    return t->line;
}
static __forceinline unsigned short RangeOf(Tuple *t)
{
    __assume(t->flags & 1);
    return t->rangeNumber;
}
static __forceinline int HasDefinition(Tuple *leaf)
{
    return KindMask(leaf, 6) && Read_definition(leaf->sym);
}
static __forceinline int IsStruct(const TupleType &type)
{
    return type.BaseType() == 6 || type.BaseType() == 7;
}
static __forceinline int IsPowerOfTwo(unsigned value)
{
    return !(value & (value - 1));
}
// A struct that is moved as an integer would be.
static __forceinline int FitsRegister(const TupleType &type)
{
    return IsStruct(type) && type.Size() && type.Size() <= 8 && IsPowerOfTwo(type.Size()) && !tlsContext.managed;
}
static __forceinline int NeedsConversion(Tuple *const &value, Tuple *dst, const TupleType &type)
{
    if (IntegerMask(type) && IntegerMask(value->type)) {
        if (MdmPutShorteningConverts() && value->type.Size() > dst->type.Size())
            return 1;
        if (value->type.Size() < dst->type.Size())
            return 1;
    }
    return 0;
}
// A vector whose type asks for an alignment (the low byte of its type).
static __forceinline int NeedsAlignment(unsigned base, const TupleType &type)
{
    if (base != 0xd) {
        if (base <= 0x10)
            return 0;
        if (base > 0x13)
            return base <= 0x16 && type.Size() == 0x20 && (unsigned char)type.bits;
    }
    return type.Size() == 0x10 && (unsigned char)type.bits;
}
static __forceinline void UpdateMarklist(tagTUPLELIST **head, Tuple *old, Tuple *replacement)
{
    for (tagTUPLELIST *mark = *head; mark; mark = mark->next)
        for (tagTUPLELIST *use = mark->tuple->marked; use; use = use->next)
            if (use->tuple == old)
                use->tuple = replacement;
}

// @ 0x100ba7b0 forced frame align on; speed off; conv ?MoveBlkends@@YIXPAVTuple@@0PAUtagFUNC@@@Z dead=2; conv ?CleanupInlinee@@YIPAUtagPROBEINFO@@PAUtagFUNC@@0PAUtagSYM@@PAVTuple@@1PAPAUtagTUPLELIST@@@Z dead=4; conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; conv ?newname_mustalign@@YIPAUtagSYMBOL@@IJGW4tagMEMPOOL@@HKE@Z dead=2,3,5; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; counts entry=1000 fill @107=1 @108=9 L3#1=0/1 L5#1=9/91 L7#1=1/0 L13#1=1/0 L18#1=1/0 L23#1=9/1 L24#1=2/8 L29#1=1/0 L43#1=6/4 L44#1=1/9 L44#3=14/4 L46#1=1/9 L46#2=1/9 L46#3=1/9 L48#1=55/45 L57#1=1/9 L62#1=88/12 L67#1=1/0 L75#1=1/0 L80#1=1/0 L95#1=6/4 L97#1=75/25 L99#1=1/9 L99#2=1/9 L105#1=1/0 L109#1=1/0 L115#1=3/1 L115#2=1/0 L128#1=1/0 L138#1=9/1 L140#1=8/2 L147#1=1/0 L157#1=75/25 L166#1=1/4 L172#1=1/3 L174#1=1/0 L184#1=1/0 L186#1=1/0 L188#1=86/14; prio k0xfff last; reg _target$1 esi; reg _size$1 edi; reg _result$1#1 eax; reg k0x10#2 edx; corder _last$1 < _map$1 < _function$1 < _caller$1; lines docs/forced/100ba7b0.txt
int InlineInlinee(tagFUNC *inlinee, tagFUNC *caller, Tuple *entry, Tuple *where, Tuple *call, int, int flags,
                  tagTUPLELIST **marks)
{
    Tuple *target = call->src;
    tagSYMBOL *function = target->kind == 4 ? target->function : target->sym->base->symbol;
    tlsContext.line = LineOf(call);
    if (LineOf(call))
        tlsContext.sourceLine = caller->firstLine + LineOf(call);
    if ((inlinee->flags & 0x1000) && (flags & 2) && !NoCodeGenPass.value && caller == tlsContext.func)
        InlCreateWarning(1, 0x2ee, function);

    MergeSymTab(caller->symbolTable, inlinee->symbolTable);
    Tuple *refInstr = RefCounting::TryCreateRefInstrFromCall(call, inlinee->symbol, &where);
    Tuple *inlineArg = CreateOpInlineArg(call, marks);
    if (tlsContext.managed)
        InlFixLDOBJ(call, marks);
    Tuple *returnTuple;
    tagARGMAP *map = BuildArgMap(inlinee, entry, call);
    int canMove = ExamineInlinee(entry, map, &returnTuple);
    if (!tlsContext.optimizing && IsDPDebugInfoGenerationEnabled()) {
        for (tagARGMAP *arg = map; arg; arg = arg->next)
            if (arg->substitute && arg->formal->symbol && KindMask(arg->substitute, 0x1e))
                RecordFormalSubstitution(arg->formal->symbol, arg->substitute->sym);
    }
    for (tagARGMAP *arg = map; arg; arg = arg->next) {
        if (arg->substitute) {
            RewriteFormals(inlinee->flowGraph->firstBlock->firstTuple);
            break;
        }
    }
    if (tlsContext.managed) {
        Module *module = tlsContext.funcSymbol->module;
        if (module != inlinee->symbol->module)
            WvmFixLocalCorSigs(tlsContext.func, inlinee);
    }

    tagSYM *unused = 0;
    where = ActualsToFormals(call, map, where, inlinee->flowGraph->lastBlock->lastTuple, &unused, 0, marks);
    Tuple *last = where;
    entry->parameters = 0;

    // Where the returned value goes: the expression itself, or a variable.
    Tuple *value = 0;
    tagSYM *result = 0;
    if (call->dst) {
        if (KindMask(call->dst, 6) && Read_sym(call->dst)->kind == 3 && Read_sym(call->dst)->field_b_2)
            Read_sym(call->dst)->field_b_2 = 0;
        if (canMove == 1 && !(inlinee->flags & 0x40) && CanMoveReturnExpr(returnTuple, last, call)) {
            Tuple *expr = returnTuple->src;
            if (HasDefinition(expr)) {
                value = expr;
                returnTuple->src = 0;
                value->operandFlags &= ~0x40;
            } else {
                value = Tuple::Copy(expr, MEMPOOL_0);
            }
        } else {
            result = UseCallDst(call, &where, entry, marks);
            if (!result) {
                TupleType type;
                unsigned long size = function->size;
                int flags = function->flags;
                unsigned base = function->baseType;
                if (MscHasStructParam(flags, p2type(base, size, 0, 0), size)) {
                    base = 3;
                    type = call->dst->type;
                } else {
                    base = function->baseType;
                    if (base == 7) {
                        type = call->dst->type;
                        base = iltype(type);
                    } else {
                        type = p2type(base, function->size, 0, 0);
                    }
                }
                tagSYMBOL *symbol;
                if (NeedsAlignment(base, type))
                    symbol = newname_mustalign(base, type.Size(), 1, MEMPOOL_0, 4, 0,
                                               (unsigned char)(Log2((unsigned char)type.bits) + 1));
                else
                    symbol = newname(base, type.Size(), 1, MEMPOOL_0, 4, 0);
                if (tlsContext.managed) {
                    tagCORSIG *sig = WvmGetNontrivialRetTypeFromSig(function);
                    if (sig) {
                        symbol->flags |= 0x2000000;
                        symbol->corSig = sig;
                    }
                }
                result = SymMakeUserVar(symbol);
            }
            last = where;
        }
    }

    tagPROBEINFO *probe = CleanupInlinee(inlinee, caller, result, call, 0, marks);
    PropagateFlags(caller, inlinee);
    if (call->dst) {
        Tuple *dst = call->dst;
        if (result)
            value = Tuple::MakeSym(0x4fc, result->type, result);
        if (HasDefinition(dst) && CanAvoidTempCopy(call, value)) {
            Tuple *expr = SubstituteReturnExpr(call, value);
            MoveBlkends(entry, expr, inlinee);
        } else {
            call->dst = 0;
            dst->operandFlags &= ~0x40;
            if (NeedsConversion(value, dst, dst->type)) {
                RdrAddCvts(&value, dst->type, &call->prev);
            } else {
                TupleType type = value->type;
                if (dst->type.bits != type.bits) {
                    dst->type = type;
                    dst->sym = SymMakeEquiv(dst->sym, type, 0, 0);
                }
            }
            Tuple *assignment;
            if (HasDefinition(value) && HasDefinition(dst)) {
                // The instruction that computes the value sets the call's destination itself.
                assignment = value->sym->definition;
                if (!TupleType::EquivType(assignment->dst->type, dst->type)) {
                    Tuple *reg = Tuple::MakeReg(0x4fb, assignment->dst->type,
                                                SymMakeEquiv(Read_sym(dst), assignment->dst->type,
                                                             assignment->dst->type.Size(), 0), dst->sym);
                    Tuple::Free(dst);
                    dst = reg;
                }
                Tuple::ReplaceDst(assignment, assignment->dst, dst);
                Tuple::Unlink(assignment);
                Tuple::InsertAfter(call, assignment);
            } else if (IsStruct(dst->type) && !FitsRegister(dst->type) && tlsContext.managed) {
                assignment = Tuple::MakeMbUnary(0x525, dst->type, dst, value,
                                                Tuple::MakeIntConst(g_103e7a80, (int)dst->type.Size()),
                                                Tuple::InsertAfter, call);
                assignment->probe = probe;
            } else {
                assignment = Tuple::MakeUnary(0x510, dst->type, dst, value, Tuple::InsertAfter, call);
            }
            assignment->line = LineOf(call);
            assignment->rangeNumber = RangeOf(call);
            if (HasDefinition(dst))
                SymSetSyDef(dst->sym, assignment);
            if (HasDefinition(value))
                MoveExpr(assignment, assignment->rangeNumber);
            if (!result)
                MoveBlkends(entry, assignment, inlinee);
        }
    }

    if (!tlsContext.optimizing && IsDPDebugInfoGenerationEnabled()) {
        ((int &)tlsContext.savedLine) = tlsContext.line;
        tlsContext.line = call->line;
        last = Tuple::MakeIntrinsic(0, g_103e7a84, 0, 0, 0, 0, 0, 0x992, Tuple::InsertAfter, last);
        tlsContext.line = ((int &)tlsContext.savedLine);
    }

    // The body stands between two pragmas that name the function.
    Tuple *begin = Tuple::NewPragma(0x5a3, last);
    begin->inlinee = inlinee->symbol;
    if (inlineArg)
        Tuple::InsertBefore(begin, inlineArg);
    Tuple *end = Tuple::NewPragma(0x5a4, begin);
    end->inlinee = inlinee->symbol;
    Tuple::LinkListAfter(begin, inlinee->flowGraph->firstBlock->firstTuple);

    // The function's entry and exit are not needed any more.
    Tuple *next;
    Tuple *body = entry->next;
    for (Tuple *t = inlinee->flowGraph->firstBlock->firstTuple; t != body; t = next) {
        next = t->next;
        UpdateMarklist(marks, t, begin);
        RemoveHere(t);
    }
    Tuple *prev;
    for (Tuple *t = inlinee->flowGraph->lastBlock->lastTuple; t; t = prev) {
        if (t->kind == 0x18) {
            if (IsDPDebugCodegen() && LineOf(t))
                DebugProcessInlineFunctionExit(t);
            prev = 0;
        } else {
            prev = t->prev;
        }
        UpdateMarklist(marks, t, begin);
        RemoveHere(t);
    }

    if (tlsContext.profileMode)
        call->probe = 0;
    if (tlsContext.profileMode == 2 && (FPogoNtoskrnl.value || FPogoKmode.value))
        State()->func->field_70 = State()->func->field_70 + inlinee->field_70;
    if (refInstr)
        RefCounting::CompleteRefInstrFromInliner(refInstr, call, begin, end, value, map);
    WrnUpdateMarklist(marks, call, begin);
    RemoveHere(call);
    return 1;
}
