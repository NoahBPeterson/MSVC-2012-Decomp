// build: ltcg
// Whole-program virtual call specialization.
class Tuple;
struct tagPROBEINFO;
struct tagSYMBOL {
    int field_0;
    char *name;
    char field_8[0x2c];
    unsigned char kind;
    char field_35[10];
    unsigned char : 1;
    unsigned char storage : 3;

    // The assertions keep c2 from merging the reads.
    __forceinline unsigned Storage() const { unsigned s = storage; __assume(this != 0); return s; }
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;
    unsigned char kind;
    char field_9[3];
    tagSYM *root;
    tagSYM *nextEquiv;
    int field_14;
    Tuple *definition;
    char field_1c[8];
    long size;
    long offset;

    __forceinline tagSYMBOL *Symbol() const { __assume(root != 0); return root->symbol; }
    __forceinline Tuple *Definition() const { __assume(this != 0); return definition; }
};
class TupleType {
public:
    union { unsigned bits; unsigned short width : 12; };
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline bool isBlock() const {
        unsigned base = (bits >> 12) & 31;
        return base == 6 || base == 7;
    }
    __forceinline unsigned short size() const { return width; }
};
enum tagMEMPOOL { PoolZero };
typedef void (__fastcall *Insert)(Tuple *, Tuple *);
class Tuple {
public:
    int field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    int field_14;
    Tuple *prev;
    char field_1c[8];
    tagSYM *sym;
    tagPROBEINFO *probe;
    int field_2c;
    Tuple *src, *dst;

