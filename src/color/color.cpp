// build: ltcg /Zc:wchar_t-
// Spilling one global register across the old allocator's live blocks.
struct tagBV { void *head; unsigned char pool; };
struct tagBLOCK;
struct tagSYM;

enum tagMEMPOOL { MEMPOOL_9 = 9 };

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short Size() const { return (unsigned short)bits & 0xfff; }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_0e[2];
    TupleType type;
    char pad_14[4];
    Tuple *prev;
    unsigned flags2;
    unsigned short line, field_22;
    tagSYM *sym;
    tagSYM *reg;
    char pad_2c[4];
    Tuple *src, *dst;

    static void Free(Tuple *);
    static void Remove(Tuple *, int);
    static Tuple *ChangeToSym(Tuple *);
    static Tuple *MakeTmpReg(TupleType);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *Volatilize(Tuple *, int);
    static Tuple *ReplaceDstVolatile(Tuple *, Tuple *, int, Tuple *, int);
    static Tuple *ReplaceDst(Tuple *, Tuple *, Tuple *);
};

struct tagSYM {
    TupleType type;
    char pad_04[4];
    unsigned char kind, flags;
    char pad_0a[0xa];
    tagSYM *real;                             // 0x14
    Tuple *def;
    char pad_1c[4];
    unsigned long bit;
    char pad_24[4];
    int field_28;
    tagBLOCK *first, *last;
};

struct tagBLOCK {
    tagBLOCK *next;
    char pad_04[0x14];
    unsigned flags;
    Tuple *first, *last;
    char pad_24[0x24];
    tagBV *bv48, *bv4c, *bv50;
};

struct tagFUNC {
    char pad_00[0x48];
    unsigned baseLine;
};

struct CContext {
    char pad_8[0xca14];
    tagBV *pending;                           // 0xca1c
    char pad_ca20[0x1290];
    unsigned absoluteLine;                    // 0xdcb0
    char pad_dcb4[8];
    unsigned line;                            // 0xdcbc
};
struct ThreadBlock {
    int field_0[2];
    CContext context;                         // 0x08
};
__declspec(thread) ThreadBlock tls_0;

extern const int RegClass[];
void __declspec(noreturn) assert(const unsigned short *, int);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
tagBV *BvAllocPbv(tagMEMPOOL);
Tuple *GrgChangeRegToImmed(Tuple *, Tuple *, tagSYM *);
Tuple *SduRemoveNoEffect(Tuple *, int);
unsigned long LoMoveOpcode(TupleType);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
void LoLegalize(Tuple *);
Tuple *MscFixUpAlignmentAndSizeMismatch(Tuple *);
void ColRemoveGlobregFromHashTable(tagSYM *, int);

// The linked version discards the second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// Accessors that state the kind of their operand (__assume). c2 then reads the field at every use, as the original does.
static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t->flags & 1);
    return t->line;
}

// A copy by value: the operand is stored before the next one is loaded.
static __forceinline void SetType(Tuple *opr, TupleType type)
{
    opr->type = type;
}

// As SetLine, with the checked read for the store and the test.
static __forceinline void SetCheckedLine(tagFUNC *func, Tuple *t)
{
    tls_0.context.line = LineOf(t);
    if (LineOf(t))
        tls_0.context.absoluteLine = t->line + func->baseLine;
}

static __forceinline void SetLine(tagFUNC *func, Tuple *t)
{
    tls_0.context.line = t->line;
    if (t->line)
        tls_0.context.absoluteLine = t->line + func->baseLine;
}

static __forceinline tagSYM *RegOf(Tuple *opr)
{
    __assume(opr->kind == 1);
    return opr->reg;
}

template<class T> static __forceinline unsigned short SizeOf(T *sym)
{
    __assume(sym != 0);
    return sym->type.Size();
}

