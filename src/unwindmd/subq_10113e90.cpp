// build: /Zc:wchar_t-
// @ 0x10113e90 forced 0,9,10,11,15,20,21,22,24,25,27,28,29,16,17,1,5,6,14,8,7,26,30,31,32,35,2,3,4/36,33,34,18,19,12,13,23; counts entry=1000 fill; speed off; reg _reg$1 eax; reg s30 ecx
#include "tuple.h"

struct tagSEGDSCR;
struct tagSYM {
    char field_0[8];
    unsigned char kind;            // 0x08
    char field_9[3];
    char field_c[0x14];
    unsigned field_20;             // 0x20
    char field_24[0x40];
};
struct tagFUNC {
    char field_0[0xac];
    long savedRegs;                // 0xac
};
struct tagWRAPRGN {
    char field_0[0x2c];
    union {
        unsigned short field_2c;
        struct {
            unsigned char field_2c_low;
            unsigned char field_2d; // 0x2d
        };
    };
    unsigned char slots;           // 0x2e
    char field_2f[0xd];
    Tuple *ops[4];                 // 0x3c
    unsigned char count;           // 0x4c
    char field_4d[0xb];
};
struct RegisterEntry {
    char field_0[0x2c];
    unsigned field_2c;             // 0x2c
    char field_30[0x34];
};
extern __declspec(thread) RegisterEntry *tls_113f4;
int __fastcall UWInsertUnwindOpcode(tagFUNC *func, Tuple *t, tagWRAPRGN *wrap, int a, int b);
void __fastcall UWEmitEarlyUnwind(tagFUNC *func, tagWRAPRGN *wrap, int arg);
__declspec(noreturn) void __fastcall assert(const unsigned short *file, int line);

static __forceinline unsigned char SizeOf(Tuple *t)
{
    unsigned char size = (unsigned char)t->field_24;
    __assume(t != 0);
    return size;
}

// The bit a register has in tagFUNC::savedRegs.
static __forceinline unsigned SavedRegIndex(unsigned number)
{
    return tls_113f4[number].field_2c + (number > 16 ? 16 : 0);
}

static __forceinline bool IsSavedReg(tagFUNC *func, Tuple *t)
{
    if (t->kind != 1)
        return false;
    tagSYM *reg = t->reg;
    return reg && reg->kind == 1 && (func->savedRegs & (1 << SavedRegIndex(reg->field_20)));
}

// Builds a region's unwind codes from the tuples between the branch and the
// end of the prologue.
int __fastcall UWBuildUnwindCodes(tagFUNC *func, tagWRAPRGN *wrap, tagSEGDSCR *seg, Tuple *t)
{
    int result = 0;
    int early = 0;
    int last = 0;
    unsigned offset = 0;
    Tuple *node;
    for (node = t->next; node; node = node->next) {
        unsigned opcode = node->opcode;
        if (opcode == 0x595)
            break;
        if (opcode == 0x59f) {
            if (wrap->slots)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\unwindmd.c", 0x461);
            result = 1;
            break;
        }
        if ((node->flags & TUPLE_IS_INSTR) && opcode != 0 && opcode < 0x4f5) {
            offset += SizeOf(node);
            if ((opcode == 0x7e || opcode == 0x141) && IsSavedReg(func, node->src)) {
                UWEmitEarlyUnwind(func, wrap, offset - SizeOf(node));
                early = 1;
            } else {
                int inserted = UWInsertUnwindOpcode(func, node, wrap, offset, 0);
                if (!early)
                    last = offset;
                else if (inserted)
                    assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\unwindmd.c", 0x48a);
            }
        }
    }
    for (int i = 0; i < wrap->count; i++)
        UWInsertUnwindOpcode(func, wrap->ops[i], wrap, offset, 1);
    wrap->count = 0;
    if (node && wrap->slots)
        wrap->field_2d = (unsigned char)last;
    else {
        wrap->field_2d = 0;
        wrap->slots = 0;
    }
    return result;
}
