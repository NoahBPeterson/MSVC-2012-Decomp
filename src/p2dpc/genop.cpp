// build: ltcg /Ob1
// HLSL expression emission.
#include "accessors.h"
CHECKED_READ(sym)
struct tagBV;
unsigned char FbvTestBit(tagBV *, unsigned long);
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM {
    char field_0[12];
    tagSYM *base;
    char field_10[8];
    int field_18;
    char field_1c[12];
    long offset;
};
class Tuple {
public:
    int field_0;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    char field_d[3];
    TupleType type;
    char field_14[16];
    union { tagSYM *sym; unsigned char field_24; };
    int field_28, field_2c;
    Tuple *src, *dst;
    char field_38[0x10];
    unsigned short intrinNum;

    // Three spellings of one kind test: the original repeats the shift and keeps the `and` in two of the places.
    __forceinline unsigned hasSymbol() const { return (1u << kind) & 6; }
    __forceinline unsigned symbolMask() const
    {
        unsigned mask = (1u << kind) & 6;
        if (!mask)
            return 0;
        return mask;
    }
    __forceinline int definedSymbolMask() const
    {
        unsigned char k = kind;
        __assume(this != 0);
        int mask = (1 << k) & 6;
        if (!mask)
            return 0;
        return mask;
    }
    __forceinline bool hasDef() const { return definedSymbolMask() && sym->field_18; }
    __forceinline unsigned short intrinsic() const
    {
        unsigned short id = intrinNum;
        __assume(this != 0);
        return id;
    }
    __forceinline bool isIntrinsic(unsigned short id) const { return intrinsic() == id; }
    static Tuple *FindUse(Tuple *, Tuple **);
    static unsigned char IsOpcodeBinary(unsigned long);
    static unsigned char IsOpcodeUnary(unsigned long);
};
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
    template<class T, class Alloc> class vector {
    public:
        void push_back(const T &);
    };
}
struct EmissionInfo {
    char pad[0x24];
    tagSYM *field_24;                     // 0x24
    char pad_28[0xc];
    tagBV *written;
    char pad_38[0x44];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *lines; // 0x7c
};
extern "C" EmissionInfo *sub_102342d0();
extern TupleType g_103fa598;
extern char g_1003da08[];
extern char g_1003dd54[];
extern char g_1003dd5c[];
extern char g_10019430[];
extern char g_1003dd68[];
extern char g_1003afdc[];
extern char g_1003dd74[];
extern char g_10028578[];
extern char g_1003dac8[];
extern char g_1002d548[];
extern char g_1002bb2c[];
extern char g_1002853c[];
extern char g_1003dd38[];
extern char g_1003dd80[];
extern char g_1003dd90[];
extern char g_1003dd44[];
extern char g_1003dd9c[];

class DPCCodeEmitter {
protected:
    class TextBuffer {
        char pad[0xc4];
    public:
        template<class T> void Append(T);
        void NewLine();
        void __cdecl Format(const char *, ...);
    };
    char pad[0xc];
    Tuple *current;
    int field_10;                         // 0x10
    EmissionInfo *info;
    TextBuffer buf;                       // 0x18
    char field_dc[12];
    int field_e8;
    static int UseArray(tagSYM *);
    static int UseDwordType(Tuple *);
    void GenPrimType(TupleType);
    void GenReinterpreter(TupleType);
    void GenVarDecl(Tuple *, int);
    void GenVarUse(Tuple *, int, int, int);
    void GenDoubleUse(Tuple *, int);
    void GenDoubleOpOperandsInit(Tuple *);
    void GenDoubleAssign(Tuple *, Tuple *);
    void GenMultibyteAssign(Tuple *, Tuple *, int);
    void GenOperator(unsigned long);
    int GenAssignmentOperator(Tuple *);
    void LowerIntrinsics(int, Tuple *);
    void GenOpCmp(Tuple *, int, int, int);
    void GenOp(Tuple *, int);
    __forceinline void EndLine() {
        info->lines->push_back(current);
        buf.NewLine();
    }
};

// The bodies of these two (src/tuple/opcode.cpp) are here for their registers: GenOp keeps the opcode in ecx and edx
// over the call of the first.
__declspec(noinline) unsigned char Tuple::IsOpcodeBinary(unsigned long opcode)
{
    switch (opcode) {
    case 0x52c: case 0x52d: case 0x52e:
    case 0x530: case 0x531: case 0x532: case 0x533: case 0x534:
    case 0x535: case 0x536: case 0x537: case 0x538:
    case 0x53d:
    case 0x53f: case 0x540: case 0x541: case 0x542: case 0x543: case 0x544:
        return true;
    default:
        return false;
    }
}

__declspec(noinline) unsigned char Tuple::IsOpcodeUnary(unsigned long opcode)
{
    switch (opcode) {
    case 0x50d: case 0x50f: case 0x510:
    case 0x512: case 0x513: case 0x514: case 0x515:
    case 0x516: case 0x517: case 0x518: case 0x519:
    case 0x51c: case 0x51d:
    case 0x524: case 0x525:
    case 0x528: case 0x547: case 0x550: case 0x58e:
        return true;
    default:
        return false;
    }
}

