// globdf.obj / globlopt.obj: global data-flow and loop-optimiser functions (batch b8).
// The layouts are the field offsets read off the disassembly of c2.dll 17.00.61030;
// see src/globdf/gdf.h, src/globdf/_internal.h and src/globlopt/loptint.h.

#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// The compiler's thread block; the thread-local offsets are relative to it.
extern __declspec(thread) unsigned char tls_0[0x13000];

char *__fastcall getmem(unsigned pool, unsigned bytes);

// One bit-vector set: at +0 the free-list link (or the first node), at +4 the
// pool it was taken from and the number of bits, packed.
struct tagBV {
    union { tagBV *nextFree; void *head; void *field_0; };
    union {
        struct { int pool : 8; unsigned bitCount : 24; };
        int field_4;
        unsigned char field_4b;
    };
};

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

struct tagFUNC;
struct tagBLOCK;
struct tagLOOP;
struct tagGOPTLIST;
struct tagSYMList;
struct tagIVDef;
class Tuple;

struct TupleType {
    unsigned bits;                 // bits 0..11: size, bits 12..16: base type
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(unsigned b) : bits(b) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short size() const { return (unsigned short)(bits & 0xfff); }
    int CanEnreg() const;          // ?CanEnreg@TupleType@@QBEHXZ
};

// What a symbol's field_37 points at; +8 of it is the block's bit vector.
struct SymAux {
    char pad_0[8];
    tagBV *field_8;                // 0x08
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x47];
    unsigned short field_47;       // 0x47
    char field_49[4];
};
#pragma pack(pop)

struct tagIVDef {
    void *field_0;                 // 0x00
    int opcode;                    // 0x04
    TupleType type;                // 0x08
    Tuple *operand;                // 0x0c
};

struct tagGOPTLIST {
    tagGOPTLIST *next;             // 0x00
    Tuple *item;                   // 0x04
    Tuple *field_8;                // 0x08
    Tuple *field_c;                // 0x0c
};

struct tagSYMList {
    tagSYMList *next;              // 0x00
    void *field_4;                 // 0x04
    struct tagSYM *sym;            // 0x08
};

#pragma pack(push, 1)

struct tagSYM {
    TupleType type;                // 0x00
    union { tagSYMBOL *symbol; int field_4; };        // 0x04
    unsigned char storage;         // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *root;                  // 0x0c
    tagSYM *nextEquiv;              // 0x10
    int field_14;                  // 0x14
    Tuple *definition;             // 0x18
    union { void *value; tagIVDef *ivDef; };          // 0x1c
    unsigned long number;          // 0x20
    int size;                      // 0x24
    int offset;                    // 0x28
    char field_2c[0xb];            // 0x2c
    union {
        Tuple *field_37;           // 0x37
        struct { char pad_37[3]; unsigned short flags_3a; };   // 0x3a
    };
    tagSYMList *field_3c;          // 0x3c
    unsigned char field_40[0x1c];   // 0x40..0x5b
    tagGOPTLIST *defs;             // 0x5c
    tagGOPTLIST *uses;             // 0x60
};

struct tagFUNC {
    char field_0[0x08];
    void *graph;                   // 0x08
    char field_c[0x3c];
    int field_48;                  // 0x48
};

struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    tagBLOCK *prev;                // 0x04
    void *field_8;                 // 0x08  (a bit vector here, an inherit record in GdfInitFlowGraphNode)
    tagBV *outgoing;               // 0x0c
    char field_10[8];              // 0x10..0x17
    unsigned flags;                // 0x18
    Tuple *marker;                 // 0x1c  (first tuple)
    Tuple *last;                   // 0x20  (last tuple)
    tagBV *bv_24;                  // 0x24
    tagBV *bv_28;                  // 0x28
    tagBV *bv_2c;                  // 0x2c
    tagBV *bv_30;                  // 0x30
    tagBV *bv_34;                  // 0x34
    tagBV *bv_38;                  // 0x38
    tagBV *bv_3c;                  // 0x3c
    tagBV *bv_40;                  // 0x40
    tagBV *bv_44;                  // 0x44
    tagBV *bv_48;                  // 0x48
    tagBV *bv_4c;                  // 0x4c
    tagBV *bv_50;                  // 0x50
    tagBV *bv_54;                  // 0x54
    tagBV *bv_58;                  // 0x58
    tagBV *bv_5c;                  // 0x5c
    tagBV *bv_60;                  // 0x60
    tagBV *bv_64;                  // 0x64
    tagBV *bv_68;                  // 0x68
    char field_6c[0x40];           // 0x6c..0xab
    void *loop;                    // 0xac
};

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    unsigned long opcode;          // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    union { unsigned operandFlags; unsigned char field_1c_byte; };   // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    union { int field_24; tagSYM *sym; };                        // 0x24
    union {                                                     // 0x28
        __int64 value;
        struct {
            union { int valueLo; tagSYM *reg; SymAux *aux; };
            union { int valueHi; tagSYM *field_2c; tagSYMBOL *label; };    // 0x2c
        };
    };
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    union { int field_3c; Tuple *condSetterList; unsigned char field_3cB; }; // 0x3c
    int field_40;                  // 0x40
    int field_44;                  // 0x44
    unsigned short field_48;       // 0x48
    unsigned short field_4a;
    int field_4c;
    int field_50;
    int field_54;

    static Tuple *__fastcall FindUseSym(Tuple *, tagSYM *, Tuple **);
    static Tuple *__fastcall FindNextInstr(Tuple *);
    static Tuple *__fastcall FindPrev(Tuple *, unsigned char);
    static int __fastcall CmpLeafs(Tuple *, Tuple *);
    static Tuple *__fastcall Copy(Tuple *, tagMEMPOOL);
    static __int64 __fastcall FixIval(__int64, TupleType);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall MakeSym(unsigned long, TupleType, tagSYM *);
    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                                      void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                                         void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *__fastcall MakeHshUnary(unsigned long, TupleType, Tuple *,
                                          void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall ReplaceDst(Tuple *, Tuple *, Tuple *);
    static void __fastcall ChangeToExtract(Tuple *);
    static void __fastcall ChangeToAddress(Tuple *);
    static void __fastcall Free(Tuple *);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *, unsigned char);
};

// The two levels a block's bit-vector flags are inherited through.
struct tagInner {
    tagBLOCK *owner;              // 0x00
    char pad_4[8];                // 0x04
    void *field_c;                // 0x0c
    char pad_10[8];               // 0x10
    unsigned flags;               // 0x18
    char pad_1c[0x14];            // 0x1c
    tagBV *bv_30;                 // 0x30
    char pad_34[0xc];             // 0x34
    tagBV *bv_40;                 // 0x40
    char pad_44[0x10];            // 0x44
    tagBV *bv_54;                 // 0x54
    char pad_58[8];               // 0x58
    tagBV *bv_60;                 // 0x60
    char pad_64[4];               // 0x64
    tagBV *bv_68;                 // 0x68
};

struct tagOuter {
    char pad_0[4];                // 0x00
    void *field_4;                // 0x04
    tagInner *field_8;            // 0x08
};

struct tagLOOP {
    char pad_0[0x10];
    tagBLOCK *field_10;           // 0x10
    tagBLOCK *field_14;           // 0x14
    tagBLOCK *field_18;           // 0x18
    tagBLOCK *field_1c;           // 0x1c
};

struct tagSBVNEXTPOS { int field_0[4]; };

#pragma pack(pop)

tagSYM *__fastcall HshEnterAssign(Tuple *t, unsigned char kind);

// ---- GdfInsertArtificialAssign ----

static __forceinline int IsSymRef(Tuple *t)
{
    int isRef = (1 << t->kind) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

static __forceinline int KindMask(Tuple *t, int bits)
{
    int mask = (1 << t->kind) & bits;
    if (!mask)
        return 0;
    return mask;
}

CHECKED_READ(next)

// The original loads the kind into a register before it compares it.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    _ReadWriteBarrier();
    return kind;
}

