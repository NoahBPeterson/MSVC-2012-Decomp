// Makes a new induction variable for an expression, set before the loop and updated after each update of the old one.
#include "context.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    union { unsigned bits; unsigned size : 12; };
    unsigned short Size() const { return bits & 0xfff; }
    unsigned Base() const { return bits & 0x1f000; }
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    unsigned short line;
    union { tagSYM *sym; struct { unsigned char size, mark; }; };
    union { __int64 value; struct {
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; }; }; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void Free(Tuple *);
    static void Unlink(Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeTmpBinary(unsigned long, TupleType, Tuple *, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeBlock();
};
struct tagGOPTLIST {
    tagGOPTLIST *next;
    Tuple *item;
};
// The expression a variable stands for.
struct tagHSH {
    int field_0;
    unsigned long opcode;           // 0x04
    TupleType type;                 // 0x08
    Tuple *src;                     // 0x0c
};
struct tagSYM {
    TupleType type;
    int field_4[2];
    int base;                       // 0x0c
    int field_10[2];
    Tuple *def;                     // 0x18
    tagHSH *hash;                   // 0x1c
    unsigned number;                // 0x20
    int field_24;
    int offset;                     // 0x28
    char field_2c[0xe];
    unsigned short flags;           // 0x3a
    char field_3c[0x20];
    tagGOPTLIST *uses;              // 0x5c
    tagGOPTLIST *folded;            // 0x60
};
struct tagBV {
    void *head;
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4[6];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};
struct tagLOOP {
    tagLOOP *next;
    tagLOOP *inner;                 // 0x04
    int field_8;
    tagBLOCK *preheader;            // 0x0c
    tagBLOCK *body;                 // 0x10
    tagBLOCK *head;                 // 0x14
    tagBLOCK *tail;                 // 0x18
    int field_1c[3];
    Tuple *count;                   // 0x28
    int field_2c;
    int hasCount;                   // 0x30
};

struct tagFUNC;
Tuple *LoptGenExpression(TupleType type, Tuple *t, Tuple *where, unsigned char flag);
void LoptOptimizeLandingPadRange(Tuple *first, Tuple *last, tagLOOP *loop, tagFUNC *func);
void LoptAddCandidate(Tuple *t);
tagGOPTLIST *GoptListPush(tagGOPTLIST *list, void *item);
// @ 0x101a6480 forced conv ?Free@Tuple@@SIXPAV1@@Z dead=0
Tuple *LoptRegenIV(Tuple *iv, TupleType type, Tuple *step, unsigned long opcode, tagSYM *old, int reuse, tagLOOP *loop,
    tagFUNC *func)
{
    Tuple *candidate = 0;
    tagSYM *sym = iv->sym;
    Tuple *begin = Tuple::MakeBlock();
    Tuple::InsertBefore(tlsContext.initializerPlace, begin);
    Tuple *value = LoptGenExpression(type, iv, tlsContext.initializerPlace, 0);
    Tuple::MakeUnary(0x510, type, iv, value, Tuple::InsertBefore, tlsContext.initializerPlace);
    Tuple *end = Tuple::MakeBlock();
    Tuple::InsertBefore(tlsContext.initializerPlace, end);
    LoptOptimizeLandingPadRange(begin, end, loop, func);
    if (reuse) {
        Tuple *last = end->prev;
        if (last->opcode == 0x510) {
            candidate = last;
            LoptAddCandidate(last);
            iv = last->dst;
        }
    }
    Tuple::Unlink(begin);
    Tuple::Free(begin);
    Tuple::Unlink(end);
    Tuple::Free(end);
    for (tagGOPTLIST *use = old->uses; use; use = use->next) {
        Tuple *update = Tuple::MakeTmpBinary(opcode, type, iv, step, Tuple::InsertAfter, use->item);
        update->mark = 4;
        sym->folded = GoptListPush(sym->folded, update);
        Tuple *copy = Tuple::MakeUnary(0x510, type, iv, update->dst, Tuple::InsertAfter, update);
        copy->mark = 4;
        sym->uses = GoptListPush(sym->uses, copy);
    }
    return candidate;
}
