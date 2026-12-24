// build: ltcg
// Extra compare peephole: folds a compare of a register against a constant into
// the condition code of the instruction that set the flags, then rewrites the
// branch (or other flag user) that consumed them.
#include <stddef.h>

struct tagSYM;
struct tagBLOCK;
struct tagREGION;
struct tagFUNC;

class Tuple;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

// The SSA use record of one definition, at tls_114cc: 12 bytes per definition.
struct SsaDefUses {
    unsigned count;                 // 0x00
    void *list;                     // 0x04
    unsigned field_8;               // 0x08
};

struct tagSYM {
    int field_0;                    // 0x00
    int field_4;                    // 0x04
    union {
        int field_8;
        struct {
            unsigned char opcode;   // 0x08
            unsigned char field_9;
            unsigned char field_a;
            unsigned char field_b;
        };
    };
    union {
        tagSYM *field_c;            // 0x0c
        unsigned char byte_c;
    };
    int field_10;                   // 0x10
    int field_14;                   // 0x14
    Tuple *def;                     // 0x18 the instruction that defines this symbol
    int field_1c;                   // 0x1c
    int number;                     // 0x20 register number
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    int field_30;                   // 0x30
    int field_34;                   // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c
    int field_40;                   // 0x40
    int field_44;                   // 0x44
};

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14 SSA definition number, low bits are flags
    union {
        Tuple *prev;                // 0x18
        Tuple *ud_link;
    };
    union {
        tagBLOCK *block;            // 0x1c
        unsigned operandFlags;
        tagREGION *region;
    };
    unsigned short line;            // 0x20
    union {
        unsigned short field_22;
        unsigned short symbolTag;
    };
    union {
        int field_24;
        tagSYM *sym;                // 0x24
        unsigned short rangeNumber;
    };
    union {
        int field_28;
        tagSYM *reg;                // 0x28
    };
    union {
        int field_2c;
        tagSYM *indirectSym;        // 0x2c
        Tuple *parameters;
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c
    int field_40;                   // 0x40
    int field_44;                   // 0x44

    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall RemoveDst(Tuple *t, Tuple *dst);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    void set_ssa_DefNo(unsigned value);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *a);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a,
                                        Tuple *b, Tuple *c, void (__fastcall *fn)(Tuple *, Tuple *),
                                        Tuple *extra);
    static Tuple *__fastcall MakeExcept(unsigned long code, TupleType type);
    static Tuple *__fastcall FindDef(Tuple *t, Tuple *leaf, Tuple **out);
    static Tuple *__fastcall FindDefSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *__fastcall FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindDstSym(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindSrcRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall FindDstRegInterf(Tuple *t, tagSYM *sym);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static int __fastcall HasBranchLabel(Tuple *t);
    static void __fastcall InvertCBranchCondCode(Tuple *t);
};

int __fastcall LoTupMayTrashCC(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
unsigned long __fastcall MapOpcode(unsigned long op);
unsigned char __fastcall CCPTupCondcode(Tuple *t);
void __fastcall CCPChangeCC(Tuple *t, unsigned char cc);
int __fastcall PpIsTwoDTwoU(Tuple *t);
Tuple *__fastcall PpTestFold(Tuple *t, Tuple *next);
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int flag);
void __fastcall FgRemoveBranch(Tuple *t);
void __fastcall PogoFixCBranch(Tuple *t, unsigned char cc);
void __fastcall PpSsaTupRemove(Tuple *t);
void __fastcall PpSsaTupReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);

extern int tls_index;
extern int FWvmSafe;
extern const unsigned long RegAttrib[];
extern const unsigned char TupCCInverse[];
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) unsigned char *tls_113f4;
extern __declspec(thread) char *tls_114cc;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) int tls_dd28;
extern __declspec(thread) char *tls_850;

// The flags register symbol, and the register-symbol set it belongs to.
static __forceinline tagSYM *FlagsSym()
{
    return (tagSYM *)(tls_113f4 + 0x89e4);
}

// A leaf that names a physical register.
static __forceinline int IsPhysReg(Tuple *leaf)
{
    return leaf->kind == 1 && leaf->reg != 0 && leaf->reg->opcode == 1
        && (RegAttrib[leaf->reg->number] & 4) != 0;
}

// The leaf is a register or memory operand the allocator may look at.
static __forceinline int IsRegOrMemLeaf(Tuple *leaf)
{
    return ((1 << leaf->kind) & 6) != 0 || ((1 << leaf->kind) & 0x60) != 0;
}

// How many uses the definition with this number has.
static __forceinline unsigned SsaUseCount(Tuple *t)
{
    return ((SsaDefUses *)tls_114cc)[(unsigned)t->field_14 >> 2].count;
}

