// @ 0x10088b90 forced 0,1,5,7,8,9,10,15,16,17,2,3,4,32,6~,11,12,13,14,18,19,20,21,22,23,24,25,26,28,30,31,33,29,27; frame align on; reg p ebx; prio p first; reg add edi; prio add first; reg phi edx; spill increment; spill initial; reg loop#1 edi; reg loop#2 ecx; reg iv esi; reg stepTuple ebx; reg k0#1 esi; slot loop -0x1c; slot tv375 -0x20; slot increment -0x24; slot increments -0x28; order 0 11 < 5; order 0 12 < 4
// LurClassifySecondaryLinearCycle (lur.obj): is the cycle that instr closes a secondary linear induction variable of the
// loop? If so, it is recorded on the loop.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class Tuple;
enum tagMEMPOOL { POOL_0 = 0 };

class TupleType {
public:
    unsigned bits;                  // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType(const TupleType &other) : bits(other.bits) {}
    int IsCompatibleWith(TupleType other) const;
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char field_d[3];
    TupleType type;                 // 0x10
    int field_14[7];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static int CmpLeafs(Tuple *a, Tuple *b);
};

// A member of the cycle found by LurGatherCycle, and also an entry of a loop's list of secondary induction variables.
struct tagCONS_CELL {
    Tuple *instr;                   // 0x00
    void *field_4;
    tagCONS_CELL *next;             // 0x08
};

struct SecondaryIv {
    Tuple *iv;                      // 0x00
    Tuple *step;                    // 0x04
    Tuple *instr;                   // 0x08
    int field_c;
    int field_10;
    SecondaryIv *next;              // 0x14
};

struct tagLOOP {
    char field_0[0x44];
    SecondaryIv *secondaryIvs;      // 0x44
};

extern __declspec(thread) tagCONS_CELL *tls_efcc;       // the members of the cycle
extern __declspec(thread) int tls_efd0;

void LurGatherCycle(tagLOOP *, Tuple *);
Tuple *LurDeriveInitial(tagLOOP *, Tuple *, __int64 *, Tuple **, int *, int);
Tuple *LurDeriveStep(tagCONS_CELL *, __int64 *);
int LurTmpRestrictToSi32(Tuple *);
int LurAdmissibleConstIvInc(Tuple *);
char *getmem(unsigned, unsigned);

enum {
    OP_ASSIGN = 0x510,
    OP_PHI = 0x529,
    OP_ADD = 0x52c,
    OP_SUB = 0x52d,
};

// The original reads the opcode again for every comparison.
static __forceinline int OpcodeOf(Tuple *t)
{
    return *(volatile int *)&t->opcode;
}

// The assumption gives the operand a value of its own: the address of its type is then an lea, as in the original.
static __forceinline Tuple *DstOf(Tuple *t)
{
    Tuple *dst = t->dst;
    __assume(dst != (Tuple *)1);
    return dst;
}

int LurClassifySecondaryLinearCycle(tagLOOP *loop, Tuple *instr)
{
    __int64 initialValue;
    // Nobody reads initialTuple, and the original keeps it and the step in one stack slot.
    union {
        Tuple *initialTuple;
        __int64 step;
    } out;
    int initialOk;
    Tuple *initial;

    tls_efcc = 0;
    tls_efd0 = 0;
    LurGatherCycle(loop, instr);
    Tuple *t = 0;
    int phis = 0;
    int increments = 0;
    Tuple *increment = 0;
    for (tagCONS_CELL *p = tls_efcc; p; p = p->next) {
        t = p->instr;
        Tuple *member = p->instr;
        if (OpcodeOf(member) != OP_PHI && OpcodeOf(member) != OP_ASSIGN && OpcodeOf(member) != OP_ADD &&
            OpcodeOf(member) != OP_SUB)
            return 0;
        // Without the barrier c2 sends the jump of the test for OP_ASSIGN above past this one; the original does not.
        _ReadWriteBarrier();
        if (OpcodeOf(member) == OP_ASSIGN && Tuple::CmpLeafs(member->dst, instr->dst) != 0)
            return 0;
        Tuple *phi = p->instr;
        if (OpcodeOf(phi) == OP_PHI) {
            initial = LurDeriveInitial(loop, phi, &initialValue, &out.initialTuple, &initialOk, 1);
            if (++phis > 2)
                return 0;
        }
        Tuple *add = p->instr;
        if (OpcodeOf(add) == OP_ADD || OpcodeOf(add) == OP_SUB) {
            if (!LurTmpRestrictToSi32(add))
                return 0;
            if (++increments > 1)
                return 0;
            if (!LurAdmissibleConstIvInc(add))
                return 0;
            increment = add;
        }
    }
    if (phis == 0 || initial == 0 || increment == 0)
        return 0;
    if (t != 0 && t != tls_efcc->instr)
        return 0;
    Tuple *stepTuple = LurDeriveStep(tls_efcc, &out.step);
    if (out.step == 0 || !DstOf(instr)->type.IsCompatibleWith(increment->type))
        return 0;
    SecondaryIv *iv = (SecondaryIv *)getmem(0x16, sizeof(SecondaryIv));
    iv->iv = Tuple::Copy(instr->dst, POOL_0);
    iv->step = Tuple::Copy(stepTuple, POOL_0);
    iv->instr = increment;
    if (iv->iv->type.BaseType() == 6 || iv->iv->type.BaseType() == 7)
        iv->iv->type.bits = increment->type.bits;
    if (loop->secondaryIvs) {
        iv->next = loop->secondaryIvs;
        loop->secondaryIvs = iv;
    } else {
        iv->next = 0;
        loop->secondaryIvs = iv;
    }
    return 1;
}
