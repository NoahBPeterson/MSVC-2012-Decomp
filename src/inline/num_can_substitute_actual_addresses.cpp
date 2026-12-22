// @ 0x1017c9f0 open 82%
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

    // 0x1017ca00: test edi->flags & 1 ; process one outer node
L_outer_top:
    if ((edi->flags & 1u) == 0u)
        goto L_loop_tail;
    edx = edi->src;
    if (!edx)
        goto L_no_src;

    // 0x1017ca09: walk the src chain (edx = edx->next)
L_inner:
    if (edx->kind == 3u)
        goto L_kind3;
    cl = edx->kind;
    mask = 1u << cl;
    if ((mask & 0x1eu) == 0u)
        goto L_kind_not_1234;
    if ((edx->field_1c & 0x100u) != 0u)
        goto L_f1c_100;
    if ((edx->field_1c & 0x80u) != 0u)
        goto L_f1c_80;
    if (edx->kind == 2u)
        goto L_kind2;
    goto L_advance_src;

L_kind_not_1234:
    mask = 1u << cl;
    if ((mask & 0x60u) == 0u)
        goto L_b31;
    goto L_b24;

L_b24:
    if ((edx->field_1c & 0x100u) != 0u)
        goto L_f1c_100;
    goto L_b31;

L_b31:
    if ((edx->field_1c & 0x80u) != 0u)
        goto L_f1c_80;
    goto L_b37;

L_b37:
    if (edx->kind == 2u)
        goto L_kind2;
    goto L_advance_src;

L_advance_src:
    edx = edx->next;
    if (!edx)
        goto L_no_src;
    goto L_inner;

L_kind3:
    p = edx->field_24;
    if (p->field_8 != 5u)
        goto L_b17;
    q = p->field_c;
    r = q->field_34;
    if (!r)
        goto L_b17;
    q->field_34 = 0;
    --esi;
    goto L_b17;

L_b17:
    cl = edx->kind;
    mask = 1u << cl;
    if ((mask & 0x1eu) == 0u)
        goto L_kind_not_1234;
    goto L_b24;

L_f1c_100:
    if (cl == 2u) {
        p = edx->field_24;
        if (p->field_8 == 5u)
            goto L_cold1;
    }
    if (cl != 6u)
        goto L_b37;
    goto L_cold2;

L_f1c_80:
    p = edx->field_24;
    if (p->field_8 != 5u)
        goto L_b37;
    q = p->field_c;
    r = q->field_34;
    if (!r)
        goto L_b37;
    if (r->field_c != 4u)
        goto L_b37;
    goto L_cold3;

L_kind2:
    p = edx->field_24;
    if (p->field_8 != 5u)
        goto L_advance_src;
    q = p->field_c;
    r = q->field_34;
    if (!r)
        goto L_advance_src;
    if (edx->typebits == r->field_10)
        goto L_advance_src;
    q->field_34 = 0;
    --esi;
    goto L_advance_src;

L_no_src:
    if (edi->opcode == 0x53d)
        goto L_loop_tail;
    ecxt = edi->dst;
    if (ecxt)
        goto L_dst_top;
    goto L_loop_tail;

L_dst_top:
    if (ecxt->kind == 2u)
        goto L_cabe;
    ecxt = ecxt->next;
    goto L_dst_test;

L_dst_test:
    if (ecxt != 0)
        goto L_dst_top;
    goto L_loop_tail;

L_cabe:
    p = ecxt->field_24;
    if (p->field_8 != 5u)
        goto L_advance_dst;
    q = p->field_c;
    if (q->field_34 == 0)
        goto L_advance_dst;
    q->field_34 = 0;
    --esi;
L_advance_dst:
    ecxt = ecxt->next;
    goto L_dst_test;

L_loop_tail:
    edi = edi->next;
    if (edi != 0)
        goto L_outer_top;
    return esi;

// cold blocks, placed at 0x102a5xxx by the profiled layout
L_cold1:
    q = p->field_c;
    if (q->field_34 == 0)
        goto L_b37;
    goto L_cold3;

L_cold2:
    ecxt = edx->src;
    p = ecxt->field_24;
    if (p->field_8 != 5u)
        goto L_b37;
    q = p->field_c;
    if (q->field_34 == 0)
        goto L_b37;
    goto L_cold3;

L_cold3:
    q->field_34 = 0;
    --esi;
    goto L_b37;
}
