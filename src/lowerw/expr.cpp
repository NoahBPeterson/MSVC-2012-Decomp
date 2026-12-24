// Lowering for managed code (lowerw.obj): expressions by opcode, deleted expressions, intrinsics made calls.
// build: /Zc:wchar_t-
#include "managed.h"

// @ 0x100eba10 open 15% layout: byte-exact with frame align on; layout 0,1,15,7,8,12,9,5,4,6,13,3,2,11,14/10, but tools/lib/compare.py cannot confirm it: exact() places our byte table by label plus addend, and the addend is -0x50d (the lowest case), which lies before the function. Compared as label address plus addend the forced build is EXACT. No other line and no source change is needed
void WvmLoExpr(tagFUNC *func, Tuple *t)
{
    switch (t->opcode) {
    case 0x50d: case 0x50f: case 0x510: case 0x512: case 0x514:
    case 0x515: case 0x516: case 0x517: case 0x51d:
        WvmLoUnary(func, t);
        break;
    case 0x51c:
        WvmLoOvCheck(func, t);
        break;
    case 0x524: case 0x525:
        WvmLoMBUnary(func, t);
        break;
    case 0x528:
        WvmLoReturn(func, t);
        break;
    case 0x52c: case 0x52d: case 0x52e: case 0x530: case 0x531:
    case 0x532: case 0x533: case 0x534: case 0x535: case 0x537:
        WvmLoBinary(func, t, 0);
        break;
    case 0x53d: case 0x53f: case 0x540: case 0x541: case 0x542: case 0x543: case 0x544:
        WvmLoCompare(func, t);
        break;
    case 0x545:
        WvmLoCall(func, t);
        break;
    case 0x546: case 0x547: case 0x54e:
        WvmLoBranch(func, t);
        break;
    case 0x549: case 0x54a: case 0x54b: case 0x54c: case 0x54d: case 0x551:
    case 0x56d: case 0x56e: case 0x56f: case 0x570: case 0x571: case 0x572: case 0x573: case 0x575:
    case 0x578: case 0x579: case 0x57d: case 0x57e: case 0x57f:
    case 0x581: case 0x586: case 0x587: case 0x589:
        WvmLoMoveOpcode(func, t);
        break;
    case 0x550:
        WvmLoSwitch(func, t, 0);
        break;
    case 0x552:
        WvmLoQuestion(func, t);
        break;
    case 0x553:
        WvmLoIntrin(func, t);
        break;
    case 0x574: case 0x577: case 0x580: case 0x584: case 0x585: case 0x588:
        WvmLoExcept(func, t);
        break;
    case 0x57a:
        WvmLoPopState(func, t);
        break;
    default:
        __assume(0);                        // the original does not check the range either
    }
}

// By opcode: how many values an instruction takes from the evaluation stack, and how many it leaves there.
extern const signed char g_100056d5[], g_10005545[];

// Removes the instructions before `consumer` that only made its operands, and pops the operands that are left.
// @ 0x101f2c50 forced 0,1,5,6,7,8,9,10,2,3,4; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; counts entry=1000 bi@1.0=0:0:0 fill; speed off
void WvmDeleteExpression(Tuple *t, unsigned long consumer)
{
    int count = g_100056d5[consumer];
    while (t) {
        Tuple *prev = t->prev;
        if (!count || t->kind == 0xe || Tuple::QuerySideEffectHelper(t, 1) || t->kind == 0x1a)
            break;
        unsigned long opcode = t->opcode;
        if (opcode == 0x5a1)
            break;
        Tuple::Remove(t, 0);
        count += g_100056d5[opcode] - g_10005545[opcode];
        t = prev;
    }
    tls_12438 = t->next;
    for (; count; --count)
        WvmMakeInstr(0x671, g_103f99c4);
    tls_12438 = 0;
}

// @ 0x101f2760 forced conv ?MakeCodeAddr@Tuple@@SIPAV1@KPAUtagSYMBOL@@@Z align; frame align pad
Tuple *WvmChangeIntrinToCall(Tuple *t, unsigned char)
{
    tagSYMBOL *symbol = t->function;
    symbol->flags |= 0x800;
    TLSSTATE *state = &tls_8;
    __assume(state != 0);                   // keeps the address as a value of its own
    if (!(state->module->flags_398 & 1))
        libentry(symbol->name, 0, 0);
    if (g_102e7678[t->intrinNum].flags & 0x20) {
        // The arguments of the call stand in the reverse order.
        Tuple *next;
        Tuple *src = t->src->next;
        t->src->next = 0;
        for (; src; src = next) {
            next = src->next;
            Tuple::InsertSrc1(t, src);
        }
    }
    return Tuple::ChangeToCall(t, 0x545, Tuple::MakeCodeAddr(0x505, symbol), 0);
}
