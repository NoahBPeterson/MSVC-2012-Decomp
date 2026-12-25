// build: ltcg
// Recognize broadcast sources during SSA store combining.

class TupleType {
public:
    unsigned bits;
    __forceinline unsigned Base() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

struct tagSYM {
    TupleType type;                              // 0x00
    char field_4[4];
    unsigned char kind;                          // 0x08
    char field_9[3];
    tagSYM *parent;                              // 0x0c, a register: the whole one
    tagSYM *nextPart;                            // 0x10
    char field_14[12];
    unsigned long number;                        // 0x20
    int size;                                    // 0x24, in bits
    int offset;                                  // 0x28, in bits
    char field_2c[0x38];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                 // 0x04
    unsigned long opcode;                        // 0x08
    unsigned char kind;                          // 0x0c
    char field_d[3];
    TupleType type;                              // 0x10
    unsigned ssa;
    Tuple *ud_link;                              // 0x18
    char field_1c[0xc];
    union {
        tagSYM *reg;                             // 0x28
        __int64 value;                           // of an integer constant
    };
    Tuple *src;                                  // 0x30
    Tuple *dst;
};

struct ThreadState {
    char field_0[0x113f4];
    tagSYM *registers;                           // 0x113f4, by number
};
__declspec(thread) ThreadState tls_0;
extern const TupleType g_103e8184, g_103e8188, g_103e818c;
extern const unsigned long RegAttrib[];

// The body of a callee, as in src/misc/subq_1006d040.cpp, so that the link knows what the call leaves alone.
static __forceinline tagSYM *Entry(unsigned long number) { tagSYM *regs = tls_0.registers; return &regs[number]; }
static __forceinline tagSYM *Whole(tagSYM *s) { __assume(s != 0); return s->parent; }
__declspec(noinline) tagSYM *MscGetCorrespondingXMMRegister(tagSYM *sym, int flag)
{
    tagSYM *part = sym->parent;
    unsigned long r = Whole(sym)->number;
    if (Entry(r)->type.bits == g_103e8184.bits || Entry(r)->type.bits == g_103e8188.bits ||
        Entry(r)->type.bits == g_103e818c.bits ||
        (Entry(r)->type.Base() == 0xc && Entry(r)->type.Size() <= 0x10) ||
        (Entry(r)->type.Base() == 0xd && Entry(r)->type.Size() <= 0x10) ||
        (Entry(r)->type.Base() == 0xe && Entry(r)->type.Size() <= 0x10)) {
        if (!flag && sym->size > 0x80)
            return sym;
        if (sym->offset < 0x80) {
            for (; part; part = part->nextPart)
                if (part->size == 0x80 && !part->offset)
                    break;
        }
    }
    return part;
}

// Not a function of the original. Every call below passes 0; c2.dll has other callers that pass 1, and without one here
// the link would leave the argument out.
__declspec(noinline) tagSYM *XMMRegisterOfAnySize(tagSYM *reg) { return MscGetCorrespondingXMMRegister(reg, 1); }

// Accessors: the original reads the members again at each use. Through a reference with an assume the reads stay apart
// (docs/codegen.md, "Reading fields"); NextKindOf and ValueOf only keep the value from being folded into its use.
static __forceinline unsigned char KindOf(Tuple *t) { auto &kind = t->kind; __assume(&kind != 0); return kind; }
static __forceinline Tuple *NextOf(Tuple *t) { auto &next = t->next; __assume(&next != 0); return next; }
static __forceinline Tuple *LinkOf(Tuple *t) { auto &link = t->ud_link; __assume(&link != 0); return link; }
static __forceinline tagSYM *RegOf(Tuple *t) { __assume(t != 0); return t->reg; }
static __forceinline unsigned char NextKindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline __int64 ValueOf(Tuple *t) { __int64 value = t->value; __assume(t != 0); return value; }

// Two returns keep the mask as a value.
static __forceinline int In(unsigned kind, int kinds)
{
    int mask = 1 << kind & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool isRegister(Tuple *leaf)
{
    return KindOf(leaf) == 1 && RegOf(leaf) && RegOf(leaf)->kind == 1;
}

// Whether the SSA form knows the definition of an operand.
static __forceinline int hasDefinition(Tuple *leaf)
{
    if (!In(KindOf(leaf), 6) && !In(KindOf(leaf), 0x60))
        return 0;
    if (isRegister(leaf) && (RegAttrib[RegOf(leaf)->number] & 4))
        return 0;
    if (!LinkOf(leaf))
        return 0;
    return 1;
}

// Whether both operands are the same known definition. The original asks for the first one's twice.
static __forceinline bool sameDefinition(Tuple *a)
{
    return a->kind == 1 && NextKindOf(NextOf(a)) == 1 && hasDefinition(a) && hasDefinition(a) &&
           LinkOf(a) == LinkOf(NextOf(a));
}

enum { REG_XMM0 = 144 };
// By reference: the thread's block is found at this place, the table is read where it is used.
static __forceinline tagSYM *&RegisterTable() { auto &table = tls_0.registers; __assume(&table != 0); return table; }
static __forceinline unsigned XmmIndex(tagSYM *reg)
{
    return reg->parent->number - RegisterTable()[REG_XMM0].parent->number;
}

// Whether both operands are parts of the same XMM register.
static __forceinline bool sameXmm(Tuple *a)
{
    if (a->kind != 1 || NextKindOf(NextOf(a)) != 1)
        return false;
    return XmmIndex(MscGetCorrespondingXMMRegister(RegOf(a), 0)) ==
           XmmIndex(MscGetCorrespondingXMMRegister(RegOf(NextOf(a)), 0));
}

// @ 0x10171fd0 forced 0,1,2,3,4,5,6,7,8,9,10,11,41,18,19,20,45,46,47,48,49,50,29,13,14,15,16,21,22,23,24,17,27,28,35,51,52,53,59,54,60,61,62,82,83,55,56,57,78,63,79,80,81,84,85,64,65,66,30,12,42,43,44,114,120,115,121,122,123,133,134,116,117,118,128,124,129,130,131,132,125,126,75,76/119,127,58,77,67,68,69,70,71,102,72,73,74,86,87,88,93,94,89,95,96,97,108,109,90,91,103,104,92,98,105,106,107,110,111,99,100,101,25,26,31,32,113,33,34,36,37,38,39,40,112; counts entry=1000000 v@1=2:100,4:100,6:100,8:9000 v@2=2:100,4:100,6:100,8:100,10:100,12:100,14:100,16:100,18:100,20:100,22:100,24:100,26:100 v@3=1:9000,2:100,4:100,6:100,8:100,10:100,12:100 fill; speed off
int PpSsaIsBroadcast(Tuple *t, int width)
{
    switch (width) {
    case 2: case 4: case 8:
        if (t->opcode == 0x2b5 && t->type.Size() >= 4) {
            Tuple *a = t->src;
            if (a->kind == 1 && a->next->kind == 1 && a->reg->number == a->next->reg->number)
                return 1;
        }
        return 0;
    case 16:
        switch (t->opcode) {
        case 0x13f: case 0x329:
            return 1;
        case 0x1ff: case 0x2b6: case 0x2b7:
            if (sameXmm(t->src))
                return 1;
            break;
        case 0x28c: case 0x3d5: {
            Tuple *a = t->src;
            unsigned __int64 selector = ValueOf(NextOf(NextOf(a))) & 3;
            if (sameDefinition(a) && (selector == 0 || selector == 3))
                return 1;
            break;
        }
        case 0x28d: case 0x3d6: {
            Tuple *a = t->src;
            unsigned __int64 selector = ValueOf(NextOf(NextOf(a))) & 0xff;
            if (sameDefinition(a) && (selector == 0 || selector == 0x55 ||
                                      selector == 0xaa || selector == 0xff))
                return 1;
            break;
        }
        case 0x2a8: case 0x2aa: case 0x3e4: case 0x3e6:
            if (sameDefinition(t->src))
                return 1;
            break;
        }
        break;
    }

    switch (t->opcode) {
    case 0x2eb: case 0x2ec:
        return 1;
    case 0x315: {
        Tuple *a = t->src;
        // Not sameXmm: the original subtracts for the left operand first here, and for the right one first there.
        if (a->kind == 1 && NextKindOf(NextOf(a)) == 1) {
            tagSYM *left = MscGetCorrespondingXMMRegister(RegOf(a), 0);
            if (XmmIndex(left) == XmmIndex(MscGetCorrespondingXMMRegister(NextOf(a)->reg, 0))) {
                Tuple *b = a->next;
                if (NextKindOf(NextOf(b)) == 7 && NextOf(b)->value == 1)
                    return 1;
            }
        }
        break;
    }
    case 0x3cc: case 0x3e8: case 0x3e9: {
        Tuple *a = t->src;
        if (a->kind == 1 && a->next->kind == 1) {
            Tuple *b = a->next;
            unsigned first = tls_0.registers[REG_XMM0].parent->number;
            unsigned left = MscGetCorrespondingXMMRegister(RegOf(a), 0)->parent->number - first;
            unsigned right = MscGetCorrespondingXMMRegister(RegOf(b), 0)->parent->number - first;
            if (left == right)
                return 1;
        }
        break;
    }
    }
    return 0;
}
