// Lowers a memset.
#include "accessors.h"

struct tagSYMBOL;
enum TyBaseType { IntegerType = 1, UnsignedType = 2 };
enum TyFEAlign { DefaultAlign = 0 };
class TupleType {
    void Init(TyBaseType, unsigned short size, TyFEAlign);
public:
    unsigned bits;
    TupleType(TyBaseType base, int size) { Init(base, size, DefaultAlign); }
    TupleType(const TupleType &other) : bits(other.bits) {}
};

enum { KIND_CONST = 7 };                           // Tuple::kind

class Tuple {
public:
    void *vtable;
    Tuple *next;                                   // 0x04
    int opcode;
    unsigned char kind;                            // 0x0c
    char field_d[3];
    TupleType type;                                // 0x10
    char field_14[0x14];
    __int64 value;                                 // 0x28
    Tuple *src;
    Tuple *dst;                                    // 0x34

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static Tuple *ChangeToCall(Tuple *, unsigned long opcode, Tuple *address, unsigned char);
    static Tuple *MakeMultiSrc(unsigned long, TupleType, Tuple *dst, Tuple *, Tuple *, Tuple *, Tuple *,
                               void (*insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeSymSet(unsigned);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *dst, Tuple *, void (*insert)(Tuple *, Tuple *),
                            Tuple *where);
    static Tuple *MakeUserAddr(tagSYMBOL *);
};

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103fa5dc, g_103fa5e8;

// The thread's state from its byte 8 on.
struct ThreadState {
    char field_0[0xdcec];
    int wvm;                                       // 0xdcf4 of the thread's block
};
extern __declspec(thread) ThreadState tls_8;

int CgiBestBlockIntrinExpansionMethod(Tuple *, Tuple **const args, int);
void CgiBlockIntrinToCallRemoveExtraSources(Tuple *);
int CgiGetBlockIntrinArgAlign(Tuple *, Tuple *, int, int);
Tuple *CgiLoopForBlockIntrin(Tuple *, Tuple **const args);
Tuple *CgiMakeAlignedStringInstrConstCount(unsigned long opcode, TupleType, Tuple *dst, Tuple *src, __int64 count,
                                           Tuple *where, unsigned dstPas, unsigned srcPas);
Tuple *CgiUnrollBlockIntrin(Tuple *, Tuple **const args);
Tuple *CgiUnrollXMMBlockIntrin(Tuple *, Tuple **const args);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
Tuple *LoLowerCall(Tuple *);
unsigned MscGetDstPasIndex(Tuple *);
void MscMemCpyWarning(Tuple *, Tuple *, int);
tagSYMBOL *libentry(const char *name, int, unsigned long);

CHECKED_READ(kind)

static __forceinline int IsWvm()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->wvm;
}

// Whether the operand names a symbol: a register or a variable. The mask stays a value, not a test.
static __forceinline int HasSymbol(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10153e30 forced 0,3,4,21,22,23,24,1,2,5,6,7,10,11,12,13,14,16,9,20/8,15,17,18,19; frame align on; conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align
Tuple *CgiMemset(Tuple *instr, Tuple **const args, int *isCall, int)
{
    Tuple *address = args[0];
    Tuple *fill = args[1];
    Tuple *size = args[2];
    Tuple *alignment = args[3];
    MscMemCpyWarning(address, size, 1);
    Tuple *dst = instr->dst;
    *isCall = 0;
    Tuple *next;
    if (dst && HasSymbol(dst))
        next = Tuple::MakeUnary(0x13b, g_103fa5e8, dst, address, Tuple::InsertAfter, instr);
    else
        next = instr->next;
    Tuple *result;
    if (IsWvm() && !FWvmSafe.value) {
        __int64 count;
        if (size->kind == KIND_CONST) {
            count = size->value;
            if (count == 0)
                return next;
        }
        switch (CgiBestBlockIntrinExpansionMethod(instr, args, 1)) {
        case 0:
            result = CgiUnrollBlockIntrin(instr, args);
            break;
        case 1:
            result = CgiUnrollXMMBlockIntrin(instr, args);
            break;
        case 2:
            result = Tuple::MakeMultiSrc(0x20f, g_103fa5dc, address, LoForceOprToType(fill, g_103fa5e8, instr),
                                         LoForceOprToType(size, g_103fa5e8, instr), 0, 0, Tuple::InsertBefore, instr);
            Tuple::AppendDst(result, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
            break;
        case 3: {
            TupleType type(UnsignedType, CgiGetBlockIntrinArgAlign(address, alignment, 8,
                                                                   Read_kind(args[1]) == KIND_CONST));
            result = CgiMakeAlignedStringInstrConstCount(0x20f, type, address, fill, count, instr,
                                                         MscGetDstPasIndex(instr), 0);
            break;
        }
        case 4: {
            *isCall = 1;
            CgiBlockIntrinToCallRemoveExtraSources(instr);
            tagSYMBOL *symbol = libentry("memset", 0, 0);
            return LoLowerCall(Tuple::ChangeToCall(instr, 0x18, Tuple::MakeUserAddr(symbol), 0));
        }
        default:
            result = CgiLoopForBlockIntrin(instr, args);
            break;
        }
    } else
        result = Tuple::MakeMultiSrc(0x20f, g_103fa5dc, address, LoForceOprToType(fill, g_103fa5e8, instr),
                                     LoForceOprToType(size, g_103fa5e8, instr), 0, 0, Tuple::InsertBefore, instr);
    return result;
}
