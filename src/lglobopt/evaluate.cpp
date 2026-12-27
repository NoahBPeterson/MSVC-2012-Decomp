// build: ltcg
// Track whether a block has dirty upper halves of vector registers.
enum tagMEMPOOL { POOL_1 = 1 };
struct tagBV { void *bits; unsigned char pool; };
struct tagSYM {
    char pad[0x20];
    unsigned number;                         // 0x20
    char pad_24[0x40];
};
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &t) : bits(t.bits) {}
    unsigned short Size() const { return SizeOf(bits); }
    unsigned Kind() const { return KindOf(bits); }
    static unsigned short SizeOf(unsigned bits) { return bits & 0xfff; }
    static unsigned KindOf(unsigned bits) { return (bits >> 12) & 31; }
    static bool EquivType(const TupleType &, const TupleType &);
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags;
    char pad_e[2];
    TupleType type;
    int field_14;                            // 0x14
    Tuple *prev;
    char pad_1c[12];
    tagSYM *sym;                             // 0x28
    Tuple *field_2c;                         // 0x2c
    Tuple *src, *dst;
    static void Remove(Tuple *, int);
    static void Free(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeInstr(unsigned long, TupleType, void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeReg(unsigned long, TupleType, tagSYM *, tagSYM *);
    static Tuple *MakeRegSet(tagBV *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
};
struct tagBLOCK { char pad[0xc]; int field_c; char pad_10[0xc]; Tuple *first, *last; };
struct tagBlkInfo { char pad[0xc]; int hasXmmDef; };

// LTCG drops the unused removal mode.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

static __forceinline bool WideReg(Tuple *op)
{
    if (op->kind != 1)
        return false;
    tagSYM *sym = op->sym;
    return ((sym->number >= 0x70 && sym->number <= 0x7f) ||
            (sym->number >= 0x90 && sym->number <= 0x15f)) && op->type.Size() > 16;
}

extern const TupleType g_103fa2c0;
extern TupleType g_103fa2b8;
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad[0x3b];
    unsigned returnType;                    // 0x3b
    char pad_3f[5];
    unsigned long returnSize;               // 0x44
};
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *symbol; };
// The thread's block, by offset. The name sorts first, so the link puts it at offset 0.
struct ThreadBlock {
    char field_0[0xdccc];
    tagFUNC *func;                           // 0xdccc
    char field_dcd0[0x113f4 - 0xdcd0];
    tagSYM *regs;                            // 0x113f4
};
extern __declspec(thread) ThreadBlock tls_0;
extern const TupleType g_103fa2b4, g_103fa2ac;
extern TupleType g_103fa2b0;
TupleType p2type(unsigned, unsigned long, unsigned short, unsigned short);

// Accessors with an assertion (accessors.h): the original reads these again at each use.
static __forceinline tagSYM *Register(unsigned number)
{
    ThreadBlock *block = &tls_0;
    __assume(block != 0);
    tagSYM *sym = &block->regs[number];
    __assume(sym != 0);
    return sym;
}

static __forceinline unsigned ReturnKind()
{
    ThreadBlock *block = &tls_0;
    __assume(block != 0);
    return block->func->symbol->returnType & 31;
}

static __forceinline unsigned long ReturnSize()
{
    ThreadBlock *block = &tls_0;
    __assume(block != 0);
    return block->func->symbol->returnSize;
}

static __forceinline bool AnyWideReg(Tuple *op)
{
    for (; op; op = op->next)
        if (WideReg(op))
            return true;
    return false;
}

static __forceinline void InsertClear(Tuple *t, tagBV *&set)
{
    Tuple *clear = Tuple::MakeInstr(0x3eb, g_103fa2c0, Tuple::InsertBefore, t);
    for (unsigned r = 0x80; r <= 0x8f; ++r)
        Tuple::AppendDst(clear, Tuple::MakeReg(0x4fb, g_103fa2b8, Register(r), Register(r)));
    if (!set) {
        set = BvAllocPbv(POOL_1);
        set->pool = 1;
        for (unsigned r = 0x70; r <= 0x7f; ++r)
            SbvSetBit(set, r);
    }
    Tuple::AppendSrc(clear, Tuple::MakeRegSet(set));
}

