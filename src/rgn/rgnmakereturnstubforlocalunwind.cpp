// A return inside a __try whose value must survive the local unwind: the value goes to a new variable, the
// unwind's continuation becomes a new label in front of the return, and the return is moved behind that label.
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

enum tagMEMPOOL { PoolZero };
class Tuple;
struct tagSYMBOL;

class TupleType {
public:
    union {
        unsigned bits;             // bits 0..11: size, bits 12..16: base type
        unsigned short width : 12;
    };
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short size() const { return width; }
    __forceinline bool IsMultiByte() const { return BaseType() == 6 || BaseType() == 7; }
    __forceinline bool IsRegisterSized() const;
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                    // 0x18
};

// What this function reads and writes of a label's symbol.
#pragma pack(push, 1)
struct LabelSym {
    char field_0[0x37];
    Tuple *label;                  // 0x37
    int field_3b;                  // 0x3b
    char field_3f[8];
    unsigned short field_47 : 1;   // 0x47
};
#pragma pack(pop)

typedef void (__fastcall *Insert)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;                   // 0x04
    unsigned long opcode;          // 0x08
    int field_c;
    TupleType type;                // 0x10
    int field_14;
    Tuple *prev;                   // 0x18
    char field_1c[8];
    union {
        tagSYM *sym;               // 0x24
        LabelSym *target;
    };
    int field_28;
    LabelSym *labelSym;            // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34

    static Tuple *__fastcall MakeUserVar(tagSYMBOL *);
    static Tuple *__fastcall MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeIntConst(TupleType, __int64);
    static Tuple *__fastcall ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *__fastcall FindPrevInstr(Tuple *);
    static int __fastcall HasFallThrough(Tuple *);
    static Tuple *__fastcall MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *);
    static Tuple *__fastcall FindNextLabelOrInstr(Tuple *);
    static Tuple *__fastcall FindNextLabelOrInstrBB(Tuple *);
    static void __fastcall InsertBefore(Tuple *, Tuple *);
    static void __fastcall InsertAfter(Tuple *, Tuple *);
    static Tuple *__fastcall MakeLabelRef(Tuple *, int);
    static void __fastcall ReplaceBranchTarget(Tuple *, Tuple *, int);
    static void __fastcall MoveAfter(Tuple *, Tuple *);
};

int __fastcall iltype(TupleType);
tagSYMBOL *__fastcall newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall SduTreeTop(Tuple *);

extern TupleType g_103f3360;

// Part of the thread's state is an object of its own at +8.
struct WvmState {
    char pad_0[0x123ec];
    int wvm;                       // 0x123ec
};
extern __declspec(thread) WvmState tls_8;

static __forceinline int IsWvm(WvmState *state)
{
    __assume(state != 0);
    _ReadWriteBarrier();
    return state->wvm;
}

static __forceinline bool isPowerOfTwo(unsigned nonzero)
{
    return !(nonzero & (nonzero - 1));
}

// A multi-byte type that a register can hold.
__forceinline bool TupleType::IsRegisterSized() const
{
    return (BaseType() == 6 || BaseType() == 7) && size() != 0 && size() <= 8
        && isPowerOfTwo(size()) && !IsWvm(&tls_8);
}

// @ 0x101e4300 forced frame align on; conv ?MakeLabelRef@Tuple@@SIPAV1@PAV1@H@Z dead=1; reg t477 ecx
Tuple *__fastcall RgnMakeReturnStubForLocalUnwind(Tuple *unwind, Tuple *ret, Tuple *after)
{
    Tuple *var = Tuple::MakeUserVar(newname(iltype(ret->type), ret->type.size(), 1, PoolZero, 4, 0));
    Tuple *top = SduTreeTop(unwind);
    if (ret->type.IsMultiByte() && !ret->type.IsRegisterSized())
        Tuple::MakeMbUnary(0x525, ret->type, var, ret->src,
                           Tuple::MakeIntConst(g_103f3360, (int)ret->type.size()), Tuple::InsertAfter, top);
    else
        Tuple::MakeUnary(0x510, ret->type, var, ret->src, Tuple::InsertAfter, top);
    Tuple::ReplaceSrc(ret, ret->src, var);

    Tuple *def = unwind->src->sym->def;
    Tuple *target = def->src->target->label;
    Tuple *prev = Tuple::FindPrevInstr(target);
    Tuple *where;
    if (Tuple::HasFallThrough(prev))
        where = Tuple::MakeBranch(0x547, 0, target, 0, 0, Tuple::InsertAfter, prev);
    else
        where = prev;
    Tuple *label = Tuple::MakeLabel(newlabel());
    label->labelSym->field_3b = -1;
    label->labelSym->field_47 = 1;
    Tuple::InsertBefore(Tuple::FindNextLabelOrInstr(where), label);
    Tuple *old = def->src;
    Tuple::ReplaceSrc(def, old, Tuple::MakeLabelRef(label, 0));

    Tuple *result = after;
    Tuple *next = Tuple::FindNextLabelOrInstrBB(after->prev);
    if (next) {
        result = next;
        if (next->opcode == 0x547) {
            Tuple::ReplaceBranchTarget(next, label, 0);
            result = next->next;
        }
    }
    Tuple::MoveAfter(label, ret);
    return result;
}
