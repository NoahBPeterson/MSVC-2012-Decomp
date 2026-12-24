// Generating the expression that a tuple's symbol stands for, in another type if need be (globlopt.obj).
class Tuple;
struct tagBV;
struct tagSYM;

enum tagMEMPOOL { MEMPOOL_NONE = 0 };

class TupleType {
public:
    union {
        unsigned bits;
        unsigned short size : 12;
        struct {
            unsigned : 12;
            unsigned base : 5;              // 1: signed integer
        };
    };
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
    static bool EquivType(const TupleType &a, const TupleType &b);
};

struct tagHASHENTRY {                       // the expression a symbol stands for
    tagHASHENTRY *next;
    unsigned long opcode;                   // 0x04
    TupleType type;                         // 0x08
    Tuple *src;                             // 0x0c
};

struct tagSYM {
    char pad_0[0x18];
    Tuple *definition;                      // 0x18
    tagHASHENTRY *expression;               // 0x1c
    unsigned long bit;                      // 0x20  its number in the loop's bit vectors
    char pad_24[0x16];
    unsigned char flags;                    // 0x3a  0x80: has an entry in the scalar-replacement table
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // 0x04
    unsigned long opcode;                   // 0x08
    unsigned char kind;                     // 0x0c  1, 2: a symbol, 5, 6: an indirection, 7: a constant
    char pad_d[3];
    TupleType type;                         // 0x10
    char pad_14[0x10];
    tagSYM *sym;                            // 0x24
    unsigned field_28;                      // 0x28
    char pad_2c[4];
    union {
        Tuple *base;                        // 0x30  of an indirection
        Tuple *src;
    };
    union {
        Tuple *index;                       // 0x34
        Tuple *dst;
    };
    long offset;                            // 0x38
    unsigned char field_3c;                 // 0x3c

    static void InsertBefore(Tuple *t, Tuple *where);
    static unsigned char IsOpcodeSignSensitive(unsigned long opcode);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base,
                            Tuple *index, unsigned, unsigned char);
};

struct LoptState {                          // the thread's variables from 8 on
    char pad_0[0xde20];
    tagBV *available;                       // tls_de28
};

extern __declspec(thread) LoptState tls_8;
extern __declspec(thread) tagBV *tls_de28;  // the expressions that are available

unsigned long LoptTranslateOpcode(unsigned long opcode);
unsigned char LoptIsLoopLiveIn(Tuple *t);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
tagSYM *GoptGetAvailbleAssign(tagSYM *sym, tagBV *available);
tagHASHENTRY *LoptSearchScalarReplaceHash(tagSYM *sym);
tagSYM *GoptMakeEquivSym(tagSYM *sym, TupleType type, unsigned long, long);
void LoptChangeLeafType(Tuple *leaf, TupleType type);
Tuple *LoptGenExpression(TupleType type, Tuple *t, Tuple *where, unsigned char outside);

#define IS_SYMBOL(t) KindIn((t)->kind, 6)
#define IS_INDIR(t) KindIn((t)->kind, 0x60)
#define IS_COMPUTED(t) (IS_SYMBOL(t) && (t)->sym->definition)

static __forceinline int KindIn(unsigned char kind, int set)
{
    int found = (1 << kind) & set;
    if (!found)
        return 0;
    return found;
}

static __forceinline LoptState *State()
{
    LoptState *state = &tls_8;
    __assume(state != 0);
    return state;
}

// Read again at each use, as the original does.
static __forceinline tagHASHENTRY *Expression(tagSYM *sym)
{
    __assume(sym != 0);
    return sym->expression;
}

static __forceinline Tuple *Base(Tuple *indir)
{
    __assume(indir != 0);
    return indir->base;
}

static __forceinline Tuple *Index(Tuple *indir)
{
    __assume(indir != 0);
    return indir->index;
}

