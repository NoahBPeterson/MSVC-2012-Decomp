// build: /O2
// Tuple::QuerySideEffectHelper: whether evaluating a tuple may have a side effect (tuple.obj).
struct tagINTR_INFO {
    __int64 flags;                  // 0x40: may be treated as a common subexpression; 0x10: no side effect
    char rest[0x10];
};
extern const tagINTR_INFO Intrin_attrs[];
extern const __int64 Opcode_dope[];

struct tagSYM {
    char field_0[0xa];
    unsigned char flags;            // 1: volatile
};
struct tagFUNC {
    char field_0[0xe4];
    unsigned char field_e4_0 : 5, field_e4_5 : 1, field_e4_6 : 2;
};
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) int tls_dd2c;

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    char field_d[0xf];
    unsigned operandFlags;
    char field_20[4];
    union { tagSYM *sym; Tuple *first; };
    char field_28[8];
    Tuple *src;
    Tuple *dst;
    char field_38[4];
    union { Tuple *list; unsigned char field_3c; };
    char field_40[8];
    unsigned short intrinNum;

    static int QueryCallSideEffect(Tuple *t);
    static unsigned char QuerySideEffect(Tuple *t);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char withOperands);
};
int MscCanCSEIntrin(unsigned short intrinsic, Tuple *t);
int MscWantToCSEIntrin(Tuple *t);

// Whether one of the tuples in a list has a side effect.
static __forceinline unsigned char ListHasSideEffect(Tuple *t)
{
    for (; t; t = t->next)
        if (Tuple::QuerySideEffect(t))
            return 1;
    return 0;
}

// @ 0x1005b660 forced 0,1,35,2,4,5,6,7,8,19,13,14,15,16,41,46,42,43,32,33,34~,9,10,11,12,17,18,45~,28,29,31,3,20,21,47,58,59,48,60,61,62,71,22,23,44,49,63,68,69,70,76,77,30~,24,25,36,37,64,65,72,73,26,27,38,39,40,53,54/74,75,78,50,51,52,55,56,57,66,67; lines docs/forced/1005b660.txt
unsigned char Tuple::QuerySideEffectHelper(Tuple *t, unsigned char withOperands)
{
    switch (t->kind) {
    case 1: case 2: case 3: case 4:
        if (t->operandFlags & 0x2100)
            return 1;
        break;
    case 6:
        if (t->src && QuerySideEffectHelper(t->src, 0))
            return 1;
        if (t->dst && QuerySideEffectHelper(t->dst, 0))
            return 1;
        if (t->operandFlags & 0x2100)
            return 1;
        break;
    case 5: case 7: case 8: case 9: case 0xa: case 0xb:
    case 0x16: case 0x17: case 0x18: case 0x19: case 0x1a: case 0x1b:
        break;
    case 0xf: case 0x11: case 0x13:
        return 1;
    case 0xe:
        if (tls_dd2c)
            return 1;
        return QueryCallSideEffect(t);
    case 0x12: {
        __int64 flags = Intrin_attrs[t->intrinNum].flags;
        if ((flags & 0x40) || MscCanCSEIntrin(t->intrinNum, t)) {
            if (MscWantToCSEIntrin(t))
                return 0;
        }
        if (flags & 0x10)
            return 0;
        return 1;
    }
    case 0x14:
        if (t->opcode == 0x581)
            return !tls_dccc->field_e4_5;
        if (t->opcode == 0x577 && (t->field_3c & 1))
            return 0;
        return 1;
    case 0x15:
        if (t->kind == 0x15 && t->opcode == 0x555)    // the original tests the kind again here
            return 1;
        return ListHasSideEffect(t->list);
    case 0x1f:
        return ListHasSideEffect(t->list->first);
    case 0xc: {
        unsigned long opcode = t->opcode;
        if (opcode == 0x577 || opcode == 0x51b)
            return 1;
        if (opcode != 0 && opcode < 0x4f5) {
            if (Opcode_dope[opcode] & 0xc000000000000000)
                return 1;
            if (!(opcode >= 0x13b && opcode < 0x168)) {
                switch (t->opcode) {            // read again: with `opcode` c2 adds the negative bias of each table
                case 0x1f: case 0x59: case 0x8b: case 0xb4: case 0xb5: case 0xbf: case 0xcd: case 0xe4:
                case 0xe7: case 0xe8: case 0xe9: case 0xea: case 0xf2: case 0xf8: case 0xf9: case 0xfa:
                case 0xfc: case 0xfd: case 0x116: case 0x11a: case 0x135:
                case 0x13a: case 0x168: case 0x170: case 0x171: case 0x1a8: case 0x1d5: case 0x1d7: case 0x1d8:
                case 0x1d9: case 0x1da: case 0x1db: case 0x1dc: case 0x206: case 0x207: case 0x20a: case 0x20d:
                case 0x21f: case 0x220: case 0x221: case 0x222: case 0x223: case 0x224: case 0x225: case 0x226:
                case 0x227: case 0x229: case 0x22a: case 0x22b: case 0x22c: case 0x22d: case 0x22e: case 0x22f:
                case 0x230: case 0x286:
                case 0x28e: case 0x29a: case 0x2a7: case 0x2ae: case 0x2af: case 0x2b0: case 0x2b1:
                case 0x2c4: case 0x2c5: case 0x2c6: case 0x2c7: case 0x2c8: case 0x2c9: case 0x2ca: case 0x2cb:
                case 0x2cc:
                case 0x46b: case 0x46c: case 0x46d: case 0x46e: case 0x4e8: case 0x4f0: case 0x4f2: case 0x4f3:
                    return 1;
                }
            }
        }
    }
    case 0xd: case 0x10:
        if (withOperands) {
            for (Tuple *leaf = t->dst; leaf; leaf = leaf->next)
                if (QuerySideEffectHelper(leaf, 0) || (leaf->kind == 2 && (leaf->sym->flags & 1)))
                    return 1;
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
                if (QuerySideEffectHelper(leaf, 0))
                    return 1;
        }
        break;
    default:
        __assume(0);
    }
    return 0;
}
