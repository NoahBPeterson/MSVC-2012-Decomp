// build: /O2
// Adds the base and index registers of an instruction's memory operands to its sources.
enum tagMEMPOOL { MP_HEAP = 0 };
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
    virtual int virtual_function_to_aid_debuggability();
    static void *operator new(unsigned, tagMEMPOOL);
public:
    typedef void (__fastcall *Insert)(Tuple *, Tuple *);
    Tuple *next;
    unsigned long opcode;
    unsigned char kind, flags, allocationFlags, condition;
    TupleType type;
    unsigned field_14;
    Tuple *prev;
    unsigned operandFlags;
    unsigned short line, field_22;
    Tuple(unsigned char k) : kind(k) {}
    static Tuple *UseLeaf(Tuple *);
    static void AppendSrcMemRefRegs(Tuple *, Tuple *);
    static Tuple *AppendMemRefReg(Tuple *, Tuple *);
    static void AppendSrcInstrMemRefRegs(Tuple *);
};
class OpTuple : public Tuple {
    virtual int virtual_function_to_aid_debuggability();
public:
    unsigned field_24, field_28, field_2c;
    Tuple *src, *dst;
    unsigned field_38, field_3c;
    OpTuple() : Tuple(12) {}
};
template<class T> static __forceinline Tuple *Read_src(T *p) { __assume(p != 0); return p->src; }
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
// Adds the operand to the end of the source list unless it is there already.
static __forceinline void AddOperand(OpTuple *instr, Tuple *operand)
{
    Tuple *p = instr->src;
    if (!p) {
        instr->src = operand;
        return;
    }
    Tuple *last;
    do {
        if (p == operand)
            return;
        last = p;
        p = p->next;
    } while (p);
    if (last)
        last->next = operand;
}
// @ 0x100bcd90 forced 0,1,18,19,20,23,24,2,3,4,5,6,7,9,10,11,12,13,16,17,21,22,8/14,15
void Tuple::AppendSrcInstrMemRefRegs(Tuple *t)
{
    OpTuple *instr = (OpTuple *)t;
    for (OpTuple *s = (OpTuple *)instr->src; s; s = (OpTuple *)s->next) {
        if (In(s->kind, 0x60) && !(s->operandFlags & 0x8000)) {
            Tuple *base = s->src;
            if (base && Read_src(s)->kind != 7) {
                base->operandFlags &= ~0x40;
                if (In(base->kind, 0xffe))
                    base = UseLeaf(base);
                AddOperand(instr, base);
                if (In(base->kind, 0x60) && !(base->operandFlags & 0x8000))
                    AppendSrcMemRefRegs(t, base);
            }
            Tuple *index = s->dst;
            if (index) {
                index->operandFlags &= ~0x40;
                AppendMemRefReg(t, index);
            }
        }
    }
    for (Tuple *d = instr->dst; d; d = d->next)
        if (In(d->kind, 0x60) && !(d->operandFlags & 0x8000))
            AppendSrcMemRefRegs(t, d);
}
