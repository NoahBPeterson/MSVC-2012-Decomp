// Lowering of the alloca intrinsic: rounds the size up to 16 bytes, probes the stack and reads the new stack pointer.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM;
struct tagSYMBOL;
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;             // 7: a constant
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    int field_1c;
    int line;
    tagSYM *sym;
    __int64 value;
    Tuple *src;
    Tuple *dst;

    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long, unsigned char condition, Tuple *label, Tuple *flags, Tuple *compare,
                             void (*)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeEa(unsigned long, TupleType, tagSYM *, long offset, Tuple *base, Tuple *index);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, void (*)(Tuple *, Tuple *), Tuple *where);
};
extern TupleType g_103fa5bc, g_103fa5e8;

Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
Tuple *LoMakeTmpVarReg(TupleType);
Tuple *MdmGenChkstk(Tuple *size, Tuple *where);
int MdmNeedChkstk(unsigned __int64 size);
void CgiAllocaTouch(Tuple *where, Tuple *address);
tagSYMBOL *newlabel();

// @ 0x100e86c0 forced 0,1,7,8,9,11/2,3,4,5,6,10; frame align on; cse L17#2 off
Tuple *CgiAlloca(Tuple *t, Tuple **args)
{
    int touch = 0;
    Tuple *size = LoForceOprToType(args[0], g_103fa5bc, t);
    if (size->kind != 7) {
        Tuple *rounded = LoMakeTmpVarReg(g_103fa5bc);
        Tuple *add = Tuple::MakeBinary(3, g_103fa5bc, rounded, size, Tuple::MakeIntConst(g_103fa5bc, 15), Tuple::InsertBefore, t);
        // A size that overflows becomes the largest one.
        Tuple *label = Tuple::MakeLabel(newlabel());
        Tuple::InsertBefore(t, label);
        Tuple *compare = Tuple::MakeTmpCompare(0x53d, g_103fa5e8, add->dst, size, Tuple::InsertBefore, label);
        Tuple::MakeBranch(0x546, 4, label, compare->dst, compare, Tuple::InsertAfter, compare);
        Tuple::MakeUnary(0x510, g_103fa5bc, add->dst, Tuple::MakeIntConst(g_103fa5bc, 0x0ffffffffffffff0), Tuple::InsertBefore, label);
        Tuple::MakeBinary(0xa, g_103fa5bc, rounded, rounded, Tuple::MakeIntConst(g_103fa5bc, -16), Tuple::InsertBefore, t);
        size = rounded;
    } else {
        __int64 bytes = (size->value + 15) & ~15;
        if (size->value != 0 && bytes == 0)
            bytes = -16;
        size->value = bytes;
        int need = MdmNeedChkstk(bytes);
        touch = 0;
        if (!need) {
            touch = 1;
            CgiAllocaTouch(t, 0);
        }
    }
    Tuple *result = MdmGenChkstk(size, t);
    Tuple *dst = t->dst;
    if (dst)
        Tuple::MakeUnary(0x114, g_103fa5bc, dst, Tuple::MakeEa(0x4fe, g_103fa5bc, 0, 0, Tuple::MakePhysReg(5, g_103fa5bc), 0),
                         Tuple::InsertBefore, t);
    if (touch)
        CgiAllocaTouch(t, dst);
    return result;
}
