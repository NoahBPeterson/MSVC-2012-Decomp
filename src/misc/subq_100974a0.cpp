// MscConvertVolatileOps: a load or store marked volatile becomes an ordinary one, and is folded into the instruction at
// the other end of its temporary where nothing in between forbids it.
struct tagSYM;
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned short field_e;
    TupleType type;                 // 0x10
    int field_14;
    Tuple *prev;                    // 0x18
    int field_1c, field_20;
    tagSYM *sym;                    // 0x24
    int field_28, field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    // The __assume keeps `lea ecx, [ecx + 0x10]` for the member call, where c2 would write add.
    __forceinline const TupleType &Type() const { __assume(this != 0); return type; }
    static Tuple *FindUse(Tuple *t, Tuple **operand);
    static void Remove(Tuple *t, int how);
    static Tuple *ReplaceSrcMemOpt(Tuple *instr, Tuple *operand, Tuple *replacement);
    static Tuple *ReplaceDstMemOpt(Tuple *instr, Tuple *operand, Tuple *replacement);
};
enum { TUPLE_IS_INSTR = 1 };

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct Graph {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    char field_0[8];
    Graph *graph;                   // 0x08
};
unsigned long MapOpcode(unsigned long opcode);
int MscMovableInRange(Tuple *from, Tuple *to, Tuple *instr);

static __forceinline bool HasDef(tagSYM *s) { __assume(s != 0); return s->def != 0; }

// Keeps the mask in a local, so that c2 keeps the `and`.
static __forceinline int IsRegOrTemp(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100974a0 forced 0,1,2,3,4,24,25,5,6,7,8,9,10,23,15,16,17,18,11,12,13,14,22/19,20,21; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; prio _opcode$1 first; reg _opcode$1 ebx; frame align pad; reg t457 edx; reg s525 eax
void MscConvertVolatileOps(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        unsigned opcode = t->opcode;
        switch (opcode) {
        case 0x511:
        case 0x527: {
            unsigned char k = t->kind;
            volatile unsigned char kind = k;     // read back from the stack below, as the original does
            unsigned long plain = MapOpcode((((1u << k) & 0x2000) ? 0x15 : 0) + 0x510);
            t->opcode = plain;
            if (IsRegOrTemp(t->dst->kind) && HasDef(t->dst->sym)) {
                unsigned other = (((1u << kind) & 0x2000) ? 0x17 : 0) + 0x50d;
                Tuple *operand;
                Tuple *use = Tuple::FindUse(t, &operand);
                unsigned useOpcode = use->opcode;
                if (useOpcode == t->opcode || useOpcode == other || useOpcode == 0x528 || useOpcode == opcode) {
                    Tuple *read = operand;
                    if (read == use->src
                        && read->type.IsCompatibleWith(t->src->type)
                        && MscMovableInRange(t->next, use->prev, t)) {
                        Tuple::ReplaceSrcMemOpt(use, read, t->src);
                        Tuple::Remove(t, 0);
                    }
                }
            } else if (IsRegOrTemp(t->src->kind) && HasDef(t->src->sym)) {
                Tuple *def = t->src->sym->def;
                if ((def->opcode == plain || opcode == plain)
                    && t->src->Type().IsCompatibleWith(def->dst->type)
                    && MscMovableInRange(def->next, t->prev, t)) {
                    Tuple::ReplaceDstMemOpt(def, def->dst, t->dst);
                    Tuple::Remove(t, 0);
                }
            }
            break;
        }
        }
    }
}
