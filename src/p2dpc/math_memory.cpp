// build: ltcg
#include "tuple.h"
#include "pool.h"
#include <vector>

struct tagSYM { TupleType type; };
struct ptrInfo {
    char pad[0x20];
    tagSYM *sym;
};
struct Output {
    char pad[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *lines;
};
extern TupleType g_103fa598;
struct OpcodeInfo {
    unsigned __int64 flags;
    char pad[0x10];
};
extern OpcodeInfo Intrin_attrs[];

// As in math_size.cpp, LTCG sees the predicates and keeps the opcode in edx.
__declspec(noinline) int sub_102349c0(unsigned short op)
{
    if (op == 0x97b)
        return 1;
    int result = 0;
    if ((Intrin_attrs[op].flags & 15) == 11)
        result = 1;
    return result;
}

__declspec(noinline) int sub_10234970(unsigned short op)
{
    return op == 0xa18 || op == 0xa00 || op == 0xa08;
}

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template<class T> void Append(T);
        void NewLine();
    };
protected:
    virtual int GenMathMemOpEpilog(Tuple *);
    virtual void GenMathMemOpWrite(int, unsigned, const ptrInfo &, Tuple *);
    char field_4[8];
    Tuple *current;
    unsigned field_10;
    Output *output;
    TextBuffer text;
    char field_19[0xd8 - 0x19];
    unsigned limit;
    void GenDoubleUse(Tuple *, int);
    void GenVarUse(Tuple *, int, int, int);
    int GenAssignmentOperator(Tuple *);
    void GenDefaultPrimType();
    void GenMemResourceStoreStart(Tuple *, unsigned, int);
    void GenMemResourceStoreComplete();
    void GenReinterpreter(TupleType);
    static int UseDwordType(TupleType);
};
class HLSLEmitter : public DPCCodeEmitter {
    virtual int GenMathMemOpEpilog(Tuple *);
    virtual void GenMathMemOpWrite(int, unsigned, const ptrInfo &, Tuple *);
};

// @ 0x10230de0 forced frame align on
int HLSLEmitter::GenMathMemOpEpilog(Tuple *t)
{
    unsigned short op = t->intrinNum;
    int done = 0;
    int wide = sub_102349c0(op);
    int scalar = op == 0x98e || op == 0x9d8 || op == 0xa1f;
    Tuple *dst = t->dst;
    if (dst)
        dst = (signed char)((1u << dst->kind) & 6) ? dst : 0;
    if (dst) {
        if (wide) {
            text.Append("asuint(");
            text.Append("tmpRet, ");
            GenDoubleUse(dst, 1);
            text.Append(", ");
            GenDoubleUse(dst, 0);
            text.Append(");");
            output->lines->push_back(current);
            text.NewLine();
            done = 1;
        } else if (scalar) {
            GenVarUse(dst, 0, 0, 0);
            int close = GenAssignmentOperator(dst);
            text.Append("tmpRet");
            if (close)
                text.Append(")");
            text.Append(";");
            output->lines->push_back(current);
            text.NewLine();
            done = 1;
        }
    }
    text.Append("}");
    return done;
}
