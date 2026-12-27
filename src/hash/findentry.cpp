// build: ltcg /O2 /Oy-
// hash.obj: looks up an expression in the value hash table.
#include "valuehash.h"
#include "context.h"

// three types that may be shared with each other and with short vector types
extern TupleType g_103f3884;
extern TupleType g_103f3888;
extern TupleType g_103f388c;

// The callees as the whole program's build knows them: which registers they leave alone and that they only read the
// types they are given. The first two stand in for the originals (tupleType/canenreg.cpp has them too).
extern const int g_10002820[42];
unsigned char TyMdCanEnReg(TupleType type);
__declspec(noinline) int TupleType::GetIndex() const
{
    return bits;
}
__declspec(noinline) unsigned char TyMdCanEnReg(TupleType type)
{
    TupleType *p = &type;
    return (unsigned char)(p->bits & 1);
}
__declspec(noinline) int TupleType::CanEnreg() const
{
    int index = GetIndex();
    if (TyMdCanEnReg(*this) == 1)
        return 1;
    return g_10002820[index];
}
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    unsigned x = a.bits, y = b.bits, i;
    for (i = 0; i < 32; i++)
        if (((x >> i) ^ (y >> i)) & 1)
            return false;
    return true;
}
__declspec(noinline) unsigned char Tuple::IsOpcodeCommutative(unsigned long op)
{
    if (op != 0x52c && op != 0x52e) {
        if (op <= 0x530)
            return 0;
        if (op <= 0x533)
            return 1;
        if (op > 0x540)
            return 0;
        if (op <= 0x53e)
            return 0;
    }
    return 1;
}

// Not 0 when the two operands are different values; only the low byte of the answer counts.
static __forceinline unsigned char LeafsDiffer(Tuple *a, Tuple *b)
{
    return (unsigned char)Tuple::CmpLeafs(a, b);
}
// The promised pointer keeps this read apart from the ones around it.
static __forceinline Tuple *NextOf(Tuple *t)
{
    __assume(t != 0);
    return t->next;
}
static __forceinline unsigned IsInteger(const TupleType &type)
{
    return (1 << type.BaseType()) & 0x1e;
}
// One test per kind, not one chain of ||: the original reads the size anew for each.
static __forceinline bool IsShortVector(const TupleType &type)
{
    if (type.BaseType() == 0xc && type.Size() <= 16)
        return true;
    if (type.BaseType() == 0xd && type.Size() <= 16)
        return true;
    return type.BaseType() == 0xe && type.Size() <= 16;
}

// Whether a value of type `have` can stand for one of type `want`.
static __forceinline bool HshTypesMatch(tagHASHENTRY *entry, TupleType want)
{
    if (entry->type.bits == want.bits)
        return true;
    if (IsInteger(entry->type)) {
        if (!IsInteger(want)) {
            unsigned base = want.BaseType();
            if (tlsContext.managed || (base != 6 && base != 7) || !want.CanEnreg())
                return false;
        }
        return entry->type.Size() == want.Size();
    }
    if (entry->type.BaseType() == 6 || entry->type.BaseType() == 7) {
        if (!(IsInteger(want) && !tlsContext.managed && entry->type.CanEnreg())
            && want.BaseType() != 6 && want.BaseType() != 7)
            return false;
        return entry->type.Size() == want.Size();
    }
    if (entry->type.bits == g_103f3884.bits || entry->type.bits == g_103f3888.bits || entry->type.bits == g_103f388c.bits ||
        IsShortVector(entry->type)) {
        return TupleType::EquivType(want, g_103f3884) || TupleType::EquivType(want, g_103f3888) ||
               TupleType::EquivType(want, g_103f388c) || IsShortVector(want);
    }
    return false;
}

