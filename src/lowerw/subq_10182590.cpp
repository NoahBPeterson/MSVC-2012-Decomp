// @ 0x10182590 forced 0,1,2,12,13,52,53,3,4,5,6,11,51,7,9/8,10,14,15,16,17,18,19,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,20,21; frame align pad; reg t edi; prio t first; reg f ebx; prio f first; reg odd ebx; prio odd first; reg s edx; reg align bl
// Lowering of the MSIL exception instructions (?WvmLoExcept@@YIXPAUtagFUNC@@PAVTuple@@@Z), lowerw.obj.
#include "symbol.h"
#include "accessors.h"

struct tagFUNC;
struct tagSYMBOL;




extern TupleType g_103f99c4;
extern TupleType g_103fa130;
extern TupleType g_103fa12c;
extern TupleType g_103fa128;
extern TupleType g_103fa118;
extern TupleType g_103fa10c;

CHECKED_READ(src)
CHECKED_READ(kind)
CHECKED_READ(field_1c)
CHECKED_READ(field_3c_u8)
CHECKED_READ(sym)
CHECKED_READ(def)

void __fastcall WvmMakeReturn(unsigned long, TupleType);
Tuple *__fastcall WvmMakeInstr(unsigned long, TupleType);
Tuple *__fastcall WvmMakeUnary(unsigned long, TupleType, Tuple *);
void __fastcall WvmMakeStackAdjust(int);
void __fastcall WvmLoOperand(tagFUNC *, Tuple *);
void __fastcall WvmLoIntrin(tagFUNC *, Tuple *);
unsigned char __fastcall WvmLoIndirAddr(tagFUNC *, Tuple *, int);
Tuple *__fastcall WvmMakeIndirLoadStore(TupleType, unsigned char, int, int);
void __fastcall WvmLoSymbolAddr(Tuple *);
unsigned char __fastcall WvmSymRequiresIndir(tagSYM *);

// The original reads the operand and the definition again every time.
static __forceinline Tuple *SrcOf(Tuple *t)
{
    return *(Tuple *volatile *)&t->src;
}

static __forceinline Tuple *DefOf(tagSYM *sym)
{
    return *(Tuple *volatile *)&sym->def;
}

static __forceinline int IsSymbolKind(Tuple *t)
{
    int bit = (1 << Read_kind(t)) & 6;
    __assume(bit <= 6);
    return bit;
}

void __fastcall WvmLoExcept(tagFUNC *f, Tuple *t)
{
    switch (t->opcode) {
    case 0x580:
        if (t->src == 0) {
            WvmMakeReturn(0x6ad, g_103f99c4);
            return;
        }
        // fall through
    case 0x574:
        WvmLoOperand(f, t->src);
        WvmMakeReturn(0x6ac, g_103f99c4);
        return;
    case 0x577: {
        if (Read_src(t) == 0)
            return;
        unsigned base = Read_src(t)->type.BaseType();
        if (!((base == 6 || base == 7) &&
              (Read_kind(Read_src(t)) == 6 ||
               (Read_kind(Read_src(t)) == 2 &&
                WvmSymRequiresIndir(Read_sym(Read_src(t))))))) {
            if (Read_src(t) != 0)
                WvmLoOperand(f, Read_src(t));
            return;
        }
        unsigned char align;
        Tuple *s = Read_src(t);
        unsigned size = (unsigned short)s->type.bits & 0xfff;
        int volat = (s->operandFlags >> 8) & 1;
        if (s->kind == 2) {
            WvmLoSymbolAddr(s);
            align = Read_sym(Read_src(t))->alignment;
        } else {
            Tuple *ix = Read_src(s);
            tagSYM *sym;
            if (ix != 0 && IsSymbolKind(ix) && (sym = Read_sym(SrcOf(s)), DefOf(sym) != 0) &&
                Read_kind(DefOf(sym)) == 0x12) {
                WvmLoIntrin(f, DefOf(sym));
                align = Read_field_3c_u8(Read_src(t));
            } else {
                align = WvmLoIndirAddr(f, s, 1);
            }
        }
        for (; size >= 8; size -= 8) {
            if (size > 8)
                WvmMakeInstr(0x670, g_103f99c4);
            WvmMakeIndirLoadStore(g_103fa128, align, volat, 1);
            if (size > 8) {
                WvmMakeInstr(0x671, g_103f99c4);
                WvmMakeInstr(0x600, g_103fa10c);
                WvmMakeInstr(0x60e, g_103fa10c);
            }
        }
        if (size >= 4) {
            if (size > 4)
                WvmMakeInstr(0x670, g_103f99c4);
            WvmMakeIndirLoadStore(g_103fa10c, align, volat, 1);
            if (size > 4) {
                WvmMakeInstr(0x671, g_103f99c4);
                WvmMakeInstr(0x5fc, g_103fa10c);
                WvmMakeInstr(0x60e, g_103fa10c);
            }
            size -= 4;
        }
        if (size >= 2) {
            unsigned odd = size & 1;
            if (odd)
                WvmMakeInstr(0x670, g_103f99c4);
            WvmMakeIndirLoadStore(g_103fa12c, align, volat, 1);
            if (odd) {
                WvmMakeInstr(0x671, g_103f99c4);
                WvmMakeInstr(0x5fa, g_103fa10c);
                WvmMakeInstr(0x60e, g_103fa10c);
            }
            size -= 2;
        }
        if (size != 0)
            WvmMakeIndirLoadStore(g_103fa130, align, volat, 1);
        return;
    }
    case 0x584:
        WvmLoOperand(f, t->src);
        WvmMakeInstr(0x675, t->src->type);
        return;
    case 0x585:
        WvmMakeInstr(0x676, g_103f99c4);
        return;
    default:
        // The callee never reads its argument; the original leaves f in ecx.
        WvmMakeStackAdjust((int)f);
        if (t->dst == 0) {
            WvmMakeInstr(0x671, g_103f99c4);
            return;
        }
        if (t->src != 0)
            WvmMakeUnary(0x6a2, g_103fa118, t->src);
        return;
    }
}
