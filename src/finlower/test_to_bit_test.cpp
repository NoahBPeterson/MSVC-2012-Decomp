// Turning a test against a power of two into a bit test (finlower.obj).
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "context.h"
#include "symbol.h"
#include "tuple.h"
extern TupleType g_103fa64c;        // the type of the bit's number

#pragma pack(push, 1)
class Tuple;
struct Label {
    unsigned char field_0[0x37];
    Tuple *tuple;                   // 0x37
};
#pragma pack(pop)

int LoCheckCCLiveness(Tuple *t);
unsigned char CCPTupCondcode(Tuple *t);
void CCPChangeCC(Tuple *t, unsigned char condition);
unsigned long MapOpcode(unsigned long opcode);

enum { REG_FLAGS = 0x161, REG_CARRY = 0x16a };

static __forceinline bool IsPowerOf2(unsigned __int64 value)
{
    return value > 0 && (value & (value - 1)) == 0;
}

static __forceinline bool IsConditional(Tuple *t)
{
    return t->field_3c || t->opcode_u32 == 0x54d ||
           t->opcode_u32 > 0x5bb && t->opcode_u32 < 0x71d && t->opcode_u32 != 0x627 && t->opcode_u32 != 0x63f &&
               t->opcode_u32 != 0x6ae && t->opcode_u32 != 0x6af;
}

// @ 0x10196c20 forced 0,1,2,3,4,5,6,8,7,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,27,28,25,26/29,30,31,32,33,34,35,36; counts entry=1000 bi@25.0=0:0:0 L3#1=950/50 L8#1=300/650 L10#1=290/10 L13#1=280/10 L16#1=280/900 L20#1=700/2 L22#1=40/660 L22#2=625/35 L24#1=565/60 L26#1=260/300 L27#1=100/200 L27#2=0/0 L28#1=10/190 L28#2=180/10 L34#1=100/180 L36#1=10/90 L42#1=250/10 L45#1=60/230 L45#2=225/5 fill; speed off; reg t ebx; recalc k0#1 off; prio bit first; reg bit edi; order 6 3 < 2; reg t355 eax; reg t367 cl
void LoTestToBitTestPeep(Tuple *t)
{
    Tuple *src = t->src;
    if (src->kind != 1)
        return;
    // volatile, and the assumption: the original reads the kind into a register before it compares it.
    unsigned char kind = *(volatile unsigned char *)&src->next->kind;
    __assume(kind <= 0x1f);
    if (kind != 7)
        return;
    if (src->type.Size() == 1)
        return;
    unsigned __int64 value = src->next->value_u64;
    if (!IsPowerOf2(value))
        return;
    int bit = 0;
    while (value >>= 1)
        bit++;
    Tuple *user;
    for (user = t->next;; user = user->next) {
        if (!user)
            return;
        if (user->kind == 0x1a || user->kind == 0x19)
            break;
        if (!(user->flags & 1))
            continue;
        if (Tuple::FindSrcRegInterf(user, &tlsContext.registers[REG_FLAGS])) {
            if (user->kind == 0x11 && IsConditional(user)) {
                if (LoCheckCCLiveness(((Label *)user->src->sym)->tuple->next) || LoCheckCCLiveness(user->next))
                    return;
            }
            // Zero and not zero become carry clear and set.
            // Counted down, as c2 lowers a switch, but in branches that a profile can count.
            int condition = CCPTupCondcode(user);
            if (--condition == 0)           // 1
                CCPChangeCC(user, 0xa);
            else if (--condition == 0)      // 2
                CCPChangeCC(user, 7);
            else
                return;
            break;
        }
        if (Tuple::FindDstRegInterf(user, &tlsContext.registers[REG_CARRY]))
            return;
    }
    if (user->kind == 0x1a || user->kind == 0x19)
        return;
    Tuple::ReplaceSrc(t, t->src->next, Tuple::MakeIntConst(g_103fa64c, bit));
    t->opcode_u32 = MapOpcode(0x12);
}