// The same mask as KindMask's, of a kind that is loaded with KindOf.
static __forceinline int LoadedKindMask(Tuple *t, int bits)
{
    int mask = (1 << KindOf(t)) & bits;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline __int64 ValueOf(Tuple *t)
{
    __assume(t != 0);
    __int64 value = t->value;
    return value;
}

static __forceinline int LabelFlag(tagSYMBOL *label)
{
    int flag = label->field_47 & 1;
    if (!flag)
        return 0;
    return flag;
}

// Later messages name the line of the instruction that comes after the new assignment.
static __forceinline void SetCurrentLine(tagFUNC *func, Tuple *next)
{
    if (next) {
        *(int *)&tls_0[0xdcbc] = next->line;
        unsigned short line = next->line;
        if (line)
            *(int *)&tls_0[0xdcb0] = line + func->field_48;
    }
}

static __forceinline void EnterAssign(Tuple *assign)
{
    ((unsigned char *)assign)[0x25] = 1;
    HshEnterAssign(assign, 1);
}

// @ 0x100601e0 open 90% regalloc: the block structure is the original's (106 blocks), but value, the zero and the leaves get other registers, the repeated kind masks share one shift here, and the walk back from use to t is rotated (the original tests at the top)
void __fastcall GdfInsertArtificialAssign(tagFUNC *func, Tuple *t, tagBLOCK *block)
{
    Tuple *value = 0;
    if (!block->outgoing)
        return;

    switch (t->opcode) {
    case 0x53d: {
        // ---- compare ----
        Tuple *s = t->src;
        if (IsSymRef(s) && s->sym->definition)
            return;
        s = s->next;
        if (IsSymRef(s) && s->sym->definition)
            return;
        Tuple *use;
        use = Tuple::FindUseSym(t, t->dst->sym, &use);
        if (!use)
            return;
        if (use->kind != 0x11)
            return;
        unsigned char cc = use->condition & 0x1f;
        if (cc != 1 && cc != 2)
            return;
        Tuple *memLeaf = t->src;
        Tuple *symLeaf;
        if (KindMask(memLeaf, 0x180)) {
            if (LoadedKindMask(Read_next(memLeaf), 0x180))
                return;
            symLeaf = Read_next(memLeaf);
        } else {
            symLeaf = memLeaf;
            memLeaf = memLeaf->next;
        }
        if (memLeaf->kind != 7)
            return;
        if (!IsSymRef(symLeaf))
            return;
        if (IsSymRef(symLeaf) && symLeaf->sym->definition)
            return;
        Tuple *id;
        SymAux *aux;
        if (cc == 1) {
            id = use->src->sym->field_37;
            aux = id->aux;
            if (!aux)
                aux = Tuple::FindPrev(id, 0x19)->aux;
        } else {
            aux = (SymAux *)block->next;
            id = block->next->marker;
            if (id->next->kind == 0x1a)
                id = id->next;
        }
        tagBV *bv = aux->field_8;
        if (!bv)
            return;
        if (bv->field_4)
            return;
        Tuple *n = id->next;
        if (n->kind == 0x1a && LabelFlag(n->label))
            return;
        if (!block->outgoing->field_0)
            return;
        __int64 off = memLeaf->value;
        Tuple *def = use;
        for (;;) {
            def = def->prev;
            if (def == t)
                break;
            switch (def->opcode) {
            case 0x510:
                if (Tuple::CmpLeafs(symLeaf, def->dst))
                    return;
                value = def->src;
                break;
            case 0x52c: {
                if (!value)
                    return;
                if (Tuple::CmpLeafs(value, def->dst))
                    return;
                if (Tuple::CmpLeafs(symLeaf, def->src))
                    return;
                Tuple *o = def->src;
                if (KindOf(Read_next(o)) != 7)
                    return;
                off += Read_next(o)->value;
                break;
            }
            case 0x52d: {
                if (!value)
                    return;
                if (Tuple::CmpLeafs(value, def->dst))
                    return;
                if (Tuple::CmpLeafs(symLeaf, def->src))
                    return;
                Tuple *o = def->src;
                if (KindOf(Read_next(o)) != 7)
                    return;
                off -= Read_next(o)->value;
                break;
            }
            default:
                return;
            }
        }
        if (off != memLeaf->value) {
            memLeaf = Tuple::Copy(memLeaf, MEMPOOL_ZERO);
            memLeaf->value = Tuple::FixIval(off, memLeaf->type);
        }
        SetCurrentLine(func, Tuple::FindNextInstr(id));
        EnterAssign(Tuple::MakeUnary(0x510, t->type, symLeaf, memLeaf, Tuple::InsertAfter, id));
        break;
    }
    case 0x550: {
        // ---- switch ----
        Tuple *leaf = t->src;
        if (IsSymRef(leaf) && leaf->sym->storage == 3) {
            Tuple *prev = t->prev;
            if (prev->opcode == 0x510 && !Tuple::CmpLeafs(prev->dst, leaf))
                leaf = prev->src;
        }
        if (IsSymRef(leaf) && leaf->sym->definition)
            return;
        if (leaf->kind == 7)
            return;
        if (KindMask(leaf, 0x18))
            return;
        TupleType type = leaf->type;
        for (Tuple *u = (Tuple *)t->field_40; u; u = u->next) {
            if (u->type.bits != u->field_14)
                continue;
            Tuple *where = u->prev;
            tagBV *bv = where->aux->field_8;
            if (!bv)
                continue;
            if (bv->field_4)
                continue;
            if (where->src->next)
                continue;
            SetCurrentLine(func, Tuple::FindNextInstr(where));
            Tuple *c = Tuple::MakeIntConst(type, Tuple::FixIval((int)u->type.bits, type));
            EnterAssign(Tuple::MakeUnary(0x510, type, leaf, c, Tuple::InsertAfter, where));
        }
        break;
    }
    default: {
        // ---- asm (0x58d) ----
        Tuple *prev = t->prev;
        if (!IsSymRef(t->src))
            return;
        if (!prev)
            return;
        if (prev->opcode != 0x552)
            return;
        Tuple *cmp = prev->prev;
        if (!cmp)
            return;
        if (cmp->opcode != 0x53d)
            return;
        if (Tuple::CmpLeafs(t->src, prev->dst))
            return;
        if (Tuple::CmpLeafs(prev->src, cmp->dst))
            return;
        if (prev->field_3cB != 1)
            return;
        Tuple *s1 = prev->src;
        if (KindOf(Read_next(s1)) != 7)
            return;
        Tuple *m = Read_next(s1);
        if (KindOf(Read_next(m)) != 7)
            return;
        if (ValueOf(m) == 0)
            return;
        if (ValueOf(Read_next(m)) != 0)
            return;
        Tuple *dst = cmp->src;
        Tuple *src;
        if (dst->kind == 7 && KindOf(Read_next(dst)) == 7)
            return;
        if (dst->kind == 7) {
            src = dst;
            dst = dst->next;
        } else {
            src = dst->next;
        }
        if (!IsSymRef(dst))
            return;
        if (IsSymRef(dst) && dst->sym->definition)
            return;
        if (!t->next)
            return;
        SetCurrentLine(func, Tuple::FindNextInstr(t));
        EnterAssign(Tuple::MakeUnary(0x510, cmp->type, dst, src, Tuple::InsertAfter, t));
        break;
    }
    }
}

// ---- LoptScalarReplace ----

// The optimiser's thread state, at its offsets in the thread block.
extern __declspec(thread) tagBV *tls_dd94;
extern __declspec(thread) tagBV *tls_dd98;
extern __declspec(thread) tagBV *tls_de14;
extern __declspec(thread) tagBV *tls_de18;
extern __declspec(thread) tagBV *tls_de20;
extern __declspec(thread) tagBV *tls_de2c;
extern __declspec(thread) Tuple *tls_de54;
extern __declspec(thread) int tls_123f4;
extern TupleType g_103e7908;

void *__fastcall BvAllocPbv(int pool);
void __fastcall SbvFree(tagBV *);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvClrBit(tagBV *, unsigned long);
tagBV *__fastcall SbvTestBit(tagBV *, unsigned long);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
unsigned char __fastcall LoptIsRegionConstant(Tuple *);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *, void *);
void __fastcall GoptListFree(tagGOPTLIST **);
unsigned char __fastcall GoptInstrDominates(Tuple *, Tuple *);
void __fastcall ItfWithOperandInRange(Tuple *, Tuple *, Tuple *, unsigned char *, unsigned char *);
void __fastcall LoptOptimizeSinkPad(tagLOOP *, tagFUNC *);
tagSYM *__fastcall SymMakeTmpVar(TupleType);
unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall LoptAddToScalarReplaceHash(tagSYM *, void *);

