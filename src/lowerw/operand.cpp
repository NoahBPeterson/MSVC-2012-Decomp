// build: /Zc:wchar_t-
// Operand and address lowering helpers in lowerw.obj.
#include "fleet/lowerw_s007.h"

void __fastcall WvmLoAddr(tagFUNC *func, Tuple *t);
void __fastcall WvmLoOperand(tagFUNC *func, Tuple *t);
void __fastcall WvmLoSymbolAddr(Tuple *t);
unsigned char __fastcall WvmLoIndirAddr(tagFUNC *func, Tuple *t, int flag);
tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *sym);
tagSYMBOL *__fastcall WvmLoGetFuncDescrSym(tagSYMBOL *sym, unsigned char flag);
__declspec(noreturn) void __fastcall assert(const unsigned short *text, int code);

struct LowSym {
    char pad0[4];
    void *field_4;
};

// The object in t->field_24 has a pointer at +0x18.
struct OperandDesc {
    char pad0[0x18];
    void *field_18;
};

// @ 0x10184120 forced 0,3/1,2
void __fastcall WvmLoOperandAddr(tagFUNC *func, Tuple *t)
{
    unsigned mask = 1u << t->kind;
    if (mask & 6) {
        OperandDesc *desc = (OperandDesc *)t->field_24;
        if (desc->field_18) {
            WvmLoOperand(func, t);
            return;
        }
    }
    WvmLoAddr(func, t);
}

// @ 0x100ef270 forced 0,1,3,2
Tuple *__fastcall WvmGetIntrinArg(Tuple *t)
{
    Tuple *result = t;
    Tuple *src = t->src;
    if ((1u << src->kind) & 6) {
        OperandDesc *desc = (OperandDesc *)src->field_24;
        // The volatile test keeps the original's cmp against memory and the separate reload of the pointer.
        if (*(void *volatile *)&desc->field_18)
            result = (Tuple *)desc->field_18;
    }
    return result;
}

// @ 0x10184140 forced 0,1,6,8,7/2,5,3,4
void __fastcall WvmLoAddr(tagFUNC *func, Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind > 3) {
        if (kind == 4) {
            LowSym *sym = (LowSym *)SymMakeUserVar((tagSYMBOL *)t->field_24);
            if (t->opcode - 0x505 == 0) {
                WvmLoGetFuncDescrSym((tagSYMBOL *)sym->field_4, 0);
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\lowerw.c", 0x12a6);
            } else {
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\lowerw.c", 0x12ab);
            }
        }
        WvmLoIndirAddr(func, t, 1);
        return;
    }
    WvmLoSymbolAddr(t);
}