// A register or memory operand, not a physical register, with a link to its definition.
static __forceinline int IsLinkedLeaf(Tuple *leaf)
{
    return IsRegOrMemLeaf(leaf) && !IsPhysReg(leaf) && leaf->prev != 0;
}

// The same, and nothing but the link uses it.
static __forceinline int UsableLeaf(Tuple *leaf)
{
    return IsLinkedLeaf(leaf) && SsaUseCount(leaf) <= 1;
}

static __forceinline int FoldingAllowed()
{
    return tls_dcf4 != 0 && FWvmSafe == 0;
}

static __forceinline int IsIntConst(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    return kind == 7;
}

static __forceinline __int64 &IntValue(Tuple *leaf)
{
    return *(__int64 *)&leaf->field_28;
}

// Whether the instruction writes the operand, or a register its address is made of.
static __forceinline int MayWriteLeaf(Tuple *def, Tuple *leaf)
{
    if (!FoldingAllowed())
        return 1;
    Tuple *base = 0;
    Tuple *index = 0;
    if (leaf->kind == 6) {
        base = leaf->src;
        index = leaf->dst;
    }
    for (Tuple *dst = def->dst; dst != 0; dst = dst->next) {
        if (ItfPartialInterf(dst, leaf))
            return 1;
        if (base != 0 && ItfPartialInterf(dst, base))
            return 1;
        if (index != 0 && ItfPartialInterf(dst, index))
            return 1;
    }
    return 0;
}

// field_28 is a register's first bit and field_24 its width.
static __forceinline int RegsOverlap(tagSYM *a, tagSYM *b)
{
    return a == b || (a->field_28 < b->field_24 + b->field_28 && b->field_28 < a->field_24 + a->field_28);
}

static __forceinline int RegContains(tagSYM *outer, tagSYM *inner)
{
    return outer->field_28 <= inner->field_28
        && outer->field_24 + outer->field_28 >= inner->field_24 + inner->field_28;
}

