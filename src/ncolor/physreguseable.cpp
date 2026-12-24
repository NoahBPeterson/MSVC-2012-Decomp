// build: ltcg
// Which physical registers a region may use, and which of them it would best get.
#include "accessors.h"

struct tagSYM;
struct tagBLOCK;

enum { KIND_REG = 1 };                              // Tuple::kind: a register operand

// The parts of the instruction list (src/include/tuple.h) used here. The copy constructor has to be inlined with branch
// counts given too.
class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x4
    int opcode;                                     // 0x8
    unsigned char kind;                             // 0xc
    char pad_d[3];
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *ud_link;                                 // 0x18
    union { tagBLOCK *block; unsigned operandFlags; };  // 0x1c
    char pad_20[4];
    tagSYM *sym;                                    // 0x24
    char pad_28[8];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    static Tuple *FindDstSym(Tuple *, tagSYM *);
};

typedef unsigned __int64 BitWord;

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;                                   // 0x4
    tagSBV *next;                                   // 0xc
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;                               // 0x4
};

// A candidate or a physical register. Registers that share bits hang on one chain from the widest of them.
struct tagSYM {
    TupleType type;                                 // the low 12 bits: its size
    char pad_4[8];
    tagSYM *widest;                                 // 0xc
    tagSYM *nextAlias;                              // 0x10
    char pad_14[0xc];
    unsigned index;                                 // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
    char pad_2c[8];
    tagSYM *nextPreferred;                          // 0x34
    char pad_38[0xc];
    tagBV *avoid;                                   // 0x44, registers that make a longer encoding
    char pad_48[0x1c];
};

struct tagNCOLTUPNUMLIST {
    tagNCOLTUPNUMLIST *next;
    unsigned position;                              // 0x4
};
struct tagNCOLREGION {
    tagNCOLREGION *next;
    char pad_4[0x10];
    tagNCOLTUPNUMLIST *defs;                        // 0x14
    tagNCOLTUPNUMLIST *uses;                        // 0x18
};
struct tagREGION {
    int field_0;
    unsigned kind;                                  // 0x4
    char pad_8[8];
    tagREGION *parent;                              // 0x10
};
struct Function {
    char pad_0[0x80];
    int field_80;                                   // differs from field_84 when the frame is aligned at run time
    int field_84;
    char pad_88[0x5c];
    unsigned flags;                                 // 0xe4
};

struct AllocatorState {
    char pad_8[0xdccc - 8];
    Function *function;
    char pad_dcd0[0xf654 - 0xdcd0];
    Tuple **tuples;                                 // the instruction at each position
    char pad_f658[0x113f4 - 0xf658];
    tagSYM *physregs;
    char pad_113f8[0x119c8 - 0x113f8];
    tagBV *avoidNoIndex;
    tagBV *avoidNoDisplacement;
    tagBV *avoidBoth;
};
struct ThreadBlock {
    char pad_0[8];
    AllocatorState state;
};
__declspec(thread) ThreadBlock tls_0;               // the thread's compiler state

// The table read through a pointer to the state: a value of its own next to a direct read.
static __forceinline Tuple *TupleAt(unsigned position)
{
    AllocatorState *state = &tls_0.state;
    __assume(state != 0);
    return state->tuples[position];
}

tagBV *NColMdGetInitialRegisters(TupleType);
tagSYM *NColAddToPreferences(Tuple *, unsigned, tagBV *, tagSYM *, int);
void SbvClrBit(tagBV *, unsigned long);

// The five bodies below that are marked with a file stand in for the functions there. The original link saw them: the code
// relies on the registers that they leave alone and on the arguments they never read.
// rgn/rgn.cpp
__declspec(noinline) tagREGION *RgnFindContainingFunclet(tagREGION *r)
{
    for (;;) {
        if (!r)
            break;
        int k = r->kind;
        if (k == 5 || k == 6 || k == 7 || k == 8 || k == 2)
            break;
        r = r->parent;
    }
    return r;
}

