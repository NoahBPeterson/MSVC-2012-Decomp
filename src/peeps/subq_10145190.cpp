// build: /O2
// peeps.obj: give an instruction that reads or sets the condition codes its flags-register operand.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }

char *__fastcall getmem(unsigned heap, unsigned size);

class Tuple;

#pragma pack(push, 4)
struct tagSBV {                             // one 64-bit piece of a sparse bit vector
    unsigned index;                         // number of its first bit
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)

struct tagBV {
    tagSBV *nodes;
};

struct tagSYM {
    char field_0[8];
    unsigned char kind;                     // 0x08: 1 for a register
    char field_9[3];
    tagSYM *base;                           // 0x0c
    char field_10[16];
    unsigned number;                        // 0x20
    long size, offset;                      // 0x24, 0x28
    char field_2c[0x38];
};

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    Tuple *next;                            // 0x04
    unsigned opcode;                        // 0x08
    unsigned char kind;                     // 0x0c
    unsigned char flags;                    // 0x0d
    unsigned char allocationFlags;          // 0x0e
    unsigned char condition;                // 0x0f
    TupleType type;                         // 0x10
    unsigned field_14;
    Tuple *prev;                            // 0x18
    unsigned operandFlags;                  // 0x1c
    unsigned field_20;
    union { tagSYM *sym; tagBV *regs; };    // 0x24

    __forceinline Tuple(unsigned char k) { kind = k; }
    __forceinline unsigned IsMemRef() const               // the mask itself, or 0
    {
        unsigned mask = (1u << kind) & 0x60;
        if (!mask)
            return 0;
        return mask;
    }
    __forceinline unsigned IsLeaf() const                 // the mask itself, or 0
    {
        unsigned mask = (1u << kind) & 0xffe;
        if (!mask)
            return 0;
        return mask;
    }

    static Tuple *FindSrcRegInterf(Tuple *, tagSYM *);
    static Tuple *MakePhysReg(unsigned long, TupleType);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *GetListTail(Tuple *);
    static Tuple *GetListTailBeforeVolatilePas(Tuple *);
    static Tuple *GetListTailBeforeAuxiliaries(Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
};

class RegTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    tagSYM *reg;                            // 0x28
    __forceinline RegTuple() : Tuple(1) {}
};

class ImmTuple : public Tuple {
public:
    int value;                              // 0x28
};

class OpTuple : public Tuple {
public:
    char field_28[8];
    Tuple *src, *dst;                       // 0x30, 0x34
    char field_38[4];
    unsigned char setCondition;             // 0x3c: of opcode 0x552
};

extern __declspec(thread) Tuple *tls_7ac;           // free RegTuples
extern __declspec(thread) tagSYM *tls_113f4;        // the register symbols
extern const int TupCCEncode[];
extern const unsigned long MdCCToReg[];
extern const unsigned __int64 BIT_masks[];
extern TupleType g_103fa828;                        // the type of the flags

void __fastcall GCSetPtrRefTuple(Tuple *);

enum { REG_FLAGS = 0x161, REG_FLAGS_162 = 0x162, REG_FLAGS_16A = 0x16a };

static __forceinline tagSYM *RegisterSymbols()
{
    tagSYM *symbols = tls_113f4;
    __assume(symbols != 0);
    return symbols;
}

static __forceinline bool Overlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

