// The step of an induction variable (lur.obj), from the cycle of its definitions.
class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned volatile opcode;       // 0x08: volatile, because the original reads it again for every comparison
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    unsigned char field_10[0x30 - 0x10];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct tagCONS_CELL {
    Tuple *tuple;                   // 0x00
    void *field_4;
    tagCONS_CELL *next;             // 0x08
};

// The thread's state from offset 8 on.
struct LurThreadState {
    char field_0[0xf5a7];
    unsigned char field_f5a7;       // 0xf5a7: a conversion may end the cycle
};
extern __declspec(thread) LurThreadState tls_8;

int LurAdmissibleConstIvInc(Tuple *t);
__int64 LurObtainConstIvInc(Tuple *t, Tuple **constant);
Tuple *LurNegate(Tuple *t);

// The assumption keeps the load of the kind apart from the comparison, as in the original.
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(kind <= 0x1f);
    return kind;
}

// The step of the induction variable whose cycle of definitions is given: the constant, and its value in *step.
// @ 0x10089be0 forced 0,1,2,5,6,10,7,9,11,12,20,21,3,4,22,23,24,25,26,31,13,14,15,16,19,8~,17,18,27,28,29,30; frame align pad
Tuple *LurDeriveStep(tagCONS_CELL *cycle, __int64 *step)
{
    *step = 0;
    int phis = 0;
    Tuple *constant = 0;
    Tuple *increment = 0;
    if (cycle) {
        LurThreadState *state = &tls_8;
        __assume(state != 0);       // keeps the state's address in a register, as in the original
        unsigned char mayConvert = state->field_f5a7;
        for (; cycle; cycle = cycle->next) {
            if (mayConvert && cycle->tuple->opcode == 0x514 && !cycle->next)
                break;
            Tuple *t = cycle->tuple;
            if (t->opcode != 0x510 && t->opcode != 0x529 && t->opcode != 0x52c && t->opcode != 0x52d)
                return 0;
            if (t->opcode == 0x529) {
                if (++phis > 2)
                    return 0;
            }
            if (t->opcode == 0x52c || t->opcode == 0x52d) {
                if (increment || (increment = t, !LurAdmissibleConstIvInc(t))) {
                    *step = 0;
                    return 0;
                }
                if (t->opcode == 0x52c) {
                    *step += LurObtainConstIvInc(t, &constant);
                } else {
                    if (KindOf(t->src->next) != 7)
                        return 0;
                    *step -= LurObtainConstIvInc(t, &constant);
                }
            }
        }
    }
    if (*step == 0 || *step != (int)*step) {
        *step = 0;
        return 0;
    }
    if (increment->opcode == 0x52c)
        return constant;
    return LurNegate(constant);
}