CHECKED_READ(sym)
CHECKED_READ(dst)

static __forceinline int ExtentsOverlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->size + b->offset && b->offset < a->size + a->offset);
}

// r13 holds the aligned frame in a funclet, so it is not free there in any of its widths.
static __forceinline void TrimUseable(tagBV *useable, Tuple *t)
{
    Function *f = tls_0.state.function;
    if (f->field_84 == f->field_80)
        return;
    if (!(f->flags & 0x80000)) {
        unsigned kind = RgnFindContainingFunclet((tagREGION *)t->block)->kind;
        if (kind != 5 && kind != 6 && kind != 7 && kind != 8)
            return;
    }
    SbvClrBit(useable, tls_0.state.physregs[14].index);
    SbvClrBit(useable, tls_0.state.physregs[30].index);
    SbvClrBit(useable, tls_0.state.physregs[46].index);
    SbvClrBit(useable, tls_0.state.physregs[62].index);
}

// ncolormd/trim.cpp
__declspec(noinline) void NColMdTrimUseableRegisters(tagBV *useable, Tuple *t, Tuple *)
{
    TrimUseable(useable, t);
}

static __forceinline bool UsesBase(Tuple *address, Tuple *base)
{
    return address && ((1u << (address->kind & 31)) & 0x60) && address->src == base;
}

// ncolormd/addprefs.cpp
__declspec(noinline) void NColMdAddToPreferences(Tuple *t, Tuple *other, tagBV *)
{
    tagSYM *sym = t->sym;
    bool hasIndex, hasDisplacement = false;
    if (!sym)
        return;
    if (other->opcode == 0x114) {
        if (other->dst == t)
            return;
        Tuple *addr = other->src;
        if (addr->kind != 5)
            return;
        if (addr->src != t && (addr->src || addr->dst != t || (addr->operandFlags & 15) != 1))
            return;
        hasIndex = addr->dst != 0;
        if (addr->field_38)
            hasDisplacement = true;
    } else if (other->opcode == 0x13b) {
        Tuple *addr = other->dst;
        if (!UsesBase(addr, t)) {
            addr = other->src;
            if (!addr)
                return;
            if (!UsesBase(addr, t)) {
                addr = addr->next;
                if (!UsesBase(addr, t))
                    return;
            }
        }
        hasIndex = addr->dst != 0;
        if (addr->field_38)
            hasDisplacement = true;
    } else {
        return;
    }
    tagBV *avoid = sym->avoid;
    if (!hasIndex) {
        if (!avoid)
            avoid = tls_0.state.avoidNoIndex;
        else if (avoid == tls_0.state.avoidNoDisplacement)
            avoid = tls_0.state.avoidBoth;
    }
    if (!hasDisplacement) {
        if (!avoid)
            avoid = tls_0.state.avoidNoDisplacement;
        else if (avoid == tls_0.state.avoidNoIndex)
            avoid = tls_0.state.avoidBoth;
    }
    sym->avoid = avoid;
}

// ncolormd/copy.cpp
__declspec(noinline) int NColMdIsCopyInstr(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0x13b: case 0x13c: case 0x13d:
    case 0x142: case 0x143:
    case 0x326: case 0x327:
    case 0x32a: case 0x32b:
        return 1;
    case 0x154: case 0x159:
    case 0x33e: case 0x342:
        return (t->type.bits & 0x1f000) == 0x5000;
    }
    return 0;
}

// ncolormd/mdtransform.cpp
__declspec(noinline) Tuple *NColMdLeaPref(Tuple *t)
{
    Tuple *load = t->src;
    if (load->opcode == 0x4fe)
        return load->src;
    if (load->opcode == 0x501)
        return load->dst;
    return 0;
}

