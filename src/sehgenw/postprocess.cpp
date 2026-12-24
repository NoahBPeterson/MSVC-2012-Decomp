// build: ltcg
// Post-process SEH scopes and control transfers.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagFUNC;
struct tagSYMBOL;
struct tagSEHINFO;
struct tagSYM;
class TupleType {
public:
    union {
        unsigned bits;
        unsigned short size : 12;
    };
    TupleType(const TupleType &type) : bits(type.bits) {}
    static bool EquivType(const TupleType &, const TupleType &);
};
class Tuple;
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
    int field_1c;
    unsigned short line, field_22;
    tagSYM *sym;
    int field_28;
    tagSYM *label;
    Tuple *src, *dst;
    int field_38;
    tagSEHINFO *info;
    union { Tuple *targets; tagSEHINFO *scope; };
    int field_44;
    unsigned short intrinNum;
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeExcept(unsigned long, TupleType);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *FindNextInstr(Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *UseLeaf(Tuple *);
    static void Free(Tuple *);
    static void Remove(Tuple *, int);
};

// LTCG drops the unused removal mode.
__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first, *last;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;
    char field_c[0x3c];
    int lineBase;                       // +0x48
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[9];
    unsigned char flags;
    char field_a[2];
    tagSYM *base;
    int field_10, field_14;
    Tuple *definition;
    char field_1c[0x1b];
    Tuple *target;                      // +0x37
    int state;
    char field_3f[8];
    unsigned short : 3;
    unsigned short isHandler : 1;
};
#pragma pack(pop)
struct tagSEHINFO {
    int field_0, kind, field_8, state;
    int field_10, field_14, field_18;
    tagSYM *handler;
    char field_20[0x10];
    tagSYM *exitLabel;
    char field_34[12];
    unsigned flags;                     // +0x40
    char field_44[8];
    tagSYMBOL *abnormal;
    unsigned field_50;
    char field_54[8];
    Tuple *field_5c, *field_60;
    char field_64[0x30];
    tagSYMBOL *field_94;
};
struct Scope {
    tagSEHINFO *info;
    Scope *next;
};
struct ModuleState {
    char field_0[0x388];
    unsigned char flags;
};
// This link places the thread state at +0x1a0.
struct ThreadState {
    char field_1a0[0x850 - 0x1a0];
    ModuleState *module;
    char field_854[0xdbec - 0x854];
    Scope *top, *freeList;
    tagSEHINFO *tries;
    char field_dbf8[0xdca0 - 0xdbf8];
    unsigned intTypeBits;
    char field_dca4[12];
    int absLine;
    char field_dcb4[8];
    int line;
};
extern __declspec(thread) ThreadState tls_1a0;
static inline TupleType &intType() { return (TupleType &)tls_1a0.intTypeBits; }
enum tagMEMPOOL { PoolZero };
tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
void SymSetAddrTaken(tagSYM *);
Tuple *ExceptPrevInstrOrLab(Tuple *);
extern unsigned short g_1001ac6c[], g_1001ac90[];
tagSEHINFO *find_ti(tagSEHINFO *, int);
Tuple *WvmEhMakeComCall(Tuple *, unsigned short *, Insert, Tuple *);
void SymSetSyDef(tagSYM *, Tuple *);
void ComEhRecalcStates(tagFUNC *);
tagSEHINFO *current_try();
void except_push(tagSEHINFO *);
tagSYMBOL *newlabel();
void ExceptInsertScopeExit(Tuple *, Tuple *, Tuple *, Tuple *);

// The two readers load the field before they promise that the pointer is not null.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

static __forceinline unsigned short LineOf(Tuple *t)
{
    unsigned short line = t->line;
    __assume(t != 0);
    return line;
}

static __forceinline tagSYM *SymOf(Tuple *t)
{
    tagSYM *sym = t->sym;
    __assume(t != 0);
    return sym;
}

static __forceinline unsigned IsHandler(tagSYM *sym)
{
    unsigned handler = sym->isHandler;
    __assume(sym != 0);
    return handler;
}

static __forceinline Tuple *FilterOf(tagSEHINFO *info)
{
    Tuple *filter = info->field_5c;
    __assume(info != 0);
    return filter;
}

static __forceinline Tuple *HandlerOf(tagSEHINFO *info)
{
    Tuple *handler = info->field_60;
    __assume(info != 0);
    return handler;
}

