// build: /O2 /GS
// Functions of mdmisc.obj and lur.obj reconstructed from their disassembly.
#include "tuple.h"
#include "sym.h"
#include "accessors.h"

CHECKED_READ(opcode)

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

// Which of the short jumps and calls the opcodes 0x83 to 0x140 are not.
static __forceinline bool IsLabel(Tuple *src)
{
    __assume(src != 0);
    return src->kind == 4 && src->sym->kind == 3;
}

static __forceinline bool HasOpcode(Tuple *t, unsigned long opcode)
{
    return *(volatile int *)&t->opcode == opcode;
}

static __forceinline unsigned long Same(unsigned long v)
{
    __assume(v < 0x4f7);
    return v;
}

static __forceinline bool InMiddle(unsigned long op)
{
    if (op < 0x83)
        return false;
    if (op >= 0x141)
        return false;
    return true;
}

// @ 0x100c0780 open 84% regalloc: 90% with conv of decode dead 0, a guessed profile and size in edx; left are the slot of the saved pointer, the copy of the opcode the switch uses and the order of its tests
void __fastcall MdPrepAdjustBranchLength(tagFUNC *func)
{
    char buf[0x44];
    char *saved = func->field_74;
    for (Tuple *t = func->field_8->blocks->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            if (t->kind == 0x11 && IsLabel(t->src)) {
                if (HasOpcode(t, 0xff))
                    t->opcode = MapOpcode(0x100);
                else if (HasOpcode(t, 0x103))
                    t->opcode = MapOpcode(0x107);
            }
            unsigned long op = t->opcode, which = Same(op);
            if (InMiddle(which)) {
                op = 0x4f6;
            } else {
                switch (which) {
                case 0x7e: t->opcode = MapOpcode(0x13b); break;
                case 0x80: t->opcode = MapOpcode(0x1d4); break;
                case 0x81: t->opcode = MapOpcode(0x1fd); break;
                case 0x82: t->opcode = MapOpcode(0x212); break;
                case 0x141: t->opcode = MapOpcode(0x13d); break;
                default: op = 0x4f6; break;
                }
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
