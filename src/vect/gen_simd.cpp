// build: ltcg
// Vectoriser: turn the statements of a vectorised loop body into SIMD intrinsics.

struct tagFUNC;
struct tagBLOCK;
class Tuple;
enum ISA_AVAILABILITY { ISA_DEFAULT };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, 12..16: the base type
    static bool EquivType(const TupleType &a, const TupleType &b);
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};
extern const TupleType g_103e7370;
extern const TupleType g_103e736c;
extern const TupleType g_103e7368;     // the 16-byte vector types
extern const TupleType g_103e818c;
extern const TupleType g_103e8188;
extern const TupleType g_103e8184;     // the 32-byte vector types

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                                     // 0x18, the only definition
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e, field_f;
    TupleType type;                                 // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };         // 0x18
    int field_1c;
    unsigned short line;                            // 0x20
    unsigned short field_22;
    tagSYM *sym;                                    // 0x24
    char field_28[8];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char field_38[0x10];
    unsigned short intrinNum;                       // 0x48

    Tuple *get_src();
    Tuple *get_dst();
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *now);
    static void Remove(Tuple *t, int how);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                                  // 0x1c
    Tuple *last;                                    // 0x20
};

struct tagFUNC {
    char field_0[0x48];
    int baseLine;                                   // 0x48
    char field_4c[0x9c];
    unsigned flags_0 : 4;                           // 0xe8
    unsigned usesXmm : 1;
    unsigned usesYmm : 1;
};

// The thread's state, from its start at offset 8.
struct ThreadState {
    char field_0[0xdca8];
    int fileLine;                                   // 0xdca8, the current line in the file
    char field_dcac[8];
    int line;                                       // 0xdcb4, the same from the function's first line
    char field_dcb8[0xc];
    tagFUNC *func;                                  // 0xdcc4
};

// The thread's block. It is defined here, not only declared: this file's own link then puts it at 0, as in the original.
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

bool VECT_IsAddressInstruction(Tuple *t);
bool VNF_IsAllowableStmtFormIntrinsic(Tuple *t);
void VECT_GenOpIntrinsic(Tuple *t, int width, ISA_AVAILABILITY isa);
Tuple *VECT_GenLoadIntrinsic(Tuple *loop, Tuple *t, int width, ISA_AVAILABILITY isa);
void VECT_GenStoreIntrinsic(Tuple *loop, Tuple *t, int width, ISA_AVAILABILITY isa);
Tuple *VECT_GenConvertIntrinsic(Tuple *t, int width, ISA_AVAILABILITY isa);
void VECT_GenIntrinsicIntrinsic(Tuple *t, int width, ISA_AVAILABILITY isa);

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// Bodies of callees (tupletype.obj, tupleGetSet.obj): the caller relies on the registers they leave alone. The barrier keeps the calls, whose
// results nobody reads.
// A stand-in: the caller loads ecx again for each call but relies on edx.
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    unsigned bits = a.bits;
    return (bits & 0xfff) == (b.bits & 0xfff) && ((bits >> 12) & 0x1f) == b.BaseType();
}

__declspec(noinline) Tuple *Tuple::get_src()
{
    _ReadWriteBarrier();
    return src;
}

__declspec(noinline) Tuple *Tuple::get_dst()
{
    _ReadWriteBarrier();
    return dst;
}

// Loads the byte into a register of its own before the test, as the original does.
static __forceinline unsigned char LoadByte(volatile unsigned char &field)
{
    unsigned char value = field;
    __assume(value < 0x40);
    return value;
}

// The mask is kept in a local and returned, so that the compiler leaves the `and`.
static __forceinline int SymMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool Fits(const TupleType &type)
{
    // volatile: each base type's test loads the size again
    return (*(const volatile unsigned short *)&type.bits & 0xfff) <= 16;
}

static __forceinline int IsXmmScalar(const TupleType &type)
{
    unsigned base = type.BaseType();
    return (base == 12 && Fits(type)) || (base == 13 && Fits(type)) || (base == 14 && Fits(type));
}

static __forceinline int IsXmm(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368) || IsXmmScalar(type);
}

