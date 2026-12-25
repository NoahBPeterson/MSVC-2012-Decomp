// Lowering for managed code (lowerw.obj): brings the tuples of a function into the form that the lowering expects.
// build: ltcg /Zc:wchar_t-
#include "managed.h"

template <class T, class Validate> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103fa108;

enum FPMOperation { FPM_8 = 8 };

tagBV *BvAllocPbv(tagMEMPOOL);
unsigned char FPMOperationIsAllowed(FPMOperation);
unsigned long MapOpcode(unsigned long);
tagCORSIG *ModGetCorSig(tagSYMBOL *, int);
tagSYMBOL *newlabel();
void SduMoveTreeBefore(Tuple *, Tuple *);
void WvmCanonLiveness(tagFUNC *, tagBV *);
Tuple *WvmExpandIntrin(tagFUNC *, Tuple *);
int WvmFuncReturnsByRef(tagSYMBOL *);
tagCORSIG *WvmGetNontrivialRetTypeFromSig(tagSYMBOL *);
tagCORSIG *WvmGetRetTypeFromFnptrSig(tagCORSIG *);
int WvmLoIsIndirectStore(Tuple *);
void WvmLowerSrcToTmp(Tuple *, Tuple *);
void WvmLowerSrcsToTmps(Tuple *);
int WvmTryMBCopyProp(Tuple *, tagBV *, int);

// The thread's compiler state, from where the link puts it in this file.
struct ThreadState {
    char field_310[0xdcb0 - 0x310];
    int line;                               // tls_dcb0: the current line of the file
    char field_dcb4[8];
    int functionLine;                       // tls_dcbc: the same, counted from the first line of the function
    char field_dcc0[0x34];
    int field_dcf4;
    char field_dcf8[0x3c];
    int field_dd34;
};
extern __declspec(thread) ThreadState tls_310;

// The state through a pointer: a store there may change a tuple, so the original reads the line again after it.
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_310;
    __assume(state != 0);
    return state;
}

// The instructions that follow belong to the line of t.
static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    State()->functionLine = t->line;
    unsigned short line = t->line;
    if (line)
        tls_310.line = line + func->firstLine;
}

static __forceinline bool IsGotoOpcode(unsigned long opcode)
{
    if (opcode == 0x54d)
        return false;
    if (opcode <= 0x5bb)
        return true;
    if (opcode >= 0x71d)
        return true;
    return opcode == 0x627 || opcode == 0x63f || opcode == 0x6ae || opcode == 0x6af;
}

static __forceinline bool IsGoto(Tuple *t)
{
    return !t->label && IsGotoOpcode(t->opcode);
}

// Whether the kind is one of the bits of `kinds`. A local for the mask would cost a stack slot that the original does not have.
static __forceinline int In(unsigned char kind, int kinds)
{
    if (!((1 << kind) & kinds))
        return 0;
    return (1 << kind) & kinds;
}

static __forceinline int SignatureKind(tagSYMBOL *symbol)
{
    int kind = symbol->field_3f >> 5 & 1;
    __assume(kind >= 0);
    return kind;
}

// The volatile reads below: the original compares these members in memory at each test, where plain reads are merged.
static __forceinline unsigned char StorageOf(tagSYM *sym)
{
    return *(volatile unsigned char *)&sym->storage;
}

static __forceinline bool IsMemory(tagSYM *sym)
{
    return StorageOf(sym) == 3 || StorageOf(sym) == 4 || StorageOf(sym) == 5 || StorageOf(sym) == 6;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    return *(volatile unsigned char *)&t->kind;
}

static __forceinline Tuple *Read_def(tagSYM *sym)
{
    return *(Tuple *volatile *)&sym->definition;
}

static __forceinline bool IsSetBy(Tuple *t, int intrinsic)
{
    return Read_kind(Read_def(t->sym)) == 0x12 && Read_intrinNum(Read_def(t->sym)) == intrinsic;
}

