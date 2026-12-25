// An instruction that extracts an integer from an XMM register, and a store of the result that is its only use: the store
// becomes the extract with a memory destination.

class TupleType {
public:
    unsigned bits;
    __forceinline unsigned Base() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                          // 0x08
    char field_9[3];
    tagSYM *base;                                // 0x0c: the full register
    char field_10[0x10];
    unsigned number;                             // 0x20
    long size, offset;                           // 0x24, 0x28
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                 // 0x04
    unsigned long opcode;                        // 0x08
    unsigned char kind;                          // 0x0c
    char field_d[3];
    TupleType type;                              // 0x10
    unsigned ssaKind : 2;                        // 0x14
    unsigned ssa : 30;                           // the SSA definition number
    Tuple *ud_link;                              // 0x18
    char field_1c[0xc];
    tagSYM *reg;                                 // 0x28
    int field_2c;
    Tuple *src;                                  // 0x30
    Tuple *dst;                                  // 0x34
};

struct SsaUse { Tuple **link; Tuple *instr; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
struct TargetOptions { char field_0[0x363]; unsigned char field_363; };

struct ThreadState {
    char field_0[0x850];
    TargetOptions *options;                      // 0x850
    char field_854[0x114cc - 0x854];
    SsaDefUses *uses;                            // 0x114cc: the uses of each SSA definition
};
extern __declspec(thread) ThreadState tls_0;
extern const unsigned long RegAttrib[];
extern const __int64 Opcode_dope[];

int MscIsTupCopy(Tuple *, int);
Tuple *PpSsaDefInRange(Tuple *first, Tuple *last, Tuple *leaf);
int PpCanPropagateForward(Tuple *leaf, Tuple *from, Tuple *to);
unsigned long MapOpcode(unsigned long);
void PpSsaTupAppendSrc(Tuple *, Tuple *);
void PpSsaTupRemoveSrc(Tuple *, Tuple *);

// Through these two helpers c2 makes the tests in HasDefinition although IsReg has just made them, as the original does.
static __forceinline unsigned char KindOf(Tuple *t) { return t->kind; }
static __forceinline tagSYM *RegOf(Tuple *t) { return t->reg; }

// The original reads these members again at each use. Through a reference with an assertion c2 keeps the reads apart
// (docs/codegen.md, "Reading fields").
static __forceinline unsigned NumberOf(tagSYM *reg) { auto &number = reg->number; __assume(&number != 0); return number; }
static __forceinline Tuple *NextOf(Tuple *t) { auto &next = t->next; __assume(&next != 0); return next; }

static __forceinline unsigned char TargetKind(Tuple *store)
{
    auto &kind = store->dst->kind;
    __assume(&kind != 0);
    return kind;
}

static __forceinline SsaDefUses *UsesOf(unsigned id)
{
    auto &table = tls_0.uses;
    __assume(&table != 0);
    return &table[id];
}

// A register of one of the XMM banks.
static __forceinline bool IsXmm(tagSYM *reg)
{
    return (NumberOf(reg) <= 0x7f && NumberOf(reg) >= 0x70) || (NumberOf(reg) >= 0x90 && NumberOf(reg) <= 0x15f);
}

static __forceinline bool IsReg(Tuple *t)
{
    return KindOf(t) == 1 && RegOf(t) && RegOf(t)->kind == 1;
}

// Whether the target has the pextrw that writes to memory, as it seems from the use below. A helper, because the
// original loads the byte before it tests it.
static __forceinline unsigned char CanStoreWord()
{
    return tls_0.options->field_363;
}

// Two returns keep the masks as values (docs/codegen.md, a kind test).
static __forceinline int In(unsigned kind, int kinds)
{
    int mask = 1 << kind & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Whether the SSA form knows the definition of an operand.
static __forceinline bool HasDefinition(Tuple *t)
{
    if (!In(KindOf(t), 6) && !In(KindOf(t), 0x60))
        return false;
    if (IsReg(t) && (RegAttrib[RegOf(t)->number] & 4))
        return false;
    if (!t->ud_link)
        return false;
    return true;
}

// The one caller (src/ssapeeps/subq_10076bf0.cpp) passes only the opcodes of the switch. Its cases give the size of what
// is extracted, in bytes.
// @ 0x1019dfa0 forced 0,1,3,4,5,6,7,8,10,11,12,13,14,15,16,17,47,48,2~,18,19,21,22,23,24,25,26,40,41,42,43,44,46,38,45/9,20,27,28,29,30,31,32,33,34,35,36,37,39; frame align pad; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1
int PpSsaIntExtractToStore(Tuple *t, Tuple **out)
{
    Tuple *src = t->src;
    Tuple *dst = t->dst;
    if (src->kind != 1 || !IsXmm(src->reg))
        return 0;
    if (!IsReg(dst))
        return 0;
    if (!HasDefinition(dst))
        return 0;
    if (!In(dst->type.Base(), 0x1e))
        return 0;
    unsigned id = dst->ssa;
    if (tls_0.uses[id].count != 1)
        return 0;
    Tuple **link = UsesOf(id)->list[0].link;
    Tuple *store = UsesOf(id)->list[0].instr;
    if (!MscIsTupCopy(store, 0))
        return 0;
    if (store->src != *link)
        return 0;
    if (TargetKind(store) != 6 && TargetKind(store) != 2)
        return 0;
    if (PpSsaDefInRange(t->next, store, src))
        return 0;
    if (!PpCanPropagateForward(t->src, t, store))
        return 0;

    unsigned long opcode = t->opcode;
    unsigned size;
    switch (opcode) {
    case 0x250: case 0x375:         // pextrb, vpextrb
        size = 1;
        break;
    case 0x1b2: case 0x378:         // pextrw, vpextrw
        if (!CanStoreWord())
            return 0;
        size = 2;
        if (Opcode_dope[opcode] & 0x4000000)
            opcode = 0x379;         // the other vpextrw: it seems, the one that can write to memory
        break;
    case 0x13e: case 0x328:         // movd, vmovd
    case 0x251: case 0x376:         // pextrd, vpextrd
        size = 4;
        break;
    case 0x151: case 0x33c:         // movq, vmovq
    case 0x252: case 0x377:         // pextrq, vpextrq
        size = 8;
        break;
    default:
        __assume(0);
    }
    if (store->dst->type.Size() != size)
        return 0;
    if (RegOf(dst)->offset != RegOf(*link)->offset)
        return 0;

    Tuple *source = t->src;     // read before the store through `out`
    *out = store->next;
    PpSsaTupAppendSrc(store, source);
    if (NextOf(t->src))
        PpSsaTupAppendSrc(store, NextOf(t->src));
    PpSsaTupRemoveSrc(store, store->src);
    store->opcode = MapOpcode(opcode);
    return 1;
}