static __forceinline unsigned char TestBit(tagBV *set, unsigned long bit)
{
    tagSBV *node = set->nodes;
    unsigned index = bit & ~63;
    while (node && node->index < index)
        node = node->next;
    if (!node || node->index != index)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

static __forceinline Tuple *FindDstRegInterf(OpTuple *instr, tagSYM *sym)
{
    Tuple *p = instr->dst;
    if (p) {
        tagSYM *base = sym->base;
        do {
            if (p->kind == 1) {
                tagSYM *reg = ((RegTuple *)p)->reg;
                if (reg && reg->base == base && Overlaps(reg, sym))
                    break;
            } else if (p->kind == 10) {
                tagBV *regs = p->regs;
                if (TestBit(regs, base->number))
                    break;
            }
            p = p->next;
        } while (p);
    }
    return p;
}

static __forceinline Tuple *NewPhysReg(unsigned long number, const TupleType &type)
{
    tagSYM *sym = &RegisterSymbols()[number];
    Tuple *p = tls_7ac;
    TupleType saved = type;
    volatile unsigned stored = saved.bits;          // the original stores the type and never reads it back
    if (p) {
        tls_7ac = p->next;
        memset(p, 0, sizeof(RegTuple));
    } else {
        p = (Tuple *)getmem(0, sizeof(RegTuple));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    RegTuple *t = ::new(p) RegTuple;
    t->opcode = 0x4fb;
    t->type = saved;
    t->sym = sym;
    t->reg = sym;
    return t;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// The operand after which a new one goes, or 0 for the start of the list.
static __forceinline Tuple *InsertionPoint(OpTuple *t, Tuple *volatile &list, Tuple *leaf)
{
    if ((leaf->IsLeaf() && (leaf->operandFlags & 0x80)) || leaf->kind == 11 || leaf->kind == 10) {
        if (t->kind == 14 && !(leaf->kind == 11 && (leaf->operandFlags & 0x100)))
            return Tuple::GetListTailBeforeVolatilePas(list);
        return Tuple::GetListTail(list);
    }
    if (t->kind == 14 && KindOf(leaf) == 1 && ((RegTuple *)leaf)->reg && ((RegTuple *)leaf)->reg->kind == KindOf(leaf))
        return Tuple::GetListTailBeforeVolatilePas(list);
    return Tuple::GetListTailBeforeAuxiliaries(list);
}

static __forceinline void AppendDstInline(OpTuple *t, Tuple *dst)
{
    Tuple *leaf = Tuple::UseLeaf(dst);
    Tuple *volatile next = t->dst;                  // the original reads it from the stack at each use
    Tuple *tail = InsertionPoint(t, next, leaf);
    if (tail) {
        next = tail->next;
        tail->next = leaf;
    } else {
        t->dst = leaf;
    }
    if (leaf->IsMemRef() && !(leaf->operandFlags & 0x8000))
        Tuple::AppendSrcMemRefRegs(t, leaf);
    GCSetPtrRefTuple(t);
    if (Tuple *rest = next) {
        Tuple *last = leaf;
        while (Tuple *after = last->next)
            last = after;
        last->next = rest;
    }
}

// @ 0x10145190 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,62,63,20,21,22,23,24,25,26,27,28,29,64,65,66,67,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,85,86,30,31,32,33,56,57,58,96,72,54,55,59,60,61,71,68,69,70,73,74,75,18,19,76,90,81,78,80,82,83,79,88,89,77,87,84,91,92,93,94,95,97,98/99,100,101,102,103,104,105,106,107,108,109,110,111,112,113,114; lines docs/forced/10145190.txt
void __fastcall CCSetUse(Tuple *instr)
{
    OpTuple *t = (OpTuple *)instr;
    if (!(t->flags & 1))
        return;

    // The condition the instruction tests, or 0.
    unsigned char cc = 0;
    switch (t->opcode) {
    case 0xff: case 0x100: case 0x546:
        cc = t->condition & 0x1f; break;
    case 0x552:
        cc = t->setCondition; break;
    case 0x26: case 0x27a: cc = 1; break;
    case 0x27: case 0x27b: cc = 2; break;
    case 0x22: case 0x276: cc = 15; break;
    case 0x2e: case 0x282: cc = 3; break;
    case 0x24: case 0x278: cc = 7; break;
    case 0x29: case 0x27d: cc = 8; break;
    case 0x31: case 0x285: cc = 4; break;
    case 0x25: case 0x279: cc = 10; break;
    case 0x28: case 0x27c: cc = 9; break;
    case 0x2f: case 0x283: cc = 6; break;
    case 0x30: case 0x284: cc = 5; break;
    case 0x2a: case 0x27e: cc = 11; break;
    case 0x2b: case 0x27f: cc = 12; break;
    case 0x2c: case 0x280: cc = 13; break;
    case 0x2d: case 0x281: cc = 14; break;
    case 0x23: case 0x277: cc = 16; break;
    }
    if (cc) {
        Tuple *use = Tuple::FindSrcRegInterf(t, &tls_113f4[REG_FLAGS]);
        ((RegTuple *)use)->reg = &RegisterSymbols()[MdCCToReg[TupCCEncode[cc]]];
        return;
    }

    Tuple *def = FindDstRegInterf(t, &tls_113f4[REG_FLAGS]);
    switch (t->opcode) {
    case 0x0a: case 0x0f: case 0x10: case 0x12: case 0x13: case 0x14: case 0x15: case 0x18:
    case 0x4f: case 0x54: case 0x76: case 0x82: case 0xf3: case 0xf4: case 0xf5: case 0xf6:
    case 0x120: case 0x121: case 0x125: case 0x126: case 0x127: case 0x163: case 0x16d:
    case 0x20e: case 0x212: case 0x21a: case 0x21c: case 0x288: case 0x289: case 0x28b:
    case 0x2a4: case 0x2b2: case 0x2b5: case 0x2c1: case 0x2cd:
    case 0x4ea: case 0x4eb: case 0x4ed: case 0x4ee:
        if (!def)
            AppendDstInline(t, NewPhysReg(REG_FLAGS, g_103fa828));
        break;
    case 0x03: case 0x110: case 0x11f: case 0x169: case 0x28a: case 0x29e: case 0x4e9: case 0x4ec:
        if (!def)
            Tuple::AppendDst(t, Tuple::MakePhysReg(REG_FLAGS, g_103fa828));
        break;
    case 0x51b:
        if (((ImmTuple *)t->src)->value != 0xb9d)
            break;
        // fall through
    case 0x75: case 0xf7:
        if (def) {
            _ReadWriteBarrier();                        // the original reads the table's address again
            ((RegTuple *)def)->reg = &RegisterSymbols()[REG_FLAGS_162];
        } else
            Tuple::AppendDst(t, Tuple::MakePhysReg(REG_FLAGS_162, g_103fa828));
        break;
    case 0x200: case 0x203: case 0x215: case 0x216:
        if (!def)
            Tuple::AppendDst(t, Tuple::MakePhysReg(REG_FLAGS_16A, g_103fa828));
        break;
    case 0x02: case 0x10a: case 0x10b: case 0x21b:
        _ReadWriteBarrier();                            // as above
        def = Tuple::FindSrcRegInterf(t, &tls_113f4[REG_FLAGS]);
        ((RegTuple *)def)->reg = &RegisterSymbols()[REG_FLAGS_16A];
        Tuple::AppendDst(t, Tuple::MakePhysReg(REG_FLAGS, g_103fa828));
        break;
    case 0x209:                                     // a case of its own in the original's table that does nothing
        def = 0;
        break;
    }
}
