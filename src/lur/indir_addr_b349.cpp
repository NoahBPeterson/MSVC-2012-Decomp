// build: ltcg
// Lowering an operand of managed code: pushing the address it stands for (lowerw.obj).
#include "accessors.h"

struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;

class TupleType {
public:
    unsigned bits;                          // bits 0..11: the size, 12..16: the base type
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // 0x04
    unsigned long opcode;                   // 0x08
    unsigned char kind;                     // 0x0c
    unsigned char flags;                    // 0x0d; 0x80: unaligned
    unsigned char field_e, condition;
    TupleType type;                         // 0x10
    char field_14[4];
    Tuple *prev;                            // 0x18
    unsigned operandFlags;                  // 0x1c; 0x100: volatile
    char field_20[4];
    union { tagSYM *sym; tagSYMBOL *symbol; };  // 0x24
    char field_28[8];
    Tuple *src;                             // 0x30: an address: the base
    Tuple *dst;                             // 0x34: an address: the index
    int offset;                             // 0x38
    unsigned char field_3c;                 // 0x3c
    char field_3d[0xb];
    unsigned short intrinsic;               // 0x48

    static void ChangeToExtract(Tuple *);
    static void SetKind(Tuple *, unsigned char);
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *MakeIntConst(TupleType, __int64);
};

struct tagSYM {
    TupleType type;                         // 0x00
    tagSYMBOL *symbol;                      // 0x04
    unsigned char kind;                     // 0x08
    char field_9[0xf];
    Tuple *def;                             // 0x18: the only instruction that sets it
};

extern TupleType g_103fa118, g_103f99c4;

void WvmLoOperand(tagFUNC *, Tuple *);
void WvmLoLoadSym(Tuple *);
void WvmLoIntConst(Tuple *);
void WvmLoIntrin(tagFUNC *, Tuple *);
Tuple *WvmMakeInstr(unsigned long, TupleType);
Tuple *WvmMakeUnary(unsigned long, TupleType, Tuple *);
unsigned char WvmSymRequiresIndir(tagSYM *);

// The original reads the member again each time.
static __forceinline Tuple *Read_def(tagSYM *sym)
{
    return *(Tuple *volatile *)&sym->def;
}
CHECKED_READ(kind)
CHECKED_READ(intrinsic)

static __forceinline int In(unsigned char kind, int kinds)
{
    signed char shift = kind;
    int bit = 1 << shift;
    __assume(bit > 0);
    int found = bit & kinds;
    __assume(found >= 0);
    return found;
}

static __forceinline bool IsKind(tagSYM *sym, unsigned char kind)
{
    return *(volatile unsigned char *)&sym->kind == kind;
}

// Is this symbol set by the given intrinsic?
static __forceinline bool IsSetBy(tagSYM *sym, int intrinsic)
{
    return Read_kind(Read_def(sym)) == 0x12 && Read_intrinsic(Read_def(sym)) == intrinsic;
}

static __forceinline int IsRegister(Tuple *t)
{
    return t != 0 && In(t->kind, 6);
}

// ChangeToExtract leaves ecx alone, which the caller below relies on. Its body is the matched one (0x1015a920,
// tuple/operands.cpp); SetKind (0x10148220) constructs the operand again as another class, here it sets the kind alone.
__declspec(noinline) void Tuple::SetKind(Tuple *t, unsigned char kind)
{
    t->kind = kind;
}
__declspec(noinline) void Tuple::ChangeToExtract(Tuple *t)
{
    SetKind(t, t->kind == 3 ? 2 : 6);
}

// @ 0x10184170 forced 0,1,2,3,4,5,6,13,14,20,21,43,30,31,32,35,36,22,23,24,25,26,27,29/7,8,9,10,11,12,15,16,17,18,19,28,33,34,37,38,39,40,41,42; frame align on; copyprop L47#2 off; copyprop L46#1 off; reg s883 eax; reg t703 eax
unsigned char WvmLoIndirAddr(tagFUNC *func, Tuple *t, int wantAddress)
{
    Tuple *address = t->src;
    Tuple *src = address;
    unsigned char result = t->field_3c;
    tagSYM *sym;
    if (IsRegister(src) && (sym = src->sym)->def != 0 && Read_kind(Read_def(sym)) == 0x12) {
        if (Read_intrinsic(Read_def(sym)) == 0xba5) {
            Tuple *inner = Read_def(sym)->src->sym->def->src;
            if (wantAddress == 0) {
                if (inner->kind == 3) {
                    tagSYM *var = inner->sym;
                    if (!IsKind(var, 3) && !IsKind(var, 4) && !IsKind(var, 5) && !IsKind(var, 6)
                        && !WvmSymRequiresIndir(var)) {
                        TupleType type = inner->sym->type;
                        Tuple::ChangeToExtract(inner);
                        Tuple::ChangeLeafType(inner, type);
                        WvmLoLoadSym(inner);
                        return result;
                    }
                }
                if (In(Read_kind(inner), 6) && (sym = inner->sym)->def != 0 && IsSetBy(sym, 0xba6)) {
                    Tuple *load = Read_def(sym);
                    Tuple *second = load->src->next->sym->def;
                    WvmLoOperand(func, load->src->sym->def->src);
                    if (load->src->operandFlags & 0x100)
                        WvmMakeInstr(0x6aa, g_103f99c4);
                    WvmMakeUnary(0x691, load->type, second->src);
                    return result;
                }
            }
            WvmLoOperand(func, inner);
            return result;
        } else if (Read_intrinsic(Read_def(sym)) == 0xba6 || Read_intrinsic(Read_def(sym)) == 0x21e
                   || Read_intrinsic(Read_def(sym)) == 0x608 || Read_intrinsic(Read_def(sym)) == 0xbad) {
            WvmLoIntrin(func, Read_def(sym));
            return result;
        } else if (Read_intrinsic(Read_def(sym)) == 0xba7) {
            Tuple *def = Read_def(sym);
            WvmLoOperand(func, def->src->sym->def->src);
            WvmLoOperand(func, def->src->next->sym->def->src);
            return result;
        } else if (Read_intrinsic(Read_def(sym)) == 0xdc) {
            src = address;                  // changes nothing; the original keeps the test and an empty branch
        }
    }
    if (src != 0)
        WvmLoOperand(func, src);
    if (t->dst != 0) {
        WvmLoOperand(func, t->dst);
        if (t->src != 0)
            WvmMakeInstr(0x60e, t->src->type);
    }
    if (t->offset != 0 || (t->src == 0 && t->dst == 0)) {
        WvmLoIntConst(Tuple::MakeIntConst(g_103fa118, t->offset));
        if (t->src != 0 || t->dst != 0)
            WvmMakeInstr(0x60e, t->src != 0 ? t->src->type : t->dst->type);
    }
    return result;
}

