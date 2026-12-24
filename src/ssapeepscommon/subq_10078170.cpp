// PpSsaMovIndir (ssapeepscommon.obj): SSA peephole that folds an indirect mov
// into all of its uses when every use accepts the memory operand in place of
// the register. Reconstructed from the 17.00.61030 listing.

class Tuple;
struct SsaRegister;

// One element of a value's def-use list: a pointer to the definition slot and
// the tuple that uses it.
struct SsaUse { Tuple **def; Tuple *use; };
struct SsaDefUses { unsigned count; unsigned capacity; SsaUse *list; };

class Tuple {
public:
    Tuple *field_0;                  // 0x00
    Tuple *next;                     // 0x04
    unsigned opcode;                 // 0x08
    unsigned char kind;              // 0x0c
    unsigned char flags;             // 0x0d
    unsigned char field_e;           // 0x0e
    unsigned char field_f;           // 0x0f
    union {
        unsigned type;               // 0x10
        unsigned short size : 12;
    };
    unsigned field_14;               // 0x14
    Tuple *prev;                     // 0x18
    unsigned block;                  // 0x1c
    unsigned field_20;               // 0x20
    void *field_24;                  // 0x24
    SsaRegister *reg;                // 0x28
    int field_2c;                    // 0x2c
    Tuple *src;                      // 0x30
    Tuple *dst;                      // 0x34
    int field_38;                    // 0x38
    unsigned char alignment;         // 0x3c
};

struct SsaRegister {
    char field_0[8];
    unsigned char kind;              // 0x08
    char field_9[0x17];
    unsigned number;                 // 0x20
};

struct FlagByte { char pad[0x398]; unsigned char flags; };

extern __declspec(thread) FlagByte *tls_850;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) SsaDefUses *tls_114cc;

extern const unsigned long RegAttrib[];
extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];