static __forceinline int IsYmm(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e8184) || TupleType::EquivType(type, g_103e8188) ||
        TupleType::EquivType(type, g_103e818c);
}

// @ 0x10173ff0 forced 0,1,2,3,50,51,52,4,5,6,7,8,9,10,11,12,77,78,79,53,54,57,58,59,60,61,64,65,67,70,71,72,73,74,76,55,80,29,30,31,13,15,16,17,18,19,20,24,68,69,28,66,25,26,27,14,32,33,34,35,36,37,40,41,43,45,47,49,62,63,21,46,75/22,23,38,39,42,44,48,56; conv ?VECT_GenOpIntrinsic@@YIXPAVTuple@@HW4ISA_AVAILABILITY@@@Z dead=2; conv ?VECT_GenConvertIntrinsic@@YIPAVTuple@@PAV1@HW4ISA_AVAILABILITY@@@Z dead=2; conv ?VECT_GenIntrinsicIntrinsic@@YIXPAVTuple@@HW4ISA_AVAILABILITY@@@Z dead=2; conv ?VECT_GenStoreIntrinsic@@YIXPAVTuple@@0HW4ISA_AVAILABILITY@@@Z dead=3; conv ?VECT_GenLoadIntrinsic@@YIPAVTuple@@PAV1@0HW4ISA_AVAILABILITY@@@Z dead=3; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad
void VECT_GenSIMDInstructions(Tuple *loop, tagBLOCK *block, int width, ISA_AVAILABILITY isa)
{
    Tuple *last = block->last;
    Tuple *next;
    for (Tuple *t = block->marker->next; t != last; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        if (VECT_IsAddressInstruction(t))
            continue;
        int line = t->line;
        __assume(line >= 0);                        // the line is read before the thread's block is found
        tls_0.state.line = line;
        if (t->line)
            tls_0.state.fileLine = t->line + tls_0.state.func->baseLine;
        switch (t->opcode) {
        case 0x50d:
        case 0x529:
            break;
        case 0x510:
            if (LoadByte(t->dst->kind) == 6) {
                VECT_GenStoreIntrinsic(loop, t, width, isa);
                break;
            }
            {
                Tuple *src = t->src;
                if (SymMask(src) && src->sym->def) {
                    Tuple *def;
                    if (IsXmm(src->type))
                        def = src->sym->def;
                    else
                        def = src->sym->def->ud_link;
                    Tuple::ReplaceDst(def, def->dst, t->dst);
                    Tuple::Remove(t, 0);
                } else {
                    t->get_dst();
                    t->get_src();
                    t->type = src->type;
                }
            }
            break;
        case 0x512:
            VECT_GenLoadIntrinsic(loop, t, width, isa);
            break;
        case 0x514:
            VECT_GenConvertIntrinsic(t, width, isa);
            break;
        case 0x553:
            if (VNF_IsAllowableStmtFormIntrinsic(t)) {
                VECT_GenIntrinsicIntrinsic(t, width, isa);
                break;
            }
            switch (t->intrinNum) {
            case 0x1fd:
            case 0x2ac:
            case 0x2f6:
            case 0x311: case 0x312: case 0x313:
            case 0x547:
            case 0x845: case 0x846: case 0x847: case 0x848: case 0x849:
                break;
            default:
                for (Tuple *src = t->src; src; src = src->next)
                    ;
                break;
            }
            break;
        default:
            VECT_GenOpIntrinsic(t, width, isa);
            break;
        }
    }

    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    tagFUNC *func = state->func;
    for (Tuple *t = block->marker->next; t != block->last; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (func->usesXmm && (width == 0x80 || func->usesYmm))
            return;
        Tuple *leaf = t->src;
        int pass = 0;
        for (;;) {
            if (!leaf) {
                if (pass++)
                    break;
                leaf = t->dst;
                if (!leaf)
                    break;
            }
            func->usesXmm |= IsXmmScalar(leaf->type);
            func->usesYmm |= IsYmm(leaf->type);
            leaf = leaf->next;
        }
    }
}