// @ 0x10231730 forced copyprop L107#8 off
void DPCCodeEmitter::GenOp(Tuple *t, int declare)
{
    unsigned long op = t->opcode;
    if (op == 0x52b)
        return;
    Tuple *dst = t->dst;
    if (op == 0x514) {
        Tuple *src = t->src;
        tagSYM *base = dst->sym->base;
        if (dst->type.bits == 0x5008) {
            if (declare)
                GenVarDecl(dst, 0);
            buf.Append(g_1003da08);
            buf.Append(g_1003dd54);
            buf.Append(g_1003dd5c);
            buf.Append(g_10019430);
            buf.Append(g_1003dd68);
            GenVarUse(src, 1, 0, 0);
            buf.Append(g_1003afdc);
            EndLine();
            GenReinterpreter(g_103fa598);
            buf.Append(g_1003dd74);
            GenDoubleUse(dst, 1);
            buf.Append(g_10028578);
            GenDoubleUse(dst, 0);
            buf.Append(g_1003dac8);
            EndLine();
            buf.Append(g_1002d548);
            EndLine();
            return;
        } else if (src->type.bits == 0x5008) {
            if (declare)
                GenVarDecl(dst, 0);
            buf.Append(g_1003da08);
            GenDoubleOpOperandsInit(t);
            GenVarUse(dst, 0, 0, 0);
            buf.Append(g_10019430);
            if (UseArray(base)) {
                GenReinterpreter(g_103fa598);
                buf.Append(g_1002bb2c);
            }
            buf.Append(g_1002bb2c);
            GenPrimType(dst->type);
            buf.Append(g_1002853c);
            buf.Append(g_1003dd38);
            if (UseArray(base))
                buf.Append(g_1002853c);
            buf.Append(g_1003afdc);
            EndLine();
            buf.Append(g_1002d548);
            EndLine();
            return;
        } else {
            if (declare)
                GenVarDecl(dst, 0);
            GenVarUse(dst, 0, 0, 0);
            buf.Append(g_10019430);
            if (UseArray(base)) {
                GenReinterpreter(g_103fa598);
                buf.Append(g_1002bb2c);
            }
            buf.Append(g_1002bb2c);
            GenPrimType(dst->type);
            buf.Append(g_1002853c);
            GenVarUse(src, 1, 0, 0);
            if (UseArray(base))
                buf.Append(g_1002853c);
            buf.Append(g_1003afdc);
            EndLine();
        }
        return;
    }
    if (op == 0x553) {
        LowerIntrinsics(declare, t);
        return;
    }
    if (op == 0x53d) {
        GenOpCmp(t, declare, 0, 0);
        return;
    }
    if (op == 0x50d && dst->symbolMask() && dst->hasDef()) {
        Tuple *use = Tuple::FindUse(t, 0);
        if (use->isIntrinsic(0x951) || use->isIntrinsic(0x950)) {
            t->field_24 = 1;
            return;
        }
    }
    if (UseDwordType(dst)) {
        Tuple *src = t->src;
        if (op == 0x536) {
            Tuple *rhs = src->next;
            unsigned long ops[] = { 0x534, 0x535 };
            for (unsigned i = 0; i < 2; dst = dst->next, ++i) {
                if (declare)
                    GenVarDecl(dst, 0);
                GenVarUse(dst, 0, 0, 0);
                int close = GenAssignmentOperator(dst);
                GenVarUse(src, 1, 0, 0);
                GenOperator(ops[i]);
                GenVarUse(rhs, 1, 0, 0);
                if (close)
                    buf.Append(g_1002853c);
                buf.Append(g_1003afdc);
            }
        } else {
            if (op == 0x510 && dst->hasSymbol() && Read_sym(dst)->base == sub_102342d0()->field_24) {
                int elementSize = 4;        // a variable: the original divides with idiv, not with a shift
                long index = Read_sym(dst)->offset / elementSize;
                if (FbvTestBit(sub_102342d0()->written, index))
                    return;
            }
            if (declare)
                GenVarDecl(dst, 0);
            int mode = field_e8 && t->field_2c ? 1 : 0;
            GenVarUse(dst, 0, 0, 0);
            int close = GenAssignmentOperator(dst);
            if (Tuple::IsOpcodeBinary(op)) {
                GenVarUse(src, 1, 0, mode);
                GenOperator(op);
                GenVarUse(t->src->next, 1, 0, mode);
            } else if (Tuple::IsOpcodeUnary(op)) {
                GenOperator(op);
                GenVarUse(src, 1, 0, mode);
            }
            if (close)
                buf.Append(g_1002853c);
            buf.Append(g_1003afdc);
        }
    } else if (dst->type.bits == 0x5008) {
        if (declare)
            GenVarDecl(dst, 0);
        if (t->opcode == 0x510) {
            GenDoubleAssign(dst, t->src);
        } else {
            buf.Append(g_1003da08);
            EndLine();
            GenDoubleOpOperandsInit(t);
            EndLine();
            buf.Append(g_1003dd80);
            buf.Append(g_10019430);
            if (Tuple::IsOpcodeBinary(op)) {
                buf.Append(g_1003dd90);
                GenOperator(op);
                buf.Append(g_1003dd44);
            } else if (Tuple::IsOpcodeUnary(op)) {
                GenOperator(op);
                buf.Append(g_1003dd90);
            }
            buf.Append(g_1003afdc);
            EndLine();
            GenReinterpreter(g_103fa598);
            buf.Append(g_1002bb2c);
            buf.Append(g_1003dd9c);
            GenDoubleUse(dst, 1);
            buf.Append(g_10028578);
            GenDoubleUse(dst, 0);
            buf.Append(g_1003dac8);
            EndLine();
            buf.Append(g_1002d548);
        }
    } else {
        if (declare)
            GenVarDecl(dst, 0);
        GenMultibyteAssign(dst, t->src, 0);
    }
    EndLine();
}
