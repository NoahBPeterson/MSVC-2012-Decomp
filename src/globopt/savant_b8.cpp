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

enum tagMEMPOOL { MEMPOOL_ZERO = 0, MEMPOOL_9 = 9 };

struct tagFUNC;
struct tagBLOCK;
struct tagLOOP;
struct tagGOPTLIST;
struct tagSYMList;
struct tagHASHENTRY;
class Tuple;

class TupleType {
public:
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

struct tagHASHENTRY {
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
    union { void *value; tagHASHENTRY *ivDef; };          // 0x1c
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

struct tagSBVNEXTPOS { int field_0[3]; };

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

// IsSymRef for the second test of the same leaf. The original computes the mask again there; `& 31`, which the shift does
// anyway, keeps c2 from sharing it with the first test.
static __forceinline int IsSymRefAgain(Tuple *t)
{
    int isRef = (1 << (t->kind & 31)) & 6;
    if (!isRef)
        return 0;
    return isRef;
}
// @ 0x100601e0 open 93% regalloc: the block structure is the original's (106 blocks), but value, the zero and the leaves get other registers, and the walk back from use to t is rotated (the original tests at the top). Forced counts keep that loop unrotated, but then c2 takes the blocks of the two small switches for cold and the layout cannot bring them back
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
        if (IsSymRefAgain(symLeaf) && symLeaf->sym->definition)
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
        for (Tuple *def = use->prev; def != t; def = def->prev) {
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
        if (IsSymRefAgain(leaf) && leaf->sym->definition)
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
        if (IsSymRefAgain(dst) && dst->sym->definition)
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

// The optimiser's thread state: its fields are addressed from the start of the thread block.
#define THREAD_BV(offset) (*(tagBV **)&tls_0[offset])

static __forceinline tagBV *ThreadBv(int offset)
{
    tagBV *set = THREAD_BV(offset);
    __assume(offset != 0);
    _ReadWriteBarrier();
    return set;
}

// Part of that state is an object of its own at +8.
struct WvmState {
    char pad_0[0x123ec];
    int wvm;                       // 0x123ec
};
extern __declspec(thread) WvmState tls_8;

static __forceinline int IsWvm(WvmState *state)
{
    __assume(state != 0);
    _ReadWriteBarrier();
    return state->wvm;
}

extern TupleType g_103e7908;

tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall SbvFree(tagBV *);
unsigned long __fastcall SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
void __fastcall SbvClrBit(tagBV *, unsigned long);
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
unsigned char __fastcall LoptIsRegionConstant(Tuple *);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *, void *);
void __fastcall GoptListFree(tagGOPTLIST **);
unsigned char __fastcall GoptInstrDominates(Tuple *, Tuple *);
void __fastcall ItfWithOperandInRange(Tuple *, Tuple *, Tuple *, unsigned char *, unsigned char *);
void __fastcall LoptOptimizeSinkPad(tagLOOP *, tagFUNC *);
tagSYM *__fastcall SymMakeTmpVar(TupleType);
unsigned long __fastcall MapOpcode(unsigned long);
void __fastcall LoptAddToScalarReplaceHash(tagSYM *, tagHASHENTRY *);

static __forceinline bool isPowerOfTwo(unsigned nonzero)
{
    return !(nonzero & (nonzero - 1));
}

static __forceinline bool IsMultiByte(TupleType type)
{
    return type.BaseType() == 6 || type.BaseType() == 7;
}

// A multi-byte type that a register can hold.
static __forceinline bool IsRegisterSized(TupleType type)
{
    unsigned base = type.BaseType();
    return (base == 6 || base == 7) && type.size() != 0 && type.size() <= 8
        && isPowerOfTwo(type.bits & 0xfff) && !IsWvm(&tls_8);
}

// An assignment of `leaf` to itself, in no list: it stands for the symbol while its accesses are looked at.
static __forceinline Tuple *MakeStandIn(TupleType type, Tuple *leaf)
{
    if (IsMultiByte(type) && !IsRegisterSized(type))
        return Tuple::MakeMbUnary(0x525, type, leaf, leaf,
                                  Tuple::MakeIntConst(g_103e7908, (int)(type.bits & 0xfff)), 0, 0);
    return Tuple::MakeUnary(0x510, type, leaf, leaf, 0, 0);
}

// Drop a symbol from the candidates: its mark, its bit, and both of its lists.
static __forceinline void LoptKillSym(tagBV *bv, tagSYM *sym)
{
    sym->flags_3a &= ~0x20;
    SbvClrBit(bv, sym->number);
    GoptListFree(&sym->uses);
    GoptListFree(&sym->defs);
}

// The same for a symbol that is read or written directly, and for every symbol its 0x3c list holds.
static __forceinline void LoptKillAliases(tagBV *bv, Tuple *leaf)
{
    tagSYM *sym = leaf->sym;
    if (sym->flags_3a & 0x20) {
        if (!(leaf->field_1c_byte & 0x80)) {
            sym->flags_3a &= ~0x20;
            SbvClrBit(bv, sym->number);
            for (tagSYMList *node = sym->field_3c; node; node = node->next) {
                tagSYM *s = node->sym;
                if (s->flags_3a & 0x20)
                    LoptKillSym(bv, s);
            }
        }
    }
}

// @ 0x1015a0d0 forced 0,3,4,5,6,8,9,7,12,10,11,13,14,15,16,17,18,19,2,1,20,58,59,60,21,22,23,24,26~,31,32,33,34,45,39,40,27,28,25,29,41,42,30,48,49,56,38,50,51,52,67,68,69,46,47,61,62,63,65,66,57,35,36,37,53,54,76,77,81,82,98,99,100,171,172,155,102,103,104,105,106,83,84,87,88,89,90,91,92,93,94,95,112,113,78,79,55,80,85,86,109,111,97,64,110,141,96,114,116,143,144,145,146,147,148,117,119,120,123,124,125,126,127,128,130,131,132,133,135,136,137,138,139,140,149,150,129,121,122,167,168,160,108,142,115,118,134/169,170,43,44,70,71,72,73,74,75,161,162,163,151,152,153,154,101,164,165,166,156,157,158,159,107; lines docs/forced/1015a0d0.txt
unsigned char __fastcall LoptScalarReplace(tagLOOP *loop, tagFUNC *func)
{
    unsigned char changed = 0;
    unsigned char noDefs = 0;
    unsigned char keepDefs;
    if (!loop->field_10 || !loop->field_1c)
        return 0;

    Tuple *first = loop->field_14->marker;
    Tuple *last = loop->field_18->last;
    tagBV *bv = BvAllocPbv(MEMPOOL_9);
    bv->field_4b = 9;

    // Mark every symbol an enregisterable region constant feeds.
    for (Tuple *t = first; t != last->next; t = t->next) {
        if (!(t->flags & 1))
            continue;
        Tuple *leaf;
        if ((t->opcode == 0x510 && (leaf = t->dst)->kind == 6)
            || (t->opcode == 0x512 && (leaf = t->src)->kind == 6)) {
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
    }

    if (bv->field_0) {
        tagSBVNEXTPOS pos;
        unsigned long key;
        for (key = SbvNextEx(bv, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos))
            SymKeyToSym(key)->flags_3a |= 0x20;

        // Collect the uses and definitions of the marked symbols, or drop them.
        for (Tuple *t = first; t != last->next; t = t->next) {
            if (KindOf(t) == 0x19 || !(t->flags & 1))
                continue;
            Tuple *leaf;
            for (leaf = t->src; leaf; leaf = leaf->next) {
                switch (leaf->kind) {
                case 1:
                case 2:
                    LoptKillAliases(bv, leaf);
                    break;
                case 6: {
                    tagSYM *s = leaf->sym;
                    if (s->flags_3a & 0x20) {
                        if (t->opcode == 0x512 && !Tuple::QuerySideEffectHelper(t, 1)) {
                            s->uses = GoptListPush(s->uses, t);
                            s->uses->field_c = leaf;
                        } else {
                            LoptKillSym(bv, s);
                        }
                    }
                    break;
                }
                }
            }
            for (leaf = t->dst; leaf; leaf = leaf->next) {
                switch (leaf->kind) {
                case 1:
                case 2:
                    LoptKillAliases(bv, leaf);
                    break;
                case 6: {
                    tagSYM *s = leaf->sym;
                    if (s->flags_3a & 0x20) {
                        if (t->opcode == 0x510 && !Tuple::QuerySideEffectHelper(t, 1)) {
                            s->defs = GoptListPush(s->defs, t);
                            s->defs->field_8 = leaf;
                        } else {
                            LoptKillSym(bv, s);
                        }
                    }
                    break;
                }
                }
            }
        }

        if (bv->field_0) {
            // Act on every symbol that still has a mark.
            for (key = SbvNextEx(bv, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos)) {
                tagSYM *sym = SymKeyToSym(key);
                tagHASHENTRY *ivd = sym->ivDef;
                sym->flags_3a &= ~0x20;
                if (!ivd || ivd->opcode != 0x4fe)
                    continue;

                tagGOPTLIST *node;
                tagGOPTLIST **uses = &sym->uses;
                unsigned char dominates = 0;
                Tuple *made = 0;
                for (node = *uses; node; node = node->next) {
                    Tuple *t = node->item;
                    Tuple *leaf = node->field_c;
                    if (!made)
                        made = MakeStandIn(t->type, leaf);
                    Tuple::ChangeToAddress(leaf);
                    if (!dominates)
                        dominates = GoptInstrDominates(t, last);
                }
                tagGOPTLIST **defs = &sym->defs;
                for (node = *defs; node; node = node->next) {
                    Tuple *t = node->item;
                    Tuple *leaf = node->field_8;
                    if (!made)
                        made = MakeStandIn(t->type, leaf);
                    Tuple::ChangeToAddress(leaf);
                    if (!dominates)
                        dominates = GoptInstrDominates(t, last);
                }

                if (dominates) {
                    unsigned char foundDst, foundSrc;
                    ItfWithOperandInRange(first, last, made->dst, &foundDst, &foundSrc);
                    if (foundDst) {
                        dominates = 0;
                    } else {
                        dominates = 1;
                        keepDefs = foundSrc;
                    }
                }
                Tuple::Free(made);
                for (node = *uses; node; node = node->next)
                    Tuple::ChangeToExtract(node->field_c);
                for (node = *defs; node; node = node->next)
                    Tuple::ChangeToExtract(node->field_8);
                if (!dominates) {
                    GoptListFree(uses);
                    GoptListFree(defs);
                    continue;
                }

                // The symbol survives: a temporary takes its place in the loop.
                if (!*defs)
                    noDefs = 1;
                tagSYM *tmp = SymMakeTmpVar(ivd->type);
                tmp->flags_3a |= 0x80;
                SbvSetBit(THREAD_BV(0xdd98), tmp->number);
                SbvSetBit(THREAD_BV(0xde14), tmp->number);
                tmp->field_b |= 4;

                Tuple *load = 0;
                for (node = *uses; node; node = node->next) {
                    changed = 1;
                    Tuple *t = node->item;
                    Tuple *leaf = node->field_c;
                    if (!load)
                        load = Tuple::Copy(leaf, MEMPOOL_ZERO);
                    Tuple::ReplaceSrc(t, leaf, Tuple::MakeSym(0x4fc, leaf->type, tmp));
                    t->opcode = MapOpcode(0x510);
                    HshEnterAssign(t, 1);
                }
                GoptListFree(uses);
                if (!*defs) {
                    tmp->flags_3a |= 2;
                    SbvSetBit(THREAD_BV(0xdd94), tmp->number);
                }

                Tuple *store = 0;
                Tuple *source = 0;
                for (node = *defs; node; node = node->next) {
                    changed = 1;
                    Tuple *t = node->item;
                    Tuple *leaf = node->field_8;
                    if (!keepDefs && !store)
                        store = Tuple::Copy(leaf, MEMPOOL_ZERO);
                    tagSYM *symbol = t->field_2c;
                    if (SbvTestBit(ThreadBv(0xde2c), symbol->number) && !source) {
                        Tuple *x = t->src;
                        if (KindMask(x, 6) && x->sym->ivDef)
                            source = Tuple::Copy(x, MEMPOOL_ZERO);
                    }
                    TupleType type = leaf->type;
                    Tuple *s = Tuple::MakeSym(0x4fc, type, tmp);
                    if (keepDefs)
                        HshEnterAssign(Tuple::MakeUnary(0x510, type, leaf, s, Tuple::InsertAfter, t), 1);
                    Tuple::ReplaceDst(t, leaf, s);
                    HshEnterAssign(t, 1);
                }
                GoptListFree(defs);

                if (load) {
                    // Load it in front of the loop.
                    *(Tuple **)&tls_0[0xde54] = loop->field_10->last;
                    Tuple *where = *(Tuple **)&tls_0[0xde54];
                    TupleType type = load->type;
                    Tuple *u = Tuple::MakeHshUnary(0x512, type, load, Tuple::InsertBefore, where);
                    u->line = 0;
                    LoptAddToScalarReplaceHash(tmp, u->dst->sym->ivDef);
                    Tuple *s = Tuple::MakeSym(0x4fc, type, tmp);
                    HshEnterAssign(Tuple::MakeUnary(0x510, type, s, u->dst, Tuple::InsertBefore, where), 1);
                    tagBV *set = loop->field_10->bv_30;
                    changed = 1;
                    SbvSetBit(set, tmp->number);
                    if (noDefs)
                        SbvSetBit(loop->field_10->bv_54, tmp->number);
                    SbvSetBit(THREAD_BV(0xde18), tmp->number);
                }
                if (store) {
                    // Store it behind the loop.
                    Tuple *where = loop->field_1c->last;
                    TupleType type = store->type;
                    Tuple *s = Tuple::MakeSym(0x4fc, type, tmp);
                    Tuple *u = Tuple::MakeUnary(0x510, type, store, s, Tuple::InsertBefore, where);
                    u->line = 0;
                    HshEnterAssign(u, 1);
                    tagSYM *address = store->src->sym;
                    tagBV *set = loop->field_1c->bv_2c;
                    changed = 1;
                    SbvSetBit(set, address->number);
                    SbvSetBit(loop->field_1c->bv_2c, tmp->number);
                    SbvSetBit(THREAD_BV(0xde20), address->number);
                    SbvSetBit(THREAD_BV(0xde20), tmp->number);
                }
            }
            LoptOptimizeSinkPad(loop, func);
        }
    }
    SbvFree(bv);
    return changed;
}
