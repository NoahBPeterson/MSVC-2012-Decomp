// Loads of symbols and copies of structs in managed code (lowerw.obj).
// build: /Zc:wchar_t-
#include "managed.h"
#include "context.h"

enum { OPERAND_VOLATILE = 0x100 };          // Tuple::operandFlags

// The assumptions keep the extracted bits as values of their own, as the original does.
static __forceinline unsigned FlagOf(tagSYMBOL *symbol)
{
    unsigned value = symbol->field_40 & 1;
    __assume(value <= 1);
    return value;
}

static __forceinline unsigned AccessOf(tagSYMBOL *symbol)
{
    unsigned value = symbol->attributes & 0x1f;
    __assume(value <= 0x1f);
    return value;
}

// A symbol whose slot holds the address of a value type.
static __forceinline bool HoldsAddress(tagSYM *sym, tagSYMBOL *symbol)
{
    return WvmSymRequiresIndir(sym)
        || (symbol && (symbol->flags & 0x2000000) && symbol->field_35 == 0x26 && !FlagOf(symbol)
            && AccessOf(symbol) != 6 && WvmSigIsET(symbol->signature, ELEMENT_TYPE_VALUETYPE));
}

// @ 0x100ebbf0 forced 0,1,2,3,4,7,16,17,18,19,23,24,29,5,6,20,21,22~,8,9,10,11,13,15/14,12,25,26,27,28; frame align pad; prio symbol last; reg _t$1 edi; reg _sym$1 ebx
void WvmLoLoadSym(Tuple *t)
{
    tagSYM *sym = t->sym;
    TupleType type = t->type;
    tagSYMBOL *symbol = sym->base->symbol;
    CContext *state = &tlsContext;
    __assume(state != 0);                   // keeps the address as a value of its own
    Tuple *prev = Tuple::FindPrevInstrBB(state->insertPlace);
    if (prev && (prev->opcode == 0x5d5 || prev->opcode == 0x5c8 || prev->opcode == 0x691 || prev->opcode == 0x693)
            && sym == prev->src->sym) {
        WvmMakeInstr(0x670, g_103f99c4);    // the value just stored is still there
        return;
    }
    switch (t->opcode) {
    case 0x4fc:
        if (!HoldsAddress(sym, symbol)) {
            unsigned long opcode = sym->storage == 5 ? 0x5d5 : 0x5c8;
            WvmMakeUnary(opcode, type, t);
            return;
        }
        break;
    case 0x4fd:
        if (sym->storage != 0xa && symbol && (symbol->flags & 0x200000)) {
            if (WvmSymRequiresIndir(sym)) {
                WvmLoSymbolAddr(t);
                WvmMakeIndirLoadStore(type, sym->alignment, t->operandFlags >> 8 & 1, 1);
            } else {
                if (t->operandFlags & OPERAND_VOLATILE)
                    WvmMakeInstr(0x6aa, g_103f99c4);
                WvmMakeUnary(0x693, type, t);
            }
            return;
        }
        break;
    default:
        __assume(0);                        // a symbol in memory has one of these two (SymExtractOpcode)
    }
    WvmLoSymbolAddr(t);
    WvmMakeIndirLoadStore((sym->field_a & 0x40) ? g_103fa120 : type, sym->alignment, t->operandFlags >> 8 & 1, 1);
}

// The call of an intrinsic that defines the operand's address.
static __forceinline bool IsAddressFrom(Tuple *leaf, int intrinsic)
{
    if (leaf->kind != 6)
        return false;
    Tuple *address = leaf->src;
    if (!LeafKindMask(address) || !Read_definition(address->sym))
        return false;
    Tuple *call = Read_definition(address->sym);
    return call->kind == 0x12 && Read_intrinNum(call) == intrinsic;
}

static __forceinline bool IsStruct(Tuple *t)
{
    return (t->type.bits & 0x1f000) == 0x7000;
}

