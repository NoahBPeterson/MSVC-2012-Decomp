// Lowering for managed code (lowerw.obj): the exit of a function, which needs a return instruction before it.
// build: /Zc:wchar_t-
#include "managed.h"

extern s_realt Flzero;
extern TupleType g_103fa108;

TupleType p2type(unsigned kind, unsigned long size, unsigned short, unsigned short);
int MscHasStructParam(int storageClass, TupleType, unsigned long size);
int WvmFuncReturnsByRef(tagSYMBOL *);
void WvmMakeReturn(unsigned long, TupleType);

// @ 0x101819c0 open 84%
void WvmLoExit(tagFUNC *func, Tuple *t)
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);                   // keeps the address as a value of its own
    if ((state->field_dcec || t->prev->opcode != 0x528) && !WvmFuncReturnsByRef(func->symbol)) {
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
                WvmPromoteStructTemp(tmp, symbol->function->signature);
                WvmMakeUnary(0x5c8, type, tmp);
                WvmMakeReturn(0x621, type);
            } else if (kind == 0xc) {
                WvmMakeInstr(0x603, g_103fa120);
                WvmMakeReturn(0x621, g_103fa120);
            } else if (kind != 0xe) {
                unsigned long size = symbol->returnSize;
                TupleType type;
                type = p2type(kind, size, 0, 0);
                if (MscHasStructParam(symbol->flags & 0x1c, type, size))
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
