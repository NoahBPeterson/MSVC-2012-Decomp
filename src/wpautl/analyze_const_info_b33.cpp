// build: ltcg
// WpaAnalyzeConstInfo of wpautl.obj: the constant that a tuple gives its destination, if it is the same on every path.
#include "tuple.h"
#include "accessors.h"
CHECKED_READ(kind)

extern const unsigned long RegAttrib[];

// A constant in the x87 format: 12 bytes, so nothing in it is 8-aligned.
#pragma pack(push, 4)
struct s_realt {
    double value;
    short field_8, precision;
};
#pragma pack(pop)

struct tagWPACONSTINFO {
    unsigned char kind;         // 1: integer, 2: real, 3 and 4: a symbol
    char field_1[7];
    union {
        __int64 integer;
        s_realt *real;
        unsigned key;
    };
};

struct tagSYMBOL {
    char field_0[0x36];
    unsigned char flags;
};

struct SymbolInfo {
    int field_0;
    tagSYMBOL *symbol;          // 0x04
    char field_8[8];
    int field_10;               // 0x10
};

struct tagSYM {
    char field_0[4];
    int field_4;                // 0x04
    unsigned char kind;         // 0x08
    char field_9[3];
    SymbolInfo *info;           // 0x0c
    char field_10[0x10];
    unsigned flags;             // 0x20
};

// The tuple's word at 0x18, which tuple.h does not name.
struct TupleView {
    char field_0[0x18];
    Tuple *definition;          // 0x18
};

enum FPMOperation { FPM_14 = 0x14 };
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation op);
int __fastcall WpaEqualConstInfo(tagWPACONSTINFO *a, tagWPACONSTINFO *b);
char *__fastcall getmem(unsigned pool, unsigned size);

// The function matched in src/wpautl/symbols.cpp. Its body stands here because the caller relies on ecx and edx across
// the call: the compiler has seen that only eax changes.
__declspec(noinline) int __fastcall WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->info->symbol;
    return symbol && (symbol->flags & 0x20);
}

// The two kinds of operand: a register or a symbol (1 and 2), and memory (5 and 6). The second shifts by a signed kind,
// so the compiler does not share the shift. Returning the mask itself keeps `and` instead of `test`.
static __forceinline int IsRegOrSym(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned IsMemory(Tuple *t)
{
    unsigned mask = (1u << (signed char)t->kind) & 0x60;
    if (!mask)
        return 0;
    return mask;
}

// By value: the original loads both halves before it stores them.
static __forceinline long long Read_value(Tuple *t) { return *(long long *)&t->field_28; }

// A register whose RegAttrib entry has bit 2 set: the function gives up on it. (The helper and its name are ours.)
static __forceinline int IsUntrackedReg(Tuple *t)
{
    if (t->kind != 1)
        return 0;
    tagSYM *reg = (tagSYM *)t->reg;
    return reg && reg->kind == 1 && (RegAttrib[reg->flags] & 4);
}

// One exit for every path but the symbol test: with a `return result` at the end only, each path that reaches it gets a
// 1, the zero register or the variable's slot, as in the original. An early `return result` comes out as a literal 0.
// @ 0x1007a910 forced 0,1,3,4,5,7,8,9,12,13,14,15,55,57,28,30,34,35,36,38,40,44,49,56,29,31,32,16,17,18,19,20,21,22,24,25,26,39,50,51,52,53,54,47,48,2~,6~,10,11,41,43,45,46,37,27,23/33,42; frame align pad
unsigned char __fastcall WpaAnalyzeConstInfo(Tuple *t, tagWPACONSTINFO *info, int force)
{
    unsigned char result = 0;
    Tuple *dst = t->dst;
    if (dst && (IsRegOrSym(dst) || IsMemory(dst)) && !IsUntrackedReg(dst)) {
        unsigned index = (unsigned)dst->field_14 >> 2;
        if (index) {
            tagWPACONSTINFO *entry = &info[index];
            if (entry->kind == 0) {
                if (!force && ((tagSYM *)dst->sym)->info->symbol)
                    return 0;
                switch (t->opcode) {
                case 0x529: {
                    Tuple *p = t->src;
                    Tuple *d = ((TupleView *)p)->definition;
                    if (d) {
                        unsigned first = (unsigned)d->field_14 >> 2;
                        if (info[first].kind != 0) {
                            unsigned char differs = 0;
                            for (p = p->next; p && !differs; p = p->next) {
                                Tuple *d2 = ((TupleView *)p)->definition;
                                if (!d2) {
                                    differs = 1;
                                    break;
                                }
                                differs = WpaEqualConstInfo(&info[first], &info[(unsigned)d2->field_14 >> 2]) == 0;
                            }
                            if (!differs) {
                                *entry = info[first];
                                result = 1;
                            }
                        }
                    }
                    break;
                }
                case 0x50d:
                case 0x510:
                case 0x517: {
                    Tuple *src = t->src;
                    if ((IsRegOrSym(src) || IsMemory(src)) && !IsUntrackedReg(src) && ((TupleView *)src)->definition) {
                        unsigned i = (unsigned)((TupleView *)src)->definition->field_14 >> 2;
                        if (i && info[i].kind != 0) {
                            *entry = info[i];
                            result = 1;
                            break;
                        }
                    }
                    if (src->kind == 7) {
                        entry->kind = 1;
                        entry->integer = Read_value(src);
                        result = 1;
                    }
                    if (Read_kind(src) == 8 && FPMOperationIsAllowed(FPM_14)) {
                        info[index].kind = 2;
                        s_realt *r = (s_realt *)getmem(5, sizeof(s_realt));
                        *r = *(s_realt *)&src->sym;
                        info[index].real = r;
                        result = 1;
                    } else if (Read_kind(src) == 4) {
                        if (src->sym) {
                            entry->kind = 3;
                            entry->key = src->field_24;
                            result = 1;
                        }
                    } else if (Read_kind(src) == 3) {
                        tagSYM *sym = (tagSYM *)src->sym;
                        if (sym && sym->info->field_10 == 0 && sym->info->symbol && WpaSymIsGlobal(sym)) {
                            entry->kind = 4;
                            entry->key = sym->field_4;
                            result = 1;
                        }
                    }
                    break;
                }
                }
            }
        }
    }
    return result;
}