// The mask of the test survives as the result (docs/codegen.md).
static __forceinline int MemoryKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int AlignmentOf(Tuple *leaf)
{
    unsigned char alignment;
    if (MemoryKindMask(leaf))
        alignment = leaf->alignment;
    else
        alignment = leaf->sym->alignment;
    return (int)(1i64 << (unsigned char)(alignment - 1));
}

static __forceinline void ClearDefinition(tagSYM *sym)
{
    if (sym->base->nextEquiv)
        SymSetSyDef(sym, 0);
    else
        sym->definition = 0;
}

// @ 0x10183f60 forced 0,1,10,15,28,29,30,31,32,42,41,43,44,45,46,48,49,51,52,53,54,56,58,50/2,3,4,5,6,7,8,20,9,11,12,13,14,16,17,18,19,21,23,22,24,25,26,27,33,34,35,36,37,38,39,40,47,55,57; spill k0; frame align pad; reg _call$1 ecx; reg s897 eax
void WvmLoMBUnary(tagFUNC *func, Tuple *t)
{
    switch (t->opcode) {
    case 0x525: {
        Tuple *src = t->src;
        Tuple *dst = t->dst;
        if (IsStruct(src) && IsAddressFrom(src, 0xba7)) {
            WvmLoOperand(func, src);
            if (dst->kind == 2)
                WvmLoStoreSym(dst);
            return;
        }
        if (src->kind == 2 && dst->kind == 2 && !WvmSymRequiresIndir(src->sym) && !WvmSymRequiresIndir(dst->sym)) {
            WvmLoLoadSym(src);
            WvmLoStoreSym(dst);
            return;
        }
        if (LeafKindMask(src) && src->sym->definition && !IsStruct(t)) {
            if (dst->kind == 2 && !WvmSymRequiresIndir(dst->sym)) {
                WvmLoOperand(func, src);
                WvmLoStoreSym(dst);
                return;
            }
            // The value goes through a temporary that has to become a variable.
            Tuple *def = src->sym->definition;
            ClearDefinition(src->sym);
            tagCORSIG *sig = def->opcode == 0x545 ? WvmGetTypeSigCallSrc(def) : WvmGetTypeSigSrc(def);
            WvmPromoteStructTemp(def->dst, sig);
            WvmLoStatement(func, def);
        }
        if (Tuple::IsStatementRoot(t) && !IsStruct(t))
            WvmLoAddr(func, t->dst);
        if (IsStruct(t)) {
            int stored = 0;
            if (dst && dst->kind == 6 && LeafKindMask(dst->src) && Read_definition(dst->src->sym)
                    && Read_kind(Read_definition(dst->src->sym)) == 0x12
                    && Read_intrinNum(Read_definition(dst->src->sym)) == 0xba5) {
                WvmLoAddr(func, t->dst);
                stored = 1;
            }
            WvmLoOperand(func, t->src);
            if (stored)
                return;
        } else {
            WvmLoOperandAddr(func, t->src);
        }
        if (!Tuple::IsStatementRoot(t))
            return;
        if (IsStruct(t)) {
            if (dst->kind == 2)
                WvmLoStoreSym(dst);
            return;
        }
        unsigned size = (unsigned short)t->type.bits & 0xfff;
        __assume(size <= 0xfff);                // keeps the size as a value of its own
        WvmLoIntConst(Tuple::MakeIntConst(g_103fa118, size));
        int alignment = AlignmentOf(t->dst);
        int srcAlignment = AlignmentOf(t->src);
        if (alignment >= srcAlignment)
            alignment = srcAlignment;
        WvmMakeUnaligned(g_103fa128, alignment);
        if ((t->dst->operandFlags & OPERAND_VOLATILE) || (t->src->operandFlags & OPERAND_VOLATILE))
            WvmMakeInstr(0x6aa, g_103f99c4);
        WvmMakeInstr(0x60b, g_103f99c4);
        break;
    }
    case 0x524:
        WvmLoOperand(func, t->src);
        break;
    default:
        __assume(0);                        // WvmLoExpr, the only caller, passes on no other opcode
    }
}
