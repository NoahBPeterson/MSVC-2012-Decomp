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
extern const unsigned __int64 Opcode_dope[];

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

// @ 0x1019e230 open 90% layout: the source has the original instructions; forced with speed off, frame align pad, MscIsTupCopy dead=1, counts entry=1000 bi@1.0=0:0:0 fill and a few reg lines (t745 edx, _use$1 ebx), only the block order and the base/index order of the two reads of SsaDefUses::list through the CSEd entry address differ (the original has [eax+ecx+8] beside a compare with [ecx+eax]); cse L7#3 off with swap 160 fixes the first, no swap or cse site was found for the second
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
