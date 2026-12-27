// build: /Zc:wchar_t-
// Puts the callee's return value where the call used its result (inline.obj).
//
// The declarations are this file's own and not those of rewrite_b177.h, because FindUseSym has to be noalias here.

struct tagSYM;
struct s_realt;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
    __forceinline unsigned short Size() const { return bits & 0xfff; }
};

enum { KIND_REG = 1, KIND_SYM, KIND_DATA_ADDR, KIND_CODE_ADDR, KIND_INT_CONST = 7, KIND_FLOAT_CONST };
enum { OP_REG = 0x4fb, OP_AUTO_SYM, OP_STATIC_SYM };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char isGcPtrRef;                       // bit 7
    unsigned char field_e[2];
    TupleType type;
    int field_14;
    Tuple *prev;
    union {
        unsigned operandFlags;
        struct { unsigned field_1c : 8; unsigned isVolatile : 1; };
    };
    int line;
    union { tagSYM *sym; unsigned short rangeNumber; s_realt *real; };
    __int64 value;
    Tuple *src;
    Tuple *dst;

    // noalias: the original was linked as a whole program and knew that this function does not keep the address of `use`.
    // Without it c2 stores the new `use` before it reads the symbol whose kind it tests, and not after the first test.
    static __declspec(noalias) Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **use);
    static Tuple *FindMemRef(Tuple *t, Tuple *use, Tuple **found);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static void Free(Tuple *t);
    static void Unlink(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static int HasVolatile(Tuple *t);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeReg(unsigned long op, TupleType type, tagSYM *sym, tagSYM *base);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeFloatConst(TupleType type, s_realt *value);
    void set_isGcPtrRef(unsigned char v);
};

struct tagSYM {
    TupleType type;
    void *symbol;
    unsigned char kind;                             // 0x08
    unsigned char field_9[3];
    tagSYM *base;                                   // 0x0c
    int field_10[2];
    Tuple *def;                                     // 0x18
};

Tuple *MoveExpr(Tuple *t, int line);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
void assert(const unsigned short *file, int line);

static __forceinline int IsRegOrSym(Tuple *t) { return (1 << t->kind) & 6; }
static __forceinline bool IsKind3Or4(tagSYM *sym) { return sym->kind == 3 || sym->kind == 4; }
static __forceinline bool IsKind5Or6(tagSYM *sym) { return sym->kind == 5 || sym->kind == 6; }

// The __assume keeps the kind in a register of its own, as in accessors.h.
static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }

// @ 0x10191ac0 forced 0,1,25,26,31,32,34,33,2,16,15,3,4,11,14,17,18,21,22,23,24,10,27,28,30,29,19,20,5,7,12,9,13/6,8; prio from first; cse L41 off; reg t538 edx; reg t539 eax; reg current esi; prio current first; reg leafType eax
Tuple *SubstituteReturnExpr(Tuple *instr, Tuple *&value)
{
    Tuple *use, *found;                             // both out here: that keeps the call of assert a call, not a jump
    Tuple *owner = Tuple::FindUseSym(instr, instr->dst->sym, &use);
    Tuple *from = value;
    switch (from->kind) {
    case KIND_REG:
        __assume(from != 0);                        // two cases, not one: the original tests each kind
    case KIND_SYM: {
        Tuple *result;
        if (from->type.bits == use->type.bits) {
            result = Tuple::ReplaceAndUnlinkSrc(owner, use, from);
            Tuple::Free(use);
        } else {
            tagSYM *sym = SymMakeEquiv(from->sym, use->type, use->type.Size(), 0);
            Tuple *current = value;
            unsigned char kind = KindOf(current);
            TupleType leafType = use->type;
            Tuple *leaf;
            if (kind == KIND_SYM)
                leaf = Tuple::MakeSym(current->opcode, leafType, sym);
            else
                leaf = Tuple::MakeReg(OP_REG, leafType, sym, sym->base);
            result = Tuple::ReplaceSrc(owner, use, leaf);
            Tuple::Free(value);
            value = leaf;
        }
        if (IsRegOrSym(result)) {
            Tuple *def = result->sym->def;
            if (def) {
                Tuple::Unlink(def);
                def->rangeNumber += owner->rangeNumber;
                Tuple::InsertBefore(owner, def);
                MoveExpr(def, owner->rangeNumber);
            }
        }
        return owner;
    }
    case KIND_DATA_ADDR:
        if (use->operandFlags & 0x80) {
            use = Tuple::FindMemRef(owner, use, &found);
            unsigned long op = IsKind3Or4(from->sym) || IsKind5Or6(from->sym) ? OP_AUTO_SYM : OP_STATIC_SYM;
            Tuple *leaf = Tuple::MakeSym(op, use->type, SymMakeEquiv(from->sym, use->type, use->type.Size(), 0));
            leaf->isVolatile = Tuple::HasVolatile(use);
            (found == owner->dst ? Tuple::ReplaceDst : Tuple::ReplaceSrc)(owner, use, leaf);
            Tuple::Free(value);
            value = leaf;
        } else {
            Tuple::ReplaceSrc(owner, use, from);
        }
        return owner;
    case KIND_CODE_ADDR:
        break;
    case KIND_INT_CONST: {
        TupleType &type = use->type;
        if (!TupleType::EquivType(from->type, type)) {
            Tuple *leaf = Tuple::MakeIntConst(type, from->value);
            if (value->isGcPtrRef & 0x80)
                leaf->set_isGcPtrRef(1);
            Tuple::ReplaceSrc(owner, use, leaf);
            Tuple::Free(value);
            value = leaf;
            return owner;
        }
        break;
    }
    case KIND_FLOAT_CONST: {
        TupleType &type = use->type;
        if (!TupleType::EquivType(from->type, type)) {
            Tuple *leaf = Tuple::MakeFloatConst(type, (s_realt *)&from->real);
            Tuple::ReplaceSrc(owner, use, leaf);
            Tuple::Free(value);
            value = leaf;
            return owner;
        }
        break;
    }
    default:
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\inline.c", 0x1f1b);
        __assume(0);
    }
    Tuple::ReplaceSrc(owner, use, from);
    return owner;
}
