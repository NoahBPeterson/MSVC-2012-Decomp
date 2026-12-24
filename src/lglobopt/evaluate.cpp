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
    unsigned short Size() const { return bits & 0xfff; }
    unsigned Kind() const { return (bits >> 12) & 31; }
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
    return ((op->sym->number >= 0x70 && op->sym->number <= 0x7f) ||
            (op->sym->number >= 0x90 && op->sym->number <= 0x15f)) && op->type.Size() > 16;
}

// The same test where the original reads the number again for each comparison (volatile gives that).
static __forceinline bool WideRegReread(Tuple *op)
{
    if (op->kind != 1)
        return false;
    volatile tagSYM *sym = op->sym;
    return ((sym->number >= 0x70 && sym->number <= 0x7f) ||
            (sym->number >= 0x90 && sym->number <= 0x15f)) && op->type.Size() > 16;
}

extern const TupleType g_103fa2b8, g_103fa2c0;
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
extern __declspec(thread) ThreadBlock AllThreadData;
extern const TupleType g_103fa2b4, g_103fa2b0, g_103fa2ac;
TupleType p2type(unsigned, unsigned long, unsigned short, unsigned short);

// Accessors with an assertion (accessors.h): the original reads these again at each use.
static __forceinline tagSYM *Register(unsigned number)
{
    ThreadBlock *block = &AllThreadData;
    __assume(block != 0);
    tagSYM *sym = &block->regs[number];
    __assume(sym != 0);
    return sym;
}

static __forceinline unsigned ReturnKind()
{
    ThreadBlock *block = &AllThreadData;
    __assume(block != 0);
    return block->func->symbol->returnType & 31;
}

static __forceinline unsigned long ReturnSize()
{
    ThreadBlock *block = &AllThreadData;
    __assume(block != 0);
    return block->func->symbol->returnSize;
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

static __forceinline bool WideResult(Tuple *t)
{
    Tuple *dst = t->dst;
    return WideType(t->type, g_103e7370, g_103e736c, g_103e7368) || (dst && WideRegReread(dst));
}

// @ 0x1021e6e0 open 90% regalloc: 93% with conv p2type dead 3,4, reg _t edi, _dirty ecx, _pending and _type esi, _op ecx, _dst ebx, and _set spilled; left: the registers in the three inlined copies of InsertClear, where the original keeps 0x70 in ebx apart from their loop counters (one web here), and the frame, 0x20 for 0x1c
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
                if (!WideResult(t)) {
                    dirty = 0;
                    Tuple *op = t->src->next;
                    while (op && !WideRegReread(op))
                        op = op->next;
                    if (!op)
                        InsertClear(t, set);
                }
                break;
            }
            if (WideResult(t)) {
                dirty = 1;
                break;
            }
            // A narrow call result still passes through the definition check.
        default:
            if (!dirty && (t->flags & 1)) {
                if (WideType(t->type, g_103e7370, g_103e736c, g_103e7368))
                    dirty = 1;
                else {
                    for (Tuple *op = t->dst; op; op = op->next)
                        if (WideReg(op)) {
                            dirty = 1;
                            break;
                        }
                }
            }
            break;
        case 0x103:
            if (!blk->field_c && dirty) {
                Tuple *op = t->src->next;
                while (op && !WideReg(op))
                    op = op->next;
                if (!op) {
                    InsertClear(t, set);
                    return 0;
                }
            }
            break;
        case 0x3ea:
            if (!dirty && pending)
                Tuple::Remove(pending, 0);
            pending = pending == t ? pending : 0;
            dirty = 0;
            break;
        case 0x3eb:
            if (!dirty)
                Tuple::Remove(t, 0);
            else {
                pending = t;
                dirty = 0;
            }
            break;
        case 0x592:
            for (Tuple *op = t->field_2c; op; op = op->next)
                if (WideReg(op)) {
                    dirty = 1;
                    break;
                }
            break;
        case 0x82: case 0x212: case 0x597:
            if (dirty) {
                TupleType type = p2type(ReturnKind(), ReturnSize(), 0, 0);
                if (!WideType(type, g_103fa2b4, g_103fa2b0, g_103fa2ac)) {
                    InsertClear(t, set);
                    return 0;
                }
            }
            return dirty;
        }
    }
    return dirty;
}
