// Expands the intrinsic strcat and wcscat.
#include "accessors.h"

struct tagSYM;
class Tuple;
enum tagMEMPOOL { MEMPOOL_0 = 0 };

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYM {
    char field_0[0x18];
    Tuple *def;                                     // 0x18
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x47];
    unsigned short flags_47;
};
#pragma pack(pop)

typedef void (*Insertion)(Tuple *, Tuple *);

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;                             // 0xb: a symbol set
    unsigned char field_d[3];
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned scale : 4;                             // 0x1c  of an address: the shift of its index
    unsigned memFlags : 28;
    int line;
    union { tagSYM *sym; unsigned pasIndex; };      // 0x24
    tagSYM *reg;
    tagSYMBOL *label;
    Tuple *src;
    Tuple *dst;
    char field_38[0x10];
    unsigned short intrinNum;                       // 0x48

    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static void Free(Tuple *);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *MakeBinary(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Insertion, Tuple *where);
    static Tuple *MakeBranch(unsigned long, unsigned char condition, Tuple *label, Tuple *flags, Tuple *compare,
                             Insertion, Tuple *where);
    static Tuple *MakeIndir(unsigned long, TupleType, tagSYM *base, long offset, Tuple *, Tuple *, unsigned pasIndex,
                            unsigned char);
    static Tuple *MakeInstrNoSrc(unsigned long, TupleType, Tuple *dst, Insertion, Tuple *where);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeLabel(tagSYMBOL *);
    static Tuple *MakeTmpReg(TupleType);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, Insertion, Tuple *where);
};

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
// The types of a pointer, a constant, the two characters and the flags.
extern TupleType g_103fa5bc, g_103fa5e8, g_103fa5cc, g_103fa5c8, g_103fa608;

struct ThreadState {
    char field_0[0xdcec];
    int wvm;
};
extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) unsigned tls_dca0;        // the type of an address
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) char *tls_113f4;          // the machine registers

enum { INTRIN_STRCAT = 0xa6, INTRIN_MEMCPY = 0xac };
enum { OP_ADDRESS = 0x4ff, OP_BRANCH = 0xff, OP_CLEAR = 0x110, OP_CMP = 0x2a4, OP_INC = 0xf7, OP_MOV = 0x13b };

Tuple *CgiMemcpy(Tuple *instr, Tuple **const args, int *result, int);
Tuple *CgiStringEndMain(Tuple *instr, Tuple *string, int wide);
bool GetStringConst(Tuple *string, bool wide, const unsigned char **text, unsigned *length);
Tuple *LoMakeTmpVarReg(TupleType);
unsigned MscGetSrcNPasIndex(Tuple *, int);
tagSYMBOL *newlabel();

static __forceinline TupleType &AddressType() { return (TupleType &)tls_dca0; }

// Finds the end of the first string, then copies the second there: by memcpy when it is a constant, else with a loop.
// @ 0x1014e1d0 forced 0,1,3,4,5,6,7,10,11,12,13,14,15,24,26,16,17,18,20,21,23,19,22/2,8,9,25; spill k0; frame align on; conv ?GetStringConst@@YI_NPAVTuple@@_NPAPBEPAI@Z dead=2; corder _pas$1 < _scale$1 < _dst$1 < _length < _args$1
Tuple *CgiStringCat(Tuple *instr, Tuple **const args, int *result)
{
    TupleType charType;
    unsigned scale;
    unsigned length;                                // first whether the characters are wide, then the length of a
                                                    // constant, then the alias set of the result: one stack slot
    int size;
    unsigned short number = instr->intrinNum;
    if (number == INTRIN_STRCAT) {
        charType = g_103fa5cc;
        scale = 0;
        length = 0;
        size = 1;
    } else {
        charType = g_103fa5c8;
        size = 2;
        scale = 1;
        length = 1;
    }
    Tuple *dst = instr->dst;
    Tuple *pas = 0;
    if (dst) {
        ThreadState *state = &tls_8;
        if (state->wvm && !FWvmSafe.value) {
            if (dst->kind == 0xb) {
                pas = dst;
                dst = 0;
            } else
                pas = dst->next;
        }
        if (dst) {
            dst = Tuple::Copy(dst, MEMPOOL_0);
            Tuple::Free(instr->dst);
        }
        instr->dst = 0;
    }
    Tuple *start = LoMakeTmpVarReg(g_103fa5bc);
    Tuple::MakeUnary(OP_MOV, AddressType(), start, args[0], Tuple::InsertBefore, instr);
    args[0] = CgiStringEndMain(instr, start, length);
    Tuple *last;
    if (GetStringConst(args[1], length != 0, 0, &length)) {
        args[2] = Tuple::MakeIntConst(g_103fa5e8, length);
        args[3] = Tuple::MakeIntConst(g_103fa5e8, size);
        args[4] = Tuple::MakeIntConst(g_103fa5e8, size);
        if (tls_dcf4 && !FWvmSafe.value)
            instr->dst = pas;
        instr->intrinNum = INTRIN_MEMCPY;
        last = CgiMemcpy(instr, args, result, 0);
    } else {
        unsigned srcPas = tls_dcf4 && !FWvmSafe.value ? MscGetSrcNPasIndex(instr, 2) : 0;
        length = pas ? pas->pasIndex : 0;
        Tuple *to = LoMakeTmpVarReg(g_103fa5bc);
        Tuple::MakeUnary(OP_MOV, AddressType(), to, args[0], Tuple::InsertBefore, instr);
        Tuple *from = LoMakeTmpVarReg(g_103fa5bc);
        Tuple::MakeUnary(OP_MOV, AddressType(), from, args[1], Tuple::InsertBefore, instr);
        Tuple *index = LoMakeTmpVarReg(g_103fa5bc);
        Tuple::MakeInstrNoSrc(OP_CLEAR, g_103fa5bc, index, Tuple::InsertBefore, instr);
        Tuple *character = LoMakeTmpVarReg(charType);
        Tuple *loop = Tuple::MakeLabel(newlabel());
        loop->label->flags_47 |= 4;
        Tuple::InsertBefore(instr, loop);
        Tuple *address = Tuple::MakeIndir(OP_ADDRESS, charType, 0, 0, from, index, srcPas, 0xff);
        address->scale = scale;
        Tuple::MakeUnary(OP_MOV, charType, character, address, Tuple::InsertBefore, instr);
        address = Tuple::MakeIndir(OP_ADDRESS, charType, 0, 0, to, index, length, 0xff);
        address->scale = scale;
        Tuple::MakeUnary(OP_MOV, charType, address, character, Tuple::InsertBefore, instr);
        Tuple::MakeUnary(OP_INC, g_103fa5bc, index, index, Tuple::InsertBefore, instr);
        Tuple *flags = Tuple::MakeTmpReg(g_103fa608);
        flags->reg = (tagSYM *)(tls_113f4 + 0x89e4);
        Tuple *compare = Tuple::MakeBinary(OP_CMP, charType, flags, character, character, Tuple::InsertBefore, instr);
        flags->sym->def = compare;
        last = Tuple::MakeBranch(OP_BRANCH, 2, loop, flags, compare, Tuple::InsertBefore, instr);
    }
    if (dst)
        Tuple::MakeUnary(OP_MOV, g_103fa5bc, dst, start, Tuple::InsertBefore, instr);
    return last;
}