static __forceinline void DropDefinition(Tuple *t, Tuple *dst, tagBLOCK *block)
{
    for (Tuple *src = t->src; src; src = src->next) {
        if (src->kind != 1)
            continue;
        if (RegOf(src)->kind == 3 && RegOf(src)->def) {
            SduRemoveNoEffect(RegOf(src)->def, 0);
        } else if (RegOf(src)->kind == 2 && !RegOf(src)->real &&
                   RegClass[dst->type.BaseType()] == RegClass[src->type.BaseType()]) {
            if (!tls_0.context.pending) {
                tagBV *set = BvAllocPbv(MEMPOOL_9);
                set->pool = 9;
                tls_0.context.pending = set;
            }
            SbvSetBit(tls_0.context.pending, RegOf(src)->bit);
            RegOf(src)->flags |= 2;
            block->flags |= 0x40000;
        }
    }
    Tuple::Remove(t, 0);
    block->flags |= 0x80000;
}

static __forceinline void SpillReferences(tagFUNC *func, tagSYM *sym)
{
    int needLegal = 0;
    int needFix = 0;
    unsigned long bit = sym->bit;
    for (tagBLOCK *block = sym->first;; block = block->next) {
        if (!SbvTestBit(block->bv50, bit))
            continue;
        SbvClrBit(block->bv50, bit);
        SbvClrBit(block->bv48, bit);
        SbvClrBit(block->bv4c, bit);
        Tuple *next;
        for (Tuple *t = block->first; t != block->last; t = next) {
            if (t->flags & 1) {
                if (t->opcode == 0x518) {
                    next = t->next;
                    if (t->dst->reg == sym)
                        Tuple::Remove(t, 0);
                    continue;
                }
                if (t->opcode == 0x519) {
                    next = t->next;
                    if (t->src->reg == sym)
                        Tuple::Remove(t, 0);
                    continue;
                }

                for (int pass = 0; pass < 2; ++pass) {
                    for (Tuple *p = !pass ? t->dst : t->src; p; p = p->next) {
                        if (p->kind != 1 || p->reg != sym)
                            continue;
                        if (p->sym->kind == 0xd) {
                            p = GrgChangeRegToImmed(t, p, p->sym);
                            continue;
                        }
                        if (!pass && p->prev && sym->field_28 == 1) {
                            DropDefinition(t, p, block);
                            return;
                        }
                        if (p->flags2 & 0x80)
                            needLegal = 1;
                        else if (p->flags2 & 0x20000)
                            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 0x1ac);
                        else
                            needFix = 1;

                        Tuple::ChangeToSym(p);
                        if (SizeOf(p->sym) < SizeOf(p) && !pass) {
                            SetCheckedLine(func, t);
                            Tuple *tmp = Tuple::MakeTmpReg(p->type);
                            tmp->sym->def = t;
                            Tuple *move = Tuple::MakeUnary(LoMoveOpcode(p->type), p->sym->type,
                                                           p, tmp, Tuple::InsertAfter, t);
                            if (p->flags2 & 0x100) {
                                Tuple::Volatilize(move, 0);
                                // The old destination is volatile, the new temporary is private.
                                p = Tuple::ReplaceDstVolatile(t, p, 1, tmp, 0);
                            } else {
                                p = Tuple::ReplaceDst(t, p, tmp);
                            }
                            SetType(move->dst, move->type);
                            SetType(move->src, move->type);
                            move->src->sym = SymMakeEquiv(move->src->sym, move->type, move->type.Size(), 0);
                        }
                    }
                }
                if (needLegal) {
                    needLegal = 0;
                    SetLine(func, t);
                    LoLegalize(t);
                    block->flags |= 0x80000;
                }
                if (needFix) {
                    needFix = 0;
                    SetLine(func, t);
                    LoLegalize(t);
                    t = MscFixUpAlignmentAndSizeMismatch(t);
                    block->flags |= 0x80000;
                }
            }
            next = t->next;
        }
        if (block == sym->last)
            break;
    }
}

// @ 0x101b7860 forced speed off; conv ?ReplaceDstVolatile@Tuple@@SIPAV1@PAV1@0H0H@Z dead=2,4; prio _sym$1 44; reg _tmp$1#1 edx; reg t946 eax; reg t932 cx; reg t933 ax; order 9 8 < 6
// The walk is a helper of its own: its early return and its end share the one call that removes sym from the table.
void __fastcall ColSpill(tagFUNC *func, tagSYM *sym)
{
    SpillReferences(func, sym);
    ColRemoveGlobregFromHashTable(sym, 1);
}
