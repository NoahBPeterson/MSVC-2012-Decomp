// Computing the number of times a loop runs, on the loop optimiser's calculator list (globlopt.obj).
class Tuple;

enum TyBaseType { TyInt = 1, TyUnsigned = 2 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;                          // bits 0..11: the size in bytes, 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, TY_ALIGN_DEFAULT); }
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    __forceinline unsigned Base() const { return bits >> 12 & 0x1f; }
    __forceinline bool operator!=(TupleType other) const { return bits != other.bits; }
    __forceinline bool IsInteger() const { return (1 << Base() & 0x1e) != 0; }

private:
    // noalias: as the whole-program link found, it changes nothing but its object.
    __declspec(noalias) void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagSYM {
    char pad_0[0x18];
    void *field_18;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // 0x04
    unsigned long opcode;                   // 0x08
    unsigned char kind;                     // 0x0c  7: a constant
    unsigned char flags;
    char pad_e[2];
    TupleType type;                         // 0x10
    int field_14;
    Tuple *prev;                            // 0x18
    char pad_1c[8];
    tagSYM *sym;                            // 0x24
    char pad_28[8];
    Tuple *src;                             // 0x30
    Tuple *dst;                             // 0x34

    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
};

struct LoptState {
    char pad_0[0xdde0];
    Tuple *calcList;                        // 0xdde8 of the thread's block: the end of the calculator's list
};
extern __declspec(thread) LoptState tls_8;
extern TupleType g_103e7904;                // the four-byte unsigned type

void LoptCalcClear();
Tuple *SduReplicatePureTree(tagSYM *sym, Tuple **first, Tuple **last);
Tuple *RdrAddCvts(Tuple **leaf, TupleType type, Tuple **where);
Tuple *OptInstrExpr(Tuple *t);

// (limit - start [- 1] [+ step] [+ extra]) / step [+ 1], as four bytes
// @ 0x1008b4c0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,24,25,26,27,28,29,30,31,33,34,22,23,32; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; counts entry=1000 L6#1=1/999 L6#2=998/1 L8#1=1/999 L10#1=1/999 L10#2=998/1 L12#1=999/1 L15#1=990/10 L19#1=999/1 L25#1=1/999 L25#2=1/998 L29#1=990/10 L30#1=1/9 L30#2=1/8 L32#1=4/4 L38#1=999/1 fill; speed off; reg _start$1 ecx; reg t661 edx; reg t679 eax; reg t678 ecx
Tuple *LoptCountCalculator(Tuple *start, Tuple *limit, Tuple *step, Tuple *extra, TupleType type,
                           unsigned char adjust, unsigned char inclusive, unsigned char addStep,
                           unsigned char exact)
{
    LoptCalcClear();
    LoptState *state = &tls_8;
    __assume(state != 0);
    Tuple *list = state->calcList;
    bool simple = !exact && !adjust && !inclusive && !addStep && !extra && start->kind == 7;
    Tuple *t = Tuple::MakeTmpBinary(0x52d, type, limit, start, Tuple::InsertBefore, list);
    if (adjust)
        t = Tuple::MakeTmpBinary(0x52d, type, t->dst, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, list);
    if (inclusive || addStep)
        t = Tuple::MakeTmpBinary(0x52c, type, t->dst, step, Tuple::InsertBefore, list);
    if (extra)
        t = Tuple::MakeTmpBinary(0x52c, type, t->dst, extra, Tuple::InsertBefore, list);
    Tuple *leaf = t->dst;
    if ((type.bits & 0x1f000) == 0x1000) {
        type = TupleType(TyUnsigned, type.Size());
        RdrAddCvts(&leaf, type, &t);
    }
    if (simple) {
        t = Tuple::MakeTmpBinary(0x52c, type, leaf, step, Tuple::InsertBefore, list);
        leaf = t->dst;
    }
    t = Tuple::MakeTmpBinary(0x534, type, leaf, step, Tuple::InsertBefore, list);
    leaf = t->dst;
    if (!simple && !exact) {
        t = Tuple::MakeTmpBinary(0x52c, type, leaf, Tuple::MakeIntConst(type, 1), Tuple::InsertBefore, list);
        leaf = t->dst;
    }
    if (type != g_103e7904) {
        if (type.Size() > 4 && type.IsInteger()) {
            TupleType wide(TyUnsigned, type.Size());
            if (type != wide)
                RdrAddCvts(&leaf, wide, &t);
        } else {
            RdrAddCvts(&leaf, g_103e7904, &t);
        }
    }
    if (exact)
        t = Tuple::MakeTmpBinary(0x52c, g_103e7904, leaf, Tuple::MakeIntConst(g_103e7904, 1), Tuple::InsertBefore,
                                 list);
    {
        Tuple *first;
        Tuple *last;
        SduReplicatePureTree(t->dst->sym, &first, &last);
        LoptCalcClear();
        for (t = first; t;) {
            Tuple *next = t->next;
            Tuple::InsertBefore(list, t);
            t = next;
        }
    }
    t = list->prev;
    leaf = Tuple::MakeSym(0x4fc, t->dst->type, t->dst->sym);
    leaf->sym->field_18 = 0;
    Tuple::ReplaceDst(t, t->dst, leaf);
    OptInstrExpr(t);
    return list->prev;
}
