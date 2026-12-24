// build: ltcg
// Comparisons: the difference of two pointers, of two doubles, and everything that HLSL compares itself.
#include <vector>
#include <intrin.h>
#include "pool.h"
class TupleType {
public:
    unsigned bits;                       // 0x5008: a double
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM;
class Tuple {
public:
    void *field_0;
    Tuple *next;                         // 0x4
    unsigned long opcode;                // 0x8
    unsigned char kind;                  // 0xc
    char field_d[2];
    unsigned char condition;             // 0xf
    TupleType type;                      // 0x10
    char field_14[0x10];
    tagSYM *sym;                         // 0x24
    int field_28, hasClasses;            // 0x2c
    Tuple *src, *dst;                    // 0x30
    char field_38[4];
    union {
        int field_3c;                    // 0x3c
        unsigned char operandCondition;
    };

    __forceinline bool IsSymbol() const { return ((1 << kind) & 6) != 0; }
    __forceinline bool IsDouble() const { return type.bits == 0x5008; }
    static Tuple *FindUse(Tuple *, Tuple **);
};
extern TupleType g_103fa598;             // the type of an unsigned
typedef std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > TupleVector;
template<> void TupleVector::push_back(Tuple *const &);
struct EmissionInfo {
    char field_0[0x7c];
    TupleVector *lines;                  // 0x7c
};
class DPCCodeEmitter {
protected:
    class TextBuffer {
        char field_0[0xc0];
    public:
        template<class T> void Append(T);
        void AppendStringLiteral(const char *);
        void NewLine();
        void Format(const char *, ...);
    };
    char field_0[0xc];
    Tuple *current;                      // 0xc
    int field_10;
    EmissionInfo *info;                  // 0x14
    TextBuffer text;                     // 0x18
    char field_d8[0x10];
    int usesClasses;                     // 0xe8
    static int IsTuplePtr(Tuple *);
    void GenDefaultPrimType();
    void GenReinterpreter(TupleType);
    void GenVarDecl(Tuple *, int);
    void GenVarUse(Tuple *, int, int, int);
    void GenDoubleOpOperandsInit(Tuple *);
    void GenCond(unsigned char, int);
    void GenOpCmp(Tuple *, int, int, int);
    __forceinline void EndLine() {
        info->lines->push_back(current);
        text.NewLine();
    }
};

__declspec(noinline) int DPCCodeEmitter::IsTuplePtr(Tuple *t)
{
    struct OpInfo { char field_0[0x50]; int isPointer; };
    int result = 1;
    if (((1 << t->kind) & 6) == 0 || (((OpInfo *)t->sym)->isPointer & 1) == 0) {
        if (t->kind != 3)
            result = 0;
    }
    return result;
}

static __forceinline bool HasCondition(const Tuple *t)
{
    return t->kind == 0x11 &&
        (t->field_3c || t->opcode == 0x54d ||
         (t->opcode > 0x5bb && t->opcode < 0x71d && t->opcode != 0x627 && t->opcode != 0x63f &&
          t->opcode != 0x6ae && t->opcode != 0x6af));
}

// A comparison whose only use is the select behind it is written into that one: there `inSelect` is set.
// @ 0x10231e10 open 90% schedule: with frame align pad forced one thing differs: c2 loads the zero that later compares and pushes share (xor edx, edx) in front of the test for a conditional branch here and behind it in the original, which compares field_3c with an immediate; no spelling of that test, the condition or the mode, barriers, priorities or fit changes that
void DPCCodeEmitter::GenOpCmp(Tuple *t, int declare, int isUnsigned, int inSelect)
{
    int inlined = 0;
    Tuple *left = t->src;
    Tuple *dst = t->dst;
    Tuple *select = t->next;
    Tuple *right = left->next;
    if (!left->IsDouble() && select->opcode == 0x546) {
        Tuple *operand = select->src;
        tagSYM *symbol = dst->sym;
        _ReadWriteBarrier();             // the original reads this symbol before the next operand
        if (symbol == operand->next->sym)
            inlined = 1;
    }
    int pointers = 0;
    if (IsTuplePtr(left) || IsTuplePtr(right))
        pointers = 1;
    if (inlined && !pointers) {
        inlined = 1;
        if (!inSelect)
            return;
    } else
        inlined = 0;
    if (declare && !inlined) {
        GenVarDecl(dst, 0);
        EndLine();
    }
    unsigned char condition;
    {
        Tuple *operand;
        Tuple *use = Tuple::FindUse(t, &operand);
        condition = HasCondition(use) ? use->condition & 0x1f : use->operandCondition;
    }
    int mode = usesClasses && t->hasClasses ? 1 : 0;
    if (pointers == 1 && (condition == 2 || condition == 1)) {
        text.Append((char *)"{");
        GenDefaultPrimType();
        text.Append((char *)"_diff1");
        text.Append((char *)"=");
        if (IsTuplePtr(left))
            GenVarUse(left, 1, 1, 0);
        else
            text.Append((char *)"0");
        text.Append((char *)"-");
        if (IsTuplePtr(right))
            GenVarUse(right, 1, 1, 0);
        else
            text.Append((char *)"0");
        text.Append((char *)";");
        GenDefaultPrimType();
        text.Append((char *)"_diff2");
        text.Append((char *)"=");
        GenReinterpreter(g_103fa598);
        text.Append((char *)"(");
        GenVarUse(left, 1, 0, mode);
        text.Append((char *)"-");
        GenVarUse(right, 1, 0, mode);
        text.Append((char *)")");
        text.Append((char *)";");
        EndLine();
        GenDefaultPrimType();
        text.Append((char *)"_orDiff");
        text.Append((char *)"=");
        text.Append((char *)"_diff1 | _diff2;");
        EndLine();
        GenVarUse(dst, 0, 0, 0);
        text.Append((char *)"=");
        text.Append((char *)"_orDiff ");
        GenCond(condition, isUnsigned);
        text.Append((char *)"0;");
        EndLine();
        text.Append((char *)"}");
        EndLine();
    } else if (left->IsDouble()) {
        text.Append((char *)"{");
        EndLine();
        GenDoubleOpOperandsInit(t);
        GenVarUse(dst, 0, 0, 0);
        text.Append((char *)"=");
        text.Append((char *)"_tmp_dfp_0");
        GenCond(condition, isUnsigned);
        text.Append((char *)"_tmp_dfp_1");
        text.Append((char *)";}");
        EndLine();
    } else {
        if (!inlined) {
            GenVarUse(dst, 0, 0, 0);
            text.Append((char *)"=");
        }
        GenVarUse(left, 1, 0, mode);
        GenCond(condition, isUnsigned);
        GenVarUse(right, 1, 0, mode);
        if (!inlined)
            text.Append((char *)";");
    }
}
