// The shuffle that puts a loaded or stored MMX/SSE vector into the order that its intrinsic asks for.
class Tuple;
class TupleType {
public:
    union {
        unsigned bits;
        unsigned short size : 12;
        struct { unsigned : 12; unsigned base : 5; };
    };
    TupleType(const TupleType &other) : bits(other.bits) {}
};
typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;                                   // 0x04
    unsigned long opcode;
    char field_c[4];
    TupleType type;                                // 0x10
    char field_14[0x1c];
    Tuple *src;                                    // 0x30
    Tuple *dst;                                    // 0x34

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
    static Tuple *ReplaceSrc(Tuple *, Tuple *old, Tuple *leaf);
};

struct tagMOD {
    char field_0[0x363];
    unsigned char hasMovddup;                      // 0x363: SSE3, or a newer instruction set
};
// The thread's state from its byte 8 on.
struct ThreadState {
    char field_0[0x848];
    tagMOD *module;
};
extern __declspec(thread) ThreadState tls_8;
extern TupleType g_103fa5b4, g_103fa5c4, g_103fa600, g_103fa604;

Tuple *LoMakeTmpVarReg(TupleType);
unsigned long LoMoveOpcode(TupleType);
unsigned long MapOpcode(unsigned long);

static __forceinline unsigned char HasMovddup()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    unsigned char has = state->module->hasMovddup;
    __assume(state->module != 0);
    return has;
}

// shufpd for doubles in an XMM register, shufps for the rest.
static __forceinline unsigned long ShuffleOpcode(const TupleType &type)
{
    return type.base == 0xd && type.size <= 0x10 ? 0x28c : 0x28d;
}

// @ 0x10150f00 forced 0,1,2,3,4,29,15,16,17,18,19,5,8,9,22/6,7,10,11,12,13,14,20,21,23,24,25,26,27,28; frame align on
void CgiMMIntrinShuffle(int intrin, Tuple *instr, int isStore)
{
    int order;
    if (!isStore) {
        switch (intrin) {
        case 0x207:
            order = 0;
            break;
        case 0x209:
            order = 0x1b;
            break;
        case 0x2b5:
            order = 1;
            break;
        case 0x2b2:
            if (HasMovddup()) {
                Tuple *src = instr->src->next;
                TupleType type = src->type;
                Tuple *tmp = LoMakeTmpVarReg(type);
                Tuple::MakeUnary(0x13f, type, tmp, Tuple::ChangeLeafType(src, g_103fa5b4), Tuple::InsertBefore, instr);
                Tuple::ReplaceSrc(instr, src, tmp);
                return;
            }
            order = 0;
            break;
        default:
            return;
        }
        unsigned long opcode = ShuffleOpcode(instr->type);
        Tuple *src = instr->src->next;
        TupleType type = src->type;
        Tuple *tmp = LoMakeTmpVarReg(type);
        Tuple::MakeUnary(LoMoveOpcode(type), type, tmp, src, Tuple::InsertBefore, instr);
        Tuple *shuffle = Tuple::MakeBinary(opcode, type, tmp, tmp, tmp, Tuple::InsertBefore, instr);
        Tuple::AppendSrc(shuffle, Tuple::MakeIntConst(g_103fa5c4, order));
        Tuple::ReplaceSrc(instr, src, tmp);
    } else {
        switch (intrin) {
        case 0x202:
            Tuple::ChangeLeafType(instr->src, g_103fa600);
            order = 0;
            break;
        case 0x204:
            order = 0x1b;
            break;
        case 0x2a6:
            order = 1;
            break;
        case 0x2a5:
            Tuple::ChangeLeafType(instr->src, g_103fa604);
            if (HasMovddup()) {
                instr->opcode = MapOpcode(0x13f);
                return;
            }
            order = 0;
            break;
        default:
            return;
        }
        const TupleType &ref = instr->type;
        TupleType type = ref;
        unsigned long opcode = ShuffleOpcode(ref);
        Tuple *dst = instr->dst;
        Tuple *shuffle = Tuple::MakeBinary(opcode, type, dst, dst, dst, Tuple::InsertAfter, instr);
        Tuple::AppendSrc(shuffle, Tuple::MakeIntConst(g_103fa5c4, order));
    }
}
