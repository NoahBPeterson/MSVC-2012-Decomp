// Reference counting for instruction trees.
#include "accessors.h"
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYMINFO { int field_0; int field_4; };
struct tagSYM {
    char field_0[0xc];
    tagSYMINFO *info;                                   // 0x0c
    char field_10[8];
    struct Tuple *def;                                  // 0x18
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    int opcode;                                         // 0x08
    unsigned char kind;                                 // 0x0c
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                     // 0x10
    int field_14;
    Tuple *prev;                                        // 0x18
    unsigned char operandFlags;                         // 0x1c  0x80: see below
    char field_1d[3];
    unsigned short line;                                // 0x20
    unsigned short field_22;
    tagSYM *sym;                                        // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    int field_38;
    Tuple *where;                                       // 0x3c

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void UnlinkList(Tuple *first, Tuple *last);
    static void ChangeSDSUtoSDMU(Tuple *t);
    static int CmpInstrs(Tuple *a, Tuple *b);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                            void (*insert)(Tuple *, Tuple *), Tuple *where);
};

Tuple *SduTreeTop(Tuple *t);
Tuple *SduTreeRoot(Tuple *t);
Tuple *SduMoveExpr(Tuple *t);

extern __declspec(thread) bool tls_108f1;

class RefCounting {
    static Tuple *CopySdsuLeaf(Tuple *leaf, Tuple *ref, Tuple **where);
    static void CompleteRefInstrFromCall(Tuple *ref, Tuple *call);
};

CHECKED_READ(kind)

// Kind masks, kept as values (kinds 1..11: an operand; 1 and 2: a register).
static __forceinline int IsOperand(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 0xffe;
    __assume((unsigned)mask <= 0xffe);
    return mask;
}
static __forceinline int IsReg(const Tuple *t)
{
    int mask = (1 << Read_kind(t)) & 6;
    __assume((unsigned)mask <= 6);
    return mask;
}

enum {
    OP_ASSIGN = 0x510, OP_ASSIGN2 = 0x511, OP_REF = 0x522, OP_54D = 0x54d,
    KIND_SYM = 2, KIND_REGSET = 0xa, KIND_PAS = 0xb, KIND_BLOCK = 0x19,
};

// @ 0x101e26e0 open 90% regalloc: the original keeps the constant 1 in ebx for every kind mask and the TLS store and so spills call to the stack; ours keeps call in ebx
void RefCounting::CompleteRefInstrFromCall(Tuple *ref, Tuple *call)
{
    Tuple *where = SduTreeTop(call)->next;
    Tuple *last = call;
    while (last->next->opcode == OP_54D || last->next->kind == KIND_BLOCK)
        last = last->next;
    Tuple *dst = call->dst;
    if (dst && !(IsOperand(dst) && (dst->operandFlags & 0x80)) && dst->kind != KIND_PAS && dst->kind != KIND_REGSET) {
        if (ref->opcode == OP_REF) {
            if (IsReg(dst) && dst->sym->def)
                Tuple::ChangeSDSUtoSDMU(call);
            Tuple *after = last;
            Tuple *leaf = CopySdsuLeaf(ref->dst, ref, &after);
            Tuple::MakeUnary(OP_ASSIGN, dst->type, dst, leaf, Tuple::InsertAfter, after);
        } else {
            if (IsReg(dst) && dst->sym->def)
                last = SduTreeRoot(call);
            else if (dst->kind == KIND_SYM && dst->sym->info->field_4 == 0)
                last = SduTreeRoot(last->next);
            if ((last != call && last->opcode != OP_ASSIGN && last->opcode != OP_ASSIGN2)
                || Tuple::CmpInstrs(ref->dst, last->dst)) {
                tls_108f1 = true;
                Tuple::InsertBefore(where, ref);
                return;
            }
        }
    }
    SduMoveExpr(SduTreeRoot(call));
    Tuple::InsertBefore(where, ref);
    SduMoveExpr(ref);
    ref->where = where;
    Tuple::UnlinkList(where, last);
}
