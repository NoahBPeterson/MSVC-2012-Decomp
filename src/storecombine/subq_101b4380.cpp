// build: ltcg /GS
// Broadcast an SSA value to the type requested by the store chain.
#include <string.h>

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &t) : bits(t.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *parent;
    char field_10[16];
    unsigned long number;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    unsigned ssa;
    Tuple *ud_link;
    int field_1c;
    unsigned short line;
    char field_22[6];
    union {
        struct { tagSYM *reg; int field_2c; };
        __int64 value;
    };
    Tuple *src;
    Tuple *dst;

    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *InsertSrc1(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    void set_ssa_DefNo(unsigned);
};

struct Chaintbl {
    char field_0[0xa8];
    TupleType vectorType;
    int width;
    int elementSize;
};

struct Use {
    Tuple **operand;
    Tuple *instruction;
};
struct UseList {
    unsigned count;
    int field_4;
    Use *uses;
};
union tagYMMVALTYPE {
    unsigned char bytes[32];
};
struct FunctionInfo {
    char field_0[0x363];
    unsigned char field_363;
};

struct RegBank {
    char field_0[0x384c];
    tagSYM *firstXmm;
};

struct FunctionState {
    char field_0[0x848];
    FunctionInfo *function;                 // 0x848
};
struct ThreadState {
    char field_0[8];
    FunctionState state;                    // 0x008
    char field_854[0x113f4 - 0x854];
    RegBank *registers;                     // 0x113f4
    char field_113f8[0x114cc - 0x113f8];
    UseList *definitions;                   // 0x114cc
};
__declspec(thread) ThreadState tls_0;
extern TupleType g_103fa2e4, g_103fa2f0;
extern const unsigned long RegAttrib[];

Tuple *PpSsaFindDef(Tuple *, Tuple **);
int PpSsaIsBroadcast(Tuple *, int);
int MscIsTupCopy(Tuple *, int);
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);
Tuple *MscMakeVectorConstTuple(TupleType, unsigned char *);
void PpSsaTupRemoveSrc(Tuple *, Tuple *);

unsigned long MapOpcode(unsigned long);
tagSYM *RegGetSubReg(tagSYM *, int, int);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *, int);
Tuple *PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
int PpSsaIsMemLeaf(Tuple *, long *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
unsigned SsaAddForwardEdge();

// The real body (0x1008f5b0): the link knows that it leaves ecx alone.
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned number) { ssa = (ssa & 3) | (number << 2); }

