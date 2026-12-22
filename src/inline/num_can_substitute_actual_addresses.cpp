// @ 0x1017c9f0 open 83%
// NumCanSubstituteActualAddresses(Tuple *t, int n): walks the tuple chains hanging off `t`
// and decrements `n` for each substitutable actual address found; returns the remainder.
// The Tuple layout below matches inline.obj (see src/inline/inlcommon.h).
struct R {
    char pad_0[0x0c];
    unsigned char field_c;   // 0x0c
    char pad_d[3];
    int field_10;            // 0x10
};

struct Q {
    char pad_0[0x34];
    R *field_34;             // 0x34 (R *)
};

struct P {
    char pad_0[8];
    unsigned char field_8;   // 8
    char pad_9[3];
    Q *field_c;              // 0x0c (Q *)
};

class Tuple {
public:
    void *vtable;            // 0
    Tuple *next;             // 4
    int opcode;              // 8
    unsigned char kind;      // 0xc
    unsigned char flags;     // 0xd
    char pad_e[2];           // 0xe
    int typebits;            // 0x10
    int field_14;            // 0x14
    Tuple *prev;             // 0x18
    int field_1c;            // 0x1c
    char pad_20[4];          // 0x20
    P *field_24;             // 0x24
    char pad_28[4];          // 0x28
    int field_2c;            // 0x2c
    Tuple *src;              // 0x30
    Tuple *dst;              // 0x34
};

int __fastcall NumCanSubstituteActualAddresses(Tuple *t, int n)
{
    enum Step {
        S_outer_top, S_inner, S_kind_not_1234, S_b24, S_b31, S_b37, S_advance_src,
        S_kind3, S_b17, S_f1c_100, S_f1c_80, S_kind2, S_no_src, S_dst_top,
        S_dst_test, S_cabe, S_advance_dst, S_loop_tail, S_cold1, S_cold2, S_cold3
    };

    int esi = n;
    Tuple *edi = t->next;
    if (!edi)
        return esi;

    unsigned char cl = 0;
    Tuple *edx = 0;
    P *p = 0;
    Q *q = 0;
    R *r = 0;
    Tuple *ecxt = 0;
    unsigned int mask = 0;
    Step step = S_outer_top;

    for (;;) {
        switch (step) {
        case S_outer_top:
            if ((edi->flags & 1u) == 0u) {
                step = S_loop_tail;
                break;
            }
            edx = edi->src;
            if (!edx) {
                step = S_no_src;
                break;
            }
            step = S_inner;
            break;

        case S_inner:
            if (edx->kind == 3u) {
                step = S_kind3;
                break;
            }
            cl = edx->kind;
            mask = 1u << cl;
            if ((mask & 0x1eu) == 0u) {
                step = S_kind_not_1234;
                break;
            }
            if ((edx->field_1c & 0x100u) != 0u) {
                step = S_f1c_100;
                break;
            }
            if ((edx->field_1c & 0x80u) != 0u) {
                step = S_f1c_80;
                break;
            }
            if (edx->kind == 2u) {
                step = S_kind2;
                break;
            }
            step = S_advance_src;
            break;

        case S_kind_not_1234:
            mask = 1u << cl;
            if ((mask & 0x60u) == 0u) {
                step = S_b31;
                break;
            }
            step = S_b24;
            break;

        case S_b24:
            if ((edx->field_1c & 0x100u) != 0u) {
                step = S_f1c_100;
                break;
            }
            step = S_b31;
            break;

        case S_b31:
            if ((edx->field_1c & 0x80u) != 0u) {
                step = S_f1c_80;
                break;
            }
            step = S_b37;
            break;

        case S_b37:
            if (edx->kind == 2u) {
                step = S_kind2;
                break;
            }
            step = S_advance_src;
            break;

        case S_advance_src:
            edx = edx->next;
            if (!edx) {
                step = S_no_src;
                break;
            }
            step = S_inner;
            break;

        case S_kind3:
            p = edx->field_24;
            if (p->field_8 != 5u) {
                step = S_b17;
                break;
            }
            q = p->field_c;
            r = q->field_34;
            if (!r) {
                step = S_b17;
                break;
            }
            q->field_34 = 0;
            --esi;
            step = S_b17;
            break;

        case S_b17:
            cl = edx->kind;
            mask = 1u << cl;
            if ((mask & 0x1eu) == 0u) {
                step = S_kind_not_1234;
                break;
            }
            step = S_b24;
            break;

        case S_f1c_100:
            if (cl == 2u) {
                p = edx->field_24;
                if (p->field_8 == 5u) {
                    step = S_cold1;
                    break;
                }
            }
            if (cl != 6u) {
                step = S_b37;
                break;
            }
            step = S_cold2;
            break;

        case S_f1c_80:
            p = edx->field_24;
            if (p->field_8 != 5u) {
                step = S_b37;
                break;
            }
            q = p->field_c;
            r = q->field_34;
            if (!r) {
                step = S_b37;
                break;
            }
            if (r->field_c != 4u) {
                step = S_b37;
                break;
            }
            step = S_cold3;
            break;

        case S_kind2:
            p = edx->field_24;
            if (p->field_8 != 5u) {
                step = S_advance_src;
                break;
            }
            q = p->field_c;
            r = q->field_34;
            if (!r) {
                step = S_advance_src;
                break;
            }
            if (edx->typebits == r->field_10) {
                step = S_advance_src;
                break;
            }
            q->field_34 = 0;
            --esi;
            step = S_advance_src;
            break;

        case S_no_src:
            if (edi->opcode == 0x53d) {
                step = S_loop_tail;
                break;
            }
            ecxt = edi->dst;
            if (ecxt) {
                step = S_dst_top;
                break;
            }
            step = S_loop_tail;
            break;

        case S_dst_top:
            if (ecxt->kind == 2u) {
                step = S_cabe;
                break;
            }
            ecxt = ecxt->next;
            step = S_dst_test;
            break;

        case S_dst_test:
            if (ecxt != 0) {
                step = S_dst_top;
                break;
            }
            step = S_loop_tail;
            break;

        case S_cabe:
            p = ecxt->field_24;
            if (p->field_8 != 5u) {
                step = S_advance_dst;
                break;
            }
            q = p->field_c;
            if (q->field_34 == 0) {
                step = S_advance_dst;
                break;
            }
            q->field_34 = 0;
            --esi;
            step = S_advance_dst;
            break;

        case S_advance_dst:
            ecxt = ecxt->next;
            step = S_dst_test;
            break;

        case S_loop_tail:
            edi = edi->next;
            if (edi != 0) {
                step = S_outer_top;
                break;
            }
            return esi;

        case S_cold1:
            q = p->field_c;
            if (q->field_34 == 0) {
                step = S_b37;
                break;
            }
            step = S_cold3;
            break;

        case S_cold2:
            ecxt = edx->src;
            p = ecxt->field_24;
            if (p->field_8 != 5u) {
                step = S_b37;
                break;
            }
            q = p->field_c;
            if (q->field_34 == 0) {
                step = S_b37;
                break;
            }
            step = S_cold3;
            break;

        case S_cold3:
            q->field_34 = 0;
            --esi;
            step = S_b37;
            break;
        }
    }
}
