// build: ltcg /Zc:wchar_t-
// Subsumption and recalculation in the old register allocator.
struct tagFUNC;
struct tagBLOCK;
struct tagDEFLIST;
struct tagBV {
    void *head;
    unsigned char pool;
};
enum tagMEMPOOL { Permanent = 0, Scratch = 9 };
class Tuple;

// The original color_main subset stops before the pseudo's saved use.
struct tagSYM {
    char pad_0[8];
    unsigned char kind, flags;
    char pad_a[2];
    tagSYM *root, *nextEquiv, *phys;
    Tuple *def;
    char pad_1c[4];
    unsigned long bit;
    int size;
    char pad_28[4];
    tagBLOCK *first, *last;
    char pad_34[0xc];
    Tuple *recalc;
    char pad_44[0x18];
    Tuple *useInstr, *use;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char pad_e[2];
    unsigned type;
    char pad_14[4];
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line, field_22;
    union { tagSYM *sym; unsigned char splitFlags; };
    union { tagSYM *reg; tagBV *split; };
    char pad_2c[4];
    Tuple *src, *dst;
    static Tuple *FindUseSym(Tuple *, tagSYM *, Tuple **);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void InsertBefore(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void Free(Tuple *);
};
struct tagDEFLIST {
    tagDEFLIST *next;
    Tuple *tuple;
};
struct tagARC {
    tagARC *nextSucc, *nextPred;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    tagBLOCK *next;
    char pad_4[4];
    tagARC *pred;
    char pad_c[0xc];
    unsigned flags;
    Tuple *first, *last;
    char pad_24[0x1c];
    tagBV *physIn, *physOut, *liveIn, *liveOut;
};

int ItfPartialInterf(Tuple *, Tuple *);
void SymSetSyDef(tagSYM *, Tuple *);
void __declspec(noreturn) __fastcall assert(const unsigned short *, int);

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
void SbvFree(tagBV *);
tagBV *SbvCreateFrom(tagBV *);
void SbvMinus(tagBV *, tagBV *);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned char SbvAnyCommon(tagBV *, tagBV *);
unsigned long SbvCount(tagBV *);
tagDEFLIST *ColGetNewDefList();
void ColFreeDefLists(tagDEFLIST *);
Tuple *GrgChangeRegToImmed(Tuple *, Tuple *, tagSYM *);
tagBLOCK *ColGetInstrBlock(Tuple *);

enum { LastUse = 0x4000, Changed = 0x40000 };

// From regasg/lists.cpp: the link sees that these two write nothing.
__declspec(noinline) Tuple *RegFindInDstList(tagSYM *sym, Tuple *t)
{
    for (Tuple *u = t->dst; u; u = u->next)
        if (u->kind == 1 && u->reg == sym)
            return u;
    return 0;
}

__declspec(noinline) Tuple *RegFindInSrcList(tagSYM *sym, Tuple *t)
{
    for (Tuple *u = t->src; u; u = u->next)
        if (u->kind == 1 && u->reg == sym)
            return u;
    return 0;
}

// The complete SubsumeGlobregs implementation is in subsumeglobregs_101bc2a0.cpp.
// As there, the link sees that Remove ignores its second argument.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Tuple::Free(t);
}

// The second test is folded away; the kind is a value of its own until the registers are chosen, and so what `opr` points
// to is kept out of eax.
static __forceinline bool IsReg(Tuple *opr)
{
    unsigned char k = opr->kind;
    __assume(k < 32);
    return k == 1;
}

// Reads of an operand through accessors with an assertion in them (`__assume` in a release build).
static __forceinline tagSYM *RegOf(Tuple *opr)
{
    __assume(opr->kind == 1);
    return opr->reg;
}

static __forceinline tagSYM *SymOf(Tuple *opr)
{
    __assume(opr->kind != 0x19);
    return opr->sym;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
}

static __forceinline unsigned short LineOf(Tuple *t)
{
    __assume(t->flags & 1);
    return t->line;
}