// Accessors with an assume: each use reads again, as the original does.
static __forceinline UseList *DefinitionsOf(ThreadState &state) { __assume(&state != 0); return state.definitions; }
static __forceinline Use *UsesOf(UseList &list) { __assume(&list != 0); return list.uses; }
static __forceinline RegBank *RegistersOf(ThreadState &state) { __assume(&state != 0); return state.registers; }
static __forceinline FunctionInfo *FunctionOf(FunctionState *state) { __assume(state != 0); return state->function; }
static __forceinline unsigned char Read_field_363(FunctionInfo *f) { __assume(f != 0); return f->field_363; }
static __forceinline unsigned LineOf(Tuple *t) { unsigned line = t->line; __assume(line <= 0xffff); return line; }
static __forceinline Tuple *Same(Tuple *t) { __assume(t != 0); return t; }
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
static __forceinline int IsKind(unsigned char kind, int wanted) { return kind == wanted; }
static __forceinline tagSYM *RegOf(Tuple *t) { __assume(t != 0); return t->reg; }
static __forceinline Tuple *LinkOf(Tuple *t) { __assume(t != 0); return t->ud_link; }
static __forceinline int In(unsigned kind, int kinds)
{
    int mask = 1 << kind & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Rebuilding uses can move a new use into the current slot. Advance only if
// the old one is still there. Never redirect the new broadcast's own input.
static __forceinline void redirectUses(Tuple *oldDef, Tuple *newDef)
{
    unsigned id = oldDef->ssa >> 2;
    for (unsigned i = 0; i < DefinitionsOf(tls_0)[id].count; ) {
        Tuple **operand = UsesOf(DefinitionsOf(tls_0)[id])[i].operand;
        Tuple *user = UsesOf(DefinitionsOf(tls_0)[id])[i].instruction;
        SsaRemoveAllUses(user);
        (*operand)->ud_link = newDef;
        SsaAddAllUses(user);
        if (UsesOf(DefinitionsOf(tls_0)[id])[i].operand == operand)
            ++i;
    }
}
static __forceinline void redirectUsesExcept(Tuple *oldDef, Tuple *newDef, Tuple *except)
{
    unsigned id = oldDef->ssa >> 2;
    for (unsigned i = 0; i < DefinitionsOf(tls_0)[id].count; ) {
        Tuple **operand = UsesOf(DefinitionsOf(tls_0)[id])[i].operand;
        Tuple *user = UsesOf(DefinitionsOf(tls_0)[id])[i].instruction;
        if (user != except) {
            SsaRemoveAllUses(user);
            (*operand)->ud_link = newDef;
            SsaAddAllUses(user);
        }
        if (UsesOf(DefinitionsOf(tls_0)[id])[i].operand == operand)
            ++i;
    }
}

static __forceinline const TupleType &TypeOf(Tuple *t) { __assume(t != 0); return t->type; }
static __forceinline unsigned short SizeOf(const TupleType &type) { __assume(&type != 0); return (unsigned short)type.bits & 0xfff; }

static __forceinline bool isRegister(Tuple *leaf, unsigned char kind)
{
    return IsKind(kind, 1) && RegOf(leaf) && RegOf(leaf)->kind == 1;
}

static __forceinline int hasDefinition(Tuple *leaf, unsigned char kind)
{
    if (!In(kind, 6) && !In(kind, 0x60))
        return 0;
    if (isRegister(leaf, kind) && (RegAttrib[RegOf(leaf)->number] & 4))
        return 0;
    if (!LinkOf(leaf))
        return 0;
    return 1;
}

static __forceinline void resizeRegister(Tuple *leaf, TupleType type, const int &width)
{
    Tuple::ChangeLeafType(leaf, type);
    leaf->reg = RegGetSubReg(leaf->reg->parent, width * 8, 0);
}

static __forceinline Tuple *broadcastRegister(tagSYM *reg, TupleType type, Tuple *source)
{
    Tuple *leaf = Tuple::MakePhysReg(reg->number, type);
    leaf->set_ssa_DefNo(0);
    leaf->ssa &= ~3u;
    leaf->ud_link = source;
    return leaf;
}

// Whether the value repeats its first element up to the width.
static __forceinline bool isRepeated(const tagYMMVALTYPE &value, int stride, int width)
{
    int i = stride;
    for (; i < width; i += stride)
        if (memcmp(value.bytes + i, value.bytes, stride))
            break;
    return i == width;
}

// @ 0x101b4380 open 95% frame: with a guessed profile (counts, prio and reg lines) and the padding most blocks are the original's; left are the stack slots (the original keeps `result` and `source` in one, ours are two; c2force refuses cjoin and slot under /GS), an extra copy of chain.elementSize in the memcpy loop, the index of the tls block kept in a register in the shuffle test, and a second read of the use list in the last loop. Joining the two variables in the source makes the rest differ more; tried without gain: the sizes through a reference or accessor, xmm index as a helper, the original in a third local
Tuple *PpSsaBroadcast(Tuple *t, Chaintbl &chain)
{
    TupleType type = chain.vectorType;
    TupleType vector = type;
    Tuple *result;
    Tuple *def = PpSsaFindDef(t, &result);
    if (PpSsaIsBroadcast(def, chain.width))
        return result;

    Tuple *src = def->src;
    tagYMMVALTYPE value;
    if (MscIsTupCopy(def, 0)) {
        int size = MscIsFloatOrVectorConstant(src, &value);
        if (size) {
            int width = chain.width;
            if (size < width || !isRepeated(value, chain.elementSize, width)) {
                int stride = chain.elementSize;
                for (int i = stride; i < width; i += stride)
                    memcpy(value.bytes + i, value.bytes, stride);
                Tuple *constant = MscMakeVectorConstTuple(type, value.bytes);
                PpSsaTupRemoveSrc(def, src);
                Tuple::InsertSrc1(def, constant);
            }
            def->opcode = MapOpcode(0x13d);
            def->type = type;
            Tuple::ChangeLeafType(def->src, type);
            resizeRegister(result, type, chain.width);
            return result;
        }
    }

    Tuple *source;
    if (def->opcode == 0x52a) {
        source = def->src->ud_link;
        def = source->ud_link;
        redirectUses(result, source);
    } else {
        source = Same(result);
    }

    Tuple *broadcast;
    if (chain.width != 16) {
        if (def->opcode == 0x329) {
            def->opcode = MapOpcode(0x2eb);
            def->type = type;
            resizeRegister(source, type, chain.width);
            return source;
        }

        // A zero shuffle of two uses of one load can broadcast from memory.
        if (def->opcode == 0x3d6) {
            Tuple *a = def->src;
            Tuple *b = a->next;
            Tuple *selector = b->next;
            unsigned char ak = KindOf(a);
            if (isRegister(a, KindOf(a))) {
                unsigned char bk = KindOf(b);
                if (isRegister(b, KindOf(b))) {
                    tagSYM *dst = MscGetCorrespondingXMMRegister(def->dst->reg, 0);
                    tagSYM *input = MscGetCorrespondingXMMRegister(a->reg, 0);
                    unsigned inputIndex = input->parent->number - RegistersOf(tls_0)->firstXmm->number;
                    unsigned dstIndex = dst->parent->number - RegistersOf(tls_0)->firstXmm->number;
                    if (dstIndex == inputIndex) {
                        if (hasDefinition(a, ak) && hasDefinition(b, bk) && LinkOf(a) == LinkOf(b) &&
                            selector->kind == 7 && selector->value == 0) {
                            Tuple *load = LinkOf(a)->ud_link;
                            if (MscIsTupCopy(load, 0) && PpSsaIsMemLeaf(load->src, 0) &&
                                !PpSsaDefInRange(load->next, def, load->src)) {
                                def->opcode = MapOpcode(0x2ec);
                                def->type = type;
                                resizeRegister(source, type, chain.width);
                                PpSsaTupRemoveSrc(def, selector);
                                PpSsaTupRemoveSrc(def, b);
                                PpSsaTupRemoveSrc(def, a);
                                Tuple::InsertSrc1(def, Tuple::UseLeaf(load->src));
                                return source;
                            }
                        }
                    }
                }
            }
        }
        Tuple *reg = broadcastRegister(t->reg->parent, type, source);
        broadcast = Tuple::MakeBinary(0x315, type, reg, reg, reg, Tuple::InsertAfter, def);
        Tuple::AppendSrc(broadcast, Tuple::MakeIntConst(g_103fa2f0, 1));
        Tuple::ChangeLeafType(broadcast->src->next, def->type);
        Tuple *first = broadcast->src;
        first->next->reg = RegGetSubReg(first->next->reg->parent, chain.elementSize * 8, 0);
    } else {
        if (Read_field_363(FunctionOf(&tls_0.state)) && MscIsTupCopy(def, 0) && def->src->kind != 1 &&
            SizeOf(TypeOf(def->src)) == 8) {
            def->opcode = MapOpcode(0x13f);
            def->type = type;
            Tuple::ChangeLeafType(source, type);
            return source;
        }
        tagSYM *xmm = MscGetCorrespondingXMMRegister(t->reg, 0);
        Tuple *reg = broadcastRegister(xmm, type, source);
        if (TupleType::EquivType(vector, g_103fa2e4) ||
            (((type.bits >> 12) & 0x1f) == 12 && SizeOf(type) <= 16)) {
            broadcast = Tuple::MakeBinary(0x28d, type, reg, reg, reg, Tuple::InsertAfter, def);
            Tuple::AppendSrc(broadcast, Tuple::MakeIntConst(g_103fa2f0, 0));
        } else {
            broadcast = Tuple::MakeBinary(0x2aa, type, reg, reg, reg, Tuple::InsertAfter, def);
        }
    }

    Tuple *dst = broadcast->dst;
    broadcast->line = LineOf(def);
    broadcast->field_2c = def->field_2c;
    dst->set_ssa_DefNo(SsaAddForwardEdge());
    dst->ssa = (dst->ssa & ~1u) | 2;
    dst->ud_link = broadcast;
    SsaAddAllUses(broadcast);
    redirectUsesExcept(source, dst, broadcast);
    return dst;
}