static __forceinline tagSYMBOL *newTemp(unsigned storage)
{
    unsigned short size = intType().size;
    return newname(storage, size, 1, PoolZero, 4, 0);
}

static __forceinline void popScope()
{
    Scope *next = tls_1a0.top->next;
    tls_1a0.top->next = tls_1a0.freeList;
    tls_1a0.freeList = tls_1a0.top;
    tls_1a0.top = next;
}

static __forceinline void insertMarker(Tuple *t, tagSEHINFO *info)
{
    if (!(tls_1a0.module->flags & 4)) {
        Tuple *marker = Tuple::MakeExcept(0x588, intType());
        Tuple::InsertAfter(t, marker);
        marker->info = info;
    }
}

static __forceinline void insertExit(Tuple *t, Tuple *target, tagSEHINFO *info)
{
    Tuple *handler, *filter;
    if (info->flags & 8) {
        handler = FilterOf(info);
        filter = 0;
    } else {
        handler = HandlerOf(info);
        filter = info->kind == 2 ? FilterOf(info) : 0;
    }
    ExceptInsertScopeExit(t, target, handler, filter);
}

static __forceinline int IsSymbolLeaf(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    __assume(t != 0);
    return mask;
}

static __forceinline Tuple *DefinitionOf(tagSYM *sym)
{
    Tuple *definition = sym->definition;
    __assume(sym != 0);
    return definition;
}

static __forceinline tagSYM *BaseOf(tagSYM *sym)
{
    tagSYM *base = sym->base;
    __assume(sym != 0);
    return base;
}

static __forceinline const TupleType &TypeOf(Tuple *t)
{
    __assume(t != 0);
    return t->type;
}

static __forceinline Tuple *TargetsOf(Tuple *t)
{
    Tuple *targets = t->targets;
    __assume(t != 0);
    return targets;
}

