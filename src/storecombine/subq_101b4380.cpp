// build: ltcg /GS
// Broadcast an SSA value to the type requested by the store chain.
#include <string.h>

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &t) : bits(t.bits) {}
    __forceinline unsigned Base() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &, const TupleType &);
};

struct tagSYM {
    TupleType type;                         // 0x00
    char field_4[4];
    unsigned char kind;                     // 0x08
    char field_9[3];
    tagSYM *parent;                         // 0x0c, a register: the whole one
    tagSYM *nextPart;                       // 0x10
    char field_14[12];
    unsigned long number;                   // 0x20
    int size;                               // 0x24, in bits
    int offset;                             // 0x28, in bits
    char field_2c[0x38];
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
    unsigned __int64 words[4];
};
struct FunctionInfo {
    char field_0[0x363];
    unsigned char field_363;
};

struct FunctionState {
    char field_0[0x848];
    FunctionInfo *function;                 // 0x848
};
struct ThreadState {
    char field_0[8];
    FunctionState state;                    // 0x008
    char field_854[0x113f4 - 0x854];
    tagSYM *registers;                      // 0x113f4, by number
    char field_113f8[0x114cc - 0x113f8];
    UseList *definitions;                   // 0x114cc
};
__declspec(thread) ThreadState tls_0;
extern TupleType g_103fa2e4, g_103fa2f0;
extern const TupleType g_103e7370, g_103e736c, g_103e7368, g_103e8184, g_103e8188, g_103e818c;
extern const unsigned long RegAttrib[];

int PpSsaIsBroadcast(Tuple *, int);
int MscIsFloatOrVectorConstant(Tuple *, tagYMMVALTYPE *);
Tuple *MscMakeVectorConstTuple(TupleType, unsigned char *);
void PpSsaTupRemoveSrc(Tuple *, Tuple *);

unsigned long MapOpcode(unsigned long);
tagSYM *RegGetSubReg(tagSYM *, int, int);
Tuple *PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
int PpSsaIsMemLeaf(Tuple *, long *);
void SsaRemoveAllUses(Tuple *);
void SsaAddAllUses(Tuple *);
unsigned SsaAddForwardEdge();

// The real body (0x1008f5b0): the link knows that it leaves ecx alone.
__declspec(noinline) void Tuple::set_ssa_DefNo(unsigned number) { ssa = (ssa & 3) | (number << 2); }

// The bodies of four callees, as in src/ssapeepscommon/definitions.cpp, src/fgopt/equivtype.cpp, src/misc/istupcopy.cpp
// and src/misc/subq_1006d040.cpp. The link sees from them that they keep no address, write no memory of the caller's
// and do not read the second argument of MscIsTupCopy.
__declspec(noinline) Tuple *PpSsaFindDef(Tuple *use, Tuple **definition)
{
    Tuple *def = use->ud_link;
    *definition = def;
    if (def) {
        int tag = def->ssa & 3;
        __assume(tag <= 3);
        if ((unsigned char)tag == 2)
            return def->ud_link;
    }
    return 0;
}

__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

static __forceinline const TupleType &TypeOf(Tuple *t) { __assume(t != 0); return t->type; }
static __forceinline bool isVectorType(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
           TupleType::EquivType(type, g_103e7368) || (type.Base() == 12 && type.Size() <= 16) ||
           (type.Base() == 13 && type.Size() <= 16) || (type.Base() == 14 && type.Size() <= 16);
}
__declspec(noinline) int MscIsTupCopy(Tuple *t, int)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x344: case 0x345:
        return 1;
    case 0x32b:
        return 1;
    case 0x151: case 0x33c:
        if (!isVectorType(TypeOf(t->src)) || !isVectorType(TypeOf(t->dst)))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (TypeOf(t).Size() < 16)
            return 1;
        break;
    }
    return 0;
}

static __forceinline tagSYM *Entry(unsigned long number) { tagSYM *regs = tls_0.registers; return &regs[number]; }
static __forceinline tagSYM *Whole(tagSYM *s) { __assume(s != 0); return s->parent; }
__declspec(noinline) tagSYM *MscGetCorrespondingXMMRegister(tagSYM *sym, int flag)
{
    tagSYM *part = sym->parent;
    unsigned long r = Whole(sym)->number;
    if (Entry(r)->type.bits == g_103e8184.bits || Entry(r)->type.bits == g_103e8188.bits ||
        Entry(r)->type.bits == g_103e818c.bits ||
        (Entry(r)->type.Base() == 0xc && Entry(r)->type.Size() <= 0x10) ||
        (Entry(r)->type.Base() == 0xd && Entry(r)->type.Size() <= 0x10) ||
        (Entry(r)->type.Base() == 0xe && Entry(r)->type.Size() <= 0x10)) {
        if (!flag && sym->size > 0x80)
            return sym;
        if (sym->offset < 0x80) {
            for (; part; part = part->nextPart)
                if (part->size == 0x80 && !part->offset)
                    break;
        }
    }
    return part;
}

// Not a function of the original. Every call below passes 0; c2.dll has other callers that pass 1, and without one here
// the link would leave the argument out.
__declspec(noinline) tagSYM *XMMRegisterOfAnySize(tagSYM *reg) { return MscGetCorrespondingXMMRegister(reg, 1); }