    __forceinline bool isSymbol() const {
        unsigned char k = kind;
        __assume(this != 0);
        unsigned symbolic = (1u << k) & 6;
        __assume(this != 0);
        return symbolic != 0;
    }
    __forceinline bool hasDef() const { return isSymbol() && sym->Definition(); }
    __forceinline bool unnamed() const {
        return isSymbol() && sym->Symbol() && sym->Symbol()->kind == 1 &&
            sym->Symbol()->Storage() == 1 && !sym->Symbol()->name;
    }
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *FindNext(Tuple *, unsigned char);
    static Tuple *UnlinkSrc(Tuple *, Tuple *);
    static Tuple *UnlinkDst(Tuple *, Tuple *);
    static void ChangeSDSUtoSDMU(Tuple *);
    static Tuple *MakeTmpVar(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, Insert, Tuple *);
    static Tuple *MakeTmpCompare(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeTmpReg(TupleType);
    static void Remove(Tuple *, int);
    static void Free(Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *InsertSrc1(Tuple *, Tuple *);
    static Tuple *ReplaceSrc(Tuple *, Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
};
tagSYMBOL *newlabel();
unsigned long MapOpcode(unsigned long);
void SymPromoteTmpvar(tagSYM *, int);

// A copy of the one in src/sym/setdef.cpp: the caller relies on it leaving edx alone.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->definition = def;
}

Tuple *SduTreeTop(Tuple *);
Tuple *SduTreeRoot(Tuple *);
Tuple *SduMoveExpr(Tuple *);

extern TupleType g_103e72b4;
struct tagFUNC {
    char field_0[0x18];
    void *field_18;
};
// The compiler's thread-local state, defined here so that this file's own link places the field as the original has it.
struct ThreadBlock {
    char field_0[0xf704];
    void *field_f704;
};
__declspec(thread) ThreadBlock tls_0;

// As the original's, it does not read its second argument, so the call does not pass one.
__declspec(noinline) void Tuple::Remove(Tuple *tuple, int)
{
    tuple->prev->next = tuple->next;
    tuple->next->prev = tuple->prev;
    Free(tuple);
}

// Not a function of the original: other code of c2 takes the address of this block. Without it the link knows that no
// pointer reaches field_f704, and moves reads of the tuple over the store.
void UseThreadBlock(ThreadBlock *);
void TakeAddress() { UseThreadBlock(&tls_0); }
void SduRemoveTree(Tuple *);

static __forceinline Tuple *copyArg(Tuple *arg, TupleType type, Tuple *src, Tuple *where)
{
    if (!type.isBlock())
        return Tuple::MakeTmpUnary(0x50d, type, src, Tuple::InsertBefore, where);
    Tuple *copy = Tuple::MakeMbUnary(0x524, type, Tuple::MakeTmpReg(type), src,
                                     Tuple::MakeIntConst(g_103e72b4, (int)arg->type.size()),
                                     Tuple::InsertBefore, where);
    copy->dst->sym->definition = copy;
    return copy;
}

static __forceinline Tuple *assign(TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where)
{
    if (!type.isBlock())
        return Tuple::MakeUnary(0x510, type, dst, src, insert, where);
    return Tuple::MakeMbUnary(0x525, type, dst, src,
                              Tuple::MakeIntConst(g_103e72b4, (int)src->type.size()), insert, where);
}

static __forceinline void saveResult(Tuple *call, Tuple *result, TupleType type, Insert insert, Tuple *where)
{
    Tuple::AppendDst(call, Tuple::MakeTmpReg(type));
    call->dst->sym->definition = call;
    if (!type.isBlock())
        Tuple::MakeUnary(0x510, type, result, call->dst, insert, where);
    else
        Tuple::MakeMbUnary(0x525, type, result, call->dst,
                           Tuple::MakeIntConst(g_103e72b4, (int)result->type.size()), insert, where);
}

// @ 0x101c1160 exact
void __fastcall LTCGInsertVCallCheck(tagFUNC *func, Tuple *call, tagSYMBOL *sym, int split, int unconditional)
{
    void *saved = tls_0.field_f704;
    tls_0.field_f704 = func->field_18;
    Tuple *target = call->src;
    Tuple::UnlinkSrc(call, target);
    TupleType type = target->type;
    Tuple *where, *join;
    if (split) {
        where = call;
        join = Tuple::MakeLabel(newlabel());
        for (Tuple *arg = call->src; arg; arg = arg->next) {
            if (arg->hasDef()) {
                Tuple *def = arg->sym->Definition();
                Tuple::ChangeSDSUtoSDMU(def);
                if (def->opcode == 0x50d)
                    def->opcode = MapOpcode(0x510);
                else {
                    def->opcode = MapOpcode(0x525);
                    tagSYM *variable = def->dst->sym;
                    SymPromoteTmpvar(variable, 0);
                }
            }
        }
        target = Tuple::MakeUnary(0x510, type, Tuple::MakeTmpVar(type), target,
                                  Tuple::InsertBefore, call)->dst;
    } else {
        where = SduTreeTop(call)->next;
        join = Tuple::FindNext(call, 0x1a);
    }

    Tuple *result = 0, *original = 0, *store = 0;
    TupleType resultType;
    if (call->dst) {
        if (call->dst->hasDef()) {
            original = call->dst;
            Tuple::UnlinkDst(call, original);
            if (split) {
                resultType = original->type;
                result = Tuple::MakeTmpVar(resultType);
            } else {
                store = call->next;
                result = store->dst;
                resultType = result->type;
            }
        } else {
            result = call->dst;
            resultType = result->type;
            Tuple::UnlinkDst(call, result);
        }
    }

    Tuple *address = Tuple::MakeCodeAddr(0x505, sym);
    Tuple *fallback = Tuple::MakeLabel(newlabel());
    if (!unconditional) {
        Tuple *cmp = Tuple::MakeTmpCompare(0x53d, type, target, address, Tuple::InsertBefore, where);
        Tuple::MakeBranch(0x546, 2, fallback, cmp->dst, cmp, Tuple::InsertBefore, where);
    }
    Tuple *direct = Tuple::Copy(call, PoolZero);
    Tuple::InsertSrc1(direct, Tuple::UseLeaf(address));
    Tuple::InsertBefore(where, direct);

    Tuple *insert = direct;
    for (Tuple *arg = direct->src->next; arg; ) {
        Tuple *next = arg->next;
        if ((arg->isSymbol() && arg->sym->kind == 3) || arg->unnamed()) {
            TupleType type = arg->type;
            Tuple *src = arg->hasDef() ? arg->sym->Definition()->src : arg;
            insert = copyArg(arg, type, src, insert);
            Tuple::ReplaceSrc(direct, arg, insert->dst);
        }
        arg = next;
    }
    if (result)
        saveResult(direct, result, resultType, Tuple::InsertBefore, where);
    Tuple::MakeBranch(0x547, 0, join, 0, 0, Tuple::InsertBefore, where);
    Tuple::InsertBefore(where, fallback);
    if (split)
        Tuple::InsertAfter(where, join);

    if (unconditional) {
        SduRemoveTree(call);
        if (store)
            Tuple::Remove(store, 0);
    } else {
        Tuple::InsertSrc1(call, Tuple::UseLeaf(target));

        if (split) {
            insert = where;
            for (Tuple *arg = call->src->next; arg; ) {
                Tuple *next = arg->next;
                if ((arg->isSymbol() && arg->sym->kind == 3 && !arg->sym->Definition()) || arg->unnamed()) {
                    insert = copyArg(arg, arg->type, arg, insert);
                    Tuple::ReplaceSrc(call, arg, insert->dst);
                }
                arg = next;
            }
            if (result)
                saveResult(call, result, resultType, Tuple::InsertAfter, where);
            if (original) {
                Tuple *def = assign(resultType, original, result, Tuple::InsertAfter, join);
                SymSetSyDef(original->sym, def);
                SduMoveExpr(SduTreeRoot(def));
            }
        } else if (original)
            Tuple::AppendDst(call, original);
    }
    tls_0.field_f704 = saved;
}
