// Lowering: load an operand into a register in front of the instruction.
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }
char *getmem(unsigned, unsigned);

struct tagSYM;
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: size, 12..16: base type
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;                         // 0x10
    int field_14;
    Tuple *prev;                            // 0x18
    unsigned operandFlags;                  // 0x1c
    union {
        unsigned short line;                // 0x20: of an instruction
        int symbolTag;                      // 0x20: of an operand
    };
    tagSYM *sym;                            // 0x24

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void AppendSrcInstrMemRefRegs(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *ReplaceAndUnlinkSrc(Tuple *t, Tuple *old, Tuple *nw);
    static void Free(Tuple *t);
    static int HasVolatileSrc(Tuple *t);
    static int HasVolatileDst(Tuple *t);
    static Tuple *Volatilize(Tuple *t, int mode);
};
class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *reg;                            // 0x28
    __forceinline RegTuple() : Tuple(1) {}
};
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    int field_28[2];
    Tuple *src;                             // 0x30
    Tuple *dst;                             // 0x34
    int field_38[2];
    __forceinline OpTuple() : Tuple(12) {}
};

extern __declspec(thread) Tuple *tls_7ac;           // free tuples of 0x2c bytes
extern __declspec(thread) Tuple *tls_7fc;           // free tuples of 0x40 bytes
extern __declspec(thread) unsigned short tls_dcbc;  // the source line being compiled

tagSYM *SymMakeTmpVar(TupleType type);
unsigned long MapOpcode(unsigned long op);
unsigned long LoMOVorLEA(Tuple *t);
void GCSetPtrRefTuple(Tuple *t);
Tuple *LoMdReplaceOperand(Tuple *t, Tuple *operand, Tuple *(__fastcall *replace)(Tuple *, Tuple *, Tuple *));

template<class T> static __forceinline T *AllocateTuple(Tuple *&freeList)
{
    Tuple *p = freeList;
    if (p) {
        freeList = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(MP_HEAP, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) T;
}

static __forceinline Tuple *MakeTmpReg(TupleType type)
{
    tagSYM *sym = SymMakeTmpVar(type);
    RegTuple *t = AllocateTuple<RegTuple>(tls_7ac);
    t->opcode = MapOpcode(0x4fb);
    t->reg = 0;
    t->type = type;
    t->sym = sym;
    return t;
}

// The masks are kept as values, as the original has an `and` where a plain test gives a `test`.
static __forceinline unsigned LeafMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0xffe;
    __assume(mask <= 0xffe);
    return mask;
}

static __forceinline unsigned OperandMask(Tuple *t)
{
    unsigned mask = (1u << t->kind) & 0x7e;
    __assume(mask <= 0x7e);
    return mask;
}

// An operand belongs to one instruction: one that is used already is copied.
static __forceinline Tuple *UseLeaf(Tuple *leaf)
{
    if (LeafMask(leaf)) {
        if (leaf->operandFlags & 0x40)
            leaf = Tuple::Copy(leaf, MP_HEAP);
        leaf->operandFlags |= 0x40;
    }
    return leaf;
}

static __forceinline Tuple *MarkUsed(Tuple *leaf)
{
    Tuple *used;
    if (leaf->operandFlags & 0x40)
        used = Tuple::Copy(leaf, MP_HEAP);
    else
        used = leaf;
    used->operandFlags |= 0x40;
    return used;
}

static __forceinline void CompleteInstr(Tuple *where, Tuple *t, Tuple::Insert insert)
{
    Tuple::AppendSrcInstrMemRefRegs(t);
    if (insert)
        insert(where, t);
    unsigned line = tls_dcbc;
    __assume(line <= 0xffff);               // without it the line is read as 16 bits
    t->line = line;
}

static __forceinline Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *dst, Tuple *src, Tuple::Insert insert,
                                      Tuple *where)
{
    OpTuple *t = AllocateTuple<OpTuple>(tls_7fc);
    t->flags |= 1;
    t->opcode = MapOpcode(op);
    t->type = type;
    if (LeafMask(dst))
        dst = MarkUsed(dst);
    t->dst = dst;
    src = UseLeaf(src);
    t->src = src;
    if (op == 0x510 && dst->type.Size() == t->src->type.Size() && !dst->symbolTag)
        dst->symbolTag = src->symbolTag;
    CompleteInstr(where, t, insert);
    GCSetPtrRefTuple(t);
    return t;
}

static __forceinline int HasVolatile(Tuple *t)
{
    if (OperandMask(t))
        return t->operandFlags & 0x100 ? 1 : 0;
    if (t->flags & 1) {
        if (Tuple::HasVolatileSrc(t))
            return 1;
        if (Tuple::HasVolatileDst(t))
            return 1;
    }
    return 0;
}

// @ 0x100c0550 forced 0,1,2,3,4,5,26,7,8,9,27,10,11,12,13,14,15,17,19,18,23,20/6,21,22,28,29,24,25,30,31,16; counts entry=1000 fill; speed off; frame align on; headmerge L4#2 off; swap 97; reg t756 edi; reg t757 edx
Tuple *LoMdLoadOprToReg(Tuple *t, Tuple *operand)
{
    TupleType type = operand->type;
    Tuple *reg = MakeTmpReg(type);
    Tuple *load = MakeUnary(LoMOVorLEA(operand), type, reg, operand, Tuple::InsertBefore, t);
    if (HasVolatile(operand))
        Tuple::Volatilize(load, 0);
    LoMdReplaceOperand(load, static_cast<OpTuple *>(load)->src, Tuple::ReplaceSrc);
    reg = Tuple::ReplaceAndUnlinkSrc(t, operand, reg);
    Tuple::Free(operand);
    return reg;
}
