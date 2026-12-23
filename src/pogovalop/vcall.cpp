// Split a profiled virtual call into a checked direct call and its fallback.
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
};
struct SymbolOwner { int field_0; tagSYMBOL *symbol; };
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    SymbolOwner *owner;
    char field_10[8];
    Tuple *definition;
};
class TupleType {
public:
    union { unsigned bits; unsigned short width : 12; };
    TupleType() : bits(0) {}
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

    __forceinline bool isSymbol() const { return ((1u << kind) & 6) != 0; }
    __forceinline bool hasDef() const { return isSymbol() && sym->definition; }
    __forceinline bool unnamed() const {
        return isSymbol() && sym->owner->symbol && sym->owner->symbol->kind == 1 &&
            sym->owner->symbol->storage == 1 && !sym->owner->symbol->name;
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
void SymSetSyDef(tagSYM *, Tuple *);
Tuple *SduTreeTop(Tuple *);
Tuple *SduTreeRoot(Tuple *);
Tuple *SduMoveExpr(Tuple *);

extern TupleType g_103fa290;
struct tagPROBEINFO {
    char field_0[0x10];
    int field_10;
    char field_14[0x2c];
    __int64 count;
    unsigned short field_48;
    unsigned char flags;
};
enum _pogo_probe_type { DirectCall = 0x12 };
tagPROBEINFO *PogoAllocProbeInfoFromPool(_pogo_probe_type, int);
void PogoAnnotateValueBranch(Tuple *, __int64, __int64);

static __forceinline Tuple *copyArg(Tuple *arg, Tuple *src, Tuple *where)
{
    TupleType type = arg->type;
    if (!type.isBlock())
        return Tuple::MakeTmpUnary(0x50d, type, src, Tuple::InsertBefore, where);
    Tuple *copy = Tuple::MakeMbUnary(0x524, type, Tuple::MakeTmpReg(type), src,
                                     Tuple::MakeIntConst(g_103fa290, (int)type.size()),
                                     Tuple::InsertBefore, where);
    copy->dst->sym->definition = copy;
    return copy;
}

static __forceinline Tuple *assign(TupleType type, Tuple *dst, Tuple *src, Insert insert, Tuple *where)
{
    if (!type.isBlock())
        return Tuple::MakeUnary(0x510, type, dst, src, insert, where);
    return Tuple::MakeMbUnary(0x525, type, dst, src,
                              Tuple::MakeIntConst(g_103fa290, (int)dst->type.size()), insert, where);
}

static __forceinline void saveResult(Tuple *call, Tuple *result, TupleType type, Insert insert, Tuple *where)
{
    Tuple::AppendDst(call, Tuple::MakeTmpReg(type));
    call->dst->sym->definition = call;
    assign(type, result, call->dst, insert, where);
}

// @ 0x1021b300 open 88% regalloc: argument and result spans differ
void __fastcall PogoInsertVCallCheck(Tuple *call, tagPROBEINFO *info, tagSYMBOL *sym,
                                     __int64 hits, __int64 misses, int split)
{
    Tuple *target = call->src;
    Tuple::UnlinkSrc(call, target);
    TupleType type = target->type;
    Tuple *where, *join;
    if (split) {
        where = call;
        join = Tuple::MakeLabel(newlabel());
        for (Tuple *arg = call->src; arg; arg = arg->next) {
            if (arg->hasDef()) {
                Tuple *def = arg->sym->definition;
                Tuple::ChangeSDSUtoSDMU(def);
                if (def->opcode == 0x50d)
                    def->opcode = MapOpcode(0x510);
                else {
                    def->opcode = MapOpcode(0x525);
                    SymPromoteTmpvar(def->dst->sym, 0);
                }
            }
        }
        target = Tuple::MakeUnary(0x510, type, Tuple::MakeTmpVar(type), target,
                                  Tuple::InsertBefore, call)->dst;
    } else {
        where = SduTreeTop(call)->next;
        join = Tuple::FindNext(call, 0x1a);
    }

    Tuple *original = 0, *result = 0;
    TupleType resultType;
    Tuple *dst = call->dst;
    if (dst) {
        if (dst->hasDef()) {
            original = dst;
            Tuple::UnlinkDst(call, original);
            if (split) {
                resultType = original->type;
                result = Tuple::MakeTmpVar(resultType);
            } else {
                result = call->next->dst;
                resultType = result->type;
            }
        } else {
            result = dst;
            resultType = result->type;
            Tuple::UnlinkDst(call, result);
        }
    }

    Tuple *address = Tuple::MakeCodeAddr(0x505, sym);
    Tuple *cmp = Tuple::MakeTmpCompare(0x53d, type, target, address, Tuple::InsertBefore, where);
    Tuple *fallback = Tuple::MakeLabel(newlabel());
    PogoAnnotateValueBranch(Tuple::MakeBranch(0x546, 2, fallback, cmp->dst, cmp,
                                               Tuple::InsertBefore, where), misses, hits);
    call->probe = 0;
    Tuple *direct = Tuple::Copy(call, PoolZero);
    tagPROBEINFO *probe = PogoAllocProbeInfoFromPool(DirectCall, 0);
    direct->probe = probe;
    probe->flags |= 2;
    probe->count = hits;
    probe->field_10 = info->field_10;
    Tuple::InsertSrc1(direct, Tuple::UseLeaf(address));
    Tuple::InsertBefore(where, direct);

    Tuple *insert = direct;
    for (Tuple *arg = direct->src->next; arg; ) {
        Tuple *next = arg->next;
        if ((arg->isSymbol() && arg->sym->kind == 3) || arg->unnamed()) {
            Tuple *src = arg->hasDef() ? arg->sym->definition->src : arg;
            insert = copyArg(arg, src, insert);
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
    Tuple::InsertSrc1(call, Tuple::UseLeaf(target));

    if (split) {
        insert = where;
        for (Tuple *arg = call->src->next; arg; ) {
            Tuple *next = arg->next;
            if ((arg->isSymbol() && arg->sym->kind == 3 && !arg->sym->definition) || arg->unnamed()) {
                insert = copyArg(arg, arg, insert);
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
