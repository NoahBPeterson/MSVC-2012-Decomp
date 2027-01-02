// build: ltcg /Ob1
// HLSL expression emission.
#include "accessors.h"
#include "symbol.h"
CHECKED_READ(sym)
struct tagBV;
unsigned char FbvTestBit(tagBV *, unsigned long);
// Three spellings of one kind test: the original repeats the shift and keeps the `and` in two of the places.
static __forceinline unsigned hasSymbol(const Tuple *t) { return (1u << t->kind) & 6; }
static __forceinline unsigned symbolMask(const Tuple *t)
{
    unsigned mask = (1u << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int definedSymbolMask(const Tuple *t)
{
    unsigned char k = t->kind;
    __assume(t != 0);
    int mask = (1 << k) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline bool hasDef(const Tuple *t) { return definedSymbolMask(t) && t->sym->field_18; }
static __forceinline unsigned short intrinsic(const Tuple *t)
{
    unsigned short id = t->intrinNum;
    __assume(t != 0);
    return id;
}
static __forceinline bool isIntrinsic(const Tuple *t, unsigned short id) { return intrinsic(t) == id; }
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
    template<class T, class Alloc> class vector {
    public:
        void push_back(const T &);
    };
}
struct callStubInfo {
    char pad[0x24];
    tagSYM *field_24;                     // 0x24
    char pad_28[0xc];
    tagBV *written;
    char pad_38[0x44];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *lines; // 0x7c
};
callStubInfo *sub_102342d0();
extern TupleType g_103fa598;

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
    callStubInfo *info;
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
            buf.Append("{");
            buf.Append("double ");
            buf.Append("_tmp_dfp");
            buf.Append("=");
            buf.Append("(double)");
            GenVarUse(src, 1, 0, 0);
            buf.Append(";");
            EndLine();
            GenReinterpreter(g_103fa598);
            buf.Append("(_tmp_dfp, ");
            GenDoubleUse(dst, 1);
            buf.Append(", ");
            GenDoubleUse(dst, 0);
            buf.Append(");");
            EndLine();
            buf.Append("}");
            EndLine();
            return;
        } else if (src->type.bits == 0x5008) {
            if (declare)
                GenVarDecl(dst, 0);
            buf.Append("{");
            GenDoubleOpOperandsInit(t);
            GenVarUse(dst, 0, 0, 0);
            buf.Append("=");
            if (UseArray(base)) {
                GenReinterpreter(g_103fa598);
                buf.Append("(");
            }
            buf.Append("(");
            GenPrimType(dst->type);
            buf.Append(")");
            buf.Append("_tmp_dfp_0");
            if (UseArray(base))
                buf.Append(")");
            buf.Append(";");
            EndLine();
            buf.Append("}");
            EndLine();
            return;
        } else {
            if (declare)
                GenVarDecl(dst, 0);
            GenVarUse(dst, 0, 0, 0);
            buf.Append("=");
            if (UseArray(base)) {
                GenReinterpreter(g_103fa598);
                buf.Append("(");
            }
            buf.Append("(");
            GenPrimType(dst->type);
            buf.Append(")");
            GenVarUse(src, 1, 0, 0);
            if (UseArray(base))
                buf.Append(")");
            buf.Append(";");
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
    if (op == 0x50d && symbolMask(dst) && hasDef(dst)) {
        Tuple *use = Tuple::FindUse(t, 0);
        if (isIntrinsic(use, 0x951) || isIntrinsic(use, 0x950)) {
            t->field_24_byte = 1;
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
                    buf.Append(")");
                buf.Append(";");
            }
        } else {
            if (op == 0x510 && hasSymbol(dst) && Read_sym(dst)->base == sub_102342d0()->field_24) {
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
                buf.Append(")");
            buf.Append(";");
        }
    } else if (dst->type.bits == 0x5008) {
        if (declare)
            GenVarDecl(dst, 0);
        if (t->opcode == 0x510) {
            GenDoubleAssign(dst, t->src);
        } else {
            buf.Append("{");
            EndLine();
            GenDoubleOpOperandsInit(t);
            EndLine();
            buf.Append("double _tmp_dfp");
            buf.Append("=");
            if (Tuple::IsOpcodeBinary(op)) {
                buf.Append("_tmp_dfp_0 ");
                GenOperator(op);
                buf.Append("_tmp_dfp_1");
            } else if (Tuple::IsOpcodeUnary(op)) {
                GenOperator(op);
                buf.Append("_tmp_dfp_0 ");
            }
            buf.Append(";");
            EndLine();
            GenReinterpreter(g_103fa598);
            buf.Append("(");
            buf.Append("_tmp_dfp, ");
            GenDoubleUse(dst, 1);
            buf.Append(", ");
            GenDoubleUse(dst, 0);
            buf.Append(");");
            EndLine();
            buf.Append("}");
        }
    } else {
        if (declare)
            GenVarDecl(dst, 0);
        GenMultibyteAssign(dst, t->src, 0);
    }
    EndLine();
}
