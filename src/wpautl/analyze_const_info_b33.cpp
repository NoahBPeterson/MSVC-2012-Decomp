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

// Copies a constant that is known and says so. The answer is what the original tests: its zero is set again there.
static __forceinline int CopyKnown(tagWPACONSTINFO *to, tagWPACONSTINFO *from)
{
    if (from->kind == 0)
        return 0;
    *to = *from;
    return 1;
}

// @ 0x1007a910 open 94% regalloc: with counts entry=1000 fill L31#1=100/0; speed off; shrinkwrap off; frame align pad; reg _d$1 eax; reg _i$1 eax; reg _index$1#1 esi; reg _index$1#2 ecx; reg _entry$1#1 edx; spill _result$1; copyprop L5#3, L7#3, L11#2, L15#3, L18#2, L26#3 and L93#1 off the registers, frame and instructions are the original's but for one exit: the return after the test of the first source's entry goes to the xor al, al of the symbol test's return, where the original goes to the mov al, bl of the other early returns; copyprop L29#3 off gives that exit, but then the index of the first source's entry is computed in edi with an add, not in eax with a lea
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
        unsigned first = (unsigned)d->field_14 >> 2;
        if (info[first].kind == 0)
            return result;
        unsigned char differs = 0;
        for (p = p->next; p && !differs; p = p->next) {
            Tuple *d2 = ((TupleView *)p)->definition;
            if (!d2) {
                differs = 1;
                break;
            }
            differs = WpaEqualConstInfo(&info[first], &info[(unsigned)d2->field_14 >> 2]) == 0;
        }
        if (differs)
            break;
        *entry = info[first];
        return 1;
    }
    case 0x50d:
    case 0x510:
    case 0x517: {
        Tuple *src = t->src;
        if (IsRegOrSym(src) || IsMemory(src)) {
            int skipDef = 0;
            if (src->kind == 1) {
                tagSYM *reg = (tagSYM *)src->reg;
                if (reg && reg->kind == 1 && (RegAttrib[reg->flags] & 4))
                    skipDef = 1;
            }
            int known = 0;
            if (!skipDef && ((TupleView *)src)->definition) {
                unsigned i = (unsigned)((TupleView *)src)->definition->field_14 >> 2;
                if (i)
                    known = CopyKnown(entry, &info[i]);
            }
            if (known)
                return 1;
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
            return 1;
        }
        if (Read_kind(src) == 4) {
            if (src->sym) {
                entry->kind = 3;
                entry->key = src->field_24;
                return 1;
            }
        } else if (Read_kind(src) == 3) {
            tagSYM *sym = (tagSYM *)src->sym;
            if (sym && sym->info->field_10 == 0 && sym->info->symbol && WpaSymIsGlobal(sym)) {
                entry->kind = 4;
                entry->key = sym->field_4;
                return 1;
            }
        }
        break;
    }
    default:
        return result;
    }
    return result;
}
