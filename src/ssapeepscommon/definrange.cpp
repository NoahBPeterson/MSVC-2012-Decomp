// build: ltcg /O2
// PpSsaDefInRange scans the inclusive range [first, last]. A write can
// invalidate an indirect operand either directly or through its address.

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYM *parent;
    char field_10[0x10];
    unsigned number;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind;
    unsigned char flags;
    char field_e[0x28 - 0xe];
    tagSYM *volatile reg;                   // volatile: the original loads it again for every test
    unsigned field_2c;
    Tuple *src;
    Tuple *dst;

    // Kept calls in the original; the callers rely on both leaving ecx alone.
    __declspec(noinline) unsigned char get_kind();
    __declspec(noinline) tagSYM *get_reg();
};
unsigned char Tuple::get_kind() { return kind; }
tagSYM *Tuple::get_reg() { return reg; }

struct RegisterTable {
    char field_0[0x458];
    tagSYM *field_458;
    char field_45c[0x4bc - 0x45c];
    tagSYM *field_4bc;
    char field_4c0[0x520 - 0x4c0];
    tagSYM *field_520;
};

struct ThreadState {
    char field_20[0x1073c - 0x20];
    int field_1073c;
    char field_10740[0x113f4 - 0x10740];
    RegisterTable *volatile field_113f4;
};
extern __declspec(thread) ThreadState tls_20;
int ItfPartialInterf(Tuple *, Tuple *);
int PpSsaIndir1Overlaps2(Tuple *, Tuple *);

static __forceinline RegisterTable *registers() { return tls_20.field_113f4; }

static __forceinline bool isPlainRegister(Tuple *leaf)
{
    if (leaf->kind != 1)
        return false;
    tagSYM *reg = leaf->reg;
    return reg && reg->kind == 1;
}

static __forceinline bool isRegister(Tuple *leaf)
{
    return leaf->get_kind() == 1 && leaf->get_reg() && leaf->get_reg()->kind == 1;
}

// @ 0x100dd970 forced 0,1,2,3,4,5,13,14,15,27,28,29,30,8,16,17,18,31,9,11,19,20,44,21,22,12,10,38,23,52,25,26,34,35,36,37,43~,6,7,41,42,32,33,45,24,39,40/46,47,48,49,50,51~; counts entry=1000 bi@41.0=0:0:0 @1=1000 @2=0 @37=99 @38=1 @41=1 @42=10 v@1=2:20,3:20,13:5348,14:300,15:370 fill
Tuple *__fastcall PpSsaDefInRange(Tuple *first, Tuple *last, Tuple *leaf)
{
    if (tls_20.field_1073c == 1 && isPlainRegister(leaf)) {
        if (leaf->reg->parent->number == registers()->field_4bc->number ||
            leaf->reg->parent->number == registers()->field_458->number ||
            leaf->reg->parent->number == registers()->field_520->number)
            return first;
    }
    int indirect;
    if (leaf->kind == 6) {
        indirect = 1;
        _ReadWriteBarrier();                    // keeps the branch: without it the value is a sete
    } else
        indirect = 0;
    for (Tuple *t = first; t != last->next; t = t->next) {
        if (isRegister(leaf) && (t->kind == 0x14 || t->opcode == 0x548 || t->opcode == 0x54a)) {
            switch (t->opcode) {
            case 0x548: case 0x56f: case 0x571: case 0x573: case 0x575:
            case 0x576: case 0x57e: case 0x586: case 0x587: case 0x589:
                return t;
            }
        }
        if (isRegister(leaf) && t->kind == 0x14 && t->opcode != 0x577)
            continue;
        if (!(t->flags & 1) && t->opcode != 0x577)
            continue;
        for (Tuple *d = t->dst; d; d = d->next) {
            if (ItfPartialInterf(d, leaf) &&
                (!indirect || d->kind != 6 || PpSsaIndir1Overlaps2(d, leaf)))
                return t;
            if (indirect) {
                if (leaf->src && ItfPartialInterf(d, leaf->src))
                    return t;
                if (leaf->dst && ItfPartialInterf(d, leaf->dst))
                    return t;
            }
        }
    }
    return 0;
}
