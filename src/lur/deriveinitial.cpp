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

// Volatile, because the original reads the field again at every use.
static __forceinline Tuple *Read_ud_link(Tuple *t)
{
    return *(Tuple *volatile *)&t->ud_link;
}

static __forceinline __int64 &ConstValue(Tuple *t) { return *(__int64 *)&t->field_28; }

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

// Kinds 7 and 8 are the integer constants.
static __forceinline int IsConst(Tuple *t)
{
    int mask = (1 << t->kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

// The `__assume`, true because t was just read, gives a second value: the original tests kind 3 twice.
static __forceinline unsigned char KindOf(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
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

static __forceinline void MarkSharedDef(Tuple *use)
{
    LurThread *state = &tls_0.lur;
    __assume(state != 0);
    if (!state->field_f5a4)
        Tuple::ChangeSDSUtoSDMU(use->ud_link->ud_link);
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

// @ 0x101d2100 open 94% regalloc: with reg _instr$1 edi, _link$1 and _link$2 esi, _edge$1 edx, _reaching$1 ebx, _t$1 ecx, _load$1 and _constant$1 edx, the zero constant and the ud_link before ChangeSDSUtoSDMU eax, and cse off at the second reads of the constant and of link->kind, three places are left: link->kind is copied from al to cl before the shift (ours reads it again; a copy in the source is merged into one register), the block that returns link for an opcode other than 0x510 stores immediate zeros (ours has zero in ecx and merges it with the block before; volatile stores do not change that), and the block order; without restrict the pushes for MakeIntConst and the compare with 0x510 do not pass the stores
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
    Tuple *edge = phi->src;
    if (!edge) {
        *out = 0;
        return 0;
    }
    do {
        Tuple *reaching = edge->ud_link;
        if (!reaching) {
            instr = 0;
            break;
        }
        Tuple *t = Read_ud_link(reaching)->ud_link;
        for (; t; t = t->prev) {
            if (t->kind != KIND_BLOCK)
                continue;
            tagLOOP *owner = ((BlockOwner *)t->field_28)->loop;
            if (!owner || owner != loop) {
                if (instr) {
                    *out = 0;
                    return 0;
                }
                instr = Read_ud_link(reaching);
                link = reaching;
            }
            break;
        }
        edge = edge->next;
    } while (edge);
    _ReadWriteBarrier();                           // the original tests again after `instr = 0; break;`
    if (!instr) {
        *out = 0;
        return 0;
    }
    if (instr->opcode == 0x514 && SizeOf(instr) == 8 && SizeOf(instr->src) == 4) {
        Tuple *operand = instr->src;
        if ((HasSym(operand) || IsMemory(operand)) && !IsUntrackedReg(operand) && Read_ud_link(operand) &&
            DefState(Read_ud_link(operand)) != 1) {
            Tuple *load = Read_ud_link(operand)->ud_link;
            if (load->opcode == 0x510) {
                Tuple *constant = load->src;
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
    unsigned char kind = link->kind;
    if (kind == 7) {
        *out = ConstValue(link);
        *flag = 1;
        return link;
    }
    if (kind == 2 || kind == 3) {
        Tuple *result = LurDemandDrivenConstProp(link, value, isConst);
        if (result)
            return result;
        return instr->dst;
    }
    unsigned char sameKind = KindOf(link);
    if (KindHasSym(sameKind) && link->sym->definition) {
        MarkSharedDef(link);
        if (instr->opcode != 0x510)
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\lur.c", 0x3b66);
        *out = 0;
        *flag = 0;
        return instr->src;
    }
    if (allowKind3 && sameKind == 3) {
        *out = 0;
        *flag = 1;
        return link;
    }
    *out = 0;
    *flag = 0;
    return 0;
}