// @ 0x100b17c0 open 88% layout: profile-split block order and 619 cold bytes; the whole body is reconstructed
Tuple *__fastcall PpExtraCompare(Tuple *t, tagSYM **pend, int a, int b, int *out)
{
    Tuple *next = t->next;
    Tuple *flagDst = 0;
    Tuple *saved = 0;
    char haveSaved = 0;
    char isPow2 = 0;
    int isZero = 0;
    Tuple *setter = 0;
    Tuple *resultDst;

    *out = 0;
    if (!FoldingAllowed())
        return next;
    Tuple *tsrc = t->src;
    if (((1 << tsrc->kind) & 6) == 0)
        return next;
    if (LoTupMayTrashCC(t))
        return next;

    // The compare is with zero, or tests one bit.
    char isConst = IsIntConst(tsrc->next);
    if (isConst) {
        if (IntValue(tsrc->next) > 0 && ((IntValue(tsrc->next) - 1) & IntValue(tsrc->next)) == 0)
            isPow2 = 1;
        if (IntValue(tsrc->next) == 0)
            isZero = 1;
    }
    if (b != 0 && (!isConst || isPow2))
        return next;

    // Walk back to the instruction that set the flags, or made the operand.
    Tuple *def;
    for (def = t->prev;; def = def->prev) {
        unsigned char kind = def->kind;
        if (kind == 0x1a || kind == 0x19 || (kind == 0x14 && def->opcode == 0x58f)
            || (kind == 0x15 && def->opcode == 0x555))
            break;
        if ((def->flags & 1) == 0)
            continue;
        if (LoTupMayTrashCC(def))
            return next;
        flagDst = Tuple::FindDstRegInterf(def, FlagsSym());
        if (flagDst != 0)
            break;
        if (!haveSaved && (resultDst = Tuple::FindDstSym(def, tsrc->sym)) != 0) {
            if (def->opcode != 0x13b)
                break;
            if (Tuple::CmpLeafs(resultDst, tsrc) != 0 && Tuple::CmpLeafs(def->src, tsrc) != 0)
                break;
            haveSaved = 1;
            saved = def->src;
        } else if (MayWriteLeaf(def, saved != 0 ? saved : tsrc)) {
            break;
        }
        if (Tuple::FindSrcRegInterf(def, FlagsSym()) != 0)
            break;
    }

    unsigned op = def->opcode;
    switch (op) {
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x126:
    case 0x4eb:
    case 0x4ee:
    case 0x51b:
        return next;
    }
    switch (op) {
    case 0x121:
    case 0x4ea:
    case 0x4ed:
        if (b != 0)
            return next;
        isPow2 = 0;
        break;
    default:
        if (!isConst)
            return next;
        if (IntValue(t->src->next) != 0 && !isPow2)
            return next;
        if (flagDst != 0) {
            if (isPow2) {
                if (op != 0xa)
                    return next;
                if (Tuple::CmpLeafs(t->src->next, def->src->next) != 0)
                    return next;
                if (b != 0)
                    return 0;
            }
        } else {
            if (op < 0x276 || op > 0x285) {
                if (b == 0)
                    return next;
                if (op != 0x160)
                    return next;
                if (!isZero)
                    return next;
                saved = def->src;
                if (!IsLinkedLeaf(saved))
                    return next;
                Tuple *link = saved->prev;
                if (link == 0 || (link->field_14 & 3) != 2)
                    return next;
                haveSaved = 1;
                setter = link->prev;
                if (!UsableLeaf(setter->dst))
                    return next;
                if (!UsableLeaf(def->dst))
                    return next;
                if ((unsigned)setter->opcode < 0x276 || (unsigned)setter->opcode > 0x285)
                    return next;
                def = setter;
            }
            if (isPow2)
                return next;
        }
        break;
    }

    // The instruction has to make what the compare reads.
    if (haveSaved) {
        Tuple *made;
        switch (def->opcode) {
        case 0x121:
        case 0x4ea:
        case 0x4ed:
            made = def->dst->next;
            break;
        default:
            made = def->dst;
            break;
        }
        if (Tuple::CmpLeafs(saved, made) != 0)
            return next;
    } else {
        switch (def->opcode) {
        case 0x126:
        case 0x2b2:
        case 0x4eb:
        case 0x4ee:
            resultDst = def->dst;
            break;
        default:
            resultDst = Tuple::FindDstSym(def, tsrc->sym);
            break;
        }
        if (Tuple::CmpLeafs(resultDst, tsrc) != 0)
            return next;
    }

    // The instruction that reads the compare's flags.
    Tuple *user;
    for (user = t->next; user->kind != 0x1a; user = user->next) {
        if ((user->flags & 1) != 0 && Tuple::FindSrcSym(user, t->dst->sym) != 0)
            break;
    }
    if (user->kind == 0x1a)
        return next;
    if (user->opcode == 0x10a || user->opcode == 0x10b)
        return next;
    if (isPow2) {
        if (user->opcode != 0xff)
            return next;
        unsigned char userCC = user->condition & 0x1f;
        if (userCC != 1 && userCC != 2)
            return next;
        if (b != 0)
            return next;
        *out = 1;
        Tuple::InvertCBranchCondCode(user);
        if (tls_1073c != 0)
            PogoFixCBranch(user, TupCCInverse[user->condition & 0x1f]);
    }
    Tuple *flagSrc = Tuple::FindSrcRegInterf(user, FlagsSym());
    unsigned char cc = CCPTupCondcode(user);

    switch ((unsigned)def->opcode) {
    case 0xf:
    case 0x10:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x18:
    case 0x76:
    case 0xf3:
    case 0xf4:
    case 0xf5:
    case 0xf6:
    case 0x10a:
    case 0x10b:
    case 0x163:
    case 0x200:
    case 0x203:
    case 0x215:
    case 0x216:
    case 0x289:
    case 0x28b:
        return next;

    case 0xa:
    case 0x16d:
    case 0x2a4:
    case 0x2b5:
        break;

    case 0x121:
    case 0x4ea:
    case 0x4ed: {
        // A compare of the high half: the low half has to be compared as well.
        if (cc != 1 && cc != 2)
            return next;
        if (a == 0 || b != 0)
            return next;
        setter = flagSrc->sym->def;
        Tuple *copy = Tuple::FindDef(def, def->src->next->next, 0);
        if (copy->opcode != 0x13b)
            return next;
        Tuple *other = setter->src->next;
        if (Tuple::CmpLeafs(copy->src, other) != 0)
            return next;
        if (other->kind == 2 && (other->sym->field_9 & 2) != 0)
            return next;
        Tuple *first = Tuple::FindDefSym(setter, setter->src->sym, 0);
        if (Tuple::CmpLeafs(def->dst->next, first->src) != 0)
            return next;
        break;
    }

    case 0x276: case 0x277: case 0x278: case 0x279:
    case 0x27a: case 0x27b: case 0x27c: case 0x27d:
    case 0x27e: case 0x27f: case 0x280: case 0x281:
    case 0x282: case 0x283: case 0x284: case 0x285: {
        // A flag stored in a register: use the flags it was made from.
        if (a == 0)
            return next;
        Tuple *flagLeaf;
        if (b != 0) {
            if (haveSaved && (setter == 0 || !UsableLeaf(setter->dst)))
                return next;
            if (!UsableLeaf(def->dst))
                return next;
            flagLeaf = def->src;
            if (!IsLinkedLeaf(flagLeaf) || SsaUseCount(flagLeaf->prev) != 1)
                return next;
        } else {
            flagLeaf = def->src;
            if (((1 << flagLeaf->kind) & 6) == 0)
                return next;
            if (haveSaved || flagLeaf->sym->def == 0)
                return next;
        }
        if (((1 << def->dst->kind) & 6) == 0)
            return next;
        tagSYM *stored = def->dst->sym;
        if (stored->opcode != 3 || stored->def != 0)
            return next;
        if (b == 0 && (stored->field_c->field_40 != 1 || stored->field_c->field_44 != 1))
            return next;
        if (cc != 1 && cc != 2)
            return next;
        unsigned char storedCC = CCPTupCondcode(def);
        if (cc == 1)
            storedCC = TupCCInverse[storedCC];
        Tuple *store = def;
        if (b != 0) {
            Tuple *link = def->src->prev;
            if (link == 0 || (link->field_14 & 3) != 2)
                return next;
            def = link->prev;
        } else {
            def = flagLeaf->sym->def;
        }
        if (store->src->next != 0)
            return next;
        *out = 1;
        if (b == 0)
            Tuple::Remove(store, 0);
        flagDst = Tuple::FindDstRegInterf(def, FlagsSym());
        resultDst = 0;
        cc = storedCC;
        break;
    }

    case 0x21a:
    case 0x288:
    case 0x28a:
        // A shift leaves the flags alone when its count is zero.
        if (!IsIntConst(def->src->next))
            return next;
        if (def->src->next->field_28 <= 0 || def->src->next->field_28 >= 0x20)
            return next;
        if (def->src->next->field_28 != 1 && *(unsigned short *)(tls_850 + 0x35c) != 1)
            return next;
        // fall through
    default: {
        if (b != 0)
            return next;
        tagSYM *flag = flagSrc->reg;
        if ((unsigned)flag->number >= 0x162 && (unsigned)flag->number <= 0x163)
            return next;
        if (flag->number == 0x164) {
            cc = (cc != 3) + 0xb;
            break;
        }
        if (!RegsOverlap(flag, (tagSYM *)(tls_113f4 + 0x8d68))) {
            if (!RegContains(flagDst->reg, flag))
                return next;
            break;
        }
        // The overflow flag is clear after a compare with zero.
        switch (cc) {
        case 7:
            if (user->kind != 0x11 || !Tuple::HasBranchLabel(user))
                return next;
            if (user == next)
                next = user->next;
            if (tls_1073c != 0)
                PogoTupCondToUncondBranch(user, 0);
            *pend = 0;
            FgRemoveBranch(user);
            return next;
        case 8:
            cc = 2;
            break;
        case 9:
            cc = 1;
            break;
        default: {
            if (user->kind != 0x11 || !Tuple::HasBranchLabel(user))
                return next;
            Tuple *target = *(Tuple **)((char *)user->src->sym + 0x37);
            next = user->next;
            if (tls_1073c != 0)
                PogoTupCondToUncondBranch(user, 1);
            FgRemoveBranch(user);
            Tuple::MakeBranch(0x103, 0, target, 0, 0, Tuple::InsertBefore, next);
            *pend = 0;
            return next;
        }
        }
        break;
    }
    }

    if (cc == 0)
        return next;
    *out = 1;
    CCPChangeCC(user, cc);
    if (b != 0) {
        Tuple *copy = Tuple::Copy(flagDst, MEMPOOL_DEFAULT);
        copy->field_14 &= ~3;
        copy->set_ssa_DefNo(0);
        copy->prev = flagDst;
        PpSsaTupReplaceSrc(user, flagSrc, copy);
    } else {
        flagDst->sym = flagSrc->sym;
        *pend = flagSrc->sym;
    }
    if (tls_dd28 != 0)
        flagDst->sym->def = def;
    if (b != 0)
        PpSsaTupRemove(t);
    else
        Tuple::Remove(t, 0);

    // Nobody else reads the result: drop it.
    if (!haveSaved && a != 0 && b == 0 && resultDst != 0 && PpIsTwoDTwoU(resultDst)) {
        if (resultDst->kind == 1 && resultDst->reg != 0 && resultDst->reg->opcode == 1) {
            resultDst->sym = resultDst->reg;
        } else if (def->opcode == 0xa && resultDst->next == flagDst && flagDst->next == 0) {
            Tuple::RemoveDst(def, resultDst);
        } else if (((1 << resultDst->kind) & 6) != 0 && resultDst->sym->def != 0) {
            Tuple *except = Tuple::MakeExcept(0x577, resultDst->type);
            Tuple::AppendSrc(except, resultDst);
            Tuple::InsertAfter(def, except);
            except->flags |= 0x10;
        }
    }

    // A subtraction with only the flags left is a compare.
    if (def->opcode == 0xa && def->dst == flagDst && flagDst->next == 0 && b == 0) {
        def->opcode = MapOpcode(0x2a4);
        if (tls_1073c != 1)
            next = PpTestFold(def, next);
    }
    return next;
}
