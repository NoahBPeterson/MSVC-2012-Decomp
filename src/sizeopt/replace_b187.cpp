// build: ltcg
// SzoReplace (sizeopt.obj): replaces the destination `a` of an instruction by `b`, giving `b` the type of `a` when the
// two differ. Returns 0 when the leaf, its symbol or the instruction cannot change size.
//
// The whole-program link: SmdCanResizeReg reads none of its arguments, so the original loads neither its first nor its
// third one, and it keeps sizeA in edx over the call. Its body is here for that.
struct tagSYM;

// With these two constructors the class is not plain data, so an argument of this type is built in its slot.
class TupleType {
public:
    unsigned bits;                                  // the low 12 bits are the size

    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned short size() const { return (unsigned short)bits & 0xfff; }
    static bool EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    int field_20;
    tagSYM *sym;                                    // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static Tuple *FindDstSym(Tuple *t, tagSYM *sym);
};

struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;                             // 0x08
    unsigned char field_9;                          // 0x09, flags
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                                   // 0x0c
    int field_10;
    int field_14;
    Tuple *definition;                              // 0x18
    int field_1c;
    int field_20;
    int size;                                       // 0x24
    int offset;                                     // 0x28, in the base symbol
};

struct GlobalState {
    char field_0[0x398];
    unsigned flags;                                 // 0x398
};

// The thread's state from offset 8 on.
struct ThreadState {
    char field_8[0x850 - 8];
    GlobalState *field_850;
};
// Defined here with its first 8 bytes, so that the link gives every member its offset in the original.
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_block;

Tuple *SzoMakeRetypeLeaf(Tuple *leaf, TupleType type, int size);
int SmdShortenReplace(Tuple *t, int size);
void SzoResizeInstr(Tuple *t, int size);

__declspec(noinline) int SmdCanResizeReg(tagSYM *, int, int)
{
    return 1;
}

static __forceinline int IsSymbolOperand(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline unsigned GlobalFlags()
{
    ThreadState *state = &tls_block.state;
    __assume(state != 0);
    return state->field_850->flags;
}

// @ 0x101ad8f0 forced 0,45,46,1,2,3,4,5,22,23,35,39,40,41,43,44,27,34/6,7,8,9,10,19,20,21,11,12,13,42,14,15,16,17,18,24,25,26,28,29,30,31,32,33,36,37,38; reg _t$1#1 eax; reg t537 ecx
int SzoReplace(Tuple *t, Tuple *a, Tuple *b, Tuple *(*f)(Tuple *, Tuple *, Tuple *))
{
    // Not a loop: `continue` goes past the retyping, to the one ReplaceDst that every way through shares.
    if (!TupleType::EquivType(a->type, b->type)) do {
        int sizeA = 0;
        int sizeB = 0;
        if (Kind(a) == 1)
            sizeA = a->sym->offset;
        if (b->kind == 1)
            sizeB = b->sym->offset;
        switch (b->kind) {
        case 1:
            if (IsSymbolOperand(b) && b->sym->definition) {
                if (b->sym->offset > 0 && b->type.size() == 1 && a->type.size() > 1)
                    return 0;
                Tuple *found = Tuple::FindDstSym(b->sym->definition, b->sym);
                int size = a->type.size();
                if (found->sym->offset >= size) {
                    if (((unsigned short)a->type.bits ^ (unsigned short)found->type.bits) & 0xfff)
                        return 0;
                    b = found;
                }
                if (sizeB > 0 && sizeA > 0 && sizeA != sizeB)
                    return 0;
            } else if (GlobalFlags() & 0x78000000) {
                if (b->sym && (b->sym->field_9 & 2) && a->type.size() + b->sym->offset + sizeA > b->sym->base->size)
                    return 0;
            }
            if (!SmdCanResizeReg(b->sym, sizeA, sizeB))
                return 0;
            break;
        case 3:
        case 4:
            if (sizeA > 0 || a->type.size() != 4)
                return 0;
            break;
        case 2:
            if (t->opcode == 0x4fc) {
                if ((GlobalFlags() & 0x78000000) && (b->sym->field_9 & 2) &&
                    a->type.size() + b->sym->offset > b->sym->base->size)
                    return 0;
                break;
            }
            // falls through
        case 6:
            if (b->type.size() < a->type.size()) {
                if (!SmdShortenReplace(t, b->type.size()))
                    return 0;
                SzoResizeInstr(t, b->type.size());
                continue;                           // the instruction shrank, `b` keeps its type
            }
            break;
        }
        b = SzoMakeRetypeLeaf(b, a->type, sizeA);
    } while (0);
    Tuple::ReplaceDst(t, a, b);
    return 1;
}
