// inline.obj / fg.obj / fgopt.obj functions of 17.00.61030, reconstructed from the disassembly:
//   BuildArgMap          pair a call's actual arguments with the callee's formal parameters
//   FgCrossJumpRemove    merge two branch targets whose blocks are interchangeable
// Declarations are local: only what each function reads is declared, at the offsets the code shows.

#include <string.h>
#include <new>

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

struct tagSYMBOL;
struct tagGRAPHNODE;
struct tagGRAPH;
struct tagBLOCK;

class Tuple;

class TupleType {
public:
    unsigned bits;                                   // 0x0  base type in bits 12..16, size in 0..11
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    int IsCompatibleWith(TupleType other) const;
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

// A backend symbol: the offset-0 type is the one of the value, +0xc the symbol it belongs to,
// +0x10 the next of that chain, +0x18 the tuple that defines it.
struct tagSYM {
    TupleType type;                                  // 0x0
    int field_4;                                     // 0x4
    unsigned char kind;                              // 0x8
    unsigned char field_9;                           // 0x9
    unsigned char field_a;                           // 0xa
    unsigned char field_b;                           // 0xb
    tagSYM *base;                                    // 0xc
    tagSYM *next;                                    // 0x10
    int field_14;                                    // 0x14
    Tuple *definition;                               // 0x18
    int field_1c;                                    // 0x1c
    unsigned flags;                                  // 0x20
    int size;                                        // 0x24
    int offset;                                      // 0x28
    int field_2c;                                    // 0x2c
    unsigned char field_30;                          // 0x30
    unsigned char field_31;                          // 0x31
    char pad_32[2];                                  // 0x32
    void *field_34;                                  // 0x34
    int field_38;                                    // 0x38
    unsigned char field_3c;                          // 0x3c
};

class Tuple {
public:
    void *vtable;                                    // 0x0
    Tuple *next;                                     // 0x4
    int opcode;                                      // 0x8
    unsigned char kind;                              // 0xc
    unsigned char flags;                             // 0xd
    unsigned char field_e;                           // 0xe
    unsigned char condition;                         // 0xf
    TupleType type;                                  // 0x10
    int field_14;                                    // 0x14
    Tuple *prev;                                     // 0x18
    unsigned field_1c;                               // 0x1c
    unsigned short line;                             // 0x20
    unsigned short field_22;                          // 0x22
    tagSYM *sym;                                     // 0x24
    tagSYM *reg;                                     // 0x28
    union { void *indirectSym; Tuple *field_2c; };    // 0x2c
    Tuple *src;                                      // 0x30
    Tuple *dst;                                      // 0x34
    Tuple *field_38;                                 // 0x38
    int field_3c;                                    // 0x3c
    int field_40;                                    // 0x40
    int field_44;                                    // 0x44
    unsigned short field_48;                         // 0x48
    unsigned short field_4a;                         // 0x4a
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall FindPrevLabelOrInstrBB(Tuple *t);
    static int __fastcall HasBranchLabel(Tuple *t);
    static unsigned char __fastcall AreSameFinalLeaf(Tuple *a, Tuple *b);
    static void __fastcall RemoveBranch(Tuple *t);
    static void __fastcall Unlink(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall InvertCBranch(Tuple *t);
    static void __fastcall ReplaceBranchTarget(Tuple *t, Tuple *target, int a);
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall MoveBefore(Tuple *where, Tuple *t);
};

// The block marker's real class; its vtable carries the public name the original stores.
class BlockTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    BlockTuple() : Tuple(0x19) { opcode = 0x591; line = 0; }
};

// One entry of the argument map: a list link, the formal's definition, its symbol and a copy.
struct tagARGMAP {
    tagARGMAP *next;                                 // 0x0
    Tuple *field_4;                                  // 0x4
    tagSYM *field_8;                                 // 0x8
    Tuple *field_c;                                  // 0xc
};

struct tagFUNC {
    char field_0[4];                                 // 0x0
    tagSYMBOL *field_4;                              // 0x4
    tagGRAPH *graph;                                 // 0x8
    char field_c[0x10];                              // 0xc
    int field_1c;                                    // 0x1c
    char field_20[0xc4];                             // 0x20
    unsigned char field_e4;                          // 0xe4
};

struct tagBLOCK {
    tagBLOCK *next;                                  // 0x0
    tagBLOCK *prev;                                  // 0x4
    char field_8[0x10];                              // 0x8
    int field_18;                                    // 0x18
    union { Tuple *marker; Tuple *first; };           // 0x1c
    Tuple *last;                                     // 0x20
    char field_24[0x94];                             // 0x24
    int number;                                      // 0xb8
    unsigned char profiled;                          // 0xbc
    char field_bd;                                   // 0xbd
    short field_be;                                  // 0xbe
    short field_c0;                                  // 0xc0
};

struct tagGRAPH {
    tagBLOCK *first;                                 // 0x0
    tagBLOCK *last;                                  // 0x4
    char field_8[8];                                 // 0x8
    unsigned pool;                                   // 0x10
    unsigned nodeSize;                               // 0x14
    int field_18;                                    // 0x18
    tagBLOCK *freeNodes;                             // 0x1c
};

// The branch target a branch operand keeps, packed.
#pragma pack(push, 1)
struct BranchTarget68 {
    char pad_0[0x37];
    Tuple *target;
};
struct BranchInfo68 {
    char pad_0[0x24];
    BranchTarget68 *field_24;
};
#pragma pack(pop)

extern TupleType g_103e7370, g_103e736c, g_103e7368;
extern unsigned char g_10108d8f[];
extern unsigned char g_10109304[];
extern unsigned char g_1010935c[];

// The thread state starts 8 bytes into the thread block.
struct InlThreadState {
    char field_0[0x123ec];
    int field_123ec;                                 // 0x123f4 in the thread block
};
extern __declspec(thread) InlThreadState tls_8;

struct FgThread68 {
    char field_0[0x7cc];
    Tuple *freeTuples;                               // 0x7cc
    char pad_7d0[0xdc44 - 0x7d0];
    int field_dc44;                                  // 0xdc44
    char pad_dc48[4];
    int field_dc4c;                                  // 0xdc4c
    char pad_dc50[0xdd08 - 0xdc50];
    int field_dd08;                                  // 0xdd08
    char pad_dd0c[0xdd20 - 0xdd0c];
    int field_dd20;                                  // 0xdd20
    char pad_dd24[4];
    int field_dd28;                                  // 0xdd28
    char pad_dd2c[0x1073c - 0xdd2c];
    int pogoMode;                                    // 0x1073c
    char pad_10740[0x10748 - 0x10740];
    int field_10748;                                 // 0x10748
    char pad_1074c[0x1159c - 0x1074c];
    unsigned char field_1159c;                        // 0x1159c
};
extern __declspec(thread) FgThread68 tls_0;

char *__fastcall getmem(unsigned pool, unsigned size);
tagSYM *__fastcall SSGetBESym(tagSYMBOL *sym);
int __fastcall IsDPDebugCodegen();
int __fastcall KilledBetween(Tuple *a, Tuple *b, Tuple *c);
int __fastcall TreeKilledBetween(Tuple *a, Tuple *b, Tuple *c);
Tuple *__fastcall SduTreeRoot(Tuple *t);
void __fastcall SduHoistTuple(Tuple *t);
Tuple *__fastcall SduMoveExpr(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
int __fastcall PogoBiasedBranch(Tuple *t, int n);
tagGRAPHNODE *__fastcall GrAllocNode(tagGRAPH *graph);
int __fastcall EhFirstCatch(Tuple *t);
void __fastcall PogoFgSplitBlock(tagBLOCK *a, tagBLOCK *b, Tuple *t);

// Is the operand a register or variable (kind 1 or 2)? The mask is changed in place and returned by value: that keeps
// the original's `and eax, 6`, and a local for it would take a stack slot of its own.
static __forceinline int MaskKind(const Tuple *t, unsigned mask)
{
    unsigned char k = t->kind;
    __assume(t != 0);
    mask &= 1 << k;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int IsValue(const Tuple *t)
{
    return MaskKind(t, 6);
}

static __forceinline Tuple *DefinitionOf(const Tuple *t)
{
    tagSYM *sym = t->sym;
    __assume(sym != 0);
    return sym->definition;
}

static __forceinline Tuple *SourceOf(const Tuple *t)
{
    Tuple *src = t->src;
    __assume(t != 0);
    return src;
}

static __forceinline Tuple *NextOf(const Tuple *t)
{
    Tuple *n = t->next;
    __assume(t != 0);
    return n;
}

// The barrier makes the compiler read the fields again, as the original does.
static __forceinline Tuple *ReadDefinition(const Tuple *t)
{
    _ReadWriteBarrier();
    return t->sym->definition;
}

static __forceinline Tuple *ReadSource(const Tuple *t)
{
    _ReadWriteBarrier();
    return t->src;
}

static __forceinline unsigned short IntrinsicOf(const Tuple *t)
{
    unsigned short id = t->field_48;
    __assume(t != 0);
    return id;
}

// Is `t` a value with a single definition?
static __forceinline int HasDefinition(const Tuple *t)
{
    return IsValue(t) && DefinitionOf(t);
}

// The assertion between the read and its use keeps the kind in a register.
static __forceinline unsigned char KindOf(const Tuple *t)
{
    unsigned char k = t->kind;
    __assume(t != 0);
    return k;
}

static __forceinline int InlineOptionSet()
{
    InlThreadState *state = &tls_8;
    __assume(state != 0);
    return state->field_123ec;
}

static __forceinline int KilledAsTree(Tuple *definition, Tuple *end)
{
    return TreeKilledBetween(definition, definition, end);
}

// @ 0x100b9e10 forced 0,2,3,54,55,66,67,69,70,71,73,74,75,4,5,6,8,11,15,16,17,20,21,22,24,25,26,27,28,29,30,31,32,53,56,57,58,59,60,61,62,72,33,48,50,51,52,63,64,65,7,76,23~,18,19~,34,35,49,68,1/9,10,12,13,14,36,37,38,39,40,41,42,43,44,45,46,47; slot _func$1 -20; slot _arg$2 -16; slot _param$1 -12; slot _root$1 -24; slot _last$1 -8; reg _def$1#1 ebx; reg _root$1#1 eax; reg _n$1 edi; reg _kept$1 ecx; prio _head$1 104; reg _head$1#1 edx; reg s1647#1 edx; reg _k$1#7 dl; reg t1370#1 ecx; reg t1369#1 ecx; reg t1401 edx; reg _sym$1#1 ecx; reg _sym$1#6 eax; reg _sym$1#7 ecx; reg _sym$1#8 eax
tagARGMAP *__fastcall BuildArgMap(tagFUNC *func, Tuple *callee, Tuple *call)
{
    tagARGMAP *head;
    tagARGMAP *last;
    Tuple *arg;

    if (func->field_4) {
        tagARGMAP *map = (tagARGMAP *)getmem(8, sizeof(tagARGMAP));
        map->field_4 = DefinitionOf(call->src->next);
        map->field_c = Tuple::Copy(map->field_4->src, MEMPOOL_ZERO);
        map->field_c->prev = 0;
        map->field_8 = SSGetBESym(func->field_4);
        map->field_8->field_34 = map;
        map->field_8->base->field_1c = (int)func;
        arg = call->src->next;
        last = head = map;
    } else {
        head = 0;
        last = 0;
        arg = call->src;
    }

    arg = arg->next;
    for (Tuple *param = callee->field_2c; arg; param = param->next, arg = arg->next) {
        if (!HasDefinition(arg))
            break;
        Tuple *source = DefinitionOf(arg);
        if (source->opcode != 0x50d && source->opcode != 0x524)
            break;

        tagARGMAP *map = (tagARGMAP *)getmem(8, sizeof(tagARGMAP));
        map->field_4 = DefinitionOf(arg);
        map->field_8 = param->sym;
        map->field_8->base->field_34 = map;
        map->field_8->base->field_1c = (int)func;

        int ok;
        if ((InlineOptionSet() && KindOf(SourceOf(DefinitionOf(arg))) == 4
             && (SourceOf(DefinitionOf(arg))->sym->flags & 0x40))
            || (IsDPDebugCodegen() && (!IsValue(SourceOf(map->field_4)) || HasDefinition(ReadSource(map->field_4))))
            || !arg->type.IsCompatibleWith(param->type)) {
            ok = 0;
        } else {
            tagSYM *formal = map->field_8;
            ok = 1;
            for (tagSYM *part = formal->base; part; part = part->next) {
                if (part != formal
                    && (part->offset >= formal->size + formal->offset || formal->offset >= part->size + part->offset))
                    continue;
                if ((part->type.BaseType() != 5 && formal->type.BaseType() == 5)
                    || (part->type.BaseType() == 5 && formal->type.BaseType() != 5) || part->size > formal->size) {
                    ok = 0;
                    break;
                }
            }
        }
        if (map->field_8->field_31 & 1)
            ok = 0;
        if (ok && !(map->field_8->field_9 & 2)) {
            Tuple *def = map->field_4;
            Tuple *value = def->src;
            map->field_c = value;
            if (HasDefinition(value)) {
                Tuple *source = DefinitionOf(value);
                if (source->opcode == 0x553 && IntrinsicOf(source) == 0xde) {
                    Tuple *root;                     // FindUse needs a place for its result, too: one slot in the original
                    Tuple *use = call;
                    do {
                        use = Tuple::FindUse(use, &root);
                    } while (use->kind != 0xe);
                    Tuple *result = use->dst;
                    if (result) {
                        if (HasDefinition(result)) {
                            root = SduTreeRoot(use);
                            SduHoistTuple(use);
                            if (root->kind == 0x11) {
                                if (root->src->next) {
                                    Tuple *other = NextOf(root->src);
                                    if (HasDefinition(other))
                                        SduMoveExpr(DefinitionOf(other));
                                }
                            } else {
                                SduMoveExpr(root);
                            }
                        }
                        result->sym->field_b |= 4;
                    }
                }
                Tuple *kept = map->field_c;
                if ((ReadDefinition(kept)->opcode == 0x553 && IntrinsicOf(ReadDefinition(kept)) == 0x21b)
                    || (func->field_e4 & 0x40)
                    || KilledAsTree(ReadDefinition(kept), call))
                    map->field_c = 0;
            } else if (value->kind == 2) {
                if ((value->field_1c & 0x100) || KilledBetween(value, def, call))
                    map->field_c = 0;
            } else if (value->kind == 6) {
                if ((func->field_e4 & 0x40) || (value->field_1c & 0x100) || KilledBetween(value, def, call)) {
                    map->field_c = 0;
                } else {
                    Tuple *address = map->field_c->src;
                    if (HasDefinition(address)) {
                        if (KilledAsTree(DefinitionOf(address), call))
                            map->field_c = 0;
                    } else if (address->kind == 2) {
                        if ((address->field_1c & 0x100) || KilledBetween(address, map->field_4, call))
                            map->field_c = 0;
                    }
                }
            }
            if (map->field_c) {
                map->field_c = Tuple::Copy(map->field_c, MEMPOOL_ZERO);
                map->field_c->prev = 0;
            }
        }
        tagARGMAP *before = last;
        last = map;
        if (before)
            before->next = map;
        else
            head = map;
    }
    return head;
}

static __forceinline bool SameReg(const Tuple *a, const Tuple *b)
{
    __assume(b != 0);
    return a->reg == b->reg;
}

// One of the three vector types, or a vector class of at most 16 bytes.
static __forceinline bool IsVectorType(const TupleType &type, unsigned base)
{
    return TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c)
        || TupleType::EquivType(type, g_103e7368)
        || (base == 0xc && type.Size() <= 0x10)
        || (base == 0xd && type.Size() <= 0x10)
        || (base == 0xe && type.Size() <= 0x10);
}

// @ 0x100b58e0 open 92% regalloc: the original keeps _otherDefs$1 and _use$1 in memory: `spill` with `prio first` for both, `reg _flags$1 ecx` and the padding take most differences away (about 20 are left after a search); left: `independent` is tested in ecx where we compare memory, and ecx is copied to edx after Unlink(other): `build: ltcg` with the body of Unlink in the file gives that copy when these lines are forced, but does not raise the figure
Tuple *__fastcall FgCrossJumpRemove(Tuple *t)
{
    int independent = 1;
    Tuple *instr = Tuple::FindPrevLabelOrInstrBB(t);
    if (!Tuple::HasBranchLabel(t))
        return 0;
    Tuple *target = ((BranchInfo68 *)t->src)->field_24->target;
    Tuple *other = Tuple::FindPrevLabelOrInstrBB(target);
    if (!instr || !other)
        return 0;
    if (instr->kind != 0xc || other->kind != 0xc)
        return 0;
    if (!instr->dst || !instr->src || !other->dst || !other->src)
        return 0;
    if (instr->dst->kind == 0xb || other->dst->kind == 0xb)
        return 0;
    if (instr->opcode == 0x51b || other->opcode == 0x51b)
        return 0;
    if (!Tuple::AreSameFinalLeaf(instr->dst, other->dst))
        return 0;
    unsigned base = instr->type.BaseType();
    if (base == 5)
        return 0;
    unsigned otherBase = other->type.BaseType();
    if (otherBase == 5)
        return 0;
    if (IsVectorType(instr->type, base))
        return 0;
    if (IsVectorType(other->type, otherBase))
        return 0;

    Tuple *dst = instr->dst;
    if (instr->dst->kind == 6 || KindOf(instr->src) == 6) {
        independent = 0;
        if (KindOf(other->dst) == 6 || KindOf(other->src) == 6)
            return 0;
    }

    Tuple *label = Tuple::FindPrevLabelOrInstrBB(other);
    if (!label || label->kind != 0x1a)
        return 0;
    if (t != Tuple::FindPrevLabelOrInstrBB(label))
        return 0;
    Tuple *branch = Tuple::FindPrevLabelOrInstrBB(instr);
    if (!branch || branch->kind != 0x11 || !branch->field_3c)
        return 0;
    if (!Tuple::HasBranchLabel(branch))
        return 0;
    if (((BranchInfo68 *)branch->src)->field_24->target != label)
        return 0;
    if (tls_0.pogoMode == 2 && tls_0.field_dd08) {
        if (PogoBiasedBranch(branch, 0x3c))
            return 0;
    }
    Tuple *src = branch->src;

    if (independent) {
        for (Tuple *use = src; use; use = use->next)
            for (Tuple *def = dst; def; def = def->next)
                if (ItfPartialInterf(use, def))
                    independent = 0;
    }
    if (!independent) {
        if (src) {
            Tuple *otherDefs = other->dst;
            for (; src; src = src->next)
                for (Tuple *otherDef = otherDefs; otherDef; otherDef = otherDef->next)
                    if (ItfPartialInterf(src, otherDef))
                        return 0;
        }
    }
    if (independent) {
        if (dst) {
            Tuple *otherUses = other->src;
            for (; dst; dst = dst->next)
                for (Tuple *otherUse = otherUses; otherUse; otherUse = otherUse->next)
                    if (ItfPartialInterf(dst, otherUse))
                        return 0;
        }
        Tuple::RemoveBranch(t);
        Tuple::Unlink(instr);
        Tuple::InsertBefore(branch, instr);
        Tuple::InvertCBranch(branch);
    } else {
        // `r = r op r` with a flags result that nobody defined does not read its operand.
        Tuple *flags;
        if (!(instr->opcode == 0x2b5 && dst->kind == 1 && instr->src->kind == 1
              && KindOf(NextOf(instr->src)) == 1 && SameReg(dst, instr->src)
              && SameReg(instr->src, NextOf(instr->src)))
            || ((flags = dst->next)->kind == 1 && flags->reg && flags->sym->kind == 3
                && flags->sym->definition)) {
            for (Tuple *def2 = other->dst; def2; def2 = def2->next)
                for (Tuple *use2 = instr->src; use2; use2 = use2->next)
                    if (ItfPartialInterf(def2, use2))
                        return 0;
        }
        for (Tuple *p = label->src; p; p = p->next)
            if (p != branch)
                return 0;
        Tuple::RemoveBranch(t);
        Tuple::Unlink(other);
        Tuple::InsertBefore(branch, other);
        Tuple::Unlink(instr);
        Tuple::InsertAfter(branch, instr);
    }
    Tuple::ReplaceBranchTarget(branch, target, 0);
    return target;
}
