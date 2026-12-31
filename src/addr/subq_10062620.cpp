// AddrModes: address-mode formation over a function's tuple stream. A first forward
// pass loads an 8-byte memory operand of 0x4fd into a temporary and clears the address
// marks of register results; a second backward pass hands every address whose base has
// a definition to BuildAddr and marks the symbols of the remaining operands.

// build: /O2
#include "tuple.h"
#include "accessors.h"
#include "context.h"
CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(def)
CHECKED_READ(src)
CHECKED_READ(base)
CHECKED_READ(dst)
CHECKED_READ(line)

struct tagBLOCK;

// A symbol of the tuple stream: a register, an address or a variable.
struct tagSYM {
    char field_0[0xc];
    void *info;                 // 0x0c
    char field_10[8];
    Tuple *def;                 // 0x18
    char field_1c[0x28];
    int field_44;               // 0x44
};


// The tuple stream. Offsets seen in this function (17.00.61030).

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *firstTuple;          // 0x1c
    Tuple *lastTuple;           // 0x20
};

struct FG {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};

struct tagFUNC {
    char field_0[8];
    FG *fg;                     // 0x08
    char field_c[0x48 - 0xc];
    int field_48;
};

struct tagMOD {
    char field_0[0x398];
    unsigned flags_398;         // 0x398
};

// The whole-program link leaves out arguments a callee does not read.
void __fastcall BuildAddr(Tuple *t, Tuple *a, Tuple *ref, __int64 offset,
                          Tuple *(__fastcall *replace)(Tuple *, Tuple *, Tuple *));
void __fastcall MscVolatileCleanup(tagFUNC *f);

extern TupleType g_103fa5ac;

// The kinds that name a register (1, 2). Keeping the mask in a local makes the
// compiler emit `shl / and` instead of `test`.
static __forceinline int IsReg(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int Is4ByteOp(TupleType type)
{
    int mask = (1 << ((type.bits >> 12) & 0x1f)) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// An address (0x4fe) without an indirect symbol, and whether its base is a register with a definition. Macros, so
// each test reads the leaf's base again.
#define IS_PLAIN_ADDRESS(leaf) ((leaf)->opcode == 0x4fe && (leaf)->field_2c == 0)
#define HAS_BASE_DEF(leaf) \
    (Read_base(leaf) && IsReg(Read_kind(Read_base(leaf))) && Read_def(Read_sym(Read_base(leaf))))
#define BUILD_FROM_BASE(t, leaf, replace) \
    BuildAddr(t, Read_def(Read_sym(Read_base(leaf))), leaf, (leaf)->offset, replace)

// The line of the instruction being rewritten, for the error message.
static __forceinline void SetLine(tagFUNC *f, Tuple *t)
{
    tlsContext.line = Read_line(t);
    if (Read_line(t))
        tlsContext.sourceLine = f->field_48 + Read_line(t);
}

// @ 0x10062620 forced 0,2,4,5,6,7,8,9,13,14,18,19,20,21,22,23,24,25,26,27,28,34,35,36,37,38,39,40,46,56,57,58,60,47,53,55~,54,41,42,43,44,45,29,30,31,32,33,10,11,12,15,16,17,59,48,49,50,51,52/1,3; reg _leaf$1 edi; reg _leaf$4 edi; reg t864 eax; reg t868 eax; reg _f$1 edi; reg t847 esi; prio s1001 first; prio s1011 first; reg t876 ecx
void __fastcall AddrModes(tagFUNC *f)
{
    Tuple *leaf;
    Tuple *t;

    if ((tlsContext.module->flags_398 & 0x78000000) && tlsContext.hasGuards)
        return;
    tlsContext.tls_115ac = 1;
    tlsContext.tls_115b0 = 0;
    if (tlsContext.module->flags_398 & 0x40)
        tlsContext.tls_115ac = 0;

    for (t = f->fg->first->firstTuple; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x50d || t->opcode == 0x524)
            continue;
        for (leaf = t->src; leaf; leaf = leaf->next) {
            if (leaf->kind == 3 && t->opcode != 0x510 && leaf->opcode == 0x4fd && (leaf->type.size() & 0xfff) == 8) {
                SetLine(f, t);
                Tuple *tmp = Tuple::MakeTmpUnary(0x510, g_103fa5ac, leaf, Tuple::InsertBefore, t);
                Tuple::ReplaceSrc(t, leaf, tmp->dst);
                break;
            }
        }
        if (t->dst && t->dst->kind == 1)
            t->dst->sym->field_44 = 0;
    }

    for (t = f->fg->last->lastTuple; t; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        SetLine(f, t);

        leaf = t->dst;
        if (leaf) {
            if (IS_PLAIN_ADDRESS(leaf)) {
                if (HAS_BASE_DEF(leaf))
                    BUILD_FROM_BASE(t, leaf, Tuple::ReplaceDst);
            } else if (Is4ByteOp(t->type) && (t->type.size() & 0xfff) >= 4 && leaf->kind == 1) {
                BuildAddr(t, t, 0, 0, 0);
            }
        }

        leaf = t->src;
        if (leaf) {
            if (IS_PLAIN_ADDRESS(leaf) && HAS_BASE_DEF(leaf))
                BUILD_FROM_BASE(t, leaf, Tuple::ReplaceSrc);
            leaf = t->src->next;
            if (leaf) {
                if (IS_PLAIN_ADDRESS(leaf) && HAS_BASE_DEF(leaf)) {
                    BUILD_FROM_BASE(t, leaf, Tuple::ReplaceSrc);
                    leaf = t->src->next;
                }
                do {
                    if (leaf->leafFlags & 0x80)
                        leaf->sym->field_44 = 1;
                    leaf = leaf->next;
                } while (leaf);
            }
        }
    }

    if (((int &)tlsContext.aliasSym))
        MscVolatileCleanup(f);
}
