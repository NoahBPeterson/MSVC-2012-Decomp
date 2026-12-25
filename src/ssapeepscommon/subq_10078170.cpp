// build: ltcg
// Folds a load into every use of its result, when each use accepts the memory operand in place of the register. The
// load goes away then.

struct tagSYM {
    char field_0[8];
    unsigned char kind;                          // 0x08
    char field_9[0x17];
    unsigned number;                             // 0x20
    char field_24[0xc];
    unsigned char alignment;                     // 0x30: of a variable
};

struct TupleType {
    unsigned bits;
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                 // 0x04
    unsigned opcode;                             // 0x08
    unsigned char kind;                          // 0x0c
    char field_d[3];
    TupleType type;                              // 0x10
    unsigned ssaKind : 2;                        // 0x14
    unsigned ssa : 30;                           // the SSA definition number
    union { Tuple *def; Tuple *prev; };          // 0x18
    unsigned flags;                              // 0x1c
    int field_20;
    tagSYM *sym;                                 // 0x24
    union { tagSYM *reg; unsigned low; };        // 0x28
    int field_2c;                                // 0x2c
    Tuple *src;                                  // 0x30
    Tuple *dst;                                  // 0x34
    long offset;                                 // 0x38: of an address
    unsigned char alignment;                     // 0x3c: of an address
};

struct SsaUse { Tuple **link; Tuple *instr; };
struct SsaDefUses { unsigned count, capacity; SsaUse *list; };
struct TargetOptions { char field_0[0x398]; unsigned char flags; };

struct ThreadState {
    char field_0[0x850];
    TargetOptions *options;                      // 0x850
    char field_854[0x1073c - 0x854];
    int profileUse;                              // 0x1073c, the name is the one in src/ncolor
    char field_10740[0x114cc - 0x10740];
    SsaDefUses *uses;                            // 0x114cc: the uses of each SSA definition
};
__declspec(thread) ThreadState tls_0;

extern const unsigned long RegAttrib[];
extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];

int __fastcall PpDstUse(Tuple *, Tuple *);
int __fastcall PpSsaCanSwapSrcs(Tuple *, Tuple **);
int __fastcall MscOpcodeFaultsIfNot16ByteAligned(unsigned long);
Tuple *__fastcall PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);
int __fastcall PpSsaCanSwapFMA3Srcs(Tuple *, Tuple **);

// Stand-in for src/misc/log2.cpp, kept as a call: the compiler sees which registers it leaves alone.
__declspec(noinline) long log2(unsigned long value)
{
    long exponent = 0;
    while (value >>= 1)
        ++exponent;
    return exponent;
}

// The state of the compiling thread, checked at each use: the original computes the fields' addresses again.
static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0;
    __assume(state != 0);
    return state;
}

// The checked accessors of an operand. The original has most of these loads at each use, which the reference in some
// and the assertion in others give.
static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline unsigned char KindRef(Tuple *t)
{
    const unsigned char &kind = t->kind;
    return kind;
}

static __forceinline tagSYM *Reg(Tuple *t)
{
    tagSYM *reg = t->reg;
    __assume(t != 0);
    return reg;
}

static __forceinline Tuple *Next(Tuple *t)
{
    Tuple *const &next = t->next;
    return next;
}

static __forceinline Tuple *Def(Tuple *t)
{
    Tuple *const &def = t->def;
    return def;
}