// A register or memory operand: the mask itself.
static __forceinline int RegOrMem(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// A copy at the end of the region: the other side is the best register for the candidate, without an lea.
static __forceinline tagSYM *AddCopy(Tuple *t, unsigned position, tagBV *useable, int copy)
{
    return NColAddToPreferences(t, position, useable, 0, !copy);
}

// The same instruction again: its next operand for the candidate. One copy for each list, with a profile of its own.
enum Place { DEFS, USES };
template<Place P> static __forceinline Tuple *NextOperand(Tuple *opr, tagSYM *sym)
{
    for (opr = opr->next; opr->kind != KIND_REG || opr->sym->widest != sym; opr = opr->next)
        ;
    return opr;
}

// The first source operand that shares storage with a symbol.
static __forceinline Tuple *FindSrcOperand(Tuple *t, tagSYM *sym)
{
    Tuple *opr;
    for (opr = t->src; opr; opr = opr->next) {
        if (!RegOrMem(opr))
            continue;
        if (Read_sym(opr) == sym)
            break;
        if (Read_sym(opr)->widest == sym->widest && ExtentsOverlap(Read_sym(opr), sym))
            break;
    }
    return opr;
}

// The registers of the candidate's class that every definition and use of the region allows, and a list of those it
// would best get, so that a copy at its ends goes away. *conflict: the position that leaves no register.
// @ 0x10068d50 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,40,41,42,36,37,38,39,43,44,45,46,47,48,49,50,51,52,53,54,62,61/63,64,65,55,57,58,59,60,66,67,56; lines docs/forced/10068d50.txt
tagBV *NColDeterminePhysregUseable(tagNCOLREGION *region, tagSYM *sym, tagSYM **preferred, unsigned *conflict)
{
    tagSYM *prefs = 0;
    tagBV *useable = NColMdGetInitialRegisters(sym->type);
    unsigned last = 0;
    Tuple *opr;
    for (tagNCOLTUPNUMLIST *def = region->defs; def; def = def->next) {
        unsigned position = def->position;
        Tuple *t = TupleAt(position);
        if (position == last) {
            // The same instruction again.
            opr = NextOperand<DEFS>(opr, sym);
        } else {
            opr = Tuple::FindDstSym(t, sym);
        }
        NColMdTrimUseableRegisters(useable, t, opr);
        if (!useable->head) {
            *conflict = position;
            return useable;
        }
        NColMdAddToPreferences(opr, t, useable);
        last = position;
    }

    last = 0;
    for (tagNCOLTUPNUMLIST *use = region->uses; use; use = use->next) {
        unsigned position = use->position;
        Tuple *t = TupleAt(position);
        if (position == last) {
            opr = NextOperand<USES>(opr, sym);
        } else {
            opr = FindSrcOperand(t, sym);
        }
        if (opr->ud_link) {
            Tuple *user = tls_0.state.tuples[(unsigned)opr->ud_link];
            NColMdTrimUseableRegisters(useable, user, opr);
            if (!useable->head) {
                *conflict = position;
                return useable;
            }
            NColMdAddToPreferences(opr, user, useable);
        } else {
            TrimUseable(useable, t);
            if (!useable->head) {
                *conflict = position;
                return useable;
            }
            NColMdAddToPreferences(opr, t, useable);
        }
        last = position;
    }

    if (last) {
        Tuple *t = tls_0.state.tuples[last];
        int copy = NColMdIsCopyInstr(t);
        if (copy || (t->opcode == 0x114 && (t->src->opcode == 0x4fe || t->src->opcode == 0x501)))
            prefs = AddCopy(Read_dst(t), last, useable, copy);
    }
    for (tagNCOLTUPNUMLIST *def = region->defs; def; def = def->next) {
        Tuple *t = tls_0.state.tuples[def->position];
        if (NColMdIsCopyInstr(t)) {
            prefs = NColAddToPreferences(t->src, def->position, useable, prefs, 0);
        } else {
            Tuple *lea = t->opcode == 0x114 ? NColMdLeaPref(t) : 0;
            if (lea)
                prefs = NColAddToPreferences(lea, def->position, useable, prefs, 1);
        }
    }
    *preferred = prefs;
    return useable;
}