// @ 0x101f9890 forced frame align on; spill k0; spill _depth$1; prio _old$1 first; prio _p$1 last; cse L60#1 off; prio _entered$1 last; reg _left$1 ecx
void __fastcall WvmPostProcessSEH(tagFUNC *func)
{
    int depth = 0;
    ComEhRecalcStates(func);
    tls_1a0.freeList = 0;
    tls_1a0.top = 0;
    Tuple *end = func->blocks[1]->last;
    Tuple *cursor = func->blocks[0]->first->next;
    while (cursor != end) {
        Tuple *t = cursor;
        Tuple *next = t->next;
        tls_1a0.line = t->line;
        if (LineOf(t))
            tls_1a0.absLine = LineOf(t) + func->lineBase;

        switch (t->opcode) {
        case 0x549:
            Tuple::Remove(t, 0);
            break;
        case 0x553:
            switch (t->intrinNum) {
            case 0xb94:
            case 0xb97:
                if (next->opcode == 0x528)
                    next = Tuple::FindNextInstr(next);
                if (depth != 0) {
                    tagSEHINFO *info = current_try();
                    if (!(info->flags & 8) && info->field_18 >= 0)
                        info = find_ti(tls_1a0.tries, info->field_18);
                    t->scope = info;
                }
                Tuple::Remove(t->src->sym->definition, 0);
                Tuple::Remove(t, 0);
                break;
            case 0xda:
                WvmEhMakeComCall(t->dst, g_1001ac90, Tuple::InsertBefore, t);
                Tuple::Remove(t, 0);
                break;
            case 0xd9: {
                tagSEHINFO *info = current_try();
                while (info) {
                    if (info->flags & 12)
                        break;
                    int state = info->field_14 > info->field_18 ? info->field_14 : info->field_18;
                    info = find_ti(tls_1a0.tries, state);
                }
                WvmEhMakeComCall(t->dst, g_1001ac6c, Tuple::InsertBefore, t);
                Tuple::Remove(t, 0);
                break;
            }
            case 0xd7: {
                tagSEHINFO *info = current_try();
                Tuple *value;
                if (info && (info->flags & 8) && info->kind == 2)
                    value = Tuple::UseLeaf(Tuple::MakeUserVar(info->abnormal));
                else
                    value = Tuple::MakeIntConst(t->type, 0);
                Tuple *old = t->dst;
                if (old) {
                    if (!TupleType::EquivType(TypeOf(value), TypeOf(old)))
                        Tuple::ChangeLeafType(value, old->type);
                    Tuple *copy = Tuple::MakeUnary(0x510, t->dst->type, t->dst, value,
                                                   Tuple::InsertBefore, t);
                    Tuple *dst = copy->dst;
                    // The symbol is read again for either way of setting the definition, as in the original: hence the barriers.
                    if (IsSymbolLeaf(dst) && dst->sym->definition) {
                        if (!BaseOf(dst->sym)->field_10) {
                            _ReadWriteBarrier();
                            dst->sym->definition = copy;
                        } else {
                            _ReadWriteBarrier();
                            SymSetSyDef(dst->sym, copy);
                        }
                    }
                }
                Tuple::Remove(t, 0);
                break;
            }
            }
            break;
        case 0x551: {
            tagSEHINFO *info = current_try();
            if (info) {
                int state = info->state;
                Tuple *p = TargetsOf(t);
                if (p) {
                    do {
                        if (state != p->prev->label->state)
                            insertExit(t, p, info);
                        p = p->next;
                    } while (p);
                }
            }
            break;
        }
        case 0x547:
        case 0x54e: {
            tagSEHINFO *info = current_try();
            if (!info)
                break;
            int state = t->src->sym->state;
            if (info->state != state) {
                Tuple *handler, *filter;
                if (info->flags & 8) {
                    handler = FilterOf(info);
                    filter = 0;
                } else {
                    if (info->flags & 4) {
                        Tuple::Remove(t, 0);
                        break;
                    }
                    handler = HandlerOf(info);
                    filter = info->kind == 2 ? FilterOf(info) : 0;
                }
                ExceptInsertScopeExit(t, 0, handler, filter);
            }
            break;
        }
        case 0x56d: {
            tagSEHINFO *info = t->info;
            except_push(info);
            if (info->field_50 & 8) {
                info->abnormal = newTemp(3);
                Tuple *temp = Tuple::MakeUserVar(info->abnormal);
                tagSYM *sym = SymOf(temp);
                if (!sym->base->field_10)
                    sym->flags |= 2;
                else
                    SymSetAddrTaken(sym);
                Tuple::MakeUnary(0x510, intType(), temp, Tuple::MakeIntConst(intType(), 1),
                                 Tuple::InsertBefore, t);
            }
            if (info->kind != 2)
                info->field_94 = newTemp(12);
            Tuple::MakeBranch(0x54d, 0, info->handler->target, 0, 0, Tuple::InsertAfter, t);
            break;
        }
        case 0x56e: {
            tagSEHINFO *info = current_try();
            if (info->field_50 & 8) {
                Tuple *prev = ExceptPrevInstrOrLab(t);
                if (KindOf(prev) == 0x1a && IsHandler(prev->label))
                    prev = prev->prev;
                Tuple::MakeUnary(0x510, intType(), Tuple::MakeUserVar(info->abnormal),
                                 Tuple::MakeIntConst(intType(), 0), Tuple::InsertAfter, prev);
            }
            t->info = info;
            Tuple::MakeBranch(0x54d, 0, info->handler->target, 0, 0, Tuple::InsertBefore, t);
            popScope();
            break;
        }
        case 0x56f: {
            tagSEHINFO *info = t->info;
            except_push(info);
            ++depth;
            info->flags |= 8;
            break;
        }
        case 0x570:
            --depth;
            t->info->flags &= ~8;
            popScope();
            break;
        case 0x571: {
            tagSEHINFO *entered = t->info;
            entered->flags |= 8;
            insertMarker(t, entered);
            break;
        }
        case 0x573: {
            tagSEHINFO *entered = t->info;
            entered->flags |= 4;
            except_push(entered);
            insertMarker(t, entered);
            break;
        }
        case 0x572: {
            Tuple *label = t->prev;
            tagSEHINFO *left = t->info;
            if (label->kind != 0x1a) {
                label = Tuple::MakeLabel(newlabel());
                label->label->state = left->field_14 > left->field_18 ? left->field_14 : left->field_18;
                Tuple::InsertBefore(t, label);
            }
            Tuple *branch = Tuple::MakeBranch(0x547, 0, left->exitLabel->target, 0, 0,
                                              Tuple::InsertBefore, label);
            tagSEHINFO *info = current_try();
            ExceptInsertScopeExit(branch, 0, info->field_5c, 0);
            info->flags &= ~8;
            popScope();
            break;
        }
        case 0x575:
            current_try()->flags &= ~4;
            break;
        case 0x588:
            t->info = current_try();
            break;
        }
        cursor = next;
    }
}
