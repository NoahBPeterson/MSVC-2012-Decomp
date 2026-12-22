enum tagMEMPOOL { DefaultPool = 0 };
struct tagSYM;
class Tuple {
public:
    int field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[0x17];
    tagSYM *sym;
    int field_28[2];
    Tuple *src, *dst;
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *GetListTail(Tuple *);
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
};
struct tagSYM { char field_0[0x18]; Tuple *definition; };
struct tagTUPSTACK { tagTUPSTACK *next; Tuple *head, *tail; };
void SduHoistTuple(Tuple *);

// @ 0x10176650 forced 0,3,4,9,10,13,14,11,12,1,2~,5,7,8/6; frame align pad; spill k0xffe
void RdrTopStackHoistCalls(Tuple *t, tagTUPSTACK *stack)
{
    unsigned leaf = (1u << t->kind) & 0xffe;
    __assume(leaf <= 0xffe);
    if (leaf) {
        if (((1u << (signed char)t->kind) & 6) && t->sym->definition)
            RdrTopStackHoistCalls(t->sym->definition, stack);
    } else if (t->kind == 0xe) {
        SduHoistTuple(t);
        if (stack->tail == t) {
            Tuple *copy = Tuple::Copy(t->dst, DefaultPool);
            Tuple::InsertListAfter(t, copy, 0);
            stack->tail = t->next;
        } else
            stack->tail = Tuple::GetListTail(t);
    } else {
        Tuple *next;
        for (Tuple *p = t->src; p; p = next) {
            next = p->next;
            if (((1u << p->kind) & 6) && p->sym->definition)
                RdrTopStackHoistCalls(p->sym->definition, stack);
        }
    }
}
