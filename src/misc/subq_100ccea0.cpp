// MscFixUpAlignmentAndSizeMismatch: an operand whose symbol does not have the alignment or the size that the instruction
// needs is moved through a register of its own, with an unaligned move.
struct tagSYM;
class TupleType {
public:
    unsigned bits;
    // __forceinline: with a profile forced, c2 would call the copy in the blocks that hardly run
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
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
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *replacement);
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                     // 0x18
    char field_1c[0x14];
    unsigned char field_30;         // 0x30
};
extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];

int MscCheckSymAlignmentConstraint(unsigned long opcode, tagSYM *sym, unsigned char align);
int MscCheckSymSizeConstraint(Tuple *instr, Tuple *operand, int *size);
unsigned long LoUnalignedMoveOpcode(TupleType type);

// @ 0x100ccea0 open 93% schedule: two instructions stand the other way round (`mov edx, [esi + 8]` before `mov ecx, [ebp - 4]` after the checks), everything else is the original's with `conv ?MscCheckSymSizeConstraint@@YIHPAVTuple@@0PAH@Z dead=2; speed off; counts entry=1000 fill bi@17.0=0:0:0; reg _opcode$1 edx` and the order 0,3,4,5,6,7,13,14,15,1,2,8,9,16,12,10,11/17,18,20,19. The first of the two is probably no statement but a reload: neither check writes memory. No order line reaches it, and ltcg with both checks in the file spills the opcode instead
Tuple *MscFixUpAlignmentAndSizeMismatch(Tuple *t)
{
    int i = 0;
    Tuple *next = 0;
    unsigned long opcode = t->opcode;
    if (opcode && opcode < 0x4f5) {
        Tuple *operand;
        if (Opcode_dope[opcode] & 0x800) {       // the destination is read too
            operand = t->dst;
            next = t->src;
        } else {
            operand = t->src;
            if (operand)
                next = operand->next;
        }
        for (; i < Opcode_oprnum[opcode]; ++i) {
            if (operand->kind == 2) {
                if (!MscCheckSymAlignmentConstraint(t->opcode, operand->sym, operand->sym->field_30)
                    || !MscCheckSymSizeConstraint(t, operand, 0)) {
                    Tuple *reg = Tuple::MakeTmpReg(operand->type);
                    Tuple *move;
                    if (t->dst == operand) {
                        move = Tuple::MakeUnary(LoUnalignedMoveOpcode(t->type), t->type, operand, reg,
                                                Tuple::InsertAfter, t);
                        Tuple::ReplaceDst(t, operand, reg);
                        reg->sym->def = t;
                    } else {
                        move = Tuple::MakeUnary(LoUnalignedMoveOpcode(t->type), t->type, reg, operand,
                                                Tuple::InsertBefore, t);
                        Tuple::ReplaceSrc(t, operand, reg);
                        reg->sym->def = move;
                    }
                    return move;
                }
                opcode = t->opcode;                 // read again: the calls may have changed it
            }
            operand = next;
            if (next)
                next = next->next;
        }
    }
    return t;
}
