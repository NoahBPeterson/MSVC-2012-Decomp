// The SSA peephole that folds the compare, increment or decrement after an XADD into a locked instruction.
struct tagSYM { char field_0[0x64]; };

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;
    unsigned char condition;        // 0x0f
    unsigned type;                  // 0x10
    unsigned field_14;              // 0x14: the SSA definition number above two flag bits
    union { Tuple *prev; Tuple *ud_link; };     // 0x18
    char pad_1c[0xc];
    union {
        __int64 value;              // 0x28
        struct { int low; int field_2c; };
    };
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *reg);
    static void RemoveDst(Tuple *t, Tuple *dst);
    static int CmpLeafs(Tuple *a, Tuple *b);
};

struct SsaUse {
    Tuple **leaf;                   // the link that holds the use
    Tuple *instr;
};
struct SsaDefUses {
    unsigned count;
    unsigned capacity;
    SsaUse *list;
    __forceinline SsaUse *uses() { __assume(this != 0); return list; }
};
struct ThreadState {
    char field_0[0x113f4];
    tagSYM *registers;              // 0x113f4
    char field_113f8[0x114cc - 0x113f8];
    SsaDefUses *defUses;            // 0x114cc: by SSA definition number
};
extern __declspec(thread) ThreadState tls_0;
extern const __int64 Opcode_dope[];

enum { REG_FLAGS = 353 };

int MscIsTupCopy(Tuple *t, int);
unsigned long MapOpcode(unsigned long opcode);
void PpSsaTupRemove(Tuple *t);
void PpSsaTupRemoveSrc(Tuple *t, Tuple *src);
void PpSsaTupReplaceSrc(Tuple *t, Tuple *old, Tuple *src);
void PpSsaTupReplaceSpecificDst(Tuple *t, Tuple *old, Tuple *dst);


