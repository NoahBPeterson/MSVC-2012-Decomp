// build: ltcg
// Post-process SEH scopes and control transfers.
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

static __forceinline void popScope()
{
    Scope *next = tls_1a0.top->next;
    tls_1a0.top->next = tls_1a0.freeList;
    tls_1a0.freeList = tls_1a0.top;
    tls_1a0.top = next;
}

static __forceinline void pushHandler(Tuple *t, tagSEHINFO *info)
{
    except_push(info);
    if (!(tls_1a0.module->flags & 4)) {
        Tuple *marker = Tuple::MakeExcept(0x588, intType());
        Tuple::InsertAfter(t, marker);
        marker->info = info;
    }
}

static __forceinline void insertExit(Tuple *t, Tuple *target, tagSEHINFO *info)
{
    if (info->flags & 8)
        ExceptInsertScopeExit(t, target, info->field_5c, 0);
    else
        ExceptInsertScopeExit(t, target, info->field_60, info->kind == 2 ? info->field_5c : 0);
}

// @ 0x101f9890 open 92% frame: double alignment and cursor spills differ
void __fastcall WvmPostProcessSEH(tagFUNC *func)
{
    int depth;
    ComEhRecalcStates(func);
    tls_1a0.freeList = 0;
    tls_1a0.top = 0;
    depth = 0;
    Tuple *end = func->blocks[1]->last;
    Tuple *cursor = func->blocks[0]->first->next;
    while (cursor != end) {
        Tuple *t = cursor;
        Tuple *next = t->next;
        tls_1a0.line = t->line;
        if (t->line)
            tls_1a0.absLine = func->lineBase + t->line;

        switch (t->opcode) {
        case 0x549:
            Tuple::Remove(t, 0);
            break;
        case 0x553:
            switch (t->intrinNum) {
            case 0xb94:
            case 0xb97:
                if (t->next->opcode == 0x528)
                    next = Tuple::FindNextInstr(t->next);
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
                if (t->dst) {
                    if (!TupleType::EquivType(value->type, t->dst->type))
                        Tuple::ChangeLeafType(value, t->dst->type);
                    Tuple *copy = Tuple::MakeUnary(0x510, t->dst->type, t->dst, value,
                                                   Tuple::InsertBefore, t);
                    Tuple *dst = copy->dst;
                    if (((1u << dst->kind) & 6) && dst->sym->definition) {
                        if (!dst->sym->base->field_10)
                            dst->sym->definition = copy;
                        else
                            SymSetSyDef(dst->sym, copy);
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
                Tuple *p = t->targets;
                for (; p; p = p->next) {
                    if (state != p->prev->label->state) {
                        insertExit(t, p, info);
                    }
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
                if ((info->flags & 12) == 4)
                    Tuple::Remove(t, 0);
                else
                    insertExit(t, 0, info);
            }
            break;
        }
        case 0x56d: {
            tagSEHINFO *info = t->info;
            except_push(info);
            if (info->field_50 & 8) {
                unsigned short size = intType().size;
                info->abnormal = newname(3, size, 1, PoolZero, 4, 0);
                Tuple *var = Tuple::MakeUserVar(info->abnormal);
                tagSYM *sym = var->sym;
                if (!sym->base->field_10)
                    sym->flags |= 2;
                else
                    SymSetAddrTaken(sym);
                Tuple *one = Tuple::MakeIntConst(intType(), 1);
                Tuple::MakeUnary(0x510, intType(), var, one,
                                 Tuple::InsertBefore, t);
            }
            if (info->kind != 2)
                info->field_94 = newname(12, intType().size, 1, PoolZero, 4, 0);
            Tuple::MakeBranch(0x54d, 0, info->handler->target, 0, 0, Tuple::InsertAfter, t);
            break;
        }
        case 0x56e: {
            tagSEHINFO *info = current_try();
            if (info->field_50 & 8) {
                Tuple *prev = ExceptPrevInstrOrLab(t);
                if (prev->kind == 0x1a ? prev->label->isHandler : 0)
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
        case 0x571:
            t->info->flags |= 8;
            pushHandler(t, t->info);
            break;
        case 0x573:
            t->info->flags |= 4;
            pushHandler(t, t->info);
            break;
        case 0x572: {
            Tuple *label = t->prev;
            tagSEHINFO *info = t->info;
            if (label->kind != 0x1a) {
                label = Tuple::MakeLabel(newlabel());
                label->label->state = info->field_14 > info->field_18 ? info->field_14 : info->field_18;
                Tuple::InsertBefore(t, label);
            }
            Tuple *branch = Tuple::MakeBranch(0x547, 0, info->exitLabel->target, 0, 0,
                                              Tuple::InsertBefore, label);
            info = current_try();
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
