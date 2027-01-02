// Fold a definition into the source or address operands of an instruction.
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "accessors.h"
#include "tuple.h"
#include "symbol.h"

enum tagMEMPOOL { DefaultPool = 0 };
enum TyBaseType { IntegerType = 1 };
enum TyFEAlign { DefaultAlign = 0xfff };

extern const unsigned long SymExtractOpcode[];
unsigned long MapOpcode(unsigned long);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// The accessors keep the names and result types that the original's CHECKED_READ(offset) and CHECKED_READ(flags) give.
template<class T> static __forceinline long Read_offset(T *p)
{
    __assume(p != 0);
    return p->offset;
}
template<class T> static __forceinline auto Read_flags(T *p) -> decltype(p->flags_1c)
{
    __assume(p != 0);
    return p->flags_1c;
}

static __forceinline void SetScale(Tuple *t, unsigned n)
{
    __assume(n < 16);
    t->scale = n;
}

// An operand of kind 3 or 4, which can replace a use like a constant (kind 7) does: the mask is the result, which keeps its bits in the code.
static __forceinline int IsConstantKind(Tuple *opr)
{
    int mask = (1 << opr->kind) & 0x18;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline void attachAddressPart(Tuple *instr, Tuple *&slot, Tuple *part)
{
    slot = Tuple::Copy(part, DefaultPool);
    slot->flags_1c |= 0x80;
    slot->flags_1c &= ~0x40;
    Tuple::AppendSrc(instr, slot);
}

// @ 0x100990f0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,22,19,20,21,33,34,23,24,25,26,37,38,27,28,29,30,31,35,36,56,55,32,57,39,40,49,50,41,42,44,45,52,53,51,43/58,46,47,48,54~; speed off; counts entry=63529 fill bi@141.0=0:0:0 L2#1=25141/38388 L8#1=222/38166 L9#1=42/38124 L12#1=40/2 L17#1=28/194 L20#1=34569/3819 L21#1=3597/222 L21#2=28/194 L28#1=38139/249 L30#1=200/38188 L31#1=34322/4066 L36#1=5/5 L36#2=9/5 L36#3=5/5 L36#4=5/5 L36#5=5/5 L44#1=19189/5952 L44#2=5459/493 L45#1=19682/40 L56#1=5/5 L58#1=5/5 L63#1=0/19682 L63#2=19682/0 L70#1=493/19189 L77#1=5315/144 L79#1=144/5; prio _address$1 last; reg _def$1 eax; reg t840 edx; prio t836 last
void NColMdFoldDef(Tuple *instr, Tuple *appear, Tuple *def)
{
    if (def->opcode_u32 == 0x114) {
        Tuple *address = def->src;
        Tuple *owner;
        Tuple *ref = Tuple::FindMemRef(instr, appear, &owner);
        appear->flags_1c &= ~0x80;
        Tuple::RemoveSrc(instr, appear);
        if (address->src) {
            if (ref->src == appear) {
                attachAddressPart(instr, ref->src, address->src);
            } else {
                if (ref->scale)
                    ref->offset += (1U << ref->scale) * Read_offset(address) - Read_offset(address);
                attachAddressPart(instr, ref->dst, address->src);
            }
            Tuple::Volatilize(instr, 0);
        } else if (ref->src == appear) {
            ref->src = 0;
        }
        if (address->dst) {
            if (ref->dst && ref->dst != appear)
                ref->src = ref->dst;
            attachAddressPart(instr, ref->dst, address->dst);
            SetScale(ref, Read_flags(address) & 0xf);
            Tuple::Volatilize(instr, 0);
        }
        ref->offset += (unsigned long)address->offset;
        if (address->indirectSym)
            ref->indirectSym = address->indirectSym;
        if (ref->src) {
            if (ref->dst)
                ref->opcode_u32 = MapOpcode(0x4ff);
            else
                ref->opcode_u32 = MapOpcode(0x4fe);
        } else if (ref->indirectSym && (ref->indirectSym->kind == 4 || ref->indirectSym->kind == 3 ||
                                      ref->indirectSym->kind == 5 || ref->indirectSym->kind == 6))
            ref->opcode_u32 = MapOpcode(0x500);
        else
            ref->opcode_u32 = MapOpcode(0x501);
        return;
    }

    Tuple *source = def->src;
    if (source->kind == 7 || IsConstantKind(source)) {
        if (appear->flags_1c & 0x80) {
            Tuple *t = instr->src;
            while (t && t->kind != 6)
                t = t->next;
            Tuple *ref = t;             // the first source operand of kind 6, else the destination
            if (!t)
                ref = instr->dst;
            tagSYM *sym = source->sym;
            TupleType type = ref->type;
            tagSYM *equiv = SymMakeEquiv(sym, type, type.Size(), ref->offset);
            Tuple *replacement = Tuple::MakeSym(SymExtractOpcode[sym->kind], type, equiv);
            if (ref->flags_1c & 0x100)
                replacement->flags_1c |= 0x100;
            if (ref == instr->dst)
                Tuple::ReplaceDst(instr, ref, replacement);
            else
                Tuple::ReplaceSrc(instr, ref, replacement);
        } else {
            if (appear->type.base() == 6 || appear->type.base() == 7) {
                TupleType type;
                type = TupleType(IntegerType, appear->type.Size(), DefaultAlign);
                appear->type = type;
            }
            Tuple *replacement = source->kind == 7
                ? Tuple::MakeIntConst(appear->type, source->value)
                : Tuple::Copy(source, DefaultPool);
            Tuple::ReplaceSrcMemOpt(instr, appear, replacement);
        }
    } else {
        long offset = appear->sym->offset;
        TupleType type = appear->type;
        Tuple *replacement = Tuple::ReplaceSrcMemOpt(instr, appear, source);
        if (replacement->type.Size() != type.Size()) {
            replacement->type = type;
            if (replacement->kind == 2)
                replacement->sym = SymMakeEquiv(replacement->sym, type, type.Size(), offset);
            else
                replacement->offset += (unsigned long)offset;
        }
    }
}
