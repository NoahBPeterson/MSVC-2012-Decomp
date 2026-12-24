// build: ltcg
// OptFoldConvert (optimize.obj), moved from optimize/opt.cpp. The whole-program link knows that EquivType writes
// nothing, so the original shares its reads of the instruction over the calls.
struct tagSYM;
struct tagBLOCK;

class TupleType {
public:
    union {
        unsigned bits;
        struct {
            unsigned low : 12;
            unsigned base : 5;
            unsigned rest : 15;
        };
    };
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    tagSYM *sym;                                    // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
};

Tuple *__fastcall OptLiftSrc(Tuple *instr, Tuple *src);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

// A stand-in for the callee matched in fgopt/equivtype.cpp, with the same result. It uses edx, which that body leaves
// alone: the original does not count on edx after the call.
__declspec(noinline) bool __fastcall TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    unsigned difference = a.bits ^ b.bits;
    if (difference & 0x80000000)
        return (difference >> 3) % 7 > 6;
    return a.bits == b.bits;
}

struct OptState {
    char field_0[0x123ec];
    int field_123ec;                                // the thread's 0x123f4
};

// The thread's block; defined here, so that the link of this file alone puts it at 0.
struct ThreadBlock {
    char field_0[8];
    union {
        OptState state;                             // an object of its own at 8
        struct {
            char field_8[0xf6ec - 8];
            int changed;                            // 0xf6ec: set when a pass changed the tree
        };
    };
};
__declspec(thread) ThreadBlock tls_0;

static __forceinline OptState *State()
{
    OptState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

enum { OP_CONVERT = 0x514 };
#define TYPE_SIZE(t) ((unsigned short)((t).bits & 0xfff))

// The mask of the integer base types; returned as a value, it is tested with and, not test.
static __forceinline int IntegerMask(TupleType type)
{
    int mask = (1 << type.base) & 0x1e;
    if (!mask)
        return 0;
    return mask;
}

// The leaf test's mask, returned as a value for the same reason.
static __forceinline int LeafMask(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 0xffe;
    if (!mask)
        return 0;
    return mask;
}

// The original reads the operand of the inner convert anew at each use.
static __forceinline Tuple *Src(Tuple *t) { return *(Tuple *volatile *)&t->src; }

// A convert of a convert folds into one, or goes away when it changes nothing.
// @ 0x101dd810 forced counts entry=0 bi@1.0=0:0:0 fill; speed off; frame align pad; reg _instr$1 edi; reg _src$1 ebx; spill _size$1; corder _type < _parent$1; reg s514 eax; reg t399 ecx
Tuple *__fastcall OptFoldConvert(Tuple *instr, Tuple *parent)
{
    while (instr->opcode == OP_CONVERT) {
        // Structs: a plain short is widened to a register's 32 bits, and the original keeps 16.
        struct { unsigned short value; } size;
        struct { unsigned short value; } srcSize;
        Tuple *src = instr->src;
        if (TupleType::EquivType(instr->type, src->type)) {
            Tuple *result = instr->src;
            OptLiftSrc(instr, parent);
            tls_0.changed = 1;
            return result;
        }
        TupleType type;
        type.bits = *(volatile unsigned *)&instr->type.bits;    // the size below is a read of its own
        if (!IntegerMask(type))
            break;
        size.value = TYPE_SIZE(instr->type);
        srcSize.value = TYPE_SIZE(src->type);
        if (size.value > srcSize.value)
            break;
        if (src->opcode != OP_CONVERT)
            break;
        if (!IntegerMask(Src(src)->type))
            break;
        if (TYPE_SIZE(src->type) <= TYPE_SIZE(Src(src)->type)
            && TYPE_SIZE(Src(src)->type) <= (State()->field_123ec ? 4 : 8)) {
            OptLiftSrc(src, instr);
            tls_0.changed = 1;
            break;
        }
        if (TYPE_SIZE(src->type) < TYPE_SIZE(Src(src)->type))
            break;
        if (!TupleType::EquivType(Src(src)->type, instr->type))
            break;
        if (LeafMask(Src(src)))
            break;
        Tuple *dst = src->dst;
        dst->sym = SymMakeEquiv(dst->sym, type, size.value, 0);
        dst->type = instr->type;
        src->type = instr->type;
        OptLiftSrc(instr, parent);
        tls_0.changed = 1;
        instr = src;
    }
    return instr;
}