int __fastcall PpDstUse(Tuple *, Tuple *);
int __fastcall PpSsaCanSwapSrcs(Tuple *, Tuple **);
int __fastcall MscOpcodeFaultsIfNot16ByteAligned(unsigned);
Tuple *__fastcall PpSsaDefInRange(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupReplaceSrc(Tuple *, Tuple *, Tuple *);
void __fastcall PpSsaTupRemove(Tuple *);
int __fastcall PpSsaCanSwapFMA3Srcs(Tuple *, Tuple **);
int __fastcall log2(int);

// Fields the original loads once more although it has them already.
template<class T> static __forceinline T Again(const T &field) { return *(const volatile T *)&field; }

// The kind tests keep their mask in a value: the compiler then leaves the
// `shl`/`and` pair alone instead of turning it into a `test` (docs/codegen.md).
static __forceinline int KindMask(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsReg(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1;
}

static __forceinline bool IsIntConst(Tuple *leaf)
{
    unsigned char kind = Again(leaf->kind);
    __assume(leaf != 0);
    return kind == 7;
}

// A register or memory leaf with a definition, but no register with attribute 4.
static __forceinline bool IsTracked(Tuple *leaf)
{
    unsigned char kind = Again(leaf->kind);
    if (!KindMask(kind, 6) && !KindMask(Again(leaf->kind), 0x60))
        return false;
    if (kind == 1) {
        SsaRegister *reg = Again(leaf->reg);
        if (reg && reg->kind == 1 && (RegAttrib[reg->number] & 4))
            return false;
    }
    if (!leaf->prev)
        return false;
    return true;
}

static __forceinline bool IsNextTracked(Tuple *first)
{
    unsigned char kind = Again(first->next)->kind;
    if (!KindMask(kind, 6) && !KindMask(Again(Again(first->next)->kind), 0x60))
        return false;
    Tuple *leaf = Again(first->next);
    if (IsReg(leaf) && (RegAttrib[leaf->reg->number] & 4))
        return false;
    if (!leaf->prev)
        return false;
    return true;
}

// The two sources are the same value, and `def` is one of them.
static __forceinline bool UsedTwice(Tuple *use, Tuple *def)
{
    Tuple *first = use->src;
    if (first && first->next && IsReg(first) && IsReg(Again(first->next)) && IsTracked(first) && IsNextTracked(first)
        && (def == first || def == first->next) && first->prev == first->next->prev)
        return true;
    return false;
}

static __forceinline SsaDefUses *UsesOf(unsigned def) { return &(*(SsaDefUses *volatile *)&tls_114cc)[def]; }

static __forceinline unsigned Log2Of(unsigned value)
{
    unsigned n = 0;
    while ((value >>= 1) != 0)
        n++;
    return n;
}

// Each test reads the half of the entry that it needs.
static __forceinline bool Dope(unsigned op, unsigned flag)
{
    __int64 mask = (unsigned __int64)Again(((const unsigned *)&Opcode_dope[op])[0]) & (unsigned __int64)flag;
    if (!mask)
        return false;
    return true;
}
static __forceinline bool DopeHigh(unsigned op, unsigned flag)
{
    __int64 mask = ((unsigned __int64)Again(((const unsigned *)&Opcode_dope[op])[1]) << 32) & ((unsigned __int64)flag << 32);
    if (!mask)
        return false;
    return true;
}

// @ 0x10078170 open 90% regalloc: nearly all of the instructions are here, the values sit elsewhere: the original has def in edi, op in esi and use->src in edx from one load for the whole test, ours spills def and loads op and use->src again; forcing def and op makes other values move and a search over all registers does not converge; the original switches on a copy of op (mov eax, esi), `switch (op)` here gives compares of esi with constants in eax
int __fastcall PpSsaMovIndir(Tuple *t, unsigned, Tuple **out)
{
    unsigned alignment = 1;
    unsigned needed = 1;
    unsigned limit = 2;
    if (tls_850->flags & 0x40)
        limit = 4;
    if (tls_1073c == 1)
        return 0;
    Tuple *dst = t->dst;
    if (!IsReg(dst))
        return 0;
    Tuple *src = t->src;
    if (src->kind != 6 && src->kind != 2)
        return 0;
    if (!IsTracked(dst))
        return 0;
    if (src->block & 0x100)
        return 0;

    int disp = 0;
    unsigned char srcKind = Again(src->kind);
    if (srcKind == 6) {
        if (src->opcode == 0x504)
            return 0;
        if (src->src && IsIntConst(src->src))
            return 0;
        disp = src->field_38;
        if (src->alignment >= 1)
            alignment = src->alignment;
    } else {
        alignment = *((unsigned char *)src->field_24 + 0x30);
    }
    if (PpDstUse(src, t))
        return 0;

    unsigned defNo = dst->field_14 >> 2;
    if (srcKind == 6 && (disp > 0x7f || src->field_2c != 0 || disp < -0x80))
        limit = 1;
    if (Again(tls_114cc[defNo].count) > limit)
        return 0;

    for (unsigned i = 0; i < tls_114cc[defNo].count;) {
        Tuple **sym = UsesOf(defNo)->list[i].def;
        Tuple *use = UsesOf(defNo)->list[i].use;
        Tuple *def = *sym;
        if (def->block & 0x80)
            return 0;
        unsigned op = use->opcode;
        if (op == 0x248 || op == 0x316) {
            unsigned short size = src->size;
            if (src->size == 4 && ((unsigned)use->src->next->next->reg & 0xc0))
                return 0;
            if (src->size == 8 && ((unsigned)use->src->next->next->reg & 0x80))
                return 0;
        }
        if (def->size != src->size)
            return 0;
        if (use->field_2c != t->field_2c)
            return 0;
        if (UsedTwice(use, def))
            return 0;

        Tuple *first = use->src;
        Tuple *other;
        unsigned short size;
        // Read again here: with `op` the compiler builds the tree with constants in registers.
        switch (use->opcode) {
        case 0x2: case 0x3: case 0xa: case 0xf5: case 0x16d: case 0x21b: case 0x29e: case 0x2b5:
            if (!IsReg(use->dst))
                return 0;
            if (def != first->next)
                return 0;
            break;

        case 0x12:
            if (def != first)
                return 0;
            if (!IsIntConst(first->next))
                return 0;
            break;

        case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29:
        case 0x2a: case 0x2b: case 0x2c: case 0x2d: case 0x2e: case 0x2f: case 0x30: case 0x31:
        case 0x76: case 0xf3: case 0xf4: case 0xf6: case 0x163:
        case 0x448: case 0x449: case 0x44a: case 0x44b: case 0x458: case 0x459:
            if (def != first)
                return 0;
            break;

        case 0x32: case 0x2a4:
            if (def == first) {
                Tuple *second = first->next;
                if (!IsReg(second) && !KindMask(Again(second->kind), 0x180))
                    return 0;
            }
            if (def == first->next && !IsReg(first))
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
            if (def != first->next)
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
            size = use->size;
            needed = (unsigned char)(Log2Of(size > 16 ? 32 : 16) + 1);
            // fall through
        case 0x13b: case 0x143: case 0x154: case 0x159: case 0x15e: case 0x15f:
        case 0x32b: case 0x33e: case 0x342: case 0x344: case 0x345:
            if (!IsReg(use->dst))
                return 0;
            break;

        case 0x15b: case 0x15c: case 0x15d: case 0x160: case 0x161: case 0x162:
            break;

        case 0x41e: case 0x41f: case 0x422: case 0x423: case 0x424: case 0x425: case 0x426: case 0x427:
        case 0x42a: case 0x42b: case 0x42e: case 0x42f: case 0x43a: case 0x43b:
            needed = (unsigned char)(log2(16) + 1);
            // fall through
        case 0x420: case 0x421: case 0x428: case 0x429: case 0x42c: case 0x42d: case 0x430: case 0x431:
            if (UsesOf(defNo)->count > 1)
                return 0;
            if (def == first->next)
                other = first->next->next;
            else if (def == first->next->next)
                other = first->next;
            else
                return 0;
            if (!IsReg(other))
                return 0;
            break;

        case 0x44c: case 0x44d: case 0x44e: case 0x44f: case 0x450: case 0x451: case 0x452: case 0x453:
        case 0x454: case 0x455: case 0x456: case 0x457:
            if (UsesOf(defNo)->count > 1)
                return 0;
            if (def == first)
                other = first->next;
            else if (def == first->next)
                other = first;
            else
                return 0;
            if (!IsReg(other))
                return 0;
            break;

        default:
            if (op == 0 || op >= 0x4f5)
                return 0;
            if (Dope(op, 0x20000))
                return 0;
            if (DopeHigh(op, 0x20))
                return 0;
            if (!Dope(op, 0x2000) && !Dope(op, 0x4000) && !Dope(op, 0x80000) && !Dope(op, 0x80000)
                && !Dope(op, 0x80000) && !Dope(op, 0x80000) && !Dope(op, 0x4000000))
                return 0;
            if (Opcode_oprnum[op] < 2)
                return 0;
            if (DopeHigh(op, 0x80)) {
                if (def != first->next->next && !PpSsaCanSwapFMA3Srcs(use, sym))
                    return 0;
                break;
            }
            if ((Dope(op, 0x80000000) || Dope(op, 0x40) || Opcode_oprnum[op] >= 3)
                && !IsIntConst(first->next)) {
                if (def != Again(first->next) && !PpSsaCanSwapSrcs(use, sym))
                    return 0;
                break;
            }
            if (!Dope(op, 0x800))
                return 0;
            if ((use->type & 0x1f000) == 0x5000 && !(tls_850->flags & 0x40))
                return 0;
            if (def != first)
                return 0;
            break;
        }

        if (MscOpcodeFaultsIfNot16ByteAligned(use->opcode)) {
            unsigned vector = (unsigned char)(log2(16) + 1);
            if (needed <= vector)
                needed = vector;
        }
        if (alignment < needed)
            return 0;
        if (PpSsaDefInRange(t->next, use->prev, src))
            return 0;
        if (UsesOf(defNo)->list[i].def == sym)
            i++;
    }

    for (unsigned j = 0; j < tls_114cc[defNo].count;) {
        Tuple **sym = UsesOf(defNo)->list[j].def;
        PpSsaTupReplaceSrc(UsesOf(defNo)->list[j].use, *sym, src);
        if (UsesOf(defNo)->list[j].def == sym)
            j++;
    }
    *out = t->next;
    PpSsaTupRemove(t);
    return 1;
}