extern const TupleType g_103e7370, g_103e736c, g_103e7368;

static __forceinline bool WideType(const TupleType &type, const TupleType &a,
                                   const TupleType &b, const TupleType &c)
{
    return (TupleType::EquivType(type, a) || TupleType::EquivType(type, b) ||
            TupleType::EquivType(type, c) || (type.Kind() == 12 && type.Size() <= 16) ||
            (type.Kind() == 13 && type.Size() <= 16) || (type.Kind() == 14 && type.Size() <= 16))
           && type.Size() > 16;
}

// The return type of the function being compiled. WideType written out: the original reads the packed word once,
// right after the first comparison, and keeps it for all the later tests.
static __forceinline bool WideReturn()
{
    unsigned long size = ReturnSize(); // read before the kind
    unsigned kind = ReturnKind();
    TupleType type = p2type(kind, size, 0, 0);
    bool same = TupleType::EquivType(type, g_103fa2b4);
    unsigned bits = type.bits;
    return (same || TupleType::EquivType(type, g_103fa2b0) || TupleType::EquivType(type, g_103fa2ac) ||
            (TupleType::KindOf(bits) == 12 && TupleType::SizeOf(bits) <= 16) ||
            (TupleType::KindOf(bits) == 13 && TupleType::SizeOf(bits) <= 16) ||
            (TupleType::KindOf(bits) == 14 && TupleType::SizeOf(bits) <= 16))
           && TupleType::SizeOf(bits) > 16;
}

static __forceinline bool WideResult(Tuple *t)
{
    Tuple *dst = t->dst;
    return WideType(t->type, g_103e7370, g_103e736c, g_103e7368) || (dst && WideReg(dst));
}

// The two groups of cases leave the switch differently (`continue` and `break`): the original has a block of its own
// where the paths through the first case and the default meet.
// @ 0x1021e6e0 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; reg _t$1 edi; reg _dst$1 ebx; cse L11#21 off; cse L13#8 off; cse L17#21 off; prio _set$1 91
int LgoEvaluateUpperBits(tagBLOCK *blk, tagBlkInfo *info, int dirty)
{
    tagBV *set = 0;
    Tuple *pending = 0;
    Tuple *end = blk->last;
    for (Tuple *t = blk->first->next, *next; t != end; t = next) {
        next = t->next;
        switch (t->opcode) {
        case 0x18:
            pending = 0;
            if (dirty) {
                if (!WideResult(t))
                    dirty = 0;
                if (!AnyWideReg(t->src->next))
                    InsertClear(t, set);
                continue;
            }
            if (WideResult(t)) {
                dirty = 1;
                continue;
            }
            // A narrow call result still passes through the definition check.
        default:
            if (!dirty && (t->flags & 1)) {
                if (WideType(t->type, g_103e7370, g_103e736c, g_103e7368) || AnyWideReg(t->dst))
                    dirty = 1;
            }
            break;
        case 0x103:
            if (!blk->field_c && dirty) {
                for (Tuple *op = t->src->next; ; op = op->next) {
                    if (!op) {
                        InsertClear(t, set);
                        return 0;
                    }
                    if (WideReg(op))
                        break;
                }
            }
            break;
        case 0x3ea:
            if (!dirty && pending)
                Tuple::Remove(pending, 0);
            pending = t == pending ? pending : 0;
            dirty = 0;
            continue;
        case 0x3eb:
            if (!dirty)
                Tuple::Remove(t, 0);
            else {
                pending = t;
                dirty = 0;
            }
            continue;
        case 0x592:
            for (Tuple *op = t->field_2c; op; op = op->next)
                if (WideReg(op)) {
                    dirty = 1;
                    break;
                }
            break;
        case 0x82: case 0x212: case 0x597:
            if (dirty && !WideReturn()) {
                InsertClear(t, set);
                return 0;
            }
            return dirty;
        }
    }
    return dirty;
}
