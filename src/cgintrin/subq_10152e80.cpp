// Lowers a memcpy.
#include "context.h"
struct tagSYMBOL;
enum TyBaseType { IntegerType = 1, UnsignedType = 2 };
enum TyFEAlign { DefaultAlign = 0 };
// noalias: the call to Init does not keep the address, so the slot of a TupleType is free again after its last use.
// The constructor is an ordinary inline one here.
#define TUPLETYPE_INIT __declspec(noalias)
#define TUPLETYPE_MAKE
#include "tuple.h"

enum { KIND_CONST = 7 };                           // Tuple::kind

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103fa5dc, g_103fa5e8;

int CgiBestBlockIntrinExpansionMethod(Tuple *, Tuple **const args, int);
void CgiBlockIntrinToCallRemoveExtraSources(Tuple *);
int CgiGetBlockIntrinArgAlign(Tuple *, Tuple *, int, int);
Tuple *CgiLoopForBlockIntrin(Tuple *, Tuple **const args);
Tuple *CgiMakeAlignedStringInstrConstCount(unsigned long opcode, TupleType, Tuple *dst, Tuple *src, __int64 count,
                                           Tuple *where, unsigned dstPas, unsigned srcPas);
Tuple *CgiXmmLoopForBlockIntrin(Tuple *, Tuple **const args, int *isCall);
Tuple *CgiUnrollBlockIntrin(Tuple *, Tuple **const args);
Tuple *CgiUnrollXMMBlockIntrin(Tuple *, Tuple **const args);
Tuple *LoForceOprToType(Tuple *, TupleType, Tuple *where);
Tuple *LoLowerCall(Tuple *);
unsigned MscGetDstPasIndex(Tuple *);
unsigned MscGetSrcPasIndex(Tuple *);
tagSYMBOL *libentry(const char *name, int, unsigned long);

static __forceinline int IsWvm()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return state->optimizing;
}

// Whether the operand names a symbol: a register or a variable. The mask stays a value, not a test.
static __forceinline int HasSymbol(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10152e80 forced 0,1,3,4,5,6,7,10,11,23,26,27,28,12,13,14,15,16,9,18,24,2,25,17/8,19,20,21,22; conv ?MakeMultiSrc@Tuple@@SIPAV1@KVTupleType@@PAV1@1111P6IX11@Z1@Z dead=5,6,7; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?MakeUserAddr@Tuple@@SIPAV1@PAUtagSYMBOL@@@Z align; frame align on
Tuple *CgiMemcpy(Tuple *instr, Tuple **const args, int *isCall, int isMove)
{
    Tuple *to = args[0];
    Tuple *from = args[1];
    Tuple *size = args[2];
    *isCall = 0;
    Tuple *dst = instr->dst;
    Tuple *next;
    if (dst && HasSymbol(dst))
        next = Tuple::MakeUnary(0x13b, g_103fa5e8, dst, to, Tuple::InsertAfter, instr);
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
        switch (CgiBestBlockIntrinExpansionMethod(instr, args, isMove)) {
        case 0:
            result = CgiUnrollBlockIntrin(instr, args);
            break;
        case 1:
            result = CgiUnrollXMMBlockIntrin(instr, args);
            break;
        case 2:
            result = Tuple::MakeMultiSrc(0x20c, g_103fa5dc, to, from, LoForceOprToType(size, g_103fa5e8, instr), 0, 0,
                                         Tuple::InsertBefore, instr);
            Tuple::AppendSrc(result, Tuple::MakeSymSet(MscGetSrcPasIndex(instr)));
            Tuple::AppendDst(result, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
            break;
        case 3: {
            unsigned toAlign = CgiGetBlockIntrinArgAlign(to, args[3], 8, 1);
            unsigned fromAlign = CgiGetBlockIntrinArgAlign(to, args[4], 8, 1);
            TupleType type(UnsignedType, toAlign < fromAlign ? toAlign : fromAlign);
            result = CgiMakeAlignedStringInstrConstCount(0x20c, type, to, from, count, instr, MscGetDstPasIndex(instr),
                                                         MscGetSrcPasIndex(instr));
            break;
        }
        case 4: {
            *isCall = 1;
            CgiBlockIntrinToCallRemoveExtraSources(instr);
            tagSYMBOL *symbol = libentry("memcpy", 0, 0);
            return LoLowerCall(Tuple::ChangeToCall(instr, 0x18, Tuple::MakeUserAddr(symbol), 0));
        }
        case 5:
            result = CgiLoopForBlockIntrin(instr, args);
            break;
        default:
            result = CgiXmmLoopForBlockIntrin(instr, args, isCall);
            break;
        }
    } else
        result = Tuple::MakeMultiSrc(0x20c, g_103fa5dc, to, from, LoForceOprToType(size, g_103fa5e8, instr), 0, 0,
                                     Tuple::InsertBefore, instr);
    return result;
}