// Not zero for a register (kind 1) or a symbol in memory (kind 2).
static __forceinline int SymbolKind(Tuple *opr)
{
    int mask = (1 << KindOf(opr)) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The definition of `pseudo` before `start`, or 0 when there is none or another operand overlaps `other` first.
static __forceinline Tuple *FindReachingDefinition(Tuple *start, tagSYM *pseudo, Tuple *other, int backward)
{
    Tuple *match = 0;
    for (Tuple *t = start->prev; t; t = t->prev) {
        if (!(t->flags & 1))
            continue;
        for (match = t->dst; match; match = match->next) {
            if (IsReg(match) && match->reg == pseudo)
                return match;
            if (ItfPartialInterf(match, other))
                return 0;
        }
        if (backward) {
            bool overlaps = false;
            for (match = t->src; match; match = match->next)
                if (ItfPartialInterf(match, other)) {
                    overlaps = true;
                    break;
                }
            if (overlaps) {
                match = 0;
                break;
            }
        }
    }
    return match;
}

// Puts `reg` in place of `pseudo` in the uses from `t` on, in the direction the copy goes, up to the last use. Only a
// forward last use ends the walk normally. The allocator asserts on a destination that still names the old pseudo.
static __forceinline Tuple *ReplaceUses(Tuple *&t, tagSYM *pseudo, tagSYM *reg, tagSYM *sym, int backward)
{
    int replaced = 0;
    for (;;) {
        if (!backward)
            t = t->next;
        else
            t = t->prev;
        if (!(t->flags & 1))
            continue;
        for (Tuple *s = t->src; s; s = s->next) {
            if (!IsReg(s) || s->reg != pseudo)
                continue;
            s->operandFlags &= ~15u;
            s->reg = reg;
            if (!replaced && backward != 1) {
                replaced = 1;
                s->sym = sym;
            } else {
                s->sym = pseudo;
            }
            if (backward == 0 && (s->operandFlags & LastUse))
                return s;
            s->operandFlags |= LastUse;
        }
        Tuple *next;
        for (Tuple *d = t->dst; d; d = next) {
            next = d->next;
            if (IsReg(d) && d->reg == pseudo) {
                d->operandFlags &= ~15u;
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\colormd.c", 585);
            }
        }
    }
}

// The earlier use can lose its last-use bit when the two registers become one.
static __forceinline void TransferLastUse(tagDEFLIST *def, Tuple *t, Tuple *src, tagSYM *reg)
{
    src->operandFlags &= ~LastUse;
    for (Tuple *q = t->prev; q != def->tuple; q = q->prev) {
        if (!(q->flags & 1))
            continue;
        Tuple *last = 0;
        for (Tuple *s = q->src; s; s = s->next)
            if (IsReg(s) && s->reg == reg)
                last = s;
        if (!last)
            continue;
        if (last->operandFlags & LastUse) {
            for (tagDEFLIST *p = def->next; p; p = p->next) {
                if (p->tuple == q && SymbolKind(q->dst) && SymOf(q->dst)->def) {
                    if (!(RegOf(q->dst)->use->operandFlags & LastUse))
                        p->tuple = 0;
                    break;
                }
            }
            last->operandFlags &= ~LastUse;
            src->operandFlags |= LastUse;
        }
        break;
    }
}

// @ 0x101bc640 exact
void __fastcall SubsumePseudos(tagFUNC *, tagDEFLIST *deflist)
{
    for (tagDEFLIST *def = deflist; def; def = def->next) {
        Tuple *t = def->tuple;
        if (!t)
            continue;
        Tuple *dst = t->dst;
        Tuple *other;
        int backward;
        tagSYM *pseudo;
        tagSYM *sym;
        if (RegOf(t->dst)->kind == 3) {
            pseudo = RegOf(t->dst);
            other = t->src;
            sym = other->sym;
            backward = 0;
        } else if (RegOf(t->src)->kind == 3) {
            pseudo = RegOf(t->src);
            other = dst;
            sym = other->sym;
            backward = 1;
        } else {
            def->tuple = 0;
            continue;
        }
        tagSYM *reg = other->reg;
        Tuple *use = !backward ? Tuple::FindUseSym(t, dst->sym, 0) : t;
        if (use->opcode == 0x51b || use->opcode == 0x158)
            continue;
        if (!FindReachingDefinition(use, pseudo, other, backward))
            continue;
        if (t->opcode == 0x159 || t->opcode == 0x154 || t->opcode == 0x151 ||
            t->opcode == 0x33e || t->opcode == 0x342 || t->opcode == 0x33c) {
            int width = (unsigned short)other->type & 0xfff;
            if (pseudo->size > width || pseudo->root->size > width)
                continue;
        }
        if (!pseudo->root->nextEquiv)
            pseudo->def = 0;
        else
            SymSetSyDef(pseudo, 0);
        pseudo->useInstr = 0;
        pseudo->use = 0;

        Tuple *finalUse = ReplaceUses(t, pseudo, reg, sym, backward);
        if (!(other->operandFlags & LastUse))
            TransferLastUse(def, t, finalUse, reg);

        Tuple *last = 0;
        for (Tuple *s = t->src; s; s = s->next) {
            if (IsReg(s) && s->reg == reg) {
                if (last && (last->operandFlags & LastUse)) {
                    last->operandFlags &= ~LastUse;
                    s->operandFlags |= LastUse;
                }
                last = s;
            }
        }
        Tuple::Remove(def->tuple, 0);
    }
}

enum {
    AtEntry = 0x100000, AtExit = 0x200000,
    Appears = 0x400000, HasSplit = 0x800000
};

static __forceinline void RecalcBlockFlags(tagSYM *sym)
{
    tagBLOCK *b = sym->first;
    if (b != sym->last) {
        for (;; b = b->next) {
            b->flags &= ~(AtEntry | Appears | HasSplit);
            for (Tuple *t = b->first; t != b->last; t = t->next) {
                if (!(t->flags & 1)) {
                    if (t->kind == 0x1b && SbvTestBit(t->split, sym->bit)) {
                        b->flags &= ~Appears;
                        b->flags |= HasSplit;
                    }
                } else {
                    // The flag is tested again for the sources, as the original does; the searches write nothing.
                    if ((!(b->flags & Appears) && RegFindInDstList(sym, t)) ||
                        (!(b->flags & Appears) && RegFindInSrcList(sym, t)))
                        b->flags |= Appears;
                }
            }
            if (b->flags & Appears)
                b->flags |= AtExit;
            else
                b->flags &= ~AtExit;
            if (b == sym->last)
                break;
        }

        // Forward availability requires every incoming arc to carry it.
        int changed;
        do {
            changed = 0;
            for (b = sym->first->next; ; b = b->next) {
                if (!(b->flags & AtEntry)) {
                    tagARC *pred;
                    for (pred = b->pred; pred; pred = pred->nextPred)
                        if (!(pred->from->flags & AtExit))
                            break;
                    if (!pred) {
                        b->flags |= AtEntry;
                        if (!(b->flags & HasSplit)) {
                            b->flags |= AtExit;
                            changed = 1;
                        }
                    }
                }
                if (b == sym->last)
                    break;
            }
        } while (changed);
    } else {
        b->flags &= ~AtEntry;
    }
}

static __forceinline tagBV *NewSet()
{
    tagBV *bv = BvAllocPbv(Scratch);
    bv->pool = Scratch;
    return bv;
}

static __forceinline void AbandonRecalc(tagBV *inputs, tagDEFLIST *places)
{
    if (inputs)
        SbvFree(inputs);
    if (places)
        ColFreeDefLists(places);
}

// @ 0x101bc990 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89,90,91,92,93,94,95,96,97,98,99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114,115,116,117,118,128,119,120,121,122,123,124,125,126,127,129,130,132,133,134,131,135,136,137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,153,154,155,156,157; reg s1638 dl; reg _p$1#2 edx; reg _t$1#1 ecx
void __fastcall TryToRecalc(tagSYM *sym)
{
    Tuple *def = sym->recalc;
    tagBV *inputs = 0;
    Tuple *memory = 0;
    int count = 0;
    for (Tuple *s = def->src; s; s = s->next) {
        if (IsReg(s)) {
            if (s->sym->kind != 0xd) {
                if (!inputs)
                    inputs = NewSet();
                SbvSetBit(inputs, RegOf(s)->bit);
                if (!RegOf(s)->phys)
                    ++count;
            }
        } else if (s->kind == 2 || s->kind == 6) {
            memory = s;
        }
    }
    if (count > 1) {
        SbvFree(inputs);
        return;
    }

    RecalcBlockFlags(sym);
    tagDEFLIST *places = 0;
    tagBLOCK *extend = 0;
    tagBLOCK *b;
    for (b = sym->first; ; b = b->next) {
        unsigned available = b->flags & AtEntry;
        int live = SbvTestBit(b->liveIn, sym->bit);
        for (Tuple *t = b->first; t != b->last; t = t->next) {
            if (!(t->flags & 1)) {
                if (KindOf(t) == 0x1b && SbvTestBit(t->split, sym->bit))
                    available = 0;
                continue;
            }
            if (RegFindInDstList(sym, t)) {
                live = available = 1;
                continue;
            }
            if (!available) {
                for (Tuple *s = t->src; s; s = s->next) {
                    if (!IsReg(s) || s->reg != sym)
                        continue;
                    if (inputs && SbvTestBit(b->liveIn, sym->bit)) {
                        tagBV *missing = SbvCreateFrom(inputs);
                        SbvMinus(missing, b->liveIn);
                        if (missing->head) {
                            // A single input can reach the first instruction from the only predecessor.
                            if (extend || t != b->first->next || b->pred->nextPred ||
                                !SbvAnyCommon(b->pred->from->liveOut, inputs) || SbvCount(inputs) != 1 ||
                                !t->dst || t->dst->kind != 1 || RegOf(t->dst)->kind != 2 ||
                                !SbvTestBit(inputs, RegOf(t->dst)->bit)) {
                                SbvFree(missing);
                                AbandonRecalc(inputs, places);
                                return;
                            }
                            extend = b;
                        }
                        SbvFree(missing);
                    }
                    tagDEFLIST *site = ColGetNewDefList();
                    site->next = places;
                    site->tuple = t;
                    places = site;
                    if (!(s->operandFlags & LastUse))
                        available = 1;
                    else
                        live = 0;
                }
            }
            if (!live)
                continue;
            if (inputs) {
                for (Tuple *d = t->dst; d; d = d->next) {
                    if (IsReg(d) && RegOf(d)->kind == 2 && SbvTestBit(inputs, RegOf(d)->bit)) {
                        AbandonRecalc(inputs, places);
                        return;
                    }
                }
            }
            if (memory) {
                for (Tuple *d = t->dst; d; d = d->next) {
                    if (ItfPartialInterf(d, memory)) {
                        AbandonRecalc(inputs, places);
                        return;
                    }
                }
            }
            for (Tuple *s = t->src; s; s = s->next) {
                if (IsReg(s) && s->reg == sym && (s->operandFlags & LastUse))
                    live = available = 0;
            }
        }
        if (b == sym->last)
            break;
    }

    if (!places) {
        if (inputs)
            SbvFree(inputs);
        return;
    }
    if (inputs) {
        for (tagDEFLIST *p = places; p; p = p->next) {
            for (Tuple *t = p->tuple->prev; ; t = t->prev) {
                if (KindOf(t) == 0x19)
                    break;
                if (!(t->flags & 1))
                    continue;
                for (Tuple *s = t->src; s; s = s->next) {
                    if (IsReg(s) && RegOf(s)->kind == 2 && (s->operandFlags & LastUse) &&
                        SbvTestBit(inputs, RegOf(s)->bit)) {
                        AbandonRecalc(inputs, places);
                        return;
                    }
                }
            }
        }
        SbvFree(inputs);
    }

    // Only after all interference checks pass can the definition be copied.
    for (tagDEFLIST *p = places; p; p = p->next) {
        Tuple *copy = Tuple::Copy(def, Permanent);
        copy->splitFlags = 0;
        copy->line = LineOf(p->tuple);
        for (Tuple *s = copy->src; s; s = s->next)
            if (IsReg(s) && s->sym->kind == 0xd)
                s = GrgChangeRegToImmed(copy, s, s->sym);
        Tuple::InsertBefore(p->tuple, copy);
        ColGetInstrBlock(p->tuple)->flags |= Changed;
    }
    ColFreeDefLists(places);
    sym->flags |= 0x10;
    if (extend) {
        Tuple *s = def->src;
        while (s && !(IsReg(s) && RegOf(s)->kind == 2 && s->sym->kind != 0xd))
            s = s->next;
        tagSYM *reg = s->reg;
        SbvSetBit(extend->liveIn, reg->bit);
        if (reg->phys)
            SbvSetBit(extend->physIn, reg->phys->bit);
        for (s = extend->first->next->src; s; s = s->next) {
            if (IsReg(s) && RegOf(s) == reg) {
                s->operandFlags |= LastUse;
                break;
            }
        }
    }
}