static __forceinline bool isPowerOfTwo(unsigned nonzero)
{
    return !(nonzero & (nonzero - 1));
}

// A conversion of `b`: a plain copy when the type is a small power of two,
// otherwise a multi-byte unary on a constant.
static __forceinline Tuple *MakeConvert(TupleType type, Tuple *a, Tuple *b)
{
    unsigned base = type.BaseType();
    if ((base == 6 || base == 7) && type.size() && type.size() <= 8
        && isPowerOfTwo(type.size()) && !tls_123f4)
        return Tuple::MakeUnary(0x510, type, a, b, 0, 0);
    return Tuple::MakeMbUnary(0x525, type, a, b,
                              Tuple::MakeIntConst(g_103e7908, (__int64)(int)(type.bits & 0xfff)), 0, 0);
}

// Drop a symbol from the sets: its mark, its bit, and both of its lists.
static __forceinline void LoptKillSym(tagBV *bv, tagSYM *sym)
{
    unsigned short clear = 0xffdf;
    sym->flags_3a &= clear;
    SbvClrBit(bv, sym->number);
    GoptListFree(&sym->uses);
    GoptListFree(&sym->defs);
}

// The same for a marked operand, and for every symbol its 0x3c list holds.
static __forceinline void LoptCleanSym(tagBV *bv, Tuple *leaf)
{
    if (leaf->field_1c_byte & 0x80)
        return;
    tagSYM *sym = leaf->sym;
    unsigned short clear = 0xffdf;
    unsigned short v = sym->flags_3a;
    v &= clear;
    sym->flags_3a = v;
    SbvClrBit(bv, sym->number);
    for (tagSYMList *node = sym->field_3c; node; node = node->next) {
        tagSYM *s = node->sym;
        if (s->flags_3a & 0x20) {
            unsigned short w = s->flags_3a;
            w &= clear;
            s->flags_3a = w;
            SbvClrBit(bv, s->number);
            GoptListFree(&s->uses);
            GoptListFree(&s->defs);
        }
    }
}

