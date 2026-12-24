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

// By value: the original loads both halves before it stores them.
static __forceinline long long Read_value(Tuple *t) { return *(long long *)&t->field_28; }

// @ 0x1007a910 open 91% regalloc: with counts entry=1000 fill L34#1=100/0, speed off, shrinkwrap off, frame align pad and reg _d$1 eax; _i$1 eax; _e$1 eax; _index$1#1 esi; _index$1#2 ecx; _entry$1#1 edx, registers, frame and instructions are the original's but for two places, the block order apart: the early exit has mov al, bl (ours xor al, al; copyprop L99#1 off gives it, but then the index of the 0x529 case moves from eax to edi), and the original loads the zero into ebx again (push 0, pop ebx) after the test of the source's entry
unsigned char __fastcall WpaAnalyzeConstInfo(Tuple *t, tagWPACONSTINFO *info, int force)
{
    unsigned char result = 0;
    // The original has two exits that return the result: this loop's end, for a tuple that is no candidate, and the one
    // after the switch.
    do {
        Tuple *dst = t->dst;
        if (!dst)
            break;
        if (!IsRegOrSym(dst) && !IsMemory(dst))
            break;
        if (dst->kind == 1) {
            tagSYM *reg = (tagSYM *)dst->reg;
            if (reg && reg->kind == 1 && (RegAttrib[reg->flags] & 4))
                break;
        }
        unsigned index = (unsigned)dst->field_14 >> 2;
        if (!index)
            break;
        tagWPACONSTINFO *entry = &info[index];
        if (entry->kind != 0)
            break;
        if (!force && ((tagSYM *)dst->sym)->info->symbol)
            return 0;
        switch (t->opcode) {
        case 0x529: {
            Tuple *p = t->src;
            Tuple *d = ((TupleView *)p)->definition;
            if (!d)
                continue;
            unsigned first = (unsigned)d->field_14 >> 2;
            if (info[first].kind == 0)
                continue;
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
                entry->integer = Read_value(src);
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
            break;
        }
        default:
            continue;
        }
        return result;
    } while (0);
    return result;
}
