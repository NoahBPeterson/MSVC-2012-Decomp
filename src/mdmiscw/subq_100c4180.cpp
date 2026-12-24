// @ 0x100c4180 open 97% layout: the profiled build moved the WvmDecode block, the MapOpcode call block and the epilogue differently and tests 0x6ae before the range; the saved registers are pushed in another order (esi first, the original ebx first)
// build: /GS
// WvmMdPrepAdjustBranchLength: every branch goes to its short form first; each
// instruction's encoded length is cached in the tuple.
#include "tuple.h"

struct DATABUF;
struct tagSYM {
    char field_0[0x34];
    unsigned char field_34; // 0x34
};
struct tagBLOCK;
struct tagFUNC {
    char field_0[8];
    tagBLOCK **field_8;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};

int WvmDecode(Tuple *, char *, long, int, DATABUF *);
unsigned long MapOpcode(unsigned long);

void __fastcall WvmMdPrepAdjustBranchLength(tagFUNC *f)
{
    char buf[0x48];
    for (Tuple *t = (*f->field_8)->first; t != 0; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            if (t->kind == 0x11) {
                Tuple *src = t->src;
                if (src->kind == 4 && ((tagSYM *)src->field_24)->field_34 == 3) {
                    unsigned long n = t->opcode;
                    switch (n) {
                    case 0x627: n = 0x63f; break;
                    case 0x628: n = 0x640; break;
                    case 0x629: n = 0x641; break;
                    case 0x62a: n = 0x6af; break;
                    case 0x62b: n = 0x635; break;
                    case 0x62c: n = 0x63a; break;
                    case 0x62d: n = 0x63e; break;
                    case 0x62e: n = 0x63b; break;
                    case 0x62f: n = 0x634; break;
                    case 0x630: n = 0x63d; break;
                    case 0x631: n = 0x636; break;
                    case 0x632: n = 0x637; break;
                    case 0x633: n = 0x63c; break;
                    case 0x6ae: n = 0x638; break;
                    }
                    t->opcode = (int)MapOpcode(n);
                }
            } else {
                *(unsigned char *)&t->field_24 = (unsigned char)WvmDecode(t, buf, 0, 0, 0);
            }
        } else if (t->kind == KIND_LABEL) {
            *(unsigned char *)&t->field_24 = 0;
        }
    }
}