// @ 0x1015a0d0 open 88% schedule: every callee and call count is the original's; what remains is the profile's block order (34 unconditional jumps there against 16 here), constant rematerialisation and spill reloads.
unsigned char __fastcall LoptScalarReplace(tagLOOP *loop, tagFUNC *func)
{
    volatile unsigned char changed = 0;
    unsigned char flag3 = 0;
    unsigned char flag2 = 0;
    unsigned char mark = 0x20;
    if (!loop->field_10 || !loop->field_1c)
        return 0;

    Tuple *volatile first = loop->field_14->marker;
    Tuple *volatile last = loop->field_18->last;
    tagBV *volatile bv = (tagBV *)BvAllocPbv(9);
    bv->field_4b = 9;

    // Mark every symbol an enregisterable region constant feeds.
    for (Tuple *t = first; t != last->next; t = t->next) {
        if (!(t->flags & 1))
            continue;
        Tuple *leaf;
        if (t->opcode == 0x510) {
            leaf = t->dst;
            if (leaf->kind != 6)
                continue;
        } else if (t->opcode == 0x512) {
            leaf = t->src;
            if (leaf->kind != 6)
                continue;
        } else {
            continue;
        }
        tagSYM *sym = leaf->sym;
        if (!sym)
            continue;
        Tuple *op = sym->ivDef->operand;
        if (!LoptIsRegionConstant(op))
            continue;
        if (!sym->type.CanEnreg())
            continue;
        tagSYM *osym = op->sym;
        SbvSetBit(bv, osym->number);
        SbvSetBit(bv, sym->number);
        sym->defs = 0;
        sym->uses = 0;
        osym->defs = 0;
        osym->uses = 0;
    }

    if (bv->field_0) {
        tagSBVNEXTPOS pos;
        unsigned long key = SbvNextEx(bv, &pos);
        while (key != (unsigned long)-1) {
            tagSYM *sym = SymKeyToSym(key);
            sym->flags_3a |= mark;
            key = SbvNextEx(0, &pos);
        }

        // Collect the uses and definitions of the marked symbols, or drop them.
        for (Tuple *t = first; t != last->next; t = t->next) {
            if (t->kind == 0x19)
                continue;
            if (!(t->flags & 1))
                continue;
            Tuple *leaf;
            for (leaf = t->src; leaf; leaf = leaf->next) {
                unsigned char k = leaf->kind;
                if (k == 0)
                    continue;
                if (k > 2) {
                    if (k != 6)
                        continue;
                    tagSYM *s = leaf->sym;
                    if (s->flags_3a & mark) {
                        if (t->opcode != 0x512)
                            LoptKillSym(bv, s);
                        else if (Tuple::QuerySideEffectHelper(t, 1))
                            LoptKillSym(bv, s);
                        else {
                            tagGOPTLIST *node = GoptListPush(s->uses, t);
                            s->uses = node;
                            node->field_c = leaf;
                        }
                    }
                    continue;
                }
                tagSYM *s = leaf->sym;
                if (s->flags_3a & mark)
                    LoptCleanSym(bv, leaf);
            }
            for (leaf = t->dst; leaf; leaf = leaf->next) {
                unsigned char k = leaf->kind;
                if (k == 0)
                    continue;
                if (k > 2) {
                    if (k != 6)
                        continue;
                    tagSYM *s = leaf->sym;
                    if (s->flags_3a & mark) {
                        if (t->opcode != 0x510)
                            LoptKillSym(bv, s);
                        else if (Tuple::QuerySideEffectHelper(t, 1))
                            LoptKillSym(bv, s);
                        else {
                            tagGOPTLIST *node = GoptListPush(s->defs, t);
                            s->defs = node;
                            node->field_8 = leaf;
                        }
                    }
                    continue;
                }
                tagSYM *s = leaf->sym;
                if (s->flags_3a & mark)
                    LoptCleanSym(bv, leaf);
            }
        }

        // Act on every symbol that still has a mark.
        for (key = SbvNextEx(bv, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos)) {
            tagSYM *sym = SymKeyToSym(key);
            tagIVDef *ivd = sym->ivDef;
            sym->flags_3a &= 0xffdf;
            if (!ivd)
                continue;
            if (ivd->opcode != 0x4fe)
                continue;

            tagGOPTLIST **uses = &sym->uses;
            unsigned char bl = 0;
            Tuple *made = 0;
            for (tagGOPTLIST *node = *uses; node; node = node->next) {
                Tuple *a = node->item;
                Tuple *b = node->field_8;
                if (!made)
                    made = MakeConvert(a->type, (Tuple *)uses, b);
                Tuple::ChangeToAddress(b);
                if (!bl)
                    bl = GoptInstrDominates(a, last);
            }

            tagGOPTLIST **defs = &sym->defs;
            for (tagGOPTLIST *node = *defs; node; node = node->next) {
                Tuple *a = node->item;
                Tuple *b = node->field_8;
                if (!made)
                    made = MakeConvert(a->type, (Tuple *)uses, b);
                Tuple::ChangeToAddress(b);
                if (!bl)
                    bl = GoptInstrDominates(a, last);
            }

            if (bl) {
                unsigned char foundDst, foundSrc;
                ItfWithOperandInRange(first, last, made->dst, &foundDst, &foundSrc);
                if (foundDst) {
                    bl = 0;
                } else {
                    bl = 1;
                    flag2 = foundSrc;
                }
            }
            Tuple::Free(made);
            for (tagGOPTLIST *p = *uses; p; p = p->next)
                Tuple::ChangeToExtract(p->field_c);
            for (tagGOPTLIST *p = *defs; p; p = p->next)
                Tuple::ChangeToExtract(p->field_8);
            if (!bl) {
                GoptListFree(uses);
                GoptListFree(defs);
                continue;
            }

            // The symbol survives: give it a temporary, rewrite its copies and
            // definitions, and record it in the scalar-replacement hash.
            if (!*defs)
                flag3 = 1;
            tagSYM *tmp = SymMakeTmpVar(ivd->type);
            tmp->flags_3a |= 0x80;
            SbvSetBit(tls_dd98, tmp->number);
            SbvSetBit(tls_de14, tmp->number);
            tmp->field_b |= 4;
            Tuple *copy = 0;
            changed = 1;
            for (tagGOPTLIST *node = *uses; node; node = node->next) {
                Tuple *a = node->item;
                Tuple *b = node->field_c;
                if (!copy)
                    copy = Tuple::Copy(b, MEMPOOL_ZERO);
                Tuple *s = Tuple::MakeSym(0x4fc, b->type, tmp);
                Tuple::ReplaceSrc(a, b, s);
                a->opcode = MapOpcode(0x510);
                HshEnterAssign(a, 1);
            }
            GoptListFree(uses);
            if (!*defs) {
                tmp->flags_3a |= 2;
                SbvSetBit(tls_dd94, tmp->number);
            }

            Tuple *copy2 = 0;
            Tuple *copied = 0;
            for (tagGOPTLIST *node = *defs; node; node = node->next) {
                Tuple *a = node->item;
                Tuple *b = node->field_8;
                changed = 1;
                if (!flag2 && !copy2)
                    copy2 = Tuple::Copy(b, MEMPOOL_ZERO);
                if (SbvTestBit(tls_de2c, a->field_2c->number)) {
                    if (!copied) {
                        Tuple *x = a->src;
                        if (((1 << x->kind) & 6) && x->sym->ivDef)
                            copied = Tuple::Copy(x, MEMPOOL_ZERO);
                    }
                }
                Tuple *s = Tuple::MakeSym(0x4fc, b->type, tmp);
                if (flag2) {
                    Tuple *u = Tuple::MakeUnary(0x510, b->type, b, s, Tuple::InsertAfter, a);
                    HshEnterAssign(u, 1);
                }
                Tuple::ReplaceDst(a, b, s);
                HshEnterAssign(a, 1);
            }
            GoptListFree(defs);

            if (copy2) {
                Tuple *lastTup = loop->field_10->last;
                tls_de54 = lastTup;
                Tuple *u = Tuple::MakeHshUnary(0x512, copy2->type, copy2, Tuple::InsertBefore, lastTup);
                u->line = 0;
                LoptAddToScalarReplaceHash(tmp, u->dst->sym->ivDef);
                Tuple *s = Tuple::MakeSym(0x4fc, copy2->type, tmp);
                Tuple *u2 = Tuple::MakeUnary(0x510, copy2->type, 0, s, Tuple::InsertBefore, u->dst);
                HshEnterAssign(u2, 1);
                SbvSetBit(loop->field_10->bv_30, tmp->number);
                changed = 1;
                if (flag3)
                    SbvSetBit(loop->field_10->bv_54, tmp->number);
                SbvSetBit(tls_de18, tmp->number);
            }
            if (copy2) {
                Tuple *s = Tuple::MakeSym(0x4fc, copy2->type, tmp);
                Tuple *u = Tuple::MakeUnary(0x510, copy2->type, 0, s, Tuple::InsertBefore, loop->field_1c->last);
                u->line = 0;
                HshEnterAssign(u, 1);
                Tuple *src = copy2->src;
                tagSYM *xs = src->sym;
                SbvSetBit(loop->field_1c->bv_2c, xs->number);
                SbvSetBit(loop->field_1c->bv_2c, tmp->number);
                SbvSetBit(tls_de20, xs->number);
                SbvSetBit(tls_de20, tmp->number);
                changed = 1;
            }
        }
        LoptOptimizeSinkPad(loop, func);
    }
    SbvFree(bv);
    return changed;
}