// A branch that is taken on a condition.
static __forceinline bool IsConditional(Tuple *t)
{
    unsigned char relation = t->condition & 0x1f;
    return relation > 0 && relation < 0x11 || t->opcode == 0x54d;
}

// The instruction that computes the operand, if only one does.
static __forceinline Tuple *DefinitionOf(Tuple *t)
{
    if (!In(t->kind, 6))
        return 0;
    return Read_definition(t->sym);
}

static __forceinline bool IsStruct(TupleType type)
{
    unsigned base = type.BaseType();
    return base == 6 || base == 7;
}

static __forceinline bool IsScalar(TupleType type)
{
    int mask = (1 << type.BaseType()) & 0x1e;
    if (!mask)
        return false;
    return true;
}

// Whether the scalar t is wider than `narrow`.
static __forceinline bool IsWider(Tuple *t, Tuple *narrow)
{
    if (!IsScalar(t->type))
        return false;
    unsigned short size = SizeOf(t->type);
    unsigned short have = SizeOf(narrow->type);
    if (size <= have)
        return false;
    return true;
}

static __forceinline bool IsLeaf(Tuple *t)
{
    return In(t->kind, 0x7e) != 0;
}

// The bodies of findsrcsym.cpp and finduse.cpp: the link sees that both leave edx alone.
__declspec(noinline) Tuple *Tuple::FindSrcSym(Tuple *t, tagSYM *sym)
{
    Tuple *leaf;
    for (leaf = t->src; leaf; leaf = leaf->next)
        if ((1 << leaf->kind) & 6) {
            tagSYM *s = leaf->sym;
            if (s == sym || (s->base == sym->base && (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset)))
                break;
        }
    return leaf;
}
__declspec(noinline) Tuple *Tuple::FindNextUseBB(Tuple *t, tagSYM *sym)
{
    for (Tuple *p = t->next; p; p = p->next) {
        if (p->kind == 0x19)
            return 0;
        if ((p->flags & 1) && Tuple::FindSrcSym(p, sym))
            return p;
    }
    return 0;
}

