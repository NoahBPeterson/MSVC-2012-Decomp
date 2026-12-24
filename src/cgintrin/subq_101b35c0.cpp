// @ 0x101b35c0 forced 0,2,4,5,6,7,8,9,10,11,12,23,18,24,27,1,19/3,13,14,15,16,17,20,21,22,25,26; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
// CgiUpdateScalarTuple: gives a scalar intrinsic its 16-byte type and retypes the operands it reads.
enum TyBaseType {};
enum TyFEAlign { TyAlignDefault = 0 };
class Tuple;
class TupleType {
    void Init(TyBaseType, unsigned short size, TyFEAlign);
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    TupleType(TyBaseType base, int size) { Init(base, size, TyAlignDefault); }
    TupleType(const TupleType &other) : bits(other.bits) {}
    TyBaseType BaseType() const { return (TyBaseType)((bits >> 12) & 0x1f); }
};
class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned kind;                                  // 0x0c
    TupleType type;                                 // 0x10
    char field_14[0x1c];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    static Tuple *PrependSrc(Tuple *, Tuple *);
};

struct tagMOD {
    char field_0[0x364];
    bool field_364;
};
struct ThreadState { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) ThreadState tls_8;

extern TupleType g_103fa5b4;
extern TupleType g_103fa5b8;
int MscUpdateOpcodeForIntrinsic(Tuple *);
Tuple *SzoRetypeLeaf(Tuple *, TupleType, int);

static __forceinline bool ModuleFlag364()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    bool flag = state->module->field_364;
    __assume(state != 0);
    return flag;
}

void CgiUpdateScalarTuple(Tuple *t, int isMove)
{
    TupleType old = t->type;
    TupleType wide(old.BaseType(), 16);
    int how = 0;
    TupleType type = old;
    if (ModuleFlag364())
        type = wide;
    t->type = type;
    if (isMove) {
        SzoRetypeLeaf(t->dst, type, 0);
        SzoRetypeLeaf(t->src, type, 0);
        SzoRetypeLeaf(t->src->next, old, 0);
        return;
    }
    switch (t->opcode) {
    case 0x32d:
    case 0x32f:
    case 0x145:
    case 0x146:
        how = 8;
        break;
    case 0x66:
    case 0x67:
    case 0x415:
    case 0x416:
        old = t->src->type;
        break;
    case 0x65:
    case 0x68:
    case 0x414:
    case 0x417:
        old = old.bits == g_103fa5b8.bits ? g_103fa5b4 : g_103fa5b8;
        break;
    }
    SzoRetypeLeaf(t->dst, type, how);
    SzoRetypeLeaf(t->src, old, 0);
    if (MscUpdateOpcodeForIntrinsic(t)) {
        Tuple::PrependSrc(t, t->dst);
        SzoRetypeLeaf(t->src, type, 0);
    }
}
