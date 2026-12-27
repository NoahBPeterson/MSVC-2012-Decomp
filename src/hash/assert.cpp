// build: /Zc:wchar_t-
// Hash table and assertion handling.
#include "accessors.h"

CHECKED_READ(intrinNum) // read a second time behind the call

// The instruction list as this file needs it: with counts for the branches the compiler inlines the copy
// constructor of a type only when it is __forceinline.
class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM;
class Tuple {
public:
    char pad_0[4];
    Tuple *next;                 // 0x4
    unsigned opcode;             // 0x8
    unsigned char kind;          // 0xc
    char pad_d[3];
    TupleType type;              // 0x10
    char pad_14[8];
    unsigned operandFlags;       // 0x1c
    char pad_20[4];
    tagSYM *sym;                 // 0x24
    char pad_28[8];
    Tuple *src;                  // 0x30
    char pad_34[0x14];
    unsigned short intrinNum;    // 0x48

    static Tuple *MakeIntConst(TupleType type, __int64 value);
};
struct tagSYM {
    char pad_0[0x18];
    Tuple *def;                  // 0x18
};

struct HashState {
    char pad_0[0xe2ac];
    Tuple *args[0x200];          // the operands of the expression looked up next, a null behind the last
};
extern __declspec(thread) HashState tls_8;

// The state is asked for anew at each use, as an accessor would.
static __forceinline HashState *State()
{
    HashState *state = &tls_8;
    __assume(state != 0);
    return state;
}

tagSYM *__fastcall HshEnterLocal(unsigned long key, TupleType type);
extern const TupleType g_103e79d0;
__declspec(noreturn) void assert(const unsigned short *, int);

// Enter an intrinsic call in the value table: its number and its arguments are the operands. An argument that was
// copied (0x50d, 0x524) stands for the source of the copy; one step more is looked through for other instructions.
// @ 0x1019e8e0 forced 0,1,2,5,12,6,7,8,9,10,11,3,4,13,14,15,16/19,17,18,20; speed off; reg t404 edi; counts entry=10000000 fill L4#1=10000000/0 L12#1=9896266/103734 @31=8267635 @32=1732365 L35#1=10000000/0 L19#1=3178278/6369 L21#1=2567469/610809 L26#1=2562334/5135 @29=1732365 @30=1452282 L27#1=2568/2567 L26#2=1284/1284
tagSYM * __fastcall HshEnterArgList(Tuple *call)
{
    unsigned n;
    Tuple *src = call->src;
    if (call->kind == 0xe) {
        State()->args[0] = src;
        n = 1;
        src = src->next;
    } else {
        Tuple *intrin = Tuple::MakeIntConst(g_103e79d0, call->intrinNum);
        tls_8.args[0] = intrin;
        n = 1;
        if (Read_intrinNum(call) == 0xba4) {
            State()->args[1] = src;
            n = 2;
            src = src->next;
        }
    }
    for (; src; src = src->next) {
        if (src->operandFlags & 0x80)
            continue;
        if (src->kind == 0x0b) {
            State()->args[n++] = src;
            continue;
        }
        Tuple *def = src->sym->def;
        if (def->opcode != 0x50d && def->opcode != 0x524) {
            if (def->opcode == 0x57a) {
                State()->args[n++] = src;
                continue;
            }
            def = def->src->sym->def;
        }
        State()->args[n++] = def->src;
    }
    if (n >= 0x200)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\hash.c", 0x356);
    State()->args[n] = 0;
    return HshEnterLocal(call->opcode, call->type);
}
