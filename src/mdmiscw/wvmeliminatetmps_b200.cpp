// build: ltcg
// Removes the temporaries of a managed function that can live on the evaluation stack: one use, and one definition or
// the two of "a = c ? x : y". The load and the store of such a temporary go away, and what lies between them runs one
// level deeper.
struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct NestedOperand;
struct LabelSym;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d: 1 for an instruction
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned operandFlags;                          // 0x1c
    int line;
    union {                                         // 0x24
        tagSYM *sym;
        LabelSym *label;
        struct { unsigned char field_24, depth; };  // depth: of the evaluation stack
    };
    int field_28;
    int field_2c;
    Tuple *src;                                     // 0x30: of a label, the branches to it
    Tuple *dst;
    int field_38;
    union { unsigned number; NestedOperand *nested; };  // 0x3c

    static void Remove(Tuple *t, int how);
    static void Free(Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeInstr(unsigned long op, TupleType type, void (*insert)(Tuple *, Tuple *), Tuple *t);
};

struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct BlockRange { tagBLOCK *first; };
struct tagFUNC { int field_0[2]; BlockRange *blocks; char field_c[0xbc]; int maxStack; };

// What an instruction with a function nested in it carries.
struct NestedInfo { char field_0[0x34]; tagFUNC *func; };
struct NestedOperand { int field_0; NestedInfo *info; };

#pragma pack(push, 1)
struct tagSYMBOL { char field_0[0x35]; unsigned char field_35; };
struct tagSYM {                                     // 0x64 bytes
    TupleType type;
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    unsigned char flags;                            // 0x09: 2 when the address is taken
    char field_a[2];
    tagSYM *base;                                   // 0x0c
    tagSYM *equiv;                                  // 0x10
    int field_14;
    Tuple *definition;                              // 0x18
    int field_1c;
    int field_20;
    int size;                                       // 0x24
    char field_28[0xc];
    tagSYM *link;                                   // 0x34: the next temporary in the list
    int defs;                                       // 0x38
    int uses;                                       // 0x3c
    unsigned firstDef;                              // 0x40: positions in the function
    unsigned secondDef;                             // 0x44
    unsigned use;                                   // 0x48
    char field_4c[0x18];
};
struct LabelSym { char field_0[0x34]; unsigned char kind; char field_35[2]; Tuple *label; };
#pragma pack(pop)

struct SymPage { SymPage *next; tagSYM *end; int field_8; tagSYM syms[1]; };
struct SymTable { char field_0[0x10]; SymPage *pages; };

// A label that something further down branches back to.
struct BackLabel { BackLabel *next; Tuple *label; };

struct ThreadState {
    char field_0[0xdcf4];
    int field_dcf4;
    char field_dcf8[0x11534 - 0xdcf8];
    SymTable *symbols;                              // 0x11534
};
__declspec(thread) ThreadState tls_0;
extern const TupleType g_103fa13c;

char *getmem(unsigned pool, unsigned size);
enum { KIND_RETURN = 0xf, KIND_BRANCH = 0x11, KIND_LABEL = 0x1a, KIND_CODEADDR = 4 };

// The kind and the flags of a tuple are read through these everywhere: the assertion after the read keeps the byte in a
// register of its own until the registers are given out, although it ends up in a compare with memory (docs/codegen.md,
// "Reading fields"). For the flags it takes the reference as well, or the last loop gets other registers.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline unsigned char KindOf(LabelSym *label)
{
    unsigned char kind = label->kind;
    __assume(label != 0);
    return kind;
}
static __forceinline unsigned char FlagsOf(Tuple *t)
{
    auto &flags = t->flags;
    __assume(&flags != 0);
    return flags;
}

