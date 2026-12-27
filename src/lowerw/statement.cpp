// Lowering for managed code (lowerw.obj): one statement, and the store of its result.
// build: /Zc:wchar_t-
#include "managed.h"
#include "context.h"

unsigned char WvmLoIndirAddr(tagFUNC *, Tuple *, int);
unsigned long WvmLoCorArrElemAddrCheck(Tuple *, Tuple *);
void WvmLoDst(tagFUNC *, Tuple *);
int WvmLoIsIndirectStore(Tuple *);

static __forceinline Tuple *Read_def(tagSYM *sym)
{
    return *(Tuple *volatile *)&sym->definition;
}

static __forceinline int In(unsigned char kind, int kinds)
{
    signed char shift = kind;
    int bit = 1 << shift;
    __assume(bit > 0);
    int found = bit & kinds;
    __assume(found >= 0);
    return found;
}

static __forceinline unsigned InSet(unsigned char kind, unsigned kinds)
{
    unsigned found = 1u << kind & kinds;
    __assume(found <= kinds);
    return found;
}

// The original reads the definition again for each of these tests.
static __forceinline bool IsSetBy(tagSYM *sym, int intrinsic)
{
    return Read_kind(Read_def(sym)) == 0x12 && Read_intrinNum(Read_def(sym)) == intrinsic;
}

// The value that a use of a temporary stands for.
static __forceinline Tuple *ValueOf(Tuple *t)
{
    return t->sym->definition->src;
}

// @ 0x100eb5d0 forced 0,1,4,35,2,3,7,8,9,10,11,12,13,24,14,15,21,25,29,32,33,34,16,17,18,19,26,28,22,20,30/23,27,31,5,6; frame align on; corder func < shared; reg t610 eax; reg t611 eax; reg t612 eax; reg t623 eax; reg t624 eax; reg t625 eax; reg t626 eax; reg t627 eax; reg t628 eax
void WvmLoStatement(tagFUNC *func, Tuple *t)
{
    unsigned long check = 0x6c3;
    Tuple *pragma = Tuple::MakePragma(0x5a1);
    CContext *state = &tlsContext;
    __assume(state != 0);                   // keeps the address as a value of its own
    Tuple::InsertBefore(state->insertPlace, pragma);

    Tuple *dst = t->dst;
    if (!WvmLoIsIndirectStore(t)) {
        WvmLoExpr(func, t);
        if (t->dst && t->opcode != 0x525) {
            WvmLoDst(func, t->dst);
        } else if (t->opcode == 0x577 && t->src) {
            WvmMakeInstr(0x671, g_103f99c4);
        }
        return;
    }

    int isField = 0;
    int isChecked = 0;
    // The original keeps both in one stack slot, although the address of the type is taken: that this was a union is
    // only inferred. With two variables c2 gives them two slots.
    union { int isElement; unsigned type; } shared;
    shared.isElement = 0;
    unsigned char alignment;
    Tuple *address;
    if (t->dst->kind == 6) {
        address = dst->src;
        unsigned char kind = address->kind;
        if (In(kind, 6) && Read_definition(address->sym) && IsSetBy(address->sym, 0xba5)) {
            isField = 1;
        } else if (InSet(kind, 6) && Read_definition(address->sym) && IsSetBy(address->sym, 0xba7)) {
            check = WvmLoCorArrElemAddrCheck(t, address);
            if (check == 0x6c3)
                shared.isElement = 1;
            else
                isChecked = 1;
        }
        if (!isField || t->type.BaseType() != 7) {
            alignment = WvmLoIndirAddr(func, t->dst, 1);
            if (shared.isElement)
                WvmMakeUnary(0x682, g_103fa118, ValueOf(ValueOf(address)->next->next));
        }
    } else {
        WvmLoSymbolAddr(t->dst);
        alignment = t->dst->sym->alignment;
    }

    WvmLoExpr(func, t);
    dst = t->dst;
    shared.type = dst->type.bits;
    if (isField) {
        Tuple *def = address->sym->definition;
        if (dst->operandFlags & 0x100)
            WvmMakeInstr(0x6aa, g_103f99c4);
        WvmMakeUnary(0x692, (TupleType &)shared.type, ValueOf(def->src->next));
    } else if (isChecked) {
        Tuple *store = WvmMakeInstr(check, (TupleType &)shared.type);
        if (check == 0x68c)
            Tuple::AppendSrc(store, ValueOf(ValueOf(address)->next->next));
    } else {
        WvmMakeIndirLoadStore(dst->flags & 0x80 ? g_103fa120 : (TupleType &)shared.type, alignment, dst->operandFlags >> 8 & 1, 0);
    }
}
