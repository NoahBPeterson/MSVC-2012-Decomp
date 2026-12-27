// Makes the tuple that reports a failed write check: a library call for the size, or a trap intrinsic.
#include "context.h"
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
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
    union { tagBLOCK *block; unsigned leafFlags; };
    unsigned short line;
    unsigned short field_22;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *Copy(Tuple *, enum tagMEMPOOL);
    static Tuple *MakeIntrinsic(unsigned long, TupleType, Tuple *, Tuple *, Tuple *, Tuple *, Tuple *, unsigned short, void (*)(Tuple *, Tuple *), Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeTmpUnary(unsigned long, TupleType, Tuple *, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char, void (*)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeIntConst(TupleType, __int64);
};
struct tagMOD;
enum tagMEMPOOL { POOL_0 };
struct tagMOD { char field_0[0x398]; unsigned flags; };
extern TupleType g_103e79a8;
extern TupleType g_103e79ac;
tagSYMBOL *libentry(const char *, int, unsigned long);
const char *WriteCheckFailFunctionName(unsigned __int64);
// @ 0x101c9830 forced conv ?MakeIntrinsic@Tuple@@SIPAV1@KVTupleType@@PAV1@1111GP6IX11@Z1@Z dead=0
Tuple *WriteCheckFailInstruction(Tuple *t, unsigned size, Tuple *where)
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    Tuple *result;
    if ((state->module->flags & 0x78000000) == 0x18000000) {
        const char *name = WriteCheckFailFunctionName(size);
        tagSYMBOL *lib = libentry(name, 0, 0);
        Tuple *code = Tuple::MakeCodeAddr(0x505, lib);
        Tuple *call = Tuple::MakeCall(0x545, g_103e79a8, 0, code, 4, Tuple::InsertBefore, where);
        result = Tuple::MakeTmpUnary(0x50d, t->type, Tuple::Copy(t, POOL_0), Tuple::InsertBefore, call);
        Tuple::AppendSrc(call, result->dst);
        if (size != 1 && size != 2 && size != 4) {
            result = Tuple::MakeTmpUnary(0x50d, g_103e79ac, Tuple::MakeIntConst(g_103e79ac, size), Tuple::InsertBefore, result);
            Tuple::AppendSrc(call, result->dst);
        }
    } else
        result = Tuple::MakeIntrinsic(0, g_103e79a8, 0, 0, 0, 0, 0, 0x21f, Tuple::InsertBefore, where);
    return result;
}
