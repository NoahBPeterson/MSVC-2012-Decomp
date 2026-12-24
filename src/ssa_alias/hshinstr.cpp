// The hash value of an instruction: its opcode and the values of its operands.
// build: ltcg
struct tagSYM {
    int field_0[2];                                     // 0x00
    unsigned char kind;                                 // 0x08, 1: a register
    unsigned char field_9[3];                           // 0x09
    tagSYM *base;                                       // 0x0c
    int field_10[2];                                    // 0x10
    class Tuple *def;                                   // 0x18, of the reference to a variable
    int field_1c;                                       // 0x1c
    unsigned number;                                    // 0x20
};

class Tuple {
public:
    void *vtable;                                       // 0x00
    Tuple *next;                                        // 0x04
    unsigned opcode;                                    // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;                                // 0x0d
    unsigned char field_e[6];                           // 0x0e
    union {
        struct {
            unsigned ssaState : 2;                      // 0x14
            unsigned defNo : 30;                        // 0x14, the number of the definition, 0: none
        };
        Tuple *instruction;                             // 0x14, a pointer when both state bits are clear
    };
    Tuple *ud_link;                                     // 0x18
    int field_1c[2];                                    // 0x1c
    tagSYM *sym;                                        // 0x24
    tagSYM *reg;                                        // 0x28
    int field_2c;                                       // 0x2c
    Tuple *src;                                         // 0x30

    static unsigned char IsOpcodeCommutative(unsigned long op);
};

struct HshEntry {
    HshEntry *next;                                     // 0x00
    int value;                                          // 0x04
    Tuple *tuple;                                       // 0x08
};

// The thread's variables used here, as one block (the offsets of separate ones depend on the link).
struct SsaTls {
    char field_40[0x11488 - 0x40];
    int *valueOfDef;                                    // 0x11488, definition number -> hash value
    int field_1148c[2];
    HshEntry **buckets;                                 // 0x11494, the instructions seen so far, 0xd3 buckets
    int field_11498[3];
    int lastValue;                                      // 0x114a4, the last value given out
};
extern __declspec(thread) SsaTls tls_40;

// Other functions take the addresses of these, so a store through a pointer may change them.
__declspec(noinline) SsaTls *SsaOptThreadBlock()
{
    return &tls_40;
}
extern const unsigned long RegAttrib[];

char *getmem(unsigned pool, unsigned size);
int SsaCmpOpLeafs(Tuple *a, Tuple *b);

// The bodies of these callees are here (they match in cmp_op_leafs.cpp and peepholes.cpp) because the original knows
// that SsaDeriveLvalDef leaves edx alone.
__declspec(noinline) Tuple *SsaDeriveInstrDef(Tuple *t)
{
    return t->ssaState ? t : t->instruction;
}

__declspec(noinline) Tuple *SsaRipThroughLoad(Tuple *t)
{
    Tuple *address = t->src;
    return address->defNo ? address : address->ud_link;
}

__declspec(noinline) Tuple *SsaDeriveLvalDef(Tuple *t)
{
    Tuple *p = t->ud_link;
    if (!p || p->opcode != 0x529) {
        if (p->defNo) {
            if (p->opcode == 0x512)
                return SsaRipThroughLoad(p);
            return SsaDeriveInstrDef(p);
        }
    }
    return t;
}

// The mask is kept in a local for the original's `and`.
static __forceinline int IsKind(Tuple *t, int kinds)
{
    int mask = (1 << t->kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101e5b10 forced frame align pad; cse L4#4 off; cse L4#5 off; order 12 4 < 3
int SsaOptHshInstr(Tuple *t)
{
    unsigned sum = 0;
    for (Tuple *op = t->src; op; op = op->next) {
        if (!IsKind(op, 6) && !IsKind(op, 0x60))
            continue;
        if (op->kind == 1 && op->reg && op->reg->kind == 1 && (RegAttrib[op->reg->number] & 4))
            continue;
        Tuple *def = op->ud_link;
        unsigned defNo;
        if (def) {
            if (def->ssaState == 2 && ((1 << def->kind) & 6) && def->sym->def)
                def = SsaDeriveLvalDef(def);
            defNo = def->defNo;
        } else {
            defNo = op->defNo;
        }
        sum += tls_40.valueOfDef[defNo];
    }
    unsigned bucket = (t->opcode + sum) % 0xd3;
    int found = 0;
    HshEntry *e = tls_40.buckets[bucket];
    if (Tuple::IsOpcodeCommutative(t->opcode)) {
        // Each operand of the earlier instruction must be among the operands of this one.
        for (; e; e = e->next) {
            if (e->tuple->opcode != t->opcode)
                continue;
            Tuple *a = e->tuple->src;
            for (;;) {
                if (!a)
                    return e->value;
                for (Tuple *b = t->src; b; b = b->next) {
                    if (SsaCmpOpLeafs(a, b)) {
                        found = 1;
                        break;
                    }
                }
                if (!found)
                    break;
                a = a->next;
                found = 0;
            }
        }
    } else {
        for (; e; e = e->next) {
            if (e->tuple->opcode != t->opcode)
                continue;
            Tuple *a = e->tuple->src;
            Tuple *b = t->src;
            for (;;) {
                if (!a || !b)
                    return e->value;
                if (!SsaCmpOpLeafs(a, b))
                    break;
                a = a->next;
                b = b->next;
            }
        }
    }
    e = (HshEntry *)getmem(0x17, sizeof(HshEntry));
    ++tls_40.lastValue;
    e->value = tls_40.lastValue;
    e->tuple = t;
    e->next = tls_40.buckets[bucket];
    tls_40.buckets[bucket] = e;
    return tls_40.lastValue;
}
