// build: /Zc:wchar_t-
// The depth of the evaluation stack after an instruction, given the depth before it.
#include "wvm_opcodes.h"
struct tagSYM;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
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
    tagBLOCK *block;
    int line;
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
};
static __forceinline bool IsKind(unsigned char kind, int wanted) { return kind == wanted; }
extern const TupleType g_103fa13c;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> MSILLowered;
__declspec(noreturn) void assert(const unsigned short *, int);
struct CallType {
    char field_0[0xc];
    TupleType result;
    int field_10;
    int arguments;
};
struct CallInfo {
    int field_0;
    CallType *type;
};
// @ 0x100f0170 forced 0,8,11,19,21,23,25,26,1,3,6,7,12,15,16,17,18,2,4,13,14,24,22/20,5,9,10; reg _pops$1 ecx; reg _pushes$1 eax; reg t235 ecx; reg t236 ecx
int WvmGetStackLevelAfterInstruction(Tuple *t, int level)
{
    int opcode = t->opcode;
    if (IsKind(t->kind, 0xe)) {
        CallType *type = ((CallInfo *)t->field_3c)->type;
        if (opcode == 0x61c)
            level--;
        level -= type->arguments;
        if (level < 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x3a5);
        if (!TupleType::EquivType(type->result, g_103fa13c))
            level++;
    } else if (opcode == 0x69b) {
        level--;
        if (level < 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x3b4);
    } else if (IsKind(t->kind, 0xf)) {
        if (MSILLowered.value) {
            if (level > 0)
                level--;
        } else {
            if (!TupleType::EquivType(t->type, g_103fa13c))
                level--;
            if (level < 0)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x3ce);
        }
    } else {
        signed char pops = WvmInstrStackOperandsConsumed[opcode - WVM_FIRSTWVM];
        if (pops < 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x3d4);
        signed char pushes = WvmInstrStackOperandsProduced[opcode - WVM_FIRSTWVM];
        if (pushes < 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x3d5);
        level -= pops;
        if (level < 0)
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\mdmiscw.c", 0x3da);
        level += pushes;
    }
    return level;
}
