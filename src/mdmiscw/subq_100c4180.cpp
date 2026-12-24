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

// The short form of a branch. 0x6ae is tested ahead of the range of the others, as in the original.
static __forceinline unsigned long ShortBranch(unsigned long n)
{
    if (n != 0x6ae) {
        if (n > 0x6ae)
            return n;
        switch (n) {
        case 0x627: return 0x63f;
        case 0x628: return 0x640;
        case 0x629: return 0x641;
        case 0x62a: return 0x634;
        case 0x62b: return 0x635;
        case 0x62c: return 0x636;
        case 0x62d: return 0x637;
        case 0x62e: return 0x638;
        case 0x62f: return 0x63a;
        case 0x630: return 0x63b;
        case 0x631: return 0x63c;
        case 0x632: return 0x63d;
        case 0x633: return 0x63e;
        }
        return n;
    }
    return 0x6af;
}

// @ 0x100c4180 forced 0,1,2,3,25,28,29,26,27,4,5,6,7,8,9,10,24,11,12,23,14,18,22,19,13,21,15,16,20,17; reg _src$1 edx; shrinkwrap off; frame align pad
void __fastcall WvmMdPrepAdjustBranchLength(tagFUNC *f)
{
    char buf[0x40];                                 // The 4 bytes the frame has over this are padding.
    for (Tuple *t = (*f->field_8)->first; t != 0; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            if (t->kind == 0x11) {
                unsigned long n = t->opcode;
                Tuple *src = t->src;
                if (src->kind == 4 && ((tagSYM *)src->field_24)->field_34 == 3)
                    t->opcode = (int)MapOpcode(ShortBranch(n));
            }
            *(unsigned char *)&t->field_24 = (unsigned char)WvmDecode(t, buf, 0, 0, 0);
        } else if (t->kind == KIND_LABEL) {
            *(unsigned char *)&t->field_24 = 0;
        }
    }
}
