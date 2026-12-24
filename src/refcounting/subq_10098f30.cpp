// Restore the reference instruction and delimit the inlined statement range.
struct tagARGMAP {
    tagARGMAP *next;
    char field_4[8];
    int field_c;
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYMINFO { int field_0; int field_4; };
struct tagSYM {
    char field_0[0xc];
    tagSYMINFO *info;                                   // 0x0c
    char field_10[8];
    struct Tuple *def;                                  // 0x18
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    unsigned operandFlags;                              // 0x1c
    unsigned short line;                                // 0x20
    unsigned short field_22;
    tagSYM *sym;                                        // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;
    Tuple *where;                                       // 0x3c

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void UnlinkList(Tuple *first, Tuple *last);
    static void InsertListAfter(Tuple *where, Tuple *first, Tuple *last);
    static Tuple *MakePragma(unsigned long opcode);
    static Tuple *FindUse(Tuple *t, Tuple **use);
    static void Remove(Tuple *t, int flags);
    static Tuple *UseLeaf(Tuple *leaf);
    static Tuple *ChangeLeafType(Tuple *leaf, TupleType type);
    static int CmpInstrs(Tuple *a, Tuple *b);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
};

Tuple *SduTreeTop(Tuple *t);
Tuple *SduTreeRoot(Tuple *t);
Tuple *SduMoveExpr(Tuple *t);

extern __declspec(thread) bool tls_108f1;

class RefCounting {
    static Tuple *CopySdsuLeaf(Tuple *leaf, Tuple *ref, Tuple **where);
public:
    static void CompleteRefInstrFromInliner(Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, tagARGMAP *);
};

static __forceinline unsigned InSet(Tuple *leaf, unsigned set)
{
    unsigned mask = (1u << leaf->kind) & set;
    __assume(mask <= set);
    return mask;
}

static __forceinline bool HasDefinition(Tuple *leaf)
{
    return leaf && InSet(leaf, 6) && leaf->sym->def;
}

// @ 0x10098f30 open 94% regalloc: different argument spills and tree walk registers, with the result-use and copy paths kept hot
void RefCounting::CompleteRefInstrFromInliner(Tuple *ref, Tuple *call, Tuple *first,
                                             Tuple *last, Tuple *result, tagARGMAP *args)
{
    Tuple *arg = first->prev;
    if (arg->opcode == 0x52b) {
        first = arg;
        arg = arg->prev;
    }
    for (; args; args = args->next) {
        if (args->field_c)
            continue;
        Tuple *leaf = arg->src;
        if ((InSet(leaf, 0x60) && (HasDefinition(leaf->src) || HasDefinition(leaf->dst))) ||
            HasDefinition(leaf)) {
            SduMoveExpr(arg);
            arg = SduTreeTop(arg);
            first = arg->next;
        } else {
            first = arg;
            arg = arg->prev;
        }
    }
    if (result && ref->opcode != 0x522) {
        last = SduTreeRoot(call->next);
        if (Tuple::CmpInstrs(ref->dst, last->dst)) {
            Tuple *use = Tuple::FindUse(last, 0);
            Tuple *scan = last->next;
            if (scan != use) {
                while (scan != use->prev->next) {
                    if ((scan->flags & 1) && SduTreeRoot(scan) != use) {
                        tls_108f1 = true;
                        Tuple::InsertBefore(first, ref);
                        Tuple::InsertBefore(first, Tuple::MakePragma(0x5b8));
                        Tuple::InsertBefore(first, Tuple::MakePragma(0x5b9));
                        return;
                    }
                    scan = scan->next;
                }
            }
            last = use;
        }
    }
    if (ref->opcode == 0x522 && result) {
        Tuple *where = last;
        Tuple *leaf = Tuple::UseLeaf(CopySdsuLeaf(ref->dst, ref, &where));
        leaf->operandFlags &= ~0x40u;
        Tuple::ChangeLeafType(leaf, result->type);
        Tuple::MakeUnary(0x510, result->type, result, leaf, Tuple::InsertAfter, where);
    }
    Tuple::InsertBefore(first, ref);
    SduMoveExpr(ref);
    Tuple *end = last->next;
    for (Tuple *t = first; t != end; ) {
        Tuple *next = t->next;
        if (t->opcode == 0x5b8 || t->opcode == 0x5b9 || t->opcode == 0x521 ||
            t->opcode == 0x520 || t->opcode == 0x522 || t->opcode == 0x523)
            Tuple::Remove(t, 0);
        t = next;
    }
    Tuple *beginPragma = Tuple::MakePragma(0x5b8);
    Tuple::InsertBefore(first, beginPragma);
    Tuple *endPragma = Tuple::MakePragma(0x5b9);
    Tuple::InsertAfter(last, endPragma);
    Tuple::UnlinkList(beginPragma, endPragma);
    Tuple::InsertListAfter(ref, beginPragma, endPragma);
}