// @ 0x100a1f20 forced 0,1,2,3,4,5,7,8,9,10,11,12,13,14,103,6,16,17,15,18,19,36,53,54,55,52,20,21,22,24,25,23,28,31,35,32,33,34,29,30,26,27,37,38,39,40,41,42,43,44,73,45,74,75,76,77,99,100,80,81,82,90,91,64,65,66,67,83,84,85,86,87,88,89,46,47,48,49,50,51,78,79,102~,96,97,98,72,57,58,59,60,61,62,63,94,95,101,70,71,56~,68,69,104,92,93/105,106,107; cse L8#2 off; cse L60#1 off; prio t931 last; reg t901 edi; counts entry=1358245 fill vflags@1=2 v@1=1:263553,2:321,3:610965,12:483403 L7#1=629737/1772255 @7=5767 @8=868752 L8#1=1091709/680546 L8#2=20538/660007 L9#1=329574/3147808 @27=0 @28=888630 L10#1=4036438/0 L12#1=3477382/559056 L15#1=559056/329572 L15#2=0/329574 L19#1=245121/170105 L19#2=170101/4 L19#3=3/1 L36#1=321/483404 L38#1=323463/5370639 @83=35851 @84=447553 L39#1=111/5370528 L39#2=5209412/161116 L40#1=44214/129631 @95=115727 @96=45389 L41#1=129631/0 L43#1=128456/1175 L46#1=1175/159941 L46#2=0/159941 L49#1=1175/0 L49#2=0/0 L49#3=0/0 L55#1=183/427 @151=67 @152=254 L58#1=148/279 L58#2=26/252 L58#3=19/233 L58#4=95/138 L59#1=91/47 L59#2=16/31 L59#3=9/129 L61#1=24/24 L61#2=24/24 L61#3=24/24; lines docs/forced/100a1f20.txt
tagHASHENTRY *HshFindEntry(unsigned hash, unsigned long opcode, TupleType type)
{
    tagHASHENTRY *entry;
    int i;
    Tuple *src, *key;
    switch (opcode) {
    default:
        for (entry = ((tagHASHENTRY **)tlsContext.tls_e0f0)[hash]; entry; entry = entry->next) {
            if (entry->opcode == opcode && HshTypesMatch(entry, type)) {
                for (src = entry->src, i = 0; src; src = src->next, ++i) {
                    if (!tlsContext.keySources[i])
                        break;
                    if (LeafsDiffer(src, tlsContext.keySources[i]))
                        break;
                }
                if (!src && !tlsContext.keySources[i])
                    break;
                // the operands of a commutative operator the other way round
                if (Tuple::IsOpcodeCommutative(opcode) && !LeafsDiffer(entry->src, tlsContext.keySources[1]) &&
                    !LeafsDiffer(NextOf(entry->src), tlsContext.keySources[0]))
                    break;
            }
        }
        break;

    // the types must be the same for these (compatible, for 0x514)
    case 0x514:
    case 0x534:
    case 0x535:
    case 0x536:
    case 0x537:
    case 0x53d:
    case 0x541:
    case 0x542:
    case 0x543:
    case 0x544:
        if (opcode != 0x514) {
            // the same search as above but for the comparison of the types
            for (entry = ((tagHASHENTRY **)tlsContext.tls_e0f0)[hash]; entry; entry = entry->next) {
                if (entry->opcode == opcode && entry->type.bits == type.bits) {
                    for (src = entry->src, i = 0; src; src = src->next, ++i) {
                        if (!tlsContext.keySources[i])
                            break;
                        if (LeafsDiffer(src, tlsContext.keySources[i]))
                            break;
                    }
                    if (!src && !tlsContext.keySources[i])
                        break;
                    if (Tuple::IsOpcodeCommutative(opcode) && !LeafsDiffer(entry->src, tlsContext.keySources[1]) &&
                        !LeafsDiffer(NextOf(entry->src), tlsContext.keySources[0]))
                        break;
                }
            }
            break;
        }
        for (entry = ((tagHASHENTRY **)State()->tls_e0f0)[hash]; entry; entry = entry->next) {
            if (entry->opcode == 0x514 && entry->type.IsCompatibleWith(type) &&
                !LeafsDiffer(entry->src, tlsContext.keySources[0]) &&
                TupleType::EquivType(entry->src->type, (key = tlsContext.keySources[0])->type)) {
                if (!(key->type.BaseType() == 5 && IsInteger(type)) && !tlsContext.managed)
                    break;
                if ((entry->type.BaseType() == 1) == (type.BaseType() == 1))
                    break;
            }
        }
        break;
    }
    return entry;
}
