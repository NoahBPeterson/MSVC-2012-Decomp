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

unsigned char __fastcall FPMOperationIsAllowed(int op);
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

// @ 0x1007a910 open 87% regalloc: with counts entry=1000 fill L4#1=10/1 L14#1=10/1 L17#1=10/1 L25#1=1000/1 L28#1=1000/1 L31#1=1/1000, speed off, shrinkwrap off, frame align pad and reg t537 ebx; _entry$1 edx; _index$1 esi; _d$1 eax; _e$1#1 edi; _e$1#2 eax; _p$1 esi; _p$2 esi; spill _result$1 nearly all instructions are the original's; left are the index of the 0x529 case in eax, the zero loaded again into ebx (push 0, pop ebx), mov al, bl at the shared exit, and the block order
unsigned char __fastcall WpaAnalyzeConstInfo(Tuple *t, tagWPACONSTINFO *info, int force)
{
    unsigned char result = 0;
    Tuple *dst = t->dst;
    if (!dst)
        return result;
    if (!IsRegOrSym(dst) && !IsMemory(dst))
        return result;
    if (dst->kind == 1) {
        tagSYM *reg = (tagSYM *)dst->reg;
        if (reg && reg->kind == 1 && (RegAttrib[reg->flags] & 4))
            return result;
    }
    unsigned index = (unsigned)dst->field_14 >> 2;
    if (!index)
        return result;
    tagWPACONSTINFO *entry = &info[index];
    if (entry->kind != 0)
        return result;
    if (!force && ((tagSYM *)dst->sym)->info->symbol)
        return 0;
    switch (t->opcode) {
    case 0x529: {
        Tuple *p = t->src;
        Tuple *d = ((TupleView *)p)->definition;
        if (!d)
            return result;
        tagWPACONSTINFO *e = &info[(unsigned)d->field_14 >> 2];
        if (e->kind == 0)
            return result;
        unsigned char differs = 0;
        for (p = p->next; p && !differs; p = p->next) {
            Tuple *d2 = ((TupleView *)p)->definition;
            if (!d2) {
                differs = 1;
                break;
            }
            differs = WpaEqualConstInfo(e, &info[(unsigned)d2->field_14 >> 2]) == 0;
        }
        if (differs)
            return result;
        *entry = *e;
        return 1;
    }
    case 0x50d:
    case 0x510:
    case 0x517:
        break;
    default:
        return result;
    }
    Tuple *src = t->src;
    if (IsRegOrSym(src) || IsMemory(src)) {
        int skipDef = 0;
        if (src->kind == 1) {
            tagSYM *reg = (tagSYM *)src->reg;
            if (reg && reg->kind == 1 && (RegAttrib[reg->flags] & 4))
                skipDef = 1;
        }
        if (!skipDef && ((TupleView *)src)->definition) {
            unsigned i = (unsigned)((TupleView *)src)->definition->field_14 >> 2;
            if (i) {
                tagWPACONSTINFO *e = &info[i];
                if (e->kind != 0) {
                    *entry = *e;
                    return 1;
                }
            }
        }
    }
    if (src->kind == 7) {
        entry->kind = 1;
        entry->integer = *(long long *)&src->field_28;
        result = 1;
    }
    if (Read_kind(src) == 8 && FPMOperationIsAllowed(0x14)) {
        info[index].kind = 2;
        s_realt *r = (s_realt *)getmem(5, sizeof(s_realt));
        *r = *(s_realt *)&src->sym;
        info[index].real = r;
        return 1;
    }
    if (Read_kind(src) == 4 && src->sym) {
        entry->kind = 3;
        entry->key = src->field_24;
        return 1;
    }
    if (Read_kind(src) == 3) {
        tagSYM *sym = (tagSYM *)src->sym;
        if (sym && sym->info->field_10 == 0 && sym->info->symbol && WpaSymIsGlobal(sym)) {
            entry->kind = 4;
            entry->key = sym->field_4;
            return 1;
        }
    }
    return result;
}
