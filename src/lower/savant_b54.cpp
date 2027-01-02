// Lowering: whether an assignment of 16 bytes of memory can be a move through an xmm register (lower.obj).
#include "module.h"
#include "fesymbol.h"
#include "func.h"
#include "context.h"
#include "symbol.h"

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

// An option of the compiler, declared as its public name says.
template <class T, class Validate> class AccessControlled {
public:
    T value;
};
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
void __fastcall SsrChangeAlignment(tagSYMBOL *sym, unsigned char align);

// The compiler's per-thread state. What the flags stand for is not known.

// How c2 numbers an alignment: the position of its highest bit, counted from 1.
static __forceinline unsigned AlignmentCode()
{
    unsigned code = 0;
    unsigned bytes = 8;
    while (bytes) {
        code++;
        bytes >>= 1;
    }
    return code;
}

static __forceinline bool IsAligned16(unsigned char align)
{
    return align == (unsigned char)(AlignmentCode() + 1);
}

static __forceinline bool IsAlignedOperand(Tuple *t)
{
    unsigned char align = t->align;
    _ReadWriteBarrier();        // the load comes before the loop
    return align == (unsigned char)(AlignmentCode() + 1);
}

// The operand kinds a symbol operand can have, in the order the original tests them.
static __forceinline bool IsSymbolOperandKind(unsigned char kind)
{
    return kind == 4 || kind == 3 || kind == 5 || kind == 6;
}

// Whether the user symbol already has an alignment, and it is not 16 bytes.
static __forceinline bool HasOtherAlignment(tagSYMBOL *user)
{
    return (user->field_42 & 0x20) && (1ui64 << (user->field_40 >> 4)) != 0x10;
}

// Give the symbol behind a register the alignment it needs, and mark the register and its
// sub-symbols as aligned.
static __forceinline void AlignSymbol(tagSYM *sym, tagSYMBOL *user)
{
    SsrChangeAlignment(user, (unsigned char)AlignmentCode());
    tlsContext.func->flags_e8 |= 8;
    user->field_42 |= 0x20;
    do {
        sym->field_b |= 0x10;
        sym = sym->nextEquiv;
    } while (sym);
}

// The vector types: the base types 12 to 14 up to 16 bytes (TupleType::IsVector in the file's words).
static __forceinline bool IsVectorType(const TupleType &type)
{
    return (type.BaseType() == 0xc && type.Size() <= 16) || (type.BaseType() == 0xd && type.Size() <= 16) ||
           (type.BaseType() == 0xe && type.Size() <= 16);
}

// @ 0x100464e0 forced 0,3,4,5,7,11,12,13,14,15,16,18,28,29,30,31,49,50,51,53,54,85,86,89,90,93,97,98,100,101,102,8,9,10,2,32,33,38,39,87,88,96,55,59,63,64,65,66,67,76,77,80,81,82,83,84,17,34,35,36,37,52~,68,71,72,73,74,75,94,99/1,6,19,20,21,22,23,24,25,26,27,40,41,42,43,44,45,46,47,48,56,57,58,60,61,62,69,70,78,79,91,92,95; reg t1006 esi; reg t1020#1 eax; reg t935 edx; reg t975 esi; reg _t$1#3 eax
int __fastcall LoIsXmmMbMove(Tuple *t)
{
    if (t->type.BaseType() != 6 && t->type.BaseType() != 7)
        return 0;
    if (t->type.Size() != 0x10)
        return 0;
    if ((1 << t->dst->kind) & 6) {
        if (t->dst->sym->value_18 && Tuple::FindUse(t, 0)->opcode == 0x577)
            return 0;
    }

    // The order of the zeros, and the casts of the kind below (they keep the compiler from sharing
    // the shift with dstKind and srcKind), are what the original's code shows.
    int dstAligned = 0, srcAligned = 0, srcVector = 0, dstVector = 0;

    Tuple *dst = t->dst;
    unsigned dstKind = 1u << dst->kind;
    if (dstKind & 0x60) {
        dstAligned = IsAlignedOperand(dst);
    } else if (dstKind & 0xc) {
        dstAligned = (dst->sym->field_b & 0x10) && IsAligned16(dst->sym->alignment);
    } else if (((1 << (signed char)dst->kind) & 6) && dst->sym->kind == 3 && IsVectorType(dst->type)) {
        dstVector = 1;
    }

    Tuple *src = t->src;
    unsigned srcKind = 1u << src->kind;
    if (srcKind & 0x60) {
        srcAligned = IsAlignedOperand(src);
    } else if (srcKind & 0xc) {
        srcAligned = (src->sym->field_b & 0x10) && IsAligned16(src->sym->alignment);
    } else if (((1 << (signed char)src->kind) & 6) && src->sym->kind == 3 && IsVectorType(src->type)) {
        srcVector = 1;
    }

    if (tlsContext.optimizing && !FWvmSafe.value && !(srcAligned && dstAligned) && (dstKind & 0xc) && (srcKind & 0xc)) {
        tagSYM *d = t->dst->sym;
        if (IsSymbolOperandKind(d->kind)) {
            tagSYM *s = src->sym;
            if (IsSymbolOperandKind(s->kind) && d->base == d && s->base == s && d->symbol &&
                s->symbol) {
                // The original reads the user symbols again from here on.
                _ReadWriteBarrier();
                bool ok = true;
                if (!dstAligned) {
                    tagSYMBOL *user = d->symbol;
                    if (HasOtherAlignment(user)) {
                        ok = false;
                    } else {
                        AlignSymbol(d, user);
                        dstAligned = 1;
                    }
                }
                if (ok && !srcAligned) {
                    tagSYM *sym = t->src->sym;
                    tagSYMBOL *user = sym->symbol;
                    if (!HasOtherAlignment(user)) {
                        AlignSymbol(sym, user);
                        srcAligned = 1;
                    }
                }
            }
        }
    }

    if (srcAligned && dstAligned)
        return 1;
    // 1: aligned moves will do; 2: the unaligned forms are needed.
    if (dstVector ? (srcVector || srcAligned) : (srcVector && dstAligned))
        return 1;
    if (dstVector || srcVector)
        return 2;
    if (!(tlsContext.module->field_394 & 0x10000000) && !tlsContext.favorSpeed)
        return 2;
    return 0;
}
