// @ 0x100c3d80 forced 0,1,2,11,17,18,12,16,4,5,19,20,6,7,8,9,13,14,15,3,10/21,22,23,26,27,24,25,28; speed off; counts entry=1000 fill; cse L20#5 off; cse L26#5 off; reg t405 edi
// get_local_base_reg: the base register symbol and displacement of a local-variable operand.
#include "func.h"
#include "context.h"
#include "tuple.h"
#include "symbol.h"
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYM;
class Tuple;


// The barrier keeps a value the compiler would otherwise fold into the test, as the original has it.
static __forceinline int flag7(Tuple *t) { int v = (unsigned char)t->field_42[0] >> 7; _ReadWriteBarrier(); return v; }
static __forceinline bool IsByte(int v) { return v >= -128 && v <= 127; }

// Accessors with their assertion: each use reads the field again, as in the original.
static __forceinline tagFUNC *FuncOf(CContext *s) { __assume(s != 0); return s->func; }
static __forceinline int FrameReg(tagFUNC *f) { __assume(f != 0); return f->frameReg; }

tagSYM *__fastcall get_local_base_reg(Tuple *t, long *out)
{
    tagSYM *base;
    int disp;
    if (t->opcode == 0x4fc) {
        base = t->sym;
        disp = 0;
    } else {
        base = t->indirectSym;
        disp = t->field_38;
    }
    disp += base->offset;

    tagSYM *reg;
    if (base->kind == 5 || base->uses_c->next && flag7(base->uses_c->next))
        reg = FuncOf(&tlsContext)->paramBase;
    else
        reg = FuncOf(&tlsContext)->frameRegister;

    if (FrameReg(tlsContext.func)) {
        int d = disp - tlsContext.func->frameOffset;
        if (disp < -128 || disp > 127 || d >= -128 && d <= 127) {
            reg = &tlsContext.registers[FrameReg(tlsContext.func)];
            disp = d;
        }
    } else if (!(tlsContext.func->flags & 0x80000) && (tlsContext.func->flags_e8 & 0x4000000)
            && !(tlsContext.func->flags_5c & 1)) {
        tagSYM *sp = &tlsContext.registers[6];
        if (reg != sp) {
            int d = disp - tlsContext.func->field_c0;
            if ((disp < -128 || disp > 127) && d >= -128 && d <= 127) {
                disp = d;
                reg = sp;
            }
        }
    }
    if (out)
        *out = disp;
    return reg;
}