// @ 0x100cd090 open 88% layout: block order and counts, kind tests that share a shift; with these forced only registers differ
Tuple *LoptGenExpression(TupleType type, Tuple *t, Tuple *where, unsigned char outside)
{
    Tuple *made = 0;
    tagHASHENTRY *expression; tagSYM *sym;
    if (!t)
        return 0;
    unsigned char kind = t->kind;
    if ((KindIn(kind, 6) && Expression(sym = t->sym) && (expression = Expression(sym)) != 0) ||
        (KindIn(kind, 6) && (t->sym->flags & 0x80) && (expression = LoptSearchScalarReplaceHash(t->sym)) != 0 &&
         (sym = t->sym, true))) {
        unsigned long opcode = expression->opcode;
        bool usable = false;                // the symbol itself will do: nothing has to be generated
        switch (opcode) {
        case 0x539: case 0x53a: case 0x53b: case 0x53c:
            opcode = LoptTranslateOpcode(opcode);
            break;
        case 0x51a: case 0x552: case 0x553:
            usable = true;
            break;
        case 0x512:
            if (!SbvTestBit(State()->available, sym->bit)) {
                usable = true;
                break;
            }
        default:
            if (!outside && LoptIsLoopLiveIn(t) && !(t->sym->flags & 2)) {
                usable = true;
            } else if (t->sym->expression && SbvTestBit(tls_de28, t->sym->bit) &&
                       GoptGetAvailbleAssign(t->sym, tls_de28)) {
                usable = true;
            } else {
                for (Tuple *src = expression->src; src; src = src->next) {
                    if (IS_COMPUTED(src)) {
                        usable = true;
                        break;
                    }
                    if (IS_INDIR(src)) {
                        if (Base(src) && IS_COMPUTED(Base(src))) {
                            usable = true;
                            break;
                        }
                        if (Index(src) && IS_COMPUTED(Index(src))) {
                            usable = true;
                            break;
                        }
                    }
                }
            }
        }
        if (!usable) {
            TupleType common = type;
            int base;
            if (!type.IsCompatibleWith(expression->type) ||
                ((1 << (base = type.base) & 0x1e) && Tuple::IsOpcodeSignSensitive(opcode) &&
                 (base == 1) != (expression->type.base == 1)))
                common = expression->type;
            if (opcode == 0x514 && expression->type.size != expression->src->type.size)
                common = expression->src->type;
            Tuple *first = expression->src, *second = first->next;
            Tuple *a = LoptGenExpression(common, first, where, outside);
            Tuple *b = LoptGenExpression(common, second, where, outside);
            if (b)
                made = Tuple::MakeTmpBinary(opcode, common, a, b, Tuple::InsertBefore, where);
            else
                made = Tuple::MakeTmpUnary(opcode, common, a, Tuple::InsertBefore, where);
            t = made->dst;
        }
    } else if (KindIn(kind, 0x60)) {
        tagHASHENTRY *address = t->sym->expression;
        TupleType common = type;
        unsigned long opcode = address->opcode;
        Tuple *base = address->src;
        unsigned field_28 = t->field_28;
        unsigned char field_3c = t->field_3c;
        if (!type.IsCompatibleWith(address->type))
            common = address->type;
        base = LoptGenExpression(base->type, base, where, outside);
        t = Tuple::MakeIndir(opcode, common, 0, t->offset, base, 0, field_28, field_3c);
        if (!TupleType::EquivType(type, t->type) && type.IsCompatibleWith(t->type))
            t->type = type;
    } else if (KindIn(kind, 6)) {
        if (!TupleType::EquivType(type, t->type) && type.IsCompatibleWith(t->type)) {
            t = Tuple::Copy(t, MEMPOOL_NONE);
            t->sym = GoptMakeEquivSym(t->sym, type, 0, 0);
            t->type = type;
        }
    } else if (kind == 7) {
        if (!TupleType::EquivType(type, t->type) && type.IsCompatibleWith(t->type)) {
            t = Tuple::Copy(t, MEMPOOL_NONE);
            LoptChangeLeafType(t, type);
        }
    }
    if (type.bits != t->type.bits) {
        if (made && made->opcode == 0x514) {
            LoptChangeLeafType(t, type);
            made->type = type;
        } else {
            t = Tuple::MakeTmpUnary(0x514, type, t, Tuple::InsertBefore, where)->dst;
        }
    }
    return t;
}
