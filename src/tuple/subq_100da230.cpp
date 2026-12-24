// @ 0x100da230 open 84% regalloc: two things and the block order are left in a forced build of this source with these changes: the switch of FinishPtrRef in the body and without the test before it, a and b kept (a = UseLeafInline(a); t->dst = a; and so on), the sizes compared as !(((unsigned short)a->type.bits ^ (unsigned short)b->type.bits) & 0xfff), mappedOpcode with two returns. It is 3 points lower as compiled. Lines: frame align on; counts with v@2=2:100,3:6000,4:8000,6:200,8:1,10:1,12:1 (3 is the range 0x33 to 0x50f) and a line for AppendInstrMemRefRegs, the 1 coloured last (prio last), a in edi, b in ebx, the mapped opcode in eax, _tls_index in esi. Left: the original has the constant 1 in edx through the first operand loop and in ebx from the second on, here edx stays for both or ebx starts one loop early; and its xor of the two sizes loads a first, here b (swap 0 to 329, one at a time, does not change that)
// build: /O2
// Tuple::MakeUnary: a unary OpTuple taken from the free list, with its
// operands attached, inserted, and finished (line stamp, GC pointer marks).

struct tagSYM;
struct tagMOD;
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned short size() const { return (unsigned short)(bits & 0xfff); }
};

class Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    unsigned operandFlags;
    union {
        struct { unsigned short line, field_22; };
        unsigned field_20;
    };
    tagSYM *sym;
    unsigned field_28;
    unsigned field_2c;
    Tuple *src, *dst;

    __forceinline Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *AppendMemRefReg(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    void set_isGcPtrRef(unsigned char);
};

class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_38;
    unsigned char predicate;
    __forceinline OpTuple() : Tuple(12) {}
};

struct tagSYM {
    char field_0[0xa];
    unsigned char gcFlags;          // +0xa
};

struct tagMOD {
    char field_0[0x364];
    unsigned char vex;              // +0x364
};

struct ThreadState {
    char field_0[0x7fc];
    Tuple *freeOps;                 // 0x7fc
    char field_800[0x50];
    tagMOD *module;                 // 0x850
    char field_854[0xdcbc - 0x854];
    unsigned short line;            // 0xdcbc
};
extern __declspec(thread) ThreadState tls_0;
extern const int Vex_Opcodes[];

char *getmem(unsigned, unsigned);
extern "C" void *__cdecl memset(void *, int, unsigned);
__forceinline void *__cdecl operator new(unsigned, void *p) { return p; }

template<class T> __forceinline T *allocateTuple(Tuple *&freeList)
{
    Tuple *p = freeList;
    if (p) {
        freeList = p->next;
        memset(p, 0, sizeof(T));
    } else {
        p = (Tuple *)getmem(0, sizeof(T));
    }
    __assume(p != 0);
    p->allocationFlags |= 1;
    return ::new(p) T;
}

static __forceinline unsigned char UsesVex(tagMOD *module)
{
    unsigned char vex = module->vex;
    __assume(module != 0);
    return vex;
}

static __forceinline unsigned long mappedOpcode(unsigned long op)
{
    unsigned long mapped = op;
    if (UsesVex(tls_0.module) && op - 1 <= 0x4f3)
        mapped = Vex_Opcodes[op];
    return mapped;
}

static __forceinline Tuple *UseLeafInline(Tuple *leaf)
{
    unsigned mask = (1u << leaf->kind) & 0xffe;
    __assume(mask <= 0xffe);
    if (mask) {
        if (leaf->operandFlags & 0x40)
            leaf = Tuple::Copy(leaf, MP_HEAP);
        leaf->operandFlags |= 0x40;
    }
    return leaf;
}

static __forceinline int memRefKindMask(unsigned kind)
{
    int mask = (1u << kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int regKindMask(unsigned kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Mirrors what AppendSrcInstrMemRefRegs expands to here: for every memory
// reference operand of the instruction, pull in its base and index registers.
static __forceinline void AppendInstrMemRefRegs(Tuple *t)
{
    for (Tuple *p = t->src; p; p = p->next) {
        if (memRefKindMask(p->kind) && !(p->operandFlags & 0x8000)) {
            Tuple *s = p->src;
            if (s && s->kind != 7) {
                s->operandFlags &= ~0x40;
                Tuple::AppendMemRefReg(t, s);
            }
            Tuple *d = p->dst;
            if (d) {
                d->operandFlags &= ~0x40;
                Tuple::AppendMemRefReg(t, d);
            }
        }
    }
    for (Tuple *p = t->dst; p; p = p->next) {
        if (memRefKindMask(p->kind) && !(p->operandFlags & 0x8000)) {
            Tuple *s = p->src;
            if (s && s->kind != 7) {
                s->operandFlags &= ~0x40;
                Tuple::AppendMemRefReg(t, s);
            }
            Tuple *d = p->dst;
            if (d) {
                d->operandFlags &= ~0x40;
                Tuple::AppendMemRefReg(t, d);
            }
        }
    }
}

static __forceinline void CopyPtrRef(Tuple *t, Tuple *src)
{
    if (regKindMask(src->kind) && (src->sym->gcFlags & 0x40))
        t->set_isGcPtrRef(1);
}

static __forceinline unsigned short CurrentLine(ThreadState *state)
{
    unsigned short line = state->line;
    __assume(state != 0);
    return line;
}

// The GC pointer marks an instruction carries on, as GCSetPtrRefTuple does.
static __forceinline void FinishPtrRef(Tuple *t)
{
    // The profile made the original leave the common opcodes here first, before the rest of the switch.
    if (t->opcode < 0x510 && t->opcode >= 0x33)
        return;
    switch (t->opcode) {
    case 0x32:
    case 0x53d:
        if ((1u << t->src->kind & 6) && (t->src->sym->gcFlags & 0x40))
            t->set_isGcPtrRef(1);
        break;
    case 0x510:
    case 0x512:
        CopyPtrRef(t, t->src);
        if (t->src->flags & 0x80)
            t->set_isGcPtrRef(1);
        // fall through
    case 0x545:
    case 0x553:
        if (regKindMask(t->dst->kind)) {
            if (t->flags & 0x80)
                t->dst->sym->gcFlags |= 0x40;
            if (t->dst->sym->gcFlags & 0x40)
                t->set_isGcPtrRef(1);
        }
    }
}

Tuple *Tuple::MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Insert fn, Tuple *where)
{
    OpTuple *t = allocateTuple<OpTuple>(tls_0.freeOps);
    t->flags |= 1;
    t->opcode = mappedOpcode(op);
    t->type = type;
    t->dst = UseLeafInline(a);
    t->src = UseLeafInline(b);
    if (op == 0x510) {
        // A move with matching operand sizes takes the source's line and tag.
        if (t->dst->type.size() == t->src->type.size() && !t->dst->field_20)
            t->dst->field_20 = t->src->field_20;
    }
    AppendInstrMemRefRegs(t);
    if (fn) {
        if (fn == InsertAfter) {
            t->next = where->next;
            where->next = t;
            t->prev = where;
            t->next->prev = t;
        } else {
            fn(where, t);
        }
    }
    t->line = CurrentLine(&tls_0);
    FinishPtrRef(t);
    return t;
}
