// Lowering for managed code (lowerw.obj): the exit of a function, which needs a return instruction before it.
// build: /Zc:wchar_t-
#include "managed.h"
#include "context.h"

extern s_realt Flzero;
extern TupleType g_103fa108;

TupleType p2type(unsigned kind, unsigned long size, unsigned short, unsigned short);
int MscHasStructParam(int storageClass, TupleType, unsigned long size);
int WvmFuncReturnsByRef(tagSYMBOL *);
void WvmMakeReturn(unsigned long, TupleType);

// @ 0x101819c0 forced 0,1,35,2,3,9,6,7,34/4,5,8,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33; frame align on; conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; prio _t$1 first; reg _t$1 ebx; prio _bytes$1 2; reg _bytes$1 edi; reg _func$1 edi; reg t552 esi; reg t562 eax; reg _tmp$1 eax
void WvmLoExit(tagFUNC *func, Tuple *t)
{
    CContext *state = &tlsContext;
    __assume(state != 0);                   // keeps the address as a value of its own
    if ((state->optimizing || t->prev->opcode != 0x528) && !WvmFuncReturnsByRef(func->symbol)) {
        if (func->endsInTailCall) {
            Tuple *prev = t->prev;
            switch (prev->opcode) {
            case 0x545:
                WvmMakeReturn(0x621, prev->type);
                break;
            case 0x547:
                WvmMakeReturn(0x621, g_103f99c4);
                break;
            }
        } else {
            // The source has no return statement here: return some value of the right type.
            tagSYMBOL *symbol = func->symbol;
            unsigned kind = symbol->attributes & 0x1f;
            if (kind == 7) {
                WvmMakeReturn(0x621, g_103f99c4);
            } else if (kind == 6) {
                unsigned long size = symbol->returnSize;
                TupleType type;
                type = p2type(kind, size, 0, 0);
                Tuple *tmp = Tuple::MakeTmpVar(type);
                unsigned base = type.BaseType();
                if ((base == 6 || base == 7) && !tmp->sym->size && size)
                    tmp->sym->size = size;
                WvmPromoteStructTemp(tmp, ((FuncInfo *)symbol->field_54)->signature);
                WvmMakeUnary(0x5c8, type, tmp);
                WvmMakeReturn(0x621, type);
            } else if (kind == 0xc) {
                WvmMakeInstr(0x603, g_103fa120);
                WvmMakeReturn(0x621, g_103fa120);
            } else if (kind != 0xe) {
                unsigned long bytes = symbol->returnSize;
                TupleType type;
                type = p2type(kind, bytes, 0, 0);
                if (MscHasStructParam(symbol->flags & 0x1c, type, bytes))
                    type = g_103fa10c;
                switch (type.bits) {
                case 0x1001: case 0x1002: case 0x1004: case 0x2001: case 0x2002: case 0x2004:
                    WvmMakeUnary(0x5f2, g_103fa10c, Tuple::MakeIntConst(g_103fa10c, 0));
                    break;
                case 0x1008: case 0x2008:
                    WvmMakeUnary(0x5f3, g_103fa128, Tuple::MakeIntConst(g_103fa128, 0));
                    break;
                case 0x5004:
                    WvmMakeUnary(0x5f4, g_103fa108, Tuple::MakeFloatConst(g_103fa108, &Flzero));
                    break;
                case 0x5008:
                    WvmMakeUnary(0x5f5, g_103fa124, Tuple::MakeFloatConst(g_103fa124, &Flzero));
                    break;
                default:
                    __assume(0);
                }
                WvmMakeReturn(0x621, type);
            }
        }
    }
    WvmMoveTuple(t);
}
