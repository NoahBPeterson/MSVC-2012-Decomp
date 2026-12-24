// The numbering pass's work on one push of an exception state (ehexcept.obj).
struct tagBLOCK;
class Tuple;
struct tagSYM {
    char field_0[0xc];
    tagSYM *base;               // +0xc
    tagSYM *nextEquiv;          // +0x10
    char field_14[4];
    Tuple *def;                 // +0x18: the only definition, or 0
};
class TupleType {
public:
    unsigned bits;              // bits 0..11: the size, bits 12..16: the base type
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};
struct tagFUNC {
    char field_0[0x64];
    int pushCount;              // +0x64: pushes of the state whose funclet this is
};
struct _eh_info {
    char field_0[0x10];
    unsigned kind : 8;
    unsigned field_10_8 : 24;
    int outer;                  // +0x14
    int state;                  // +0x18
    char field_1c[0x10];
    int uses;                   // +0x2c
    int field_30;
    tagFUNC *func;              // +0x34
};
struct EHPUSH {
    tagBLOCK *block;
    _eh_info *info;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    tagSYM *sym;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    int field_38;
    EHPUSH *push;
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void RemoveSrc(Tuple *, Tuple *);
    static void RemoveDst(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeMbUnary(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Insert, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
struct EhState {
    char field_0[0xdb38];
    _eh_info *current;          // the top of the stack of states
};
extern __declspec(thread) EhState tls_8;
extern TupleType g_103fa54c;    // the type of an int

void ehstate_push(_eh_info *);
Tuple *EhgUpdateEhState(int, int, _eh_info *, Tuple *);
Tuple *SduRemoveNoEffectDef(Tuple *);
void SduHoistTuple(Tuple *);
int EhGenFunclet(Tuple *);
void SymSetSyDef(tagSYM *, Tuple *);

static __forceinline int IsSymbolLeaf(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline _eh_info *CurrentInfo()
{
    EhState *state = &tls_8;
    __assume(state != 0);
    return state->current;
}
static __forceinline _eh_info *InfoOf(Tuple *t) { __assume(t != 0); return t->push->info; }
static __forceinline Tuple *SrcOf(Tuple *t) { __assume(t != 0); return t->src; }
static __forceinline Tuple *DstOf(Tuple *t) { __assume(t != 0); return t->dst; }
static __forceinline tagSYM *SymOf(Tuple *t) { __assume(t != 0); return t->sym; }
static __forceinline Tuple *DefOf(tagSYM *s) { __assume(s != 0); return s->def; }

// @ 0x100981c0 forced 0,2,3,4,5,9,34,6,8,10,11,12,28,29,30,13,14,1,15,16,17,18,19,20,22,23,27,7,31,32,33/21,24,26,25; frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; spill k0; reg _result$1#1 ecx; reg s340 eax
int NumOPPUSHSTATE(Tuple *t, int count, int)
{
    int result = 0;
    _eh_info *info = t->push->info;
    if (info->kind == 4)
        result = 1;
    else
        ehstate_push(info);

    if (count || !result) {
        if (!count) {
            info->field_30 = info->uses;
        } else {
            if (!result || CurrentInfo() == info)
                EhgUpdateEhState(info->outer, info->state, info, t);
        }
        if (*(volatile int *)&count) {              // tested again in the original
            if (!t->dst) {
                Tuple *src = t->src;
                if (src && IsSymbolLeaf(src) && DefOf(SymOf(src)))
                    SduRemoveNoEffectDef(src);
            } else {
                Tuple *src = t->src;
                if (IsSymbolLeaf(src) && DefOf(SymOf(src)))
                    SduHoistTuple(DefOf(SymOf(src)));
                Tuple *move;
                if (t->type.BaseType() == 6 || t->type.BaseType() == 7)
                    move = Tuple::MakeMbUnary(0x525, t->type, t->dst, t->src,
                        Tuple::MakeIntConst(g_103fa54c, (unsigned short)t->type.bits & 0xfff), Tuple::InsertAfter, t);
                else
                    move = Tuple::MakeUnary(0x510, t->type, t->dst, t->src, Tuple::InsertAfter, t);
                Tuple *dst = DstOf(t);
                if (IsSymbolLeaf(dst) && DefOf(SymOf(dst))) {
                    if (SymOf(dst)->base->nextEquiv)
                        SymSetSyDef((*(Tuple *volatile *)&t->dst)->sym, move);  // so is this
                    else
                        (*(tagSYM *volatile *)&dst->sym)->def = move;      // read again in the original
                }
                Tuple::RemoveDst(t, DstOf(t));
            }
            if (InfoOf(t)->func && EhGenFunclet(t)) {
                Tuple::RemoveSrc(t, t->src);
                t->type = g_103fa54c;
            } else {
                if (InfoOf(t)->func) {
                    info->func->pushCount--;
                    t->push->info = 0;
                }
                Tuple::Remove(t, 0);
            }
        }
    }
    return result;
}
