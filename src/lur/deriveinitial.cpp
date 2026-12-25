// build: ltcg /Ob1
// LurDeriveInitial (lur.obj): the value that an induction variable has when its loop is entered.
#include <intrin.h>
#include "tuple.h"
#include "lur.h"

struct tagSYM {
    int field_0[2];
    unsigned char kind;                            // 0x8
    unsigned char field_9[0xf];
    Tuple *definition;                             // 0x18
    int field_1c;
    int number;                                    // 0x20: a register symbol's number
};

// The loop that a block belongs to.
struct BlockOwner {
    char field_0[0xac];
    tagLOOP *loop;                                 // 0xac
};

// The thread's data, reached through a pointer to its offset 8.
struct LurThread {
    char field_0[0xf5a4];
    unsigned char field_f5a4;                      // 0xf5a4
};
// Defined, not declared, so that the one-file link gives the field the offset it has in the original.
__declspec(thread) struct ThreadState {
    char field_0[8];
    LurThread lur;
} tls_0;

extern const unsigned long RegAttrib[];
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);
Tuple *__fastcall LurDemandDrivenConstProp(Tuple *t, __int64 *value, int *isConst);

// Read_FIELD(t) reads a member through a reference whose address is asserted. The assertion is always true and makes no
// code, but it keeps each read a value of its own: the original reads the same links, constant and kind again and again.
#define REF_READ(field) \
    template<class T> static __forceinline auto Read_##field(T *p) -> decltype(p->field) \
    { \
        auto &value = p->field; \
        __assume(&value != 0); \
        return value; \
    }
REF_READ(ud_link)
REF_READ(prev)
REF_READ(next)
REF_READ(src)
REF_READ(opcode)
REF_READ(kind)

// The value of an integer constant, read in the same way.
static __forceinline __int64 ConstValue(Tuple *t)
{
    __int64 &constant = *(__int64 *)&t->field_28;
    __assume(&constant != 0);
    return constant;
}

// Kinds 1 and 2 have a symbol. The masks are kept in locals for the original's `and` (docs/codegen.md).
static __forceinline int KindHasSym(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int HasSym(Tuple *t) { return KindHasSym(t->kind); }

// Kinds 5 and 6 are memory operands. The `__assume`, true because t was just read, makes the compiler shift again.
static __forceinline int IsMemory(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// Kinds 7 and 8 are the integer and the floating-point constants.
static __forceinline int IsConst(Tuple *t)
{
    int mask = (1 << t->kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned short SizeOf(Tuple *t) { return (unsigned short)t->type.bits & 0xfff; }

// The two state bits of a definition. The assertion keeps the mask an int, which the caller compares as a byte.
static __forceinline unsigned char DefState(Tuple *def)
{
    int state = def->field_14 & 3;
    __assume(state < 4);
    return (unsigned char)state;
}

// A register that is never followed (attribute 4 of RegAttrib).
static __forceinline int IsUntrackedReg(Tuple *t)
{
    return t->kind == 1 && t->reg && t->reg->kind == 1 && (RegAttrib[t->reg->number] & 4);
}

// The instruction that a use is linked to. The `__assume` stands after both reads: before the second one it gives the
// first link another register.
static __forceinline Tuple *DefOf(Tuple *use)
{
    Tuple *def = use->ud_link;
    Tuple *instr = def->ud_link;
    __assume(def != 0);
    return instr;
}

static __forceinline void MarkSharedDef(Tuple *use)
{
    LurThread *state = &tls_0.lur;
    __assume(state != 0);
    if (!state->field_f5a4)
        Tuple::ChangeSDSUtoSDMU(DefOf(use));
}

// Its body stands in tuple/instrblock.cpp. It is here because the linked caller keeps `phi` in edx over the call.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

// Finds the one definition that reaches the phi from outside the loop: its instruction and the link to it. False when
// there is none or more than one.
static __forceinline bool FindInitial(tagLOOP *loop, Tuple *edge, Tuple *&instr, Tuple *&link)
{
    if (!edge)
        return false;
    for (; edge; edge = Read_next(edge)) {
        Tuple *reaching = Read_ud_link(edge);
        if (!reaching) {
            instr = 0;
            break;
        }
        Tuple *t = reaching->ud_link->ud_link;
        for (; t; t = Read_prev(t)) {
            if (Read_kind(t) != KIND_BLOCK)
                continue;
            tagLOOP *owner = ((BlockOwner *)t->field_28)->loop;
            if (!owner || owner != loop) {
                if (instr)
                    return false;
                instr = reaching->ud_link;
                link = reaching;
            }
            break;
        }
    }
    // No code. It keeps the test below for the way out with `instr` 0, which would otherwise jump past it.
    _ReadWriteBarrier();
    if (!instr)
        return false;
    return true;
}

// @ 0x101d2100 exact
Tuple *__fastcall LurDeriveInitial(tagLOOP *loop, Tuple *phi, __int64 *value, Tuple **conversion, int *isConst,
                                   int allowKind3)
{
    Tuple *instr = 0;
    // Restricted, because the original moves reads of tuples over the stores to its three results.
    __int64 *__restrict out = value;
    int *__restrict flag = isConst;
    Tuple **__restrict conv = conversion;
    if (loop->header != Tuple::FindBlock(phi))
        return 0;
    Tuple *link;
    Tuple *edge = Read_src(phi);
    if (!FindInitial(loop, edge, instr, link)) {
        *out = 0;
        return 0;
    }
    if (instr->opcode == 0x514 && SizeOf(instr) == 8 && SizeOf(instr->src) == 4) {
        Tuple *operand = instr->src;
        if ((HasSym(operand) || IsMemory(operand)) && !IsUntrackedReg(operand) && Read_ud_link(operand) &&
            DefState(Read_ud_link(operand)) != 1) {
            Tuple *load = Read_ud_link(Read_ud_link(operand));
            if (Read_opcode(load) == 0x510) {
                Tuple *constant = Read_src(load);
                if (IsConst(constant)) {
                    *out = ConstValue(constant);
                    *flag = 1;
                    return Tuple::MakeIntConst(instr->type, ConstValue(constant));
                }
            }
        }
        *out = 0;
        *flag = 0;
        return link;
    }
    *conv = link;
    if (instr->opcode != 0x510) {
        *out = 0;
        *flag = 0;
        return link;
    }
    link = instr->src;
    if (Read_kind(link) == 7) {
        *out = ConstValue(link);
        *flag = 1;
        return link;
    }
    if (Read_kind(link) == 2 || Read_kind(link) == 3) {
        Tuple *result = LurDemandDrivenConstProp(link, value, isConst);
        if (result)
            return result;
        return instr->dst;
    }
    if (KindHasSym(Read_kind(link)) && link->sym->definition) {
        MarkSharedDef(link);
        if (instr->opcode != 0x510)
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\lur.c", 0x3b66);
        *out = 0;
        *flag = 0;
        return instr->src;
    }
    if (allowKind3 && Read_kind(link) == 3) {
        *out = 0;
        *flag = 1;
        return link;
    }
    *out = 0;
    *flag = 0;
    return 0;
}