// @ 0x100f0310 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,97,101,105,106,208,209,210,212,213,214,215,216,217,218,229,230,231,233,128,129,130,131,132,133,144,145,163,189,200,201,202,207,203,204,205,221,222,29,30,31,41,42,164,165,175,14,20,21,28,37,38,39,134,137,138,140,141,143,98,99,100,219,220,46,47,65,66,68,69,70,71,79,91,92,93,95,96,190,191,192,193,194,195,196,90,166,167,168,169,170,171,172,173,174,102,104,116,117,118,119,120,80,81,82,84,22,23,25,83,85,86,87,88,89,121,124,226/15,16,17,18,19,24,26,27,32,33,34,35,36,40,43,44,45,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,67,72,73,74,75,76,77,78,94,103,107,108,109,110,111,112,113,114,127,115,122,123,125,126,135,136,139,142,146,147,148,149,150,151,152,153,154,155,156,157,158,159,160,161,162,176,177,178,179,180,181,182,183,184,185,186,187,188,197,198,199,206,211,223,224,225,227,228,232; frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z dead=2; conv ?WvmExpandIntrin@@YIPAVTuple@@PAUtagFUNC@@PAV1@@Z dead=0; cse L126 off; spill k0; reg _line$1#1 edx; reg _line$1#2 ecx; reg _line$1#3 ecx; reg _line$1#4 ecx; reg _object$1 ecx; reg _variable$1#1 ecx; reg _callee$1#1 edx; reg _result$1#1 eax; reg _result$1#3 edx; reg t2971 esi; reg t3041 edx; reg t3063 ecx; reg t3065 ecx; reg s3632 ecx
void WvmCanon(tagFUNC *func)
{
    Tuple *exitLabel = 0;
    Tuple *result = 0;                      // holds the value that the function returns
    tagBV *copied = BvAllocPbv(LivenessPool);
    copied->pool = LivenessPool;

    Tuple *end = func->graph->last->end;
    Tuple *next;
    for (Tuple *t = func->graph->first->begin->next; t != end; t = next) {
        next = t->next;
        SetLine(func, t);
        switch (t->kind) {
        case 0xc: {
            Tuple *use;
            Tuple *leaf;
            if (t->dst && DefinitionOf(t->dst) && (use = Tuple::FindUse(t, &leaf)) != 0
                && (t->opcode == 0x53d || use->opcode == 0x528)) {
                for (Tuple *between = t->next; between != use; between = between->next) {
                    if (Tuple::IsStatementRoot(between)) {
                        WvmLowerSrcsToTmps(t);
                        break;
                    }
                }
                if (t->opcode == 0x53d && t->next != use)
                    SduMoveTreeBefore(use, t);
            }
            if (t->dst && (t->type.bits & 0x1f000) == 0x5000 && SizeOf(t->type) == 4
                && (!tls_310.field_dcf4 || FPMOperationIsAllowed(FPM_8)) && t->dst->kind == 2
                && IsMemory(t->dst->sym)) {
                if (t->opcode == 0x510) {
                    if (DefinitionOf(t->src) && t->src->sym->definition->opcode != 0x514) {
                        Tuple *wide = Tuple::MakeTmpUnary(0x514, g_103fa108, t->src, Tuple::InsertBefore, t);
                        Tuple::ReplaceSrc(t, t->src, wide->dst);
                    }
                } else if (t->opcode != 0x514) {
                    Tuple *wide = Tuple::MakeTmpReg(g_103fa108);
                    Tuple *narrow = Tuple::MakeUnary(0x514, g_103fa108, t->dst, wide, Tuple::InsertAfter, t);
                    if (Tuple::HasVolatile(t->dst))
                        Tuple::Volatilize(narrow, 0);
                    Tuple::ReplaceDstMemOpt(t, t->dst, wide);
                    wide->sym->definition = t;
                }
            }
            if (t->opcode == 0x510) {
                if (IsScalar(t->type) && SizeOf(t->type) < 4 && IsLeaf(t->dst) && DefinitionOf(t->src)
                    && !DefinitionOf(t->dst)) {
                    Tuple *def = t->src->sym->definition;
                    if (def->opcode == 0x514 && IsWider(def->src, def)) {
                        Tuple::ReplaceSrcMemOpt(t, t->src, def->src);
                        Tuple::Remove(def, 0);
                    }
                } else if (t->src->kind == 4 && t->dst->kind != 6) {
                    // The address of a function goes into a variable.
                    tagSYM *function = t->src->sym;
                    tagSYM *variable = t->dst->sym;
                    tagSYMBOL *symbol = variable->symbol;
                    if (!symbol || !(symbol->flags & 0x1000000)) {
                        symbol = variable->base->symbol;
                        if (!symbol)
                            break;
                        if (variable != variable->base && !SignatureKind(symbol))
                            break;
                    }
                    if (((tagSYMBOL *)function)->flags & 0x2000000) {
                        tagCORSIG *type = WvmGetNontrivialRetTypeFromSig((tagSYMBOL *)function);
                        if (type && symbol->flags & 0x2000000) {
                            tagCORSIG *own = ModGetCorSig(symbol, SignatureKind(symbol));
                            if (WvmSigIsET(own, (CorElementType)0x1b))
                                WvmGetRetTypeFromFnptrSig(own);
                            if (WvmSigIsET(type, (CorElementType)0x1b))
                                WvmGetRetTypeFromFnptrSig(type);
                        }
                    }
                }
            } else if (t->opcode == 0x514) {
                if (IsScalar(t->type) && SizeOf(t->type) < 4 && SizeOf(t->src->type) > SizeOf(t->type)
                    && IsScalar(t->src->type) && IsLeaf(t->dst) && DefinitionOf(t->src) && !DefinitionOf(t->dst))
                    t->opcode = MapOpcode(0x510);
            }
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind == 2) {
                    tagSYM *sym = src->sym;
                    if (sym->storage == 3 && !sym->definition && WvmSymRequiresIndir(sym))
                        SymPromoteTmpvar(sym, 1);
                }
            }
            break;
        }
        case 0xd: {
            if (t->opcode != 0x525)
                break;
            Tuple *dst = t->dst;
            if (WvmTryMBCopyProp(t, copied, 1))
                break;
            if (DefinitionOf(dst)) {
                Tuple *leaf;
                Tuple *use = Tuple::FindUse(t, &leaf);
                Tuple::ReplaceSrcMemOpt(use, leaf, t->src);
                Tuple::Remove(t, 0);
                break;
            }
            dst = t->dst;
            if (In(dst->kind, 6) && dst->sym->storage == 3)
                WvmPromoteStructTemp(dst, WvmGetTypeSigSrc(t));
            Tuple *src = t->src;
            if (In(src->kind, 6) && src->sym->storage == 3 && !src->sym->definition)
                WvmPromoteStructTemp(src, WvmGetTypeSigSrc(t));
            break;
        }
        case 0xe: {
            if (t->callFlags & 4 && DefinitionOf(t->src)) {
                Tuple *def = t->src->sym->definition;
                Tuple::ReplaceSrcMemOpt(t, t->src, def->src);
                Tuple::Remove(def, 0);
            }
            Tuple *callee = t->src;
            if (callee->kind == 6) {
                Tuple *load = Tuple::MakeTmpUnary(0x510, callee->type, callee, Tuple::InsertBefore, t);
                if (load->src->operandFlags & 0x100)
                    Tuple::Volatilize(load, 0);
                Tuple::ReplaceSrc(t, callee, load->dst);
            }
            if (IsStruct(t->type)) {
                Tuple *dst = t->dst;
                if (dst && Read_kind(dst) != 0xb) {
                    unsigned char kind = Read_kind(dst);     // the original keeps a second copy of the kind
                    if (!((kind == 2 || kind == 1) && dst->sym->base->symbol) && !(In(kind, 6) && Read_definition(dst->sym)))
                        WvmPromoteStructTemp(dst, WvmGetTypeSigCallSrc(t));
                }
            }
            break;
        }
        case 0xf: {
            if (IsStruct(t->type)) {
                Tuple *src = t->src;
                Tuple *base;
                if (KindOf(src) == 6
                        && !((base = src->src) != 0 && DefinitionOf(base) && IsSetBy(base, 0xba5))
                    || KindOf(src) == 2 && src->opcode == 0x4fd && (src->type.bits & 0x1f000) != 0x7000
                    || KindOf(src) == 2 && WvmSymRequiresIndir(src->sym)) {
                    bool isVolatile = t->src->operandFlags >> 8 & 1;
                    WvmLowerSrcToTmp(t, t->src);
                    tagCORSIG *type = WvmGetTypeSigSrc(t);
                    if (!type)
                        type = func->symbol->function->signature;
                    WvmPromoteStructTemp(t->src, type);
                    if (isVolatile)
                        Tuple::RemoveVolatilePASes(t, 0);
                }
            }
            if (tls_310.field_dcf4)
                break;
            tagSYMBOL *symbol = func->symbol;
            tagCORSIG *signature = symbol->function->signature;
            if (FWvmSafe.value && WvmFuncReturnsByRef(symbol))
                break;
            if (Read_kind(t->next) == 0x18)
                break;
            if (!result) {
                result = Tuple::MakeTmpVar(t->type);
                if (IsStruct(result->type) && !SizeOf(result->type) && DefinitionOf(t->src)) {
                    Tuple *def = t->src->sym->definition;
                    if (def->kind == 0x12 && Read_intrinNum(def) == 0x21b) {
                        Tuple *object = def->src->sym->definition->src;
                        if (object->kind == 3)
                            result->sym->size = object->sym->size;
                    }
                }
                SymPromoteTmpvar(result->sym, 0);
                tagSYMBOL *variable = result->sym->symbol;
                variable->flags |= 0x2000000;
                variable->signature = signature;
                if (tls_310.field_dd34 && (1 << t->type.BaseType()) & 0x1e) {
                    // Set the variable to 0 at the start of the function.
                    Tuple *entry = Tuple::FindNext(func->graph->first->begin, 0x17);
                    Tuple *instr = entry;
                    while (instr && !(instr->flags & TUPLE_IS_INSTR && Read_line(instr)))
                        instr = instr->next;
                    if (instr)
                        SetLine(func, instr);
                    Tuple::MakeUnary(0x510, t->type, result, Tuple::MakeIntConst(t->type, 0), Tuple::InsertAfter, entry);
                    SetLine(func, t);
                }
            }
            if (IsStruct(t->type))
                next = Tuple::MakeMbUnary(0x525, t->type, result, t->src,
                                          Tuple::MakeIntConst(g_103fa10c, SizeOf(t->type)), Tuple::InsertAfter, t);
            else
                next = Tuple::MakeUnary(0x510, t->type, result, t->src, Tuple::InsertAfter, t);
            Tuple::Remove(t, 0);
            break;
        }
        case 0x11:
            if (!IsGoto(t) && !IsConditional(t)) {
                Tuple::RemoveBranch(t);
            } else if (t->opcode == 0x54e) {
                if (tls_310.field_dcf4) {
                    if (!exitLabel)
                        exitLabel = Tuple::MakeLabel(newlabel());
                    Tuple::ReplaceBranchTarget(t, exitLabel, 0);
                } else {
                    Tuple::Remove(t, 0);
                }
            }
            break;
        case 0x12: {
            if (Read_intrinNum(t) == 0x21b && DefinitionOf(t->dst)) {
                Tuple *use = Tuple::FindUse(t, 0);
                if (use && use->opcode == 0x525)
                    Tuple::ChangeSDSUtoSDMU(t);
            }
            Tuple *dst = t->dst;
            if (dst && Read_intrinNum(t) == 0xd8) {
                if (DefinitionOf(dst)) {
                    Tuple *variable = Tuple::MakeTmpVar(dst->type);
                    Tuple *use = Tuple::FindNextUseBB(t, dst->sym);
                    Tuple *found = Tuple::FindSrcSym(use, dst->sym);
                    __assume(found != 0);       // keeps the call before the push of `variable`
                    Tuple::ReplaceSrcMemOpt(use, found, variable);
                    Tuple::ReplaceDst(t, dst, variable);
                } else if (WvmLoIsIndirectStore(t)) {
                    Tuple *variable = Tuple::MakeTmpVar(t->dst->type);
                    Tuple::MakeUnary(0x510, t->dst->type, t->dst, variable, Tuple::InsertAfter, t);
                    Tuple::ReplaceDst(t, t->dst, variable);
                }
            }
            WvmExpandIntrin(func, t);
            break;
        }
        case 0x18:
            if (!tls_310.field_dcf4 && result)
                Tuple::MakeReturn(0x528, result->type, 0, result, Tuple::InsertBefore, t);
            break;
        }
    }
    if (copied->head)
        WvmCanonLiveness(func, copied);

    end = func->graph->last->end;
    for (Tuple *t = func->graph->first->begin->next; t != end; t = next) {
        next = t->next;
        SetLine(func, t);
        switch (t->kind) {
        case 0xd:
            if (copied->head && t->opcode == 0x525)
                WvmTryMBCopyProp(t, 0, 2);
            break;
        case 0xe:
            {
                Tuple *callee = t->src;
                if (callee->kind != 4)
                    break;
                tagSYMBOL *function = *(tagSYMBOL *volatile *)&t->function;  // read once: a plain read is folded into both compares
                if (function && !(callee->symbol->flags & 0x40) && function != callee->symbol)
                    t->function = 0;
            }
            break;
        case 0x14:
            if (t->opcode == 0x58d)
                Tuple::Remove(t, 0);
            break;
        }
    }
    if (exitLabel)
        Tuple::InsertBefore(Tuple::FindPrev(func->graph->last->end, 0x18), exitLabel);
}
