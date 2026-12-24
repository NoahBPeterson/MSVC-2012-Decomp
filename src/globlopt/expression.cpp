// Generating the expression that a tuple's symbol stands for, in another type if need be (globlopt.obj).
// IsOpcodeSignSensitive stands here with its own body because the link used what it knew of it: it leaves edx alone, and
// LoptGenExpression keeps a constant there over the call.
// build: ltcg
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
    static __declspec(noinline) unsigned char IsOpcodeSignSensitive(unsigned long opcode);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                               void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeIndir(unsigned long opcode, TupleType type, tagSYM *sym, long offset, Tuple *base,
                            Tuple *index, unsigned, unsigned char);
};

struct LoptState {                          // the thread's variables from 8 on
    char field_0[0xde20];
    tagBV *available;                       // tls_de28: the expressions that are available
};

// Defined here, so that the link of this file puts the state at its original offset.
struct ThreadBlock { __int64 field_0; LoptState state; };
__declspec(thread) ThreadBlock tls_0;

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
    unsigned char k = kind;             // the copy keeps the load of the kind apart from the shift
    int found = (1 << k) & set;
    if (!found)
        return 0;
    return found;
}

static __forceinline LoptState *State()
{
    LoptState *state = &tls_0.state;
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

unsigned char Tuple::IsOpcodeSignSensitive(unsigned long op)
{
    switch (op) {
    case 0x514:
    case 0x534: case 0x535: case 0x536: case 0x537:
    case 0x53d:
    case 0x541: case 0x542: case 0x543: case 0x544:
        return 1;
    default:
        return 0;
    }
}

// @ 0x100cd090 forced 0,1,8,9,6,20,21,31,32,42,43,50,51,45,46,47,48,10,2,12,13,22,23,15,16,17,3,4,5,14,29,30,34,35,37,38,39,40,64,65,66,69,41,70,73,74,56,57,71,7,18,19,36,52,53,44,28,49,58,59,60,83,24,61,62,67,75,76,77,68~,25,26,33,54,55,63,11/80,81,82,72,27,78,79; speed off; counts entry=1000000 L4#1=900000/100000 L9#1=100000/5000 L9#2=5000/30000 L9#3=839000/1000 L9#4=5000/900000 L9#5=5000/30000 L9#6=1000/5000 L20#1=100000/300000 L25#1=30000/900000 L25#2=10000/90000 L25#3=1000/900000 L25#4=300000/5000 L26#1=30000/60000 L26#2=50000/10000 L26#3=900000/1000 L30#1=300000/30000 L30#2=900000/5000 L34#1=5000/300000 L35#1=900000/100000 L35#2=1000/3000 L35#3=30000/5000 L39#1=300000/5000 L47#1=100000/800000 L52#1=100000/30000 L52#2=30000/900000 L52#3=5000/900000 L52#6=900000/1000 L54#1=790000/10000 L54#2=900000/1000 L59#1=30000/30000 L65#1=140000/1000 L72#1=900000/100000 L76#1=30000/1000 L78#1=40000/100000 L79#1=300000/100000 L79#2=5000/5000 L84#1=30000/100000 L85#1=39000/1000 L85#2=1000/1000 L90#1=990000/5000 L91#1=30000/30000 L91#2=900000/900000 fill; prio _made$1 first; reg _made$1 ebx; reg s1288 edx; reg t1066 ecx; reg s1283 ecx; reg _expression$1#3 eax; cse L35#6 off; cse L39#6 off; cse L55#4 off; cse L9#1 off; cse L9#2 off; cse L9#3 off; cse L9#4 off; cse L9#5 off; cse L9#6 off; cse L9#7 off; cse L9#8 off; cse L9#9 off; cse L9#10 off; cse L9#11 off; cse L9#12 off; cse L65#1 off; cse L65#2 off; cse L78#1 off; cse L78#2 off; cse L78#3 off; cse L79#1 off; cse L79#2 off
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
        bool generate = false;              // the symbol itself will not do
        switch (opcode) {
        case 0x539: case 0x53a: case 0x53b: case 0x53c:
            opcode = LoptTranslateOpcode(opcode);
            generate = true;
            break;
        case 0x51a: case 0x552: case 0x553:
            break;
        case 0x512:
            if (!SbvTestBit(State()->available, sym->bit))
                break;
        default:
            unsigned char live;
            if (outside ? (sym = t->sym, true)
                        : (live = LoptIsLoopLiveIn(t), sym = t->sym, !live || (sym->flags & 2))) {
                if (sym->expression && SbvTestBit(tls_0.state.available, sym->bit) && GoptGetAvailbleAssign(t->sym, tls_0.state.available))
                    break;
                generate = true;
                for (Tuple *src = expression->src; src; src = src->next) {
                    if (IS_COMPUTED(src)) {
                        generate = false;
                        break;
                    }
                    if (IS_INDIR(src)) {
                        if (Base(src) && IS_COMPUTED(Base(src))) {
                            generate = false;
                            break;
                        }
                        if (Index(src) && IS_COMPUTED(Index(src))) {
                            generate = false;
                            break;
                        }
                    }
                }
            }
        }
        if (generate) {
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
