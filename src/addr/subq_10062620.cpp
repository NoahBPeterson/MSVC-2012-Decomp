// @ 0x10062620 open 92% other: this body differs from what the original does. The original passes the definition of the base's symbol (sym->def) as BuildAddr's second argument, not t; its first loop only looks for a leaf of kind 3 with opcode 0x4fd and size 8 while t's opcode is not 0x510, makes the 0x510 load and leaves the loop; the second folds dst (ReplaceDst) and src (ReplaceSrc) when opcode is 0x4fe and field_2c is 0, then src->next the same way, reads src->next again after BuildAddr, and marks the symbols of the rest. Written so, with t in esi and the leaves in edi, and the thread block in ebx, f in edi, 0xfff in edx forced (t and the four leaf variables prio first), only the copy of the symbol before each BuildAddr (mov ecx, eax after the test of sym->def) and the block order are left, but the plain build scores 88%. No second read of the symbol, cast, inline parameter, __assume or copyprop off keeps that copy
// AddrModes: address-mode formation over a function's tuple stream. A first forward
// pass clears the address marks of register operands and folds memory leaves whose
// base is defined; a second backward pass follows the definitions of every memory
// operand and hands them to BuildAddr.

// build: /O2
#include "accessors.h"
CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(def)
CHECKED_READ(src)
CHECKED_READ(dst)
CHECKED_READ(line)

class Tuple;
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

class TupleType {
public:
    union {
        unsigned bits;
        unsigned short size;    // bits 0..11: the size in bytes
    };
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// The tuple stream. Offsets seen in this function (17.00.61030).
class Tuple {
public:
    void *field_0;              // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    union { tagBLOCK *block; unsigned leafFlags; };  // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    union { tagSYM *sym; unsigned char size; };      // 0x24
    union {
        struct {
            union { int field_28; tagSYM *reg; tagBLOCK *start; };
            union { int field_2c; tagSYM *indirect; int pas; };
        };
        unsigned __int64 value;
    };
    union { Tuple *src; Tuple *base; };              // 0x30
    union { Tuple *dst; Tuple *index; };             // 0x34
    int offset;                 // 0x38
    int field_3c;
    int field_40;
    int field_44;

    static Tuple *MakeTmpUnary(unsigned long op, TupleType type, Tuple *src,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *nw);
    static void InsertBefore(Tuple *where, Tuple *t);
};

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

struct Module {
    char field_0[0x398];
    unsigned flags_398;         // 0x398
};

struct ThreadState {
    char field_0[0x850];
    Module *module;             // 0x850
    char field_854[0xb950 - 0x854];
    int field_b950;             // 0xb950
    char field_b954[0xdcb0 - 0xb954];
    int field_dcb0;             // 0xdcb0
    int field_dcb4;
    int field_dcb8;
    int field_dcbc;             // 0xdcbc
    char field_dcc0[0xec38 - 0xdcc0];
    int field_ec38;             // 0xec38
    char field_ec3c[0x115ac - 0xec3c];
    int field_115ac;            // 0x115ac
    int field_115b0;            // 0x115b0
};
extern __declspec(thread) ThreadState tls_0;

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

// Tries to fold a memory leaf into the address.
static __forceinline void TryBuild(Tuple *t, Tuple *leaf, Tuple *(__fastcall *replace)(Tuple *, Tuple *, Tuple *))
{
    if (leaf->field_2c != 0)
        return;
    Tuple *def = leaf->base;
    if (def && IsReg(Read_kind(def)) && Read_sym(def)->def)
        BuildAddr(t, t, leaf, leaf->offset, replace);
}

// The line of the instruction being rewritten, for the error message.
static __forceinline void SetLine(tagFUNC *f, Tuple *t)
{
    tls_0.field_dcbc = Read_line(t);
    if (Read_line(t))
        tls_0.field_dcb0 = f->field_48 + Read_line(t);
}

void __fastcall AddrModes(tagFUNC *f)
{
    Tuple *leaf;
    Tuple *def;
    Tuple *t;

    if ((tls_0.module->flags_398 & 0x78000000) && tls_0.field_b950)
        return;
    tls_0.field_115ac = 1;
    tls_0.field_115b0 = 0;
    if (tls_0.module->flags_398 & 0x40)
        tls_0.field_115ac = 0;

    for (t = f->fg->first->firstTuple; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x50d || t->opcode == 0x524)
            continue;
        for (leaf = t->src; leaf; leaf = leaf->next) {
            if (Read_kind(leaf) != 3)
                continue;
            if (leaf->field_2c == 0) {
                def = leaf->base;
                if (def && IsReg(Read_kind(def)) && Read_sym(def)->def)
                    BuildAddr(t, t, leaf, leaf->offset, Tuple::ReplaceDst);
            } else if (Is4ByteOp(t->type) && (t->type.size & 0xfff) >= 4 &&
                       Read_kind(leaf) == 1) {
                BuildAddr(t, t, 0, 0, 0);
            }
            if (leaf->opcode == 0x510 || (leaf->opcode == 0x4fd && (leaf->type.size & 0xfff) == 8)) {
                SetLine(f, t);
                Tuple *tmp = Tuple::MakeTmpUnary(0x510, g_103fa5ac, leaf, Tuple::InsertBefore, t);
                Tuple::ReplaceSrc(t, leaf, tmp->dst);
            }
        }
        if (t->dst && Read_kind(t->dst) == 1)
            Read_sym(t->dst)->field_44 = 0;
    }

    for (t = f->fg->last->lastTuple; t; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        SetLine(f, t);

        leaf = t->dst;
        if (leaf) {
            if (leaf->opcode == 0x4fe) {
                for (; leaf; leaf = leaf->next) {
                    if (leaf->leafFlags & 0x80)
                        Read_sym(leaf)->field_44 = 1;
                    else
                        TryBuild(t, leaf, Tuple::ReplaceSrc);
                }
            } else if (Is4ByteOp(t->type) && (t->type.size & 0xfff) >= 4 &&
                       Read_kind(leaf) == 1) {
                BuildAddr(t, t, 0, 0, 0);
            }
        }

        leaf = t->src;
        if (leaf) {
            if (leaf->opcode == 0x4fe) {
                TryBuild(t, leaf, Tuple::ReplaceSrc);
            } else {
                for (leaf = t->src->next; leaf; leaf = leaf->next) {
                    if (leaf->opcode != 0x4fe) {
                        if (leaf->leafFlags & 0x80)
                            Read_sym(leaf)->field_44 = 1;
                        continue;
                    }
                    TryBuild(t, leaf, Tuple::ReplaceSrc);
                }
            }
        }
    }

    if (tls_0.field_ec38)
        MscVolatileCleanup(f);
}