// Whether bit n is in the set. Two returns keep the mask as a value.
static __forceinline int MaskOf(unsigned n, int set)
{
    int mask = (1 << n) & set;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool HasTrait(unsigned op, __int64 trait)
{
    const __int64 &traits = Opcode_dope[op];
    __int64 mask = traits & trait;
    if (!mask)
        return false;
    return true;
}

static __forceinline char SourceCount(unsigned op)
{
    const char &count = Opcode_oprnum[op];
    return count;
}

// Whether an operand is a physical register. The two say the same and differ in how the kind is read; with the other
// one at a place, one or two instructions there use other registers or load once more.
static __forceinline bool IsPhysReg(Tuple *t)
{
    const unsigned char &kind = t->kind;
    return kind == 1 && Reg(t) && Reg(t)->kind == 1;
}

static __forceinline bool IsPhysRegOfKind(Tuple *t)
{
    return Kind(t) == 1 && Reg(t) && Reg(t)->kind == 1;
}

static __forceinline bool NextIsPhysReg(Tuple *t)
{
    Tuple *behind = Next(t);
    return IsPhysRegOfKind(behind);
}

static __forceinline bool WritesPhysReg(Tuple *t)
{
    Tuple *to = t->dst;
    return IsPhysReg(to);
}

static __forceinline bool IsConstant(Tuple *t)
{
    return Kind(t) == 7;
}

// Whether the SSA form knows the definition of an operand.
static __forceinline bool HasDefinition(Tuple *t)
{
    if (!MaskOf(Kind(t), 6) && !MaskOf(Kind(t), 0x60))
        return false;
    if (Kind(t) == 1 && Reg(t) && Reg(t)->kind == 1 && (RegAttrib[t->reg->number] & 4))
        return false;
    if (!Def(t))
        return false;
    return true;
}

// Whether the operand behind the first one has a definition too, the same one, and the leaf is one of the two.
// The original has that operand in two registers, one for each half of the test: hence the two locals, and one more
// read at the end (with `behind` there, one instruction more differs).
static __forceinline bool IsUsedTwice(Tuple *first, Tuple *leaf)
{
    if (!MaskOf(Kind(Next(first)), 6) && !MaskOf(Kind(Next(first)), 0x60))
        return false;
    Tuple *next = first->next;
    if (IsPhysReg(next) && (RegAttrib[next->reg->number] & 4))
        return false;
    Tuple *behind = Next(first);
    if (!behind->def)
        return false;
    return (leaf == first || leaf == behind) && Def(first) == Def(Next(first));
}

static __forceinline unsigned WideSize(unsigned size)
{
    if (size > 16)
        return 32;
    return 16;
}

// Alignments are kept as the logarithm plus one. This one counts in place, the other calls log2.
static __forceinline unsigned AlignmentOf(unsigned size)
{
    unsigned n = 0;
    while ((size >>= 1) != 0)
        n++;
    return (unsigned char)(n + 1);
}

static __forceinline unsigned VectorAlignment()
{
    return (unsigned char)(log2(WideSize(16)) + 1);
}

// @ 0x10078170 forced 0,2,3,4,5,6,7,209,210,8,10,11,12,13,14,15,16,17,18,19,20,21,23,24,25,26,27,29,30,31,32,33,34,35,41,42,43,44,45,46,47,48,49,50,51,53,54,55,56,57,58,60,61,62,63,64,65,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,107,165,166,167,168,169,170,171,172,173,174,175,176,177,182,183,185,186,187,180,181,192,158,193,196,197,198,199,200,201,202,22,95,96,145,146,132,133,28,97,108,119,120,121,122,123,117,118,136,137,138,139,87,88,82,83,84,124,129,130,131,134,135,141,142,143,144,125,128,98,99,103,104,105,106~,89,90,91,92,93,94,140,66~,184,188,189,190,191,157~,203,204,205,206,207,208,126,127,100,101,102,109,110,111,112,113,114,115,116,194,195,85,86,1/9,36,37,38,39,40,52,59,147,148,149,150,151,152,161,153,154,164,155,156,159,160,162,163,178,179; frame align pad; prio _first$1 107; prio _op$1 108; prio _leaf$1 109; prio _limit$1 109; prio _reg$1#9 110; prio _i$1#1 112; prio _id$1 113; prio _src$1 114; prio t2506 116; prio _behind$1#2 117; prio _use$1 118; prio _t$1 119; prio _kind$1#10 119; prio _reg$1#1 119; reg _to$1#1 ecx; reg _to$1#2 ecx; reg _other$1#1 ecx; reg _list$1#1 eax; reg _next$1#1 ecx
int __fastcall PpSsaMovIndir(Tuple *t, unsigned, Tuple **out)
{
    unsigned alignment = 1;
    unsigned needed = 1;
    unsigned limit = 2;
    if (State()->options->flags & 0x40)
        limit = 4;
    if (State()->profileUse == 1)
        return 0;
    Tuple *dst = t->dst;
    if (!IsPhysReg(dst))
        return 0;
    Tuple *src = t->src;
    unsigned char form = src->kind;             // read once more below
    if (form != 6 && form != 2)
        return 0;
    if (!HasDefinition(dst))
        return 0;
    if (src->flags & 0x100)
        return 0;

    long offset;
    unsigned char kind = KindRef(src);
    if (kind == 6) {
        if (src->opcode == 0x504)
            return 0;
        if (src->src && IsConstant(src->src))
            return 0;
        offset = src->offset;
        if (src->alignment >= 1)
            alignment = src->alignment;
    } else {
        alignment = src->sym->alignment;
        offset = 0;
    }
    if (PpDstUse(src, t))
        return 0;

    unsigned id = dst->ssa;
    // An address that needs more than a byte for its displacement, or that has field_2c set, goes into one use only.
    // The assignment stands three times: with one, `src` is loaded again behind the place where the arms meet.
    if (kind == 6) {
        if (offset > 0x7f)
            limit = 1;
        else if (src->field_2c != 0)
            limit = 1;
        else if (offset < -0x80)
            limit = 1;
    }
    if (State()->uses[id].count > limit)
        return 0;

    for (unsigned i = 0; i < State()->uses[id].count;) {
        Tuple **link = State()->uses[id].list[i].link;
        Tuple *use = State()->uses[id].list[i].instr;
        Tuple *leaf = *link;
        if (leaf->flags & 0x80)
            return 0;
        unsigned op = use->opcode;
        // The size has to be the same, but for these two: there it is the third source that must be small enough.
        if (op == 0x248 || op == 0x316) {
            if (src->type.Size() == 4 && (use->src->next->next->low & 0xc0))
                return 0;
            if (src->type.Size() == 8 && (use->src->next->next->low & 0x80))
                return 0;
        } else if (((unsigned short)leaf->type.bits ^ (unsigned short)src->type.bits) & 0xfff) {
            return 0;
        }
        if (use->field_2c != t->field_2c)
            return 0;
        Tuple *first = use->src;
        if (first && Next(first) && IsPhysReg(first) && NextIsPhysReg(first) && HasDefinition(first) &&
            IsUsedTwice(first, leaf))
            return 0;

        // By opcode: which of the sources can be a memory operand, and what the others have to be. Read again here:
        // with `op` the compiler builds the tree with constants in registers.
        Tuple *other;
        switch (use->opcode) {
        case 0x2: case 0x3: case 0xa: case 0xf5: case 0x16d: case 0x21b: case 0x29e: case 0x2b5:
            if (!WritesPhysReg(use))
                return 0;
            if (leaf != first->next)
                return 0;
            break;

        case 0x12:
            if (leaf != first)
                return 0;
            if (!IsConstant(first->next))
                return 0;
            break;

        case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29:
        case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31:
        case 0x76: case 0xf3: case 0xf4: case 0xf6: case 0x163:
        case 0x448: case 0x449: case 0x44a: case 0x44b: case 0x458: case 0x459:
            if (leaf != first)
                return 0;
            break;

        case 0x32: case 0x2a4:
            if (leaf == first) {
                Tuple *second = first->next;
                if (!IsPhysReg(second) && !MaskOf(Kind(second), 0x180))
                    return 0;
            }
            if (leaf == first->next && !IsPhysReg(first))
                return 0;
            break;

        case 0x1e2: case 0x1e4: case 0x1e5: case 0x1e6: case 0x1e7: case 0x1e8: case 0x1ea: case 0x1eb:
        case 0x22e:
        case 0x3b1: case 0x3b3: case 0x3b4: case 0x3b5: case 0x3b6: case 0x3b7: case 0x3b9: case 0x3ba:
        case 0x432: case 0x433: case 0x434: case 0x435: case 0x436: case 0x437: case 0x438: case 0x439:
        case 0x43c: case 0x43d: case 0x43e: case 0x43f: case 0x440: case 0x441: case 0x442: case 0x443:
        case 0x444: case 0x445: case 0x446: case 0x447:
        case 0x45a: case 0x45b: case 0x45c: case 0x45d: case 0x45e: case 0x45f: case 0x460: case 0x461:
        case 0x462: case 0x463: case 0x464: case 0x465: case 0x466: case 0x467:
            if (leaf != first->next)
                return 0;
            break;

        case 0xaf: case 0x10d: case 0x12f: case 0x130: case 0x13a: case 0x13e: case 0x140: case 0x141:
        case 0x144: case 0x145: case 0x146: case 0x147: case 0x148: case 0x149: case 0x14a: case 0x14b:
        case 0x14c: case 0x14d: case 0x14e: case 0x14f: case 0x150: case 0x151: case 0x152: case 0x155:
        case 0x15a: case 0x168: case 0x1b2: case 0x1ce: case 0x1e3: case 0x1e9: case 0x247: case 0x249:
        case 0x250: case 0x251: case 0x252: case 0x2ea: case 0x2eb: case 0x2ec: case 0x30f: case 0x310:
        case 0x317: case 0x319: case 0x31a: case 0x31b: case 0x31c: case 0x31d: case 0x328: case 0x32c:
        case 0x32d: case 0x32f: case 0x331: case 0x332: case 0x333: case 0x334: case 0x335: case 0x336:
        case 0x337: case 0x338: case 0x339: case 0x33a: case 0x33b: case 0x33c: case 0x33f: case 0x343:
        case 0x375: case 0x376: case 0x377: case 0x378: case 0x379: case 0x393: case 0x3b2: case 0x3b8:
        case 0x475: case 0x4c2: case 0x4cf: case 0x4d0: case 0x4d1: case 0x4d2:
            return 0;

        case 0x13c: case 0x13d: case 0x142: case 0x326: case 0x327: case 0x32a:
            needed = AlignmentOf(WideSize(use->type.Size()));
            // fall through
        case 0x13b: case 0x143: case 0x154: case 0x159: case 0x15e: case 0x15f:
        case 0x32b: case 0x33e: case 0x342: case 0x344: case 0x345:
            if (!WritesPhysReg(use))
                return 0;
            break;

        case 0x15b: case 0x15c: case 0x15d: case 0x160: case 0x161: case 0x162:
            break;

        case 0x41e: case 0x41f: case 0x422: case 0x423: case 0x424: case 0x425: case 0x426: case 0x427:
        case 0x42a: case 0x42b: case 0x42e: case 0x42f: case 0x43a: case 0x43b:
            needed = VectorAlignment();
            // fall through
        case 0x420: case 0x421: case 0x428: case 0x429: case 0x42c: case 0x42d: case 0x430: case 0x431:
            if (State()->uses[id].count > 1)
                return 0;
            if (leaf == first->next)
                other = first->next->next;
            else if (leaf == first->next->next)
                other = Next(first);            // `first->next` puts both values in one register
            else
                return 0;
            if (!IsPhysReg(other))
                return 0;
            break;

        case 0x44c: case 0x44d: case 0x44e: case 0x44f: case 0x450: case 0x451: case 0x452: case 0x453:
        case 0x454: case 0x455: case 0x456: case 0x457:
            if (State()->uses[id].count > 1)
                return 0;
            // Written out for each arm: the original tests `first` in its own register.
            if (leaf == first) {
                if (!IsPhysRegOfKind(first->next))
                    return 0;
            } else if (leaf == first->next) {
                if (!IsPhysReg(first))
                    return 0;
            } else {
                return 0;
            }
            break;

        default:
            if (op == 0 || op >= 0x4f5)
                return 0;
            if (HasTrait(op, 0x20000))
                return 0;
            if (HasTrait(op, 0x2000000000LL))
                return 0;
            // The original tests 0x80000 four times.
            if (!HasTrait(op, 0x2000) && !HasTrait(op, 0x4000) && !HasTrait(op, 0x80000) && !HasTrait(op, 0x80000)
                && !HasTrait(op, 0x80000) && !HasTrait(op, 0x80000) && !HasTrait(op, 0x4000000))
                return 0;
            if (SourceCount(op) < 2)
                return 0;
            if (HasTrait(op, 0x8000000000LL)) {
                if (leaf != first->next->next && !PpSsaCanSwapFMA3Srcs(use, link))
                    return 0;
                break;
            }
            if ((HasTrait(op, 0x80000000LL) || HasTrait(op, 0x40) || SourceCount(op) >= 3)
                && !IsConstant(first->next)) {
                if (leaf != Next(first) && !PpSsaCanSwapSrcs(use, link))
                    return 0;
                break;
            }
            if (!HasTrait(op, 0x800))
                return 0;
            if ((use->type.bits & 0x1f000) == 0x5000 && !(State()->options->flags & 0x40))
                return 0;
            if (leaf != first)
                return 0;
            break;
        }

        if (MscOpcodeFaultsIfNot16ByteAligned(use->opcode)) {
            unsigned vector = VectorAlignment();
            if (needed <= vector)
                needed = vector;
        }
        if (alignment < needed)
            return 0;
        if (PpSsaDefInRange(t->next, use->prev, src))
            return 0;
        // Another use may have moved into this place.
        if (State()->uses[id].list[i].link == link)
            i++;
    }

    for (unsigned i = 0; i < State()->uses[id].count;) {
        Tuple **link = State()->uses[id].list[i].link;
        SsaUse *list = State()->uses[id].list;      // named for the line that forces its register
        PpSsaTupReplaceSrc(list[i].instr, *link, src);
        if (State()->uses[id].list[i].link == link)
            i++;
    }
    *out = t->next;
    PpSsaTupRemove(t);
    return 1;
}
