// Walks backwards from a tuple to the first tuple of the tree it belongs to.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) { bits = other.bits; }
};
class Tuple;
struct tagSYM {
    char field_0[8];
    unsigned char storage;
    unsigned char field_9;
    char field_a[2];
    Tuple *uses;                                // c
    char field_10[8];
    Tuple *def;                                 // 18
};
class Tuple {
public:
    int field_0;
    Tuple *next;                                // 4
    int opcode;
    unsigned char kind;                         // c
    unsigned char marks;                        // d
    char field_e[2];
    TupleType type;                             // 10
    char field_14[4];
    Tuple *prev;                                // 18
    unsigned flags;
    char field_20[4];
    tagSYM *sym;                                // 24
    char field_28[8];
    Tuple *src;                                 // 30
    Tuple *dst;                                 // 34
};

// An entry on SduTreeTop's pending list of tree temps.
struct SDUTMP {
    SDUTMP *next;
    tagSYM *sym;
};

// The pool-header-like state at 0x80 is five words.
struct PoolHeader {
    unsigned field_0, field_4, field_8, field_c, field_10;
};

// The compiler's thread-local working state for SSA deconstruction.
struct SdsuState {
    char pad_0[0x80];
    PoolHeader pool80;                          // 80
    char pad_1[0x468 - 0x94];
    unsigned field_468;                         // 468
    char pad_2[0x524 - 0x46c];
    unsigned field_524;                         // 524
    char pad_3[0x5e0 - 0x528];
    unsigned field_5e0;                         // 5e0
    char pad_4[0x11458 - 0x5e4];
    SDUTMP *treeTopTmps;                        // 11458
};
extern __declspec(thread) SdsuState tls_0;

struct MEMALLO;
struct pool_header;
char *getmem(unsigned pool, unsigned size);
void __fastcall freelst(MEMALLO *, pool_header *);

static __forceinline int In(unsigned kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline SDUTMP *Tmps() { SdsuState *state = &tls_0; __assume(state != 0); return state->treeTopTmps; }
static __forceinline SDUTMP *Next(SDUTMP *p) { __assume(p != 0); return p->next; }
// Takes the temp for s off SduTreeTop's pending list (same equivalence base and def).
static __forceinline int RemoveSym(tagSYM *s)
{
    if (Tmps() == 0)
        return 0;
    if (Tmps()->sym->uses == s->uses && Tmps()->sym->def == s->def) {
        tls_0.treeTopTmps = Tmps()->next;
        return 1;
    }
    for (SDUTMP *p = Tmps(); Next(p) != 0; p = Next(p)) {
        SDUTMP *q = Next(p);
        if (q->sym->uses == s->uses && q->sym->def == s->def) {
            p->next = q->next;
            return 1;
        }
    }
    return 0;
}

// @ 0x1005fd90 open 96% regalloc: with conv freelst dead=0 and reg t506 eax, t505 ecx, t527 edx, first edx, q esi, s579 edx, t516 eax, sym eax, n ecx one instruction is left: the original loads d->sym into eax and copies it to edx where RemoveSym begins; here it is loaded into edx
Tuple *__fastcall SduTreeTop(Tuple *t)
{
    int first = 1;
    Tuple *l;
    Tuple *d;
    SDUTMP *n;

    tls_0.treeTopTmps = 0;
    do {
        if (first
            || ((t->marks & 1) && (d = t->dst) != 0 && In(d->kind, 6) && d->sym->def != 0 && RemoveSym(d->sym))) {
            first = 0;
            for (l = t->src; l != 0; l = l->next) {
                if (!In(l->kind, 6))
                    continue;
                tagSYM *sym = l->sym;
                if (!sym->def)
                    continue;
                n = (SDUTMP *)getmem(6, sizeof(SDUTMP));
                n->sym = sym;
                n->next = tls_0.treeTopTmps;
                tls_0.treeTopTmps = n;
            }
        }
        t = t->prev;
    } while (tls_0.treeTopTmps != 0);
    PoolHeader *header = &tls_0.pool80;
    freelst((MEMALLO *)6, (pool_header *)header);
    header->field_0 = 0;
    header->field_8 = 0;
    header->field_4 = 0;
    header->field_10 = 0;
    header->field_c = 0;
    tls_0.field_468 = 0;
    tls_0.field_524 = 0;
    tls_0.field_5e0 = 0;
    return t;
}
