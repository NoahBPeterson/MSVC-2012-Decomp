// build: ltcg /Ob1
// A typed reference that was made once and is read in several places: the intrinsic that makes it moves to each reader.
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum TyBaseType { TYBT_STRUCT = 6 };
enum TyFEAlign { TYFEA_DEFAULT = 0 };
enum { SYM_TEMP = 3 };
enum { KIND_REG = 1, KIND_SYM = 2, KIND_INTRINSIC = 0x12 };
enum { TUPLE_IS_INSTR = 1 };
enum { INTRIN_MKREFANY = 0xbab };
class Tuple;
typedef void (*InsertFn)(Tuple *, Tuple *);

class TupleType {
public:
    unsigned bits;                                    // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;                               // 3: a temporary of the reader
    char field_9;
    unsigned char field_a_0 : 6;
    unsigned char isGcRef : 1;
    unsigned char field_a_7 : 1;
    char field_b[0xd];
    Tuple *definer;                                   // the instruction that sets a temporary
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags : 7;
    unsigned char isGcPtrRef : 1;
    unsigned char field_e, condition;
    TupleType type;
    char field_14[0x10];
    tagSYM *sym;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static void InsertBefore(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static Tuple *FindUse(Tuple *, Tuple **);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, InsertFn, Tuple *);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *,
                                unsigned short, InsertFn, Tuple *);
    void set_isGcPtrRef(unsigned char);
};
class IntrinsicTuple : public Tuple {
public:
    char field_38[0x10];
    unsigned short number;
    unsigned short Number() const
    {
        unsigned short n = number;
        __assume(this != 0);
        return n;
    }
};
struct Block {
    char field_0[0x1c];
    Tuple *first;
};
struct Graph {
    Block *entry;
};
struct tagFUNC {
    int field_0, field_4;
    Graph *graph;
};

// Kept as a call: it leaves ecx alone, and the caller relies on that.
__declspec(noinline) void Tuple::set_isGcPtrRef(unsigned char value)
{
    isGcPtrRef = value;
}

// Whether the operand is a register or a memory reference.
static __forceinline int HasSym(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    int mask = (1 << kind) & (1 << KIND_REG | 1 << KIND_SYM);
    if (!mask)
        return 0;
    return mask;
}
// A body for FindUse (0x1009a570): it shows the link that the address of the leaf is not kept, so its place on the stack is
// free again after the call. Symbols that only overlap are left out.
__declspec(noinline) Tuple *Tuple::FindUse(Tuple *t, Tuple **leaf)
{
    tagSYM *sym = t->dst->sym;
    for (Tuple *use = t->next; use; use = use->next) {
        if (use->flags & TUPLE_IS_INSTR) {
            for (Tuple *src = use->src; src; src = src->next) {
                if (HasSym(src) && src->sym == sym) {
                    if (leaf)
                        *leaf = src;
                    return use;
                }
            }
        }
    }
    return 0;
}
// Whether the operand is a temporary of the reader that no expression defines any more.
static __forceinline bool IsPlainTemp(Tuple *leaf)
{
    return HasSym(leaf) && leaf->sym->kind == SYM_TEMP && !leaf->sym->definer;
}

// @ 0x101fd200 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad
void MSILFixMkRefAny(tagFUNC *func)
{
    TupleType type;
    type = TupleType(TYBT_STRUCT, 8, TYFEA_DEFAULT);
    Tuple *next;
    for (Tuple *t = func->graph->entry->first; t; t = next) {
        next = t->next;
        if (t->kind != KIND_INTRINSIC || ((IntrinsicTuple *)t)->Number() != INTRIN_MKREFANY)
            continue;
        Tuple *variable = t->dst;
        if (!variable)
            continue;
        Tuple *copy = 0;
        if (HasSym(variable) && variable->sym->definer) {
            // The intrinsic's result is copied into a variable first.
            Tuple *leaf;
            copy = Tuple::FindUse(t, &leaf);
            if (copy->opcode == 0x524)
                continue;
            variable = copy->dst;
            if (next == copy)
                next = copy->next;
        }
        tagSYM *sym = variable->sym;

        Tuple *pointerDef = t->src->sym->definer;
        Tuple *pointer = pointerDef->src;
        if (IsPlainTemp(pointer)) {
            pointer = Tuple::Copy(pointer, MEMPOOL_DEFAULT);
        } else {
            pointer = Tuple::MakeTmpVar(pointerDef->type);
            pointer->set_isGcPtrRef(pointerDef->src->isGcPtrRef);
            pointer->sym->isGcRef = pointer->isGcPtrRef;
            Tuple::MakeUnary(0x510, pointer->type, pointer, pointerDef->src, Tuple::InsertBefore, pointerDef);
        }
        Tuple *handleDef = t->src->next->sym->definer;
        Tuple *handle = Tuple::Copy(handleDef->src, MEMPOOL_DEFAULT);
        Tuple::Remove(pointerDef, 0);
        Tuple::Remove(handleDef, 0);
        Tuple::Remove(t, 0);
        if (copy)
            Tuple::Remove(copy, 0);

        for (Tuple *use = next; use; use = use->next) {
            if (use->flags & TUPLE_IS_INSTR && use->src && IsPlainTemp(use->src) && use->src->sym == sym) {
                Tuple *result = Tuple::MakeTmpReg(type);
                Tuple *first = Tuple::MakeTmpUnary(0x50d, pointer->type, pointer, Tuple::InsertBefore, use);
                Tuple *second = Tuple::MakeTmpUnary(0x50d, handle->type, handle, Tuple::InsertBefore, use);
                result->sym->definer = Tuple::MakeIntrinsic(0x50d, type, result, first->dst, second->dst, 0, 0,
                                                            INTRIN_MKREFANY, Tuple::InsertBefore, use);
                Tuple::ReplaceSrc(use, use->src, result);
            }
        }
    }
}
