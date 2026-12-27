// build: ltcg
// Writes the operation of a math call on shared memory into the generated shader.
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

// @ 0x10231240 forced frame align on
void HLSLEmitter::GenMathMemOpWrite(int useOffset, unsigned id, const ptrInfo &p, Tuple *t)
{
    unsigned short op = t->intrinNum;
    int wide = sub_102349c0(op);
    Tuple *offset;
    if (op != 0x9d1 && op != 0xa18)
        offset = t->src->next;
    else
        offset = t->src->next->next;
    TupleType type = id <= limit ? g_103fa598 : p.sym->type;
    if (wide && !sub_10234970(op)) {
        GenDefaultPrimType();
        text.Append((char *)"u1, u2;");
        GenReinterpreter(g_103fa598);
        text.Append((char *)"(tmpOut, u1, u2);");
        GenMemResourceStoreStart(offset, 0, 0);
        text.Append((char *)"u1");
        GenMemResourceStoreComplete();
        GenMemResourceStoreStart(offset, 1, 0);
        text.Append((char *)"u2");
    } else {
        Tuple *address = offset;
        if (!useOffset)
            address = 0;
        GenMemResourceStoreStart(address, 0, 0);
        if (UseDwordType(type))
            GenReinterpreter(type);
        else
            GenReinterpreter(g_103fa598);
        text.Append((char *)"(tmpOut)");
    }
    GenMemResourceStoreComplete();
}
