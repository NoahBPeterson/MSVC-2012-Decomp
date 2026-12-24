// First check every source, then remove dead definitions or preserve exception operands.
// The members this file reads. TupleType's copy is inlined whatever the profile says, as it is in the original.
struct tagSYM;
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char pad_d[3];
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    int field_20;
    tagSYM *sym;
    tagSYM *reg;
    int field_2c;
    Tuple *src;
    Tuple *dst;

    static Tuple *MakeExcept(unsigned long opcode, TupleType type);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void Remove(Tuple *t, int flags);
};

struct tagSYM {
    char pad_0[8];
    unsigned char storage;
    char pad_9[0x18 - 9];
    Tuple *def;
};

int __fastcall IsSymRefd(Tuple *t, tagSYM *sym);

// @ 0x101a6130 forced 0,1,5,13,6,11,19,20,21,22,24,25,12,2,7,8,9,10,16,17,15,3,4,14,18/26,27,28,29,30,31,33,35,36,37,38,34,32,23; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; counts entry=1000 bi@1.0=0:0:0 bi@45.0=0:0:0 bi@81.0=0:0:0 fill; speed off; corder _def$1$2695 < _t$1$2693
static __forceinline int LeafMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0x7e;
    if (!mask)
        return 0;
    return mask;
}

int __fastcall CanRemoveDeadDef(Tuple *t)
{
    Tuple *first = t->src;
    for (Tuple *src = first; src; src = src->next) {
        if (LeafMask(src) && (src->operandFlags & 0x100))
            return 0;
        if (src->kind != 1)
            continue;
        if (!src->reg || src->reg->storage == 1)
            return 0;
        if (src->reg->storage == 2) {
            if (!IsSymRefd(t->prev, src->sym))
                return 0;
        } else {
            Tuple *def = src->sym->def;
            if (def->dst->next)
                return 0;
            for (Tuple *arg = def->src; arg; arg = arg->next) {
                if (LeafMask(arg) && (arg->operandFlags & 0x100))
                    return 0;
                if (arg->kind != 1)
                    continue;
                if (arg->reg && arg->reg->storage != 2)
                    return 0;
                if (!IsSymRefd(def->prev, arg->sym))
                    return 0;
            }
        }
    }
    for (Tuple *src = first; src; src = src->next) {
        if (src->kind == 1 && src->reg && src->reg->storage == 1) {
            Tuple *ex = Tuple::MakeExcept(0x577, src->type);
            Tuple::AppendSrc(ex, src);
            Tuple::InsertAfter(t, ex);
        } else if (src->kind == 1 && src->reg->storage == 3)
            Tuple::Remove(src->sym->def, 0);
    }
    return 1;
}
