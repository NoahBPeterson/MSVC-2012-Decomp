// Drops the arguments of every call that the called function is known not to read.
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
    union { int line; unsigned short lineOffset; };
    union { tagSYM *sym; unsigned char size; };
    union {
        struct {
            union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
            union { int field_2c; tagSYM *indirect; };
        };
        unsigned __int64 value;
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static tagSYMBOL *GetCallFeSym(Tuple *);
    static void Remove(Tuple *, int);
};
struct tagSYMLINK {
    int field_0;
    int field_4;
    int field_8;
    void *field_c;
    int field_10;
};
struct tagSYM {
    int field_0;
    int field_4;
    unsigned char kind;
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    union { tagSYMLINK *owner; tagSYM *first; };
    tagSYM *next;
    int field_14;
    Tuple *def;
    int field_1c;
    int number;
    int field_24;
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    Tuple *last;
};
// Whether the leaf's kind is one of the kinds in the mask.
static __forceinline int In(unsigned kind, int kinds)
{
    int found = 1 << kind & kinds;
    if (found)
        found = 1;
    return found;
}
struct tagSYMBOL;
struct tagCALLGRAPHNODE;
class BottomUpInformation {
public:
    unsigned get_deadParamMap();
    static bool IsReadDeterministic(tagSYMBOL *);
};
struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *sym;
    char field_8[0x48];
    BottomUpInformation summary;
    char field_51[0x2b];
    unsigned flags;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char storage;
    char field_35[6];
    unsigned bits;
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct tagFUNC {
    int field_0;
    int field_4;
    tagBLOCK **blocks;
};
struct TLSSTATE { char field_0[0xdcf8]; int field_dcf8; };
extern __declspec(thread) TLSSTATE tls_8;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
void MscRemoveDeadArgument(tagFUNC *, Tuple *, Tuple *);
#include "accessors.h"
CHECKED_READ(node)
CHECKED_READ(def)
// Whether nothing about the parameters is special.
static __forceinline bool TakesPlainArguments(tagSYMBOL *sym)
{
    unsigned bit = sym->bits >> 15 & 1;
    __assume(bit <= 1);
    return bit != 0;
}
static __forceinline bool IsArgumentStore(Tuple *t) { return t->opcode == 0x50d || t->opcode == 0x524; }
static __forceinline Tuple *DefOf(tagSYM *sym)
{
    return Read_def(sym);
}
// What the whole program analysis knows of the function, when it may be read.
static __forceinline unsigned KnownFlags(tagCALLGRAPHNODE *node)
{
    if (CGnodes.value) {
        TLSSTATE *state = &tls_8;
        __assume(state != 0);
        if (!state->field_dcf8 && BottomUpInformation::IsReadDeterministic(node->sym))
            return node->flags;
    }
    return 0;
}
// @ 0x100e15b0 forced 0,23,1,22,2,3,4,5,9,10,11,12,13,14,15,17,19,20,21,24,6,7,8,18,16~; conv ?MscRemoveDeadArgument@@YIXPAUtagFUNC@@PAVTuple@@1@Z dead=1; frame align pad
void MscRemoveDeadArguments(tagFUNC *func)
{
    for (Tuple *t = func->blocks[0]->first; t; t = t->next) {
        if (t->kind == 0xe) {
            tagSYMBOL *sym = Tuple::GetCallFeSym(t);
            if (sym && sym->storage == 4 && TakesPlainArguments(sym) && (KnownFlags(sym->node) & 1)) {
                int number = 1;
                for (Tuple *arg = t->src->next; arg; arg = arg->next) {
                    if (In(arg->kind, 6) && arg->sym->def &&
                        IsArgumentStore(DefOf(arg->sym))) {
                        if (!(Read_node(sym)->summary.get_deadParamMap() & 1 << number))
                            MscRemoveDeadArgument(func, t, arg);
                        number++;
                        if (number == 32)
                            break;
                    }
                }
            }
        }
    }
}
