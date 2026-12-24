// build: /O2 /GS
// Functions of mdmisc.obj and lur.obj reconstructed from their disassembly.
#include "tuple.h"
#include "sym.h"

struct tagFUNCDATA;
struct DATABUF;

int __fastcall decode(tagFUNC *func, Tuple *t, char *buf, long, int, tagSYMBOL *, DATABUF *);
unsigned long __fastcall MapOpcode(unsigned long opcode);


extern const int Vex_Opcodes[];
struct tagFUNCSTATE;
extern __declspec(thread) char *tls_113f4;

// The compiler's thread block, with the fields these functions read.
struct tagMOD {
    char gap_0[0x364];
    unsigned char vex;                              // 0x364
};
struct ThreadState {
    char gap_0[0x848];
    tagMOD *module;                                 // 0x850 of the thread block
};
extern __declspec(thread) ThreadState tls_8;

// The function descriptor: the first block of its instruction stream, and
// the register slot the lowering keeps there.
struct tagBLOCK {
    char gap_0[0x1c];
    Tuple *first;                                   // 0x1c
};
struct tagFUNCDATA {
    tagBLOCK *blocks;                               // 0x00
};
struct tagFUNC {
    char gap_0[8];
    tagFUNCDATA *field_8;                            // 0x08
    char gap_c[0x74 - 0xc];
    char *field_74;                                 // 0x74
};

static __forceinline unsigned long MapOpcodeInline(unsigned long opcode)
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (state->module->vex && opcode - 1 <= 0x4f3)
        opcode = Vex_Opcodes[opcode];
    return opcode;
}

// Whether the target is the address of a label.
static __forceinline bool IsLabel(Tuple *src)
{
    __assume(src != 0);
    return src->kind == 4 && src->sym->kind == 3;
}

static __forceinline bool HasOpcode(Tuple *t, unsigned long opcode)
{
    return *(volatile int *)&t->opcode == opcode;
}

// @ 0x100c0780 forced 0,1,2,4,5,6,7,8,9,10,11,12,21,22,23,24,26,27,28,25,3,15,16,17,18,19,20,31,30,32,33/13,14,29,34; conv ?decode@@YIHPAUtagFUNC@@PAVTuple@@PADJHPAUtagSYMBOL@@PAUDATABUF@@@Z dead=0; counts entry=1000 fill @3=1 @4=5 L4=1/1000 L5=1/10 L6=1/50 L25=100/1 L27=1/5 L30=1/50 L30#2=1000/1 v@1=1:3,2:7,4:8,6:9,8:10,9:10000,10:6,11:4; frame align pad; reg s24 ecx; reg _state$1 ecx; reg _size$1 edx; reg t380 eax
void __fastcall MdPrepAdjustBranchLength(tagFUNC *func)
{
    char buf[0x40];
    char *saved = func->field_74;
    for (Tuple *t = func->field_8->blocks->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            if (t->kind == 0x11 && IsLabel(t->src)) {
                if (HasOpcode(t, 0xff))
                    t->opcode = MapOpcode(0x100);
                else if (HasOpcode(t, 0x103))
                    t->opcode = MapOpcode(0x107);
            }
            unsigned long op = t->opcode;
            switch ((unsigned long)t->opcode) {
            case 0x7e: t->opcode = MapOpcode(0x13b); break;
            case 0x80: t->opcode = MapOpcode(0x1d4); break;
            case 0x81: t->opcode = MapOpcode(0x1fd); break;
            case 0x82: t->opcode = MapOpcode(0x212); break;
            case 0x141: t->opcode = MapOpcode(0x13d); break;
            default: op = 0x4f6; break;
            }
            unsigned long mapped = t->opcode;
            int size = decode(func, t, buf, 0, 0, 0, 0);
            t->opcode = MapOpcodeInline(mapped);
            ((char &)t->field_24) = (char)size;
            if (op != 0x4f6)
                t->opcode = MapOpcode(op);
        } else if (t->kind == KIND_LABEL) {
            ((char &)t->field_24) = 0;
            int c = ((tagSYM *)t->indirectSym)->field_35[0];
            if (c == 0x54 || c == 0x55)
                func->field_74 = tls_113f4 + 0x258;
        }
    }
    func->field_74 = saved;
}
