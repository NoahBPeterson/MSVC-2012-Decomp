// Whether an address calculation is linear in the loop's induction variable (lur.obj), and by how much it grows.
struct tagLOOP;
struct tagSYM;

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c: 7 a constant, 0x17 a definition outside the code
    unsigned char field_d[0x24 - 0xd];
    tagSYM *sym;                    // 0x24
    __int64 ival;                   // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

int LurOpcodeForLinearAddress(Tuple *t);
int LurAddressExpressionOfOperandIsLinear(tagLOOP *loop, Tuple *t, __int64 *step);
int LurIsLinearIv(tagLOOP *loop, tagSYM *sym, __int64 *step);

extern __declspec(thread) int tls_efc8;                 // an induction variable was seen

// @ 0x10089580 forced 0,5,7,8,9,10,20,22,24,25,26,21,4,1,2,3,11,15,18,19,14,23,6/12,13,16,17; reg _t$1 edi; reg _op$1 esi; reg _b$1 ecx
int LurAddressExpressionIsLinear(tagLOOP *loop, Tuple *t, __int64 *step)
{
    unsigned op = t->opcode;
    if (op == 0x529) {
        if (LurIsLinearIv(loop, t->dst->sym, step)) {
            tls_efc8 = 1;
            return 1;
        }
        return 0;
    }
    if (t->kind == 0x17) {
        *step = 0;
        return 1;
    }
    if (!LurOpcodeForLinearAddress(t))
        return 0;
    Tuple *a = t->src;
    __int64 stepA, stepB;
    if (!(unsigned char)LurAddressExpressionOfOperandIsLinear(loop, a, &stepA))
        return 0;
    switch (op) {
    case 0x514:
        *step = stepA;
        return 1;
    case 0x52c: {
        Tuple *other = t->src->next;
        if (!(unsigned char)LurAddressExpressionOfOperandIsLinear(loop, other, &stepB))
            return 0;
        *step = stepA + stepB;
        return 1;
    }
    case 0x52e: {
        Tuple *b = t->src->next;
        if (a->kind == 7) {
            if (!(unsigned char)LurAddressExpressionOfOperandIsLinear(loop, b, &stepA))
                return 0;
            *step = a->ival * stepA;
            return 1;
        }
        if (b->kind != 7)
            return 0;
        *step = b->ival * stepA;
        return 1;
    }
    default: {
        Tuple *b = t->src->next;
        if (b->kind != 7)
            return 0;
        *step = ((__int64)1 << b->ival) * stepA;
        return 1;
    }
    }
}