// Accessors with an assume: each use reads again, as the original does.
static __forceinline UseList *DefinitionsOf(ThreadState &state) { __assume(&state != 0); return state.definitions; }
static __forceinline Use *UsesOf(UseList &list) { __assume(&list != 0); return list.uses; }
static __forceinline FunctionInfo *FunctionOf(FunctionState *state) { __assume(state != 0); return state->function; }
static __forceinline unsigned char Read_field_363(FunctionInfo *f) { __assume(f != 0); return f->field_363; }
static __forceinline unsigned LineOf(Tuple *t) { unsigned line = t->line; __assume(line <= 0xffff); return line; }
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }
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
static __forceinline void redirectUses(unsigned id, Tuple *newDef)
{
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
    for (unsigned i = 0; i < tls_0.definitions[id].count; ) {
        Tuple **operand = UsesOf(DefinitionsOf(tls_0)[id])[i].operand;
        Tuple *user = UsesOf(DefinitionsOf(tls_0)[id])[i].instruction;
        if (user != except) {
            SsaRemoveAllUses(user);
            (*operand)->ud_link = newDef;
            SsaAddAllUses(user);
        }
        if (UsesOf(tls_0.definitions[id])[i].operand == operand)
            ++i;
    }
}

static __forceinline unsigned short SizeOf(const TupleType &type) { __assume(&type != 0); return type.Size(); }

static __forceinline bool isRegister(Tuple *leaf)
{
    return KindOf(leaf) == 1 && RegOf(leaf) && RegOf(leaf)->kind == 1;
}

static __forceinline int hasDefinition(Tuple *leaf)
{
    if (!In(KindOf(leaf), 6) && !In(KindOf(leaf), 0x60))
        return 0;
    if (isRegister(leaf) && (RegAttrib[RegOf(leaf)->number] & 4))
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

static __forceinline Tuple *withDefinition(Tuple *leaf, Tuple *source)
{
    leaf->set_ssa_DefNo(0);
    leaf->ssa &= ~3u;
    leaf->ud_link = source;
    return leaf;
}

enum { REG_XMM0 = 0x90 };
// By reference: the thread's block is found at this place, the table is read where it is used.
static __forceinline tagSYM *&RegisterTable() { auto &table = tls_0.registers; __assume(&table != 0); return table; }

// Both loops read the element size twice, for the first offset and for the step.
// Whether the value repeats its first element up to the width.
static __forceinline bool isRepeated(const tagYMMVALTYPE &value, Chaintbl &chain, int width)
{
    int stride = chain.elementSize;
    int i = chain.elementSize;
    for (; i < width; i += stride)
        if (memcmp(value.bytes + i, value.bytes, stride))
            break;
    return i == width;
}

// Copies the first element over the rest.
static __forceinline void repeat(tagYMMVALTYPE &value, Chaintbl &chain, int width)
{
    int stride = chain.elementSize;
    for (int i = chain.elementSize; i < width; i += stride)
        memcpy(value.bytes + i, value.bytes, stride);
}

// @ 0x101b4380 forced frame align pad; counts entry=1000 fill L6#1=0/1; speed off; reg _stride$1 ecx; reg _source$1#1 edx; prio _b$1 118; reg t1846 ecx; reg t1855 eax; reg s2179 ecx; reg t1853 eax; swap 294; swap 299; swap 413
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
            if (size < width || !isRepeated(value, chain, width)) {
                repeat(value, chain, width);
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
        // Read first: from here on the original keeps source where result was.
        unsigned id = result->ssa >> 2;
        source = def->src->ud_link;
        def = source->ud_link;
        redirectUses(id, source);
    } else {
        source = result;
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
            if (isRegister(a) && isRegister(b)) {
                tagSYM *dst = MscGetCorrespondingXMMRegister(def->dst->reg, 0);
                unsigned inputIndex = MscGetCorrespondingXMMRegister(a->reg, 0)->parent->number -
                                      RegisterTable()[REG_XMM0].parent->number;
                if (dst->parent->number - RegisterTable()[REG_XMM0].parent->number == inputIndex &&
                    hasDefinition(a) && hasDefinition(b) && LinkOf(a) == LinkOf(b) &&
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
        Tuple *reg = withDefinition(Tuple::MakePhysReg(t->reg->parent->number, type), source);
        broadcast = Tuple::MakeBinary(0x315, type, reg, reg, reg, Tuple::InsertAfter, def);
        Tuple::AppendSrc(broadcast, Tuple::MakeIntConst(g_103fa2f0, 1));
        Tuple::ChangeLeafType(broadcast->src->next, def->type);
        Tuple *first = broadcast->src;
        first->next->reg = RegGetSubReg(RegOf(first->next)->parent, chain.elementSize * 8, 0);
    } else {
        if (Read_field_363(FunctionOf(&tls_0.state)) && MscIsTupCopy(def, 0) && def->src->kind != 1 &&
            SizeOf(TypeOf(def->src)) == 8) {
            def->opcode = MapOpcode(0x13f);
            def->type = type;
            Tuple::ChangeLeafType(source, type);
            return source;
        }
        Tuple *reg =
            withDefinition(Tuple::MakePhysReg(MscGetCorrespondingXMMRegister(t->reg, 0)->number, type), source);
        if (TupleType::EquivType(vector, g_103fa2e4) ||
            (type.Base() == 12 && SizeOf(type) <= 16)) {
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