// Three callees with their matched bodies, for the whole-program link: from src/interf/asmalias.cpp,
// src/tuple/list_edits.cpp and src/mdmiscw/subq_100f1d30.cpp. It sees that SymSetAddrTaken keeps edx, that Remove does
// not read its second argument, and that WvmGetQuestionOpDef writes nothing but its last argument, so that the caller
// can read `use` and `firstDef` of the temporary again after the call.
__declspec(noinline) void SymSetAddrTaken(tagSYM *sym)
{
    if (!(sym->flags & 2))
        for (tagSYM *p = sym->base; p; p = p->equiv)
            p->flags |= 2;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// A call or another instruction the search must not cross.
static __forceinline int IsFence(Tuple *t)
{
    unsigned opcode = t->opcode;
    return opcode == 0x54b || opcode == 0x551 || opcode == 0x581 || opcode == 0x57a || opcode == 0x5d4;
}

// The second definition of a temporary with two, or 0; in *out what to put an instruction after, or 0.
__declspec(noinline) Tuple *__fastcall WvmGetQuestionOpDef(tagSYM *s, Tuple *def, Tuple **out)
{
    Tuple *t = def->next;
    Tuple *br = 0;
    Tuple *lab = 0;

    if (t == 0)
        return 0;
    for (; t != 0; t = t->next) {
        unsigned char kind = t->kind;
        if (kind == KIND_BRANCH) {
            if (br != 0)
                return 0;
            br = t;
        } else if (kind == KIND_LABEL) {
            if (lab != 0)
                return 0;
            lab = t;
        } else {
            if (kind == KIND_RETURN || IsFence(t))
                return 0;
            if (t->opcode == 0x5c8 && t->src->sym->base == s)
                return 0;
            if (t->opcode == 0x5ce && t->src->sym->base == s)
                break;
        }
    }
    if (br == 0 || KindOf(br->src) != KIND_CODEADDR)
        return 0;
    if (br->opcode == 0x627 || br->opcode == 0x63f) {
        if (lab == 0)
            return 0;
    } else if (lab != 0) {
        return 0;
    }

    Tuple *p = t->next;
    for (;; p = p->next) {
        if (p == 0)
            return 0;
        unsigned char kind = p->kind;
        if (kind == KIND_BRANCH || kind == KIND_RETURN || IsFence(p))
            return 0;
        if (kind == KIND_LABEL)
            break;
    }
    if (p->sym != br->src->sym)
        return 0;
    if (lab == 0) {
        *out = br;
        return t;
    }

    for (p = def->prev; p != 0; p = p->prev) {
        unsigned char kind = p->kind;
        if (kind == KIND_BRANCH) {
            Tuple *target = p->src;
            if (target->kind != KIND_CODEADDR || target->label->kind != 3 || target->label->label != lab ||
                lab->src->next != 0)
                return 0;
            *out = 0;
            return t;
        }
        if (kind == KIND_LABEL || kind == KIND_RETURN || IsFence(p))
            return 0;
    }
    return 0;
}

// The same for two single reads.
static __forceinline unsigned char DepthOf(Tuple *t)
{
    unsigned char depth = t->depth;
    __assume(t != 0);
    return depth;
}
static __forceinline unsigned char ClassOf(tagSYMBOL *symbol)
{
    unsigned char field_35 = symbol->field_35;
    __assume(symbol != 0);
    return field_35;
}

static __forceinline void SetAddrTaken(tagSYM *sym)
{
    if (sym->base->equiv)
        SymSetAddrTaken(sym);
    else
        sym->flags |= 2;
}

static __forceinline bool IsOutside(Tuple *label, tagSYM *s)
{
    return label->number < s->firstDef || label->number > s->use;
}

// @ 0x100f10d0 forced 0,1,17,2,3,4,5,6,7,8,9,10,16,18,19,154,11,12,13,14,15,20,52,21,22,23,24,25,26,50,51,48,49,34,30,31,32,33,53,54,55,56,57,60,61,62,63,64,65,66,68,77,78,79,80,82,83,144,145,146,67,69,70,71,72,76,27,29,84,85,86,87,88,89,90,92,93,106,107,113,114,115,116,117,118,119,128,129,130,133,134,135,137,120,124,125,126,127,108,109,110,111,112,58,59,81,139,140,138,141,142,148,150,151,147,152,153~,73,74,75~,35,46,47,36,37,38,39,45,40,42,44,149,121,122,123,131,132,91,28,41,43,136/94,95,96,97,98,99,100,101,102,103,104,105,143
void WvmEliminateTmps(tagFUNC *func)
{
    tagSYM *tmps = 0;
    for (SymPage *page = tls_0.symbols->pages; page; page = page->next) {
        for (tagSYM *sym = page->syms; sym < page->end; sym++) {
            if (sym->kind == 0x10)
                continue;
            if (sym->base != sym)
                continue;
            unsigned base = sym->type.BaseType();
            if ((base == 6 || base == 7 || sym->size >= 4) && base != 5
                && ((sym->kind == 3 && !sym->definition)
                    || (sym->kind == 4 && (ClassOf(sym->symbol) == 0x26 || tls_0.field_dcf4)))) {
                sym->defs = 0;
                sym->uses = 0;
                sym->firstDef = 0;
                sym->secondDef = 0;
                sym->use = 0;
                tagSYM *e = sym;
                do {
                    e->flags &= ~2;
                    e = e->equiv;
                } while (e);
                sym->link = tmps;
                tmps = sym;
            }
        }
    }
    if (!tmps)
        return;

    unsigned n = 1;
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (FlagsOf(t) & 1) {
            switch (t->opcode) {
            case 0x5c8: {
                tagSYM *sym = t->src->sym->base;
                sym->uses++;
                sym->use = n;
                break;
            }
            case 0x5ce: {
                tagSYM *sym = t->src->sym->base;
                sym->defs++;
                if (!sym->firstDef)
                    sym->firstDef = n;
                else if (!sym->secondDef)
                    sym->secondDef = n;
                break;
            }
            case 0x697:
            case 0x69d:
                SetAddrTaken(t->src->sym->base);
                break;
            case 0x579:
                for (Tuple *u = t->nested->info->func->blocks->first->first; u; u = u->next) {
                    switch (u->opcode) {
                    case 0x5c8:
                    case 0x5ce:
                    case 0x697:
                    case 0x69d: {
                        tagSYM *sym = u->src->sym->base;
                        if (sym->base->symbol || sym->kind == 6)
                            SetAddrTaken(sym);
                        break;
                    }
                    }
                }
                break;
            }
            n++;
        } else if (KindOf(t) == KIND_LABEL) {
            t->number = n;
            n++;
        }
    }

    // The temporaries that may go, sorted by the distance from the definition to the use.
    tagSYM *sorted = 0;
    tagSYM *rest;
    for (tagSYM *tmp = tmps; tmp; tmp = rest) {
        rest = tmp->link;
        if (!(tmp->flags & 2) && tmp->defs <= 2 && tmp->uses == 1) {
            unsigned distance = tmp->use - tmp->firstDef;
            tagSYM **link = &sorted;
            tagSYM *p;
            while ((p = *link) != 0 && distance > p->use - p->firstDef)
                link = &p->link;
            tmp->link = *link;
            *link = tmp;
        }
    }
    if (!sorted)
        return;

    Tuple **table = (Tuple **)getmem(8, n * sizeof(Tuple *));
    BackLabel *list = 0;
    unsigned at = 1;
    for (Tuple *instr = func->blocks->first->first; instr; instr = instr->next) {
        if ((FlagsOf(instr) & 1) || KindOf(instr) == KIND_LABEL) {
            table[at] = instr;
            if (KindOf(instr) == KIND_BRANCH && KindOf(instr->src) == KIND_CODEADDR
                && KindOf(instr->src->label) == 3) {
                Tuple *label = instr->src->label->label;
                if (label->number < at) {
                    BackLabel *known = list;
                    while (known && known->label != label)
                        known = known->next;
                    if (!known) {
                        known = (BackLabel *)getmem(8, sizeof(BackLabel));
                        known->label = label;
                        known->next = list;
                        list = known;
                    }
                }
            }
            at++;
        }
    }

    tagSYM *done = 0;
    tagSYM *following;
    for (tagSYM *s = sorted; s; s = following) {
        following = s->link;
        Tuple *use = table[s->use];
        if (use->next->opcode == 0x621 && !tls_0.field_dcf4)
            continue;
        if (DepthOf(use))
            continue;
        if ((FlagsOf(use) & 1) && (use->src->operandFlags & 0x100))
            continue;
        Tuple *def = table[s->firstDef];
        if (s->defs == 0)
            continue;
        Tuple *secondDef;
        Tuple *after;
        if (s->defs == 2) {
            secondDef = WvmGetQuestionOpDef(s, def, &after);
            if (!secondDef)
                continue;
        } else {
            secondDef = 0;
        }

        // Two ranges may lie one inside the other, but not overlap.
        tagSYM *o;
        for (o = done; o; o = o->link) {
            if (o->firstDef > s->use || o->use < s->firstDef)
                continue;
            if (o->firstDef > s->firstDef && o->use > s->use)
                break;
            if (o->firstDef < s->firstDef && o->use < s->use)
                break;
            if (o->firstDef < s->secondDef && s->secondDef < o->use)
                break;
        }
        if (o)
            continue;

        int branches = 0;
        Tuple *walk;
        for (walk = def; walk != use; walk = walk->next) {
            if (KindOf(walk) == KIND_BRANCH) {
                if (KindOf(walk->src) == KIND_CODEADDR && KindOf(walk->src->label) == 3) {
                    Tuple *join = walk->src->label->label;
                    if (IsOutside(join, s))
                        break;
                    branches++;
                }
            } else if (KindOf(walk) == KIND_RETURN || walk->opcode == 0x551 || walk->opcode == 0x54b
                       || walk->opcode == 0x581 || walk->opcode == 0x57a || walk->opcode == 0x5d4) {
                break;
            } else if (KindOf(walk) == KIND_LABEL) {
                BackLabel *back = list;
                while (back && back->label != walk)
                    back = back->next;
                if (back)
                    break;
                for (Tuple *r = walk->src; r; r = r->next)
                    branches--;
            }
        }
        if (walk != use)
            continue;
        if (branches && !secondDef)
            continue;

        for (Tuple *inner = def->next; inner != use; inner = inner->next)
            if (FlagsOf(inner) & 1)
                inner->depth++;
        s->link = done;
        done = s;
        if (secondDef) {
            Tuple::Remove(secondDef, 1);
            if (after)
                Tuple::MakeInstr(0x671, g_103fa13c, Tuple::InsertAfter, after);
        }
    }

    if (done) {
        int deepest = func->maxStack;
        for (Tuple *deep = func->blocks->first->first; deep; deep = deep->next)
            if ((FlagsOf(deep) & 1) && deep->depth > deepest)
                deepest = deep->depth;
        func->maxStack = deepest;
        for (tagSYM *gone = done; gone; gone = gone->link) {
            Tuple::Remove(table[gone->firstDef], 1);
            Tuple::Remove(table[gone->use], 1);
        }
    }
}