static __forceinline __int64 ValueOf(Tuple *leaf) { __assume(leaf != 0); return leaf->value; }
#define Magnitude(leaf) (ValueOf(leaf) >= 0 ? ValueOf(leaf) : -ValueOf(leaf))
static __forceinline unsigned OpcodeOf(Tuple *t) { __assume(t != 0); return t->opcode; }
#define IsLocked(t) (Opcode_dope[OpcodeOf(t)] & 0x10000)
static __forceinline unsigned char KindOf(Tuple *leaf) { unsigned char v = leaf->kind; __assume(leaf != 0); return v; }
#define USES(leaf) tls_0.defUses[(leaf)->field_14 >> 2]

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x1019e230 forced 0,1,2,3,4,5,6,50,49,7,8,9,10,11,12,13,14,58,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,73,41,42,43,44,45,46,47,48,55,56,57~,52,54,51,53/59,60,61,62,63,64,65,66,67,68,69,70,71,72~,74,75,76; counts entry=1000 bi@1.0=0:0:0 L5#1=5000/400 L11#1=3000/2000 L11#2=1000/1000 L11#3=0/1000 L14#1=100/3900 L14#2=900/3000 L16#1=890/10 L19#1=890/0 L21#1=0/0 L23#1=0/0 L29#1=10/880 L29#2=870/10 L33#1=405/470 L33#2=20/450 L36#1=5/15 L36#2=10/5 L39#1=5/5 L40#1=800/70 L43#1=700/100 L45#1=700/0 L46#1=0/0 L48#1=700/0 L49#1=0/0 L51#1=600/100 L55#1=0/600 L56#1=0/600 L56#2=600/0 L56#3=0/0 L58#1=600/0 L66#1=100/500 L69#1=100/400 L73#1=10/490 L75#1=10/480 L75#2=10/470 L75#3=470/0 L75#4=10/460 L77#1=460/0 L77#2=0/0 L79#1=460/0 L80#1=0/0 L85#1=50/410 L94#1=40/460 L98#1=450/50 fill; speed off; conv ?MscIsTupCopy@@YIHPAVTuple@@H@Z dead=1; frame align pad; reg s971 ecx; reg s967 eax; reg t834 eax; reg t824 ecx; reg _use$1 ebx; reg t770 edx; cse L7#3 off; swap 160; cse L74#11 off; swap 217
int PpSsaXADD(Tuple *t, Tuple **out)
{
    Tuple *link = t->dst->next;
    for (unsigned i = 0; ; ++i) {
        unsigned number = link->field_14 >> 2;
        if (i >= tls_0.defUses[number].count)
            return 0;
        Tuple **leaf = tls_0.defUses[number].uses()[i].leaf;
        _ReadWriteBarrier();            // the table is read again here
        Tuple *use = tls_0.defUses[number].uses()[i].instr;
        unsigned opcode = use->opcode;
        if (opcode != 0xf7 && opcode != 0x75 && opcode != 3)
            continue;
        _ReadWriteBarrier();
        if (use->dst->kind != 1 || USES(use->dst).count != 0)
            continue;
        if (use->field_2c != t->field_2c)
            continue;
        Tuple *other;
        if (opcode == 3) {
            other = use->src;
            if (*leaf == other)
                other = other->next;
            if (KindOf(other) != 7)
                continue;
        }

        // The original reuses the variable that the loop condition reads.
        link = t->src->next->ud_link;
        if (!link || (link->field_14 & 3) != 2)
            continue;
        Tuple *def = link->ud_link;
        do {
            if (def->opcode != 0x13b || def->src->kind != 1)
                break;
            link = def->src->ud_link;
            if (!link || (link->field_14 & 3) != 2)
                break;
            def = link->ud_link;
        } while (def);
        if (!MscIsTupCopy(def, 0))
            continue;
        Tuple *addend = def->src;
        if (addend->kind != 7)
            continue;
        if (use->opcode == 3) {
            if (Tuple::CmpLeafs(addend, other))
                continue;
        } else if (use->opcode == 0xf7) {
            if (addend->value != 1)
                continue;
        } else if (addend->value != -1)
            continue;

        Tuple *p;
        for (p = t->next; p; p = p->next)
            if ((p->flags & 1) && (p == use || Tuple::FindDstRegInterf(p, &tls_0.registers[REG_FLAGS])))
                break;
        if (p != use)
            continue;

        Tuple *flags = Tuple::FindDstRegInterf(t, &tls_0.registers[REG_FLAGS]);
        Tuple *useFlags = Tuple::FindDstRegInterf(use, &tls_0.registers[REG_FLAGS]);
        PpSsaTupReplaceSpecificDst(t, flags, useFlags);
        PpSsaTupRemove(use);
        Tuple *result = t->dst->next;
        if (USES(result).count == 0) {
            int unary = 0;
            Tuple::RemoveDst(t, result);
            if (IsLocked(t))
                opcode = 0x11f;
            else
                opcode = 3;
            if (USES(useFlags).count == 1) {
                Tuple *branch = USES(useFlags).uses()[0].instr;
                if (branch->opcode == 0xff && def->src->kind == 7 && Magnitude(def->src) == 1) {
                    unsigned char condition = branch->condition & 0x1f;
                    if (condition == 2 || condition == 1) {
                        unary = 1;
                        if (ValueOf(def->src) == 1) {
                            if (IsLocked(t))
                                opcode = 0x123;
                            else
                                opcode = 0xf7;
                        } else {
                            if (IsLocked(t))
                                opcode = 0x124;
                            else
                                opcode = 0x75;
                        }
                    }
                }
            }
            t->opcode = MapOpcode(opcode);
            if (unary)
                PpSsaTupRemoveSrc(t, t->src->next);
            else
                PpSsaTupReplaceSrc(t, t->src->next, def->src);
            if (USES(def->dst).count == 0)
                PpSsaTupRemove(def);
        }
        *out = t->prev;
        return 1;
    }
}
