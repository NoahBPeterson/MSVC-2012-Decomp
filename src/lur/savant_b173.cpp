// Lowering an operand of managed code: pushing its value, and pushing the address it stands for (lowerw.obj).
#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagFUNC;
struct tagSYM;
struct tagSYMBOL;
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
    T value;
public:
    __forceinline operator T() const { return value; }
};

class TupleType {
public:
    unsigned bits;                          // bits 0..11: the size, 12..16: the base type
    TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    int GetIndex() const;
    static bool EquivType(const TupleType &, const TupleType &);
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
    static Tuple *ChangeLeafType(Tuple *, TupleType);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUserVar(tagSYMBOL *);
};

struct tagSYM {
    TupleType type;                         // 0x00
    tagSYMBOL *symbol;                      // 0x04
    unsigned char kind;                     // 0x08
    char field_9[0xf];
    Tuple *def;                             // 0x18: the only instruction that sets it
};

struct FuncDescr {
    char field_0[4];
    tagSYMBOL *descriptor;                  // 0x04
    char field_8[0xc];
    signed char field_14;                   // 0x14
};
struct tagSYMBOL {
    char field_0[0x54];
    FuncDescr *descr;                       // 0x54
};

struct ModuleState {
    char field_0[0x398];
    unsigned char field_398;                // bit 0
};
struct ThreadState {
    char field_0[0x848];
    ModuleState *module;                    // 0x848
};
extern __declspec(thread) ThreadState tls_8;

static __forceinline ThreadState *CurrentThread()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state;
}

extern AccessControlled<int, ValidateNoWorkerWrite> ClrCallIL;
extern TupleType g_103fa118, g_103fa108, g_103fa120, g_103fa124, g_103f99c4;
extern unsigned long g_103f9b18[];          // the load instruction of each base type

unsigned char WvmLoIndirAddr(tagFUNC *, Tuple *, int);
void WvmLoOperand(tagFUNC *, Tuple *);
void WvmLoExpr(tagFUNC *, Tuple *);
void WvmLoLoadSym(Tuple *);
void WvmLoSymbolAddr(Tuple *);
void WvmLoIntConst(Tuple *);
void WvmLoIntrin(tagFUNC *, Tuple *);
Tuple *WvmMakeInstr(unsigned long, TupleType);
Tuple *WvmMakeUnary(unsigned long, TupleType, Tuple *);
Tuple *WvmMakeIndirLoadStore(TupleType, unsigned char, int, int);
unsigned char WvmSymRequiresIndir(tagSYM *);
tagSYM *SymMakeUserVar(tagSYMBOL *);
tagSYMBOL *WvmLoGetFuncDescrSym(tagSYMBOL *, unsigned char);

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

static __forceinline unsigned InSet(unsigned char kind, unsigned kinds)
{
    unsigned found = 1u << kind & kinds;
    __assume(found <= kinds);
    return found;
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

// @ 0x10184170 open 94% layout: with the block order, frame align on and reg s849 and t685 eax, left are a second test of src, the loads of the 0xdc compare without its cmp, and one cmp with 0 for eax. src = t->src in the 0xdc branch brings the second test back, but leaves its load, the cmp and a jump; the volatile reads of def are needed. 6000 random register, priority and spill settings found nothing better
unsigned char WvmLoIndirAddr(tagFUNC *func, Tuple *t, int wantAddress)
{
    Tuple *src = t->src;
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
            _ReadWriteBarrier();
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

// @ 0x100eb820 forced 0,1,2,46,3,45,4,5,6,7,11,12,13,14,15,16,18,42,19,20,21,30,31,32,44,33,34,43,22,23,25,27,28,24,26/8,9,10,17,29,35,36,37,38,39,40,41; frame align on; reg _user$1 esi; reg _symbol$1 ebx; reg _load$1 eax; order 8 10 < 9; reg t634 ecx; reg t635 ecx; reg t636 ecx; reg t637 ecx; reg t638 ecx; reg t639 ecx
void WvmLoOperand(tagFUNC *func, Tuple *t)
{
    unsigned char kind = t->kind;
    if (In(kind, 6) && t->sym->def != 0) {
        WvmLoExpr(func, Read_def(t->sym));
        return;
    }
    switch (kind) {
    case 2:
        WvmLoLoadSym(t);
        return;
    case 3:
        WvmLoSymbolAddr(t);
        return;
    case 4: {
        tagSYM *user = SymMakeUserVar(t->symbol);
        if (t->opcode != 0x505)
            return;
        if (!ClrCallIL && !(CurrentThread()->module->field_398 & 1)) {
            tagSYMBOL *symbol = user->symbol;
            FuncDescr *descr = symbol->descr;
            if (!(descr != 0 && descr->field_14 >= 0 && descr->field_14 <= 5)) {
                tagSYMBOL *descriptor = descr->descriptor;
                if (descriptor == 0) {
                    WvmLoGetFuncDescrSym(symbol, 0);
                    descriptor = user->symbol->descr->descriptor;
                }
                WvmMakeUnary(0x693, t->type, Tuple::MakeUserVar(descriptor));
                return;
            }
        }
        WvmMakeUnary(0x5f0, t->type, t);
        return;
    }
    case 6: {
        tagSYM *sym;
        unsigned char mode = WvmLoIndirAddr(func, t, 0);
        Tuple *address = t->src;
        TupleType type = t->type;
        unsigned char kind = address->kind;
        TupleType saved = type;
        if (In(kind, 6) && (sym = address->sym)->def != 0 && IsSetBy(sym, 0xba5)) {
            Tuple *def = sym->def;
            if (t->operandFlags & 0x100)
                WvmMakeInstr(0x6aa, g_103f99c4);
            WvmMakeUnary(0x691, type, def->src->next->sym->def->src);
            return;
        }
        if (InSet(kind, 6) && (sym = address->sym)->def != 0 && IsSetBy(sym, 0xba7)) {
            unsigned long opcode;
            if ((type.bits & 0x1f000) == 0x7000) {
                opcode = 0x683;
            } else {
                saved = t->flags & 0x80 ? g_103fa120 : saved;
                opcode = g_103f9b18[saved.GetIndex()];
            }
            Tuple *load = WvmMakeInstr(opcode, type);
            if (opcode == 0x683)
                Tuple::AppendSrc(load, Read_def(address->sym)->src->next->next->sym->def->src);
            return;
        }
        WvmMakeIndirLoadStore(t->flags & 0x80 ? g_103fa120 : saved, mode, t->operandFlags >> 8 & 1, 1);
        return;
    }
    case 7:
        WvmLoIntConst(t);
        return;
    default:
        if (TupleType::EquivType(t->type, g_103fa108))
            WvmMakeUnary(0x5f4, g_103fa108, t);
        else
            WvmMakeUnary(0x5f5, g_103fa124, t);
        return;
    }
}

