// mdmisc.obj: managed-code (MSIL) argument and frame handling.
//  MdmCalculateFrameInfo  works out the frame a function needs and saves it.
#include "real_constant.h"

enum TyBaseType { TY_BLOCK = 6 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

class Tuple;
struct tagSYM;
struct tagSYMBOL;
struct tagSYMTAB;
struct tagBV;

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: size, 12..16: base type
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
    static bool EquivType(const TupleType &a, const TupleType &b);
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

// A symbol of the back end; the register table is an array of these, 0x64 bytes each.
struct tagSYM {
    TupleType field_0;                              // +0x00
    char field_4[5];
    unsigned char field_9;                          // +0x09 register flags
    unsigned char field_a;                          // +0x0a
    unsigned char field_b;                          // +0x0b
    tagSYM *field_c;                                // +0x0c
    char field_10[8];
    Tuple *definition;                              // +0x18
    int field_1c;                                   // +0x1c
    unsigned long field_20;                         // +0x20
    int field_24;                                   // +0x24
    long field_28;                                  // +0x28
    int field_2c;                                   // +0x2c
    int field_30;                                   // +0x30
};

// One tuple of the instruction list (the fields these functions touch).
class Tuple {
public:
    void *vtable;                                   // +0x00
    Tuple *next;                                    // +0x04
    int opcode;                                     // +0x08
    unsigned char kind;                             // +0x0c
    unsigned char flags;                            // +0x0d
    unsigned char field_e;                          // +0x0e
    unsigned char condition;                        // +0x0f
    TupleType type;                                 // +0x10
    int field_14;                                   // +0x14
    Tuple *prev;                                    // +0x18
    int field_1c;                                   // +0x1c
    unsigned short line;                            // +0x20
    unsigned short field_22;                         // +0x22
    union { tagSYM *sym; int field_24; unsigned char byte_24;
            struct { unsigned char pad_24[2]; unsigned char field_26; }; };   // +0x24
    union { int field_28; tagSYM *reg; };            // +0x28
    union { int field_2c; Tuple *parameters; };      // +0x2c
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34
    int field_38;                                   // +0x38
    unsigned char field_3c;                          // +0x3c
    char field_3d[3];
    unsigned char field_40;                          // +0x40

    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static Tuple *MakeMbUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                              void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeDataAddr(unsigned long op, tagSYM *sym);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static void SetKind(Tuple *t, unsigned char kind);
    static Tuple *ChangeToReg(Tuple *t, tagSYM *sym);
    static Tuple *MakePragma(unsigned long code);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *AppendDst(Tuple *a, Tuple *b);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void Remove(Tuple *t, int how);
    static Tuple *MakeReg(unsigned long op, TupleType type, tagSYM *a, tagSYM *b);
    static Tuple *MakeInstrNoSrc(unsigned long op, TupleType type, Tuple *a,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *b);
    static Tuple *MakeUnary(unsigned long op, TupleType type, Tuple *a);
};

struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                                 // +0x20
    char field_24[0x1f];
    unsigned char field_43;                         // +0x43
};

struct tagSYMTAB;

// The argument information of a function, at tagFUNC::+0x2c.
struct ArgInfo {
    char pad_0[0x1c];
    unsigned long *regs;                            // +0x1c
};

// An entry of the physical-register table, 0x64 bytes each.
struct RegEntry {
    char pad_0[9];
    unsigned char flags;                            // +0x09
    char pad_a[0x64 - 0xa];
};

// A register descriptor: an index at +0x20.
struct FrameReg {
    char pad_0[0x20];
    int field_20;                                   // +0x20
};

// What tagFUNC::field_0 points at.
struct tagFUNC0 {
    char pad_20[0x20];
    unsigned char field_20;                         // +0x20 flags
    char pad_21[0xae - 0x21];
    unsigned field_ae;                              // +0xae
};

struct tagFUNC {
    tagFUNC0 *field_0;                              // +0x00
    void *field_4;                                  // +0x04
    void *field_8;                                  // +0x08: the block list
    char pad_c[0x18 - 0xc];
    tagSYMTAB *symbols;                             // +0x18
    char pad_1c[0x2c - 0x1c];
    ArgInfo *field_2c;                              // +0x2c
    char pad_30[0x48 - 0x30];
    int field_48;                                   // +0x48
    char pad_4c[0x70 - 0x4c];
    int field_70;                                   // +0x70
    FrameReg *field_74;                             // +0x74
    FrameReg *field_78;                             // +0x78
    FrameReg *field_7c;                             // +0x7c
    FrameReg *field_80;                             // +0x80
    FrameReg *field_84;                             // +0x84
    char pad_88[4];
    int field_8c;                                   // +0x8c
    char pad_90[4];
    int field_94;                                   // +0x94
    char pad_98[5];
    unsigned char field_9d;                         // +0x9d
    unsigned char field_9e[4];                      // +0x9e
    unsigned char field_a2;                         // +0xa2
    char pad_a3[1];
    int field_a4;                                   // +0xa4
    int field_a8;                                   // +0xa8
    int field_ac;                                   // +0xac
    char pad_b0[8];
    int field_b8;                                   // +0xb8
    char pad_bc[0xe4 - 0xbc];
    unsigned field_e4;                              // +0xe4
    unsigned field_e8;                              // +0xe8
};

// A tuple list of a block: the +0x1c field of a block is a tuple list.
struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *field_1c;                                // +0x1c
};
struct tagBLOCKLIST {
    tagBLOCK *first;                                // +0x00
};

// Something with a 32-bit field at +0xa4 (a frame object).
struct FrameA {
    char pad_0[0xa4];
    int field_a4;                                   // +0xa4
};

// The compiler's thread-local state (only the fields these functions touch).
struct MdmTlsState {
    char pad_0[0xdcb0];
    int field_dcb0;                                 // +0xdcb0
    char pad_dcb4[4];
    int field_dcb8;                                 // +0xdcb8
    int field_dcbc;                                 // +0xdcbc
    char pad_dcc0[0xc];
    FrameA *field_dccc;                             // +0xdccc
    char pad_dcd0[0xc];
    int field_dcdc;                                 // +0xdcdc
    char pad_dce0[0x14];
    int field_dcf4;                                 // +0xdcf4
    char pad_dcf8[0x10];
    int field_dd08;                                 // +0xdd08
    char pad_dd0c[0xe0c4 - 0xdd0c];
    int field_e0c4;                                 // +0xe0c4
    char pad_e0c8[0xe0ec - 0xe0c8];
    int field_e0ec;                                 // +0xe0ec
    char pad_e0f0[0xed60 - 0xe0f0];
    tagBV *field_ed60;                              // +0xed60
    tagBV *field_ed64;                              // +0xed64
    char pad_ed68[0x1073c - 0xed68];
    int field_1073c;                                // +0x1073c
    char pad_10740[0x113f4 - 0x10740];
    char *regTable;                                 // +0x113f4
    char pad_113f8[0x116a4 - 0x113f8];
    int field_116a4;                                // +0x116a4
    char pad_116a8[0x116b4 - 0x116a8];
    int field_116b4;                                // +0x116b4
    int field_116b8;                                // +0x116b8
};
extern __declspec(thread) MdmTlsState tls_0;
extern int tls_index;

template <class T, class Policy> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> RTC_GZFlag;
#define FWvmSafe (FWvmSafe.value)
#define RTC_GZFlag (RTC_GZFlag.value)

extern const unsigned long RegAttrib[];              // ?RegAttrib@@3QBKB

long log2(unsigned long value);
unsigned long MapOpcode(unsigned long op);
tagSYMBOL *newnametab(tagSYMTAB *tab, unsigned a, long b, unsigned short c, tagMEMPOOL pool,
                     int d, unsigned long e, unsigned char f);
tagSYM *SymMakeUserVar(tagSYMBOL *sym);
char *getmem(unsigned pool, unsigned size);

int MdmRegArgInfoUpdate(tagFUNC *func);
void MdmRecalcArgSizeAndRegUsage(tagFUNC *func);
void MdmRegArgInfoClear();
void MdmRegArgInfoSave(unsigned long *regs);
tagSYM *MscGetCorrespondingXMMRegister(tagSYM *sym, int n);
unsigned long MdmEstimateFrameInfo(tagFUNC *func, int n, unsigned long value,
                                   int *a, int *b, long *c, long *d);
void LoPatchAlloca(tagFUNC *func);
int MdmCanShrinkWrap(tagFUNC *func);
Tuple *MscShrinkWrap(tagFUNC *func, Tuple *t);
void MdmAdjustRegParams(tagFUNC *func);
int MdmUsesOneParamHomeLocation(tagFUNC *func, tagSYM *sym, int n);

// lower.obj helpers used by LoDivBody
__int64 our_abs64(__int64 value);
Tuple *LoDivOrRemByPow2(Tuple *t);
unsigned LinVirtualToPhysicalLine(unsigned line);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
void SbvSetBit(tagBV *bv, unsigned long bit);
void __cdecl warning(unsigned code, int level, ...);
int __FMcompare(void *a, void *b, int flags);
tagSYM *SymMakeTmpVar(TupleType type);
tagSYM *RegGetSubReg(tagSYM *sym, int a, int b);
Tuple *LoMakeTmpVarReg(TupleType type);
tagSYM *SymMakeEquiv(tagSYM *a, TupleType type, unsigned long b, long c);
extern TupleType g_103fa7bc;
extern TupleType g_103fa7ac;
extern TupleType g_103fa7b0;
extern TupleType g_103fa7d0;
extern s_realt Flzero;

// @ 0x1006c4c0 open 88% layout: profile-split blocks; the frame size and the final estimate tail still differ
void __fastcall MdmCalculateFrameInfo(tagFUNC *f)
{
    MdmTlsState *tls = &tls_0;
    int extra = 0;
    if (MdmRegArgInfoUpdate(f))
        MdmRecalcArgSizeAndRegUsage(f);
    unsigned char mark = 0x10;
    ArgInfo *arginfo = f->field_2c;
    if (arginfo) {
        unsigned long *regs = arginfo->regs;
        if (regs) {
            MdmRegArgInfoClear();
            for (unsigned i = 0; regs[i]; i++)
            ((RegEntry *)((char *)tls->regTable + regs[i] * 0x64))->flags |= 0x10;
        }
    }
    if (tls->field_1073c == 1) {
        if (!(f->field_0->field_ae & 0x800)) {
            ((RegEntry *)tls->regTable)[12].flags |= mark;
            ((RegEntry *)tls->regTable)[11].flags |= mark;
            ((RegEntry *)tls->regTable)[13].flags |= mark;
            if (f->field_a4 < 0x20)
                f->field_a4 = 0x20;
        }
    }
    if (tls->field_dcdc != 0 || RTC_GZFlag) {
        ((RegEntry *)tls->regTable)[2].flags |= mark;
        ((RegEntry *)tls->regTable)[1].flags |= mark;
        ((RegEntry *)tls->regTable)[8].flags |= mark;
        if (tls->field_e0c4 != 0 || tls->field_e0ec != 0) {
            FrameA *frame = tls->field_dccc;
            if (frame->field_a4 < 0x20)
                frame->field_a4 = 0x20;
        }
        if (tls->field_116b4 == 0x70) {
            tls->field_116a4 = f->field_a4;
            f->field_a4 += 0x20;
        } else if (MscGetCorrespondingXMMRegister(
                       (tagSYM *)((char *)tls->regTable + tls->field_116b4 * 0x64), 1)->field_20
                   == 0x90) {
            tls->field_116a4 = f->field_a4;
            f->field_a4 += mark;
        }
    }
    ((tagSYM *)((char *)tls->regTable + f->field_7c->field_20 * 0x64))->field_9 |= mark;
    ((tagSYM *)((char *)tls->regTable + f->field_74->field_20 * 0x64))->field_9 |= mark;
    ((tagSYM *)((char *)tls->regTable + f->field_78->field_20 * 0x64))->field_9 |= mark;
    if (f->field_e8 & 0x4000000)
        ((RegEntry *)((char *)tls->regTable + 6 * 0x64))->flags |= mark;
    if ((f->field_e4 & 0x80000) != 0) {
        ((tagSYM *)((char *)tls->regTable + f->field_80->field_20 * 0x64))->field_9 |= mark;
        ((tagSYM *)((char *)tls->regTable + f->field_84->field_20 * 0x64))->field_9 |= mark;
    }
    if (tls->field_dcf4 != 0) {
        if (FWvmSafe == 0 && tls->field_116b8 == 0 && !(f->field_e4 & 0x80000))
            MdmAdjustRegParams(f);
    }

    Tuple *t = ((tagBLOCKLIST *)f->field_8)->first->field_1c;
    t = t->next;
    while (t && t->kind != 0x16)
        t = t->next;
    while (t->opcode != 0x595 && t->opcode != 0x596)
        t = t->next;
    if (MdmCanShrinkWrap(f)) {
        MscShrinkWrap(f, t);
    } else {
        f->field_ac = 0;
    }

    for (unsigned i = 0x140; i <= 0x14f; i++) {
        if ((RegAttrib[i] & 3) == 1) {
            tagSYM *r = MscGetCorrespondingXMMRegister(
                (tagSYM *)((char *)tls->regTable + i * 0x64), 1);
            if (((tagSYM *)((char *)tls->regTable + r->field_20 * 0x64))->field_9 & 0x10)
                extra += 0x10;
        }
    }

    int count = 0;
    if (tls->field_dcf4 != 0 && FWvmSafe == 0 && !(f->field_e4 & 0x80000)
        && !(f->field_0->field_20 & 0x40)) {
        int index = 0;
        Tuple *param = ((Tuple *)Tuple::FindNext(
                            ((tagBLOCKLIST *)f->field_8)->first->field_1c, 0x17))->parameters;
        while (param) {
            int skip = 0;
            if (tls->field_116b8 != 0) {
                if (index < f->field_8c)
                    skip = 1;
            }
            if (!skip) {
                if (index < 4 - f->field_94) {
                    if (MdmUsesOneParamHomeLocation(f, (tagSYM *)param->field_24, index))
                        skip = 1;
                }
            }
            if (!skip)
                f->field_9e[count++] = (unsigned char)index;
            index++;
            if (index == 4)
                break;
            param = param->next;
        }
        while (index < 4)
            f->field_9e[count++] = (unsigned char)index++;
        if (count > 0) {
            unsigned long best = MdmEstimateFrameInfo(f, count, extra, &index, 0, 0, 0) + index;
            int chosen = count;
            for (int j = count - 1; j >= 0; j--) {
                unsigned long cand = MdmEstimateFrameInfo(f, j, extra, &index, 0, 0, 0) + index;
                if (cand <= best)
                    chosen = j;
            }
            count = chosen;
        }
    }

    int a, b;
    long c, d;
    int size = MdmEstimateFrameInfo(f, count, extra, &a, &b, &c, &d);
    f->field_9d = (unsigned char)count;
    f->field_a2 = (unsigned char)b;
    f->field_a4 = c;
    f->field_b8 = d;
    if ((f->field_e4 & 0x1000) || (f->field_e8 & 0x100))
        LoPatchAlloca(f);
    f->field_70 = size;
    f->field_a8 = a;
    if (f->field_2c && f->field_2c->regs)
        MdmRegArgInfoSave(f->field_2c->regs);
}

// @ 0x1014db90 open 80% layout: profile-split blocks; control flow restructured with structured loops, several inlined sequences differ
int __fastcall LoDivBody(Tuple *t, Tuple **out)
{
    unsigned type = t->type.bits;
    Tuple *divisor = t->src->next;
    unsigned base = (type >> 12) & 0x1f;

    if (!((1 << base) & 0x1e)) {
        if (divisor->kind == 8) {
            if (__FMcompare((void *)1, (char *)divisor + 0x24, (int)&Flzero) != 0)
                warning(3, 0x2d3);
        }
        t->opcode = MapOpcode((type & 0xfff) == 4 ? 0x7a : 0x79);
        *out = t;
        return 0;
    }

    if (divisor->kind == 7) {
        if ((divisor->field_28 | divisor->field_2c) == 0) {
            if (t->opcode == 0x534) {
                if (!(t->field_26 & 1)
                    || !SbvTestBit(tls_0.field_ed60,
                                   LinVirtualToPhysicalLine(t->line + tls_0.field_dcb8))) {
                    warning(3, 0x2d3);
                    SbvSetBit(tls_0.field_ed60,
                              LinVirtualToPhysicalLine(t->line + tls_0.field_dcb8));
                }
            } else {
                if (!(t->field_26 & 1)
                    || !SbvTestBit(tls_0.field_ed64,
                                   LinVirtualToPhysicalLine(t->line + tls_0.field_dcb8))) {
                    warning(3, 0x2d4);
                    SbvSetBit(tls_0.field_ed64,
                              LinVirtualToPhysicalLine(t->line + tls_0.field_dcb8));
                }
            }
        }
        if (tls_0.field_dd08 != 0 || tls_0.field_1073c != 2) {
            __int64 v = *(__int64 *)&divisor->field_28;
            if (v != 0 && v != -1) {
                v = our_abs64(v);
                if (v > 0 && (v & (v - 1)) == 0) {
                    Tuple *r = LoDivOrRemByPow2(t);
                    if (r) {
                        Tuple::Remove(t, 0);
                        *out = r;
                        return 1;
                    }
                }
            }
        }
    }

    Tuple *oldSrc = t->src;
    t->src = divisor;
    oldSrc->next = divisor->next;
    divisor->next = oldSrc;

    TupleType tt = t->type;
    if (base == 1) {
        t->opcode = MapOpcode(0xf3);
        unsigned short size = (unsigned short)(type & 0xfff);
        if (size > 1) {
            Tuple *tmp = LoMakeTmpVarReg(tt);
            tmp->reg = RegGetSubReg((tagSYM *)(tls_0.regTable + 0x64), size * 8, 0);
            Tuple *tmp2 = LoMakeTmpVarReg(tt);
            tmp2->reg = RegGetSubReg((tagSYM *)(tls_0.regTable + 0x12c), size * 8, 0);
            Tuple *u = Tuple::MakeUnary(size == 2 ? 0x70 : 0x1a, tt, tmp, oldSrc,
                                        &Tuple::InsertBefore, t);
            Tuple::AppendDst(u, tmp2);
            Tuple *made = Tuple::ReplaceSrc(t, oldSrc, tmp);
            Tuple *copy = Tuple::Copy(tmp2, MEMPOOL_ZERO);
            copy->next = made;
            divisor->next = copy;
            copy->field_1c |= 0x40;
        } else {
            Tuple *tmp = LoMakeTmpVarReg(g_103fa7d0);
            tmp->reg = (tagSYM *)(tls_0.regTable + 0xce4);
            Tuple::MakeUnary(0x19, g_103fa7d0, tmp, oldSrc, &Tuple::InsertBefore, t);
            Tuple::ReplaceSrc(t, oldSrc, tmp);
        }
    } else {
        t->opcode = MapOpcode(0x76);
        unsigned short size = (unsigned short)(type & 0xfff);
        if (size <= 1) {
            tagSYM *tmp = SymMakeTmpVar(g_103fa7bc);
            Tuple *reg = Tuple::MakeReg(0x4fb, g_103fa7bc, tmp, 0);
            reg->reg = (tagSYM *)(tls_0.regTable + 0x64);
            Tuple::MakeInstrNoSrc(0x110, g_103fa7bc, t, &Tuple::InsertBefore, 0);
            tagSYM *eq = SymMakeEquiv(tmp, g_103fa7bc, 0, (long)(tls_0.regTable + 0x1324));
            Tuple *reg2 = Tuple::MakeReg(0x4fb, g_103fa7bc, eq, 0);
            Tuple::MakeUnary(0x13b, g_103fa7ac, reg2);
            tagSYM *eq2 = SymMakeEquiv(tmp, g_103fa7b0, 0, (long)(tls_0.regTable + 0xce4));
            Tuple *reg3 = Tuple::MakeReg(0x4fb, g_103fa7b0, eq2, 0);
            Tuple::ReplaceSrc(t, oldSrc, reg3);
        } else {
            tagSYM *tmp = SymMakeTmpVar(g_103fa7bc);
            Tuple *reg = Tuple::MakeReg(0x4fb, g_103fa7bc, tmp, 0);
            reg->reg = (tagSYM *)(tls_0.regTable + 0x12c);
            Tuple::MakeInstrNoSrc(0x110, g_103fa7bc, t, &Tuple::InsertBefore, 0);
            tagSYM *sub = RegGetSubReg((tagSYM *)(tls_0.regTable + 0x12c), size * 8, 0);
            tagSYM *eq = SymMakeEquiv(tmp, g_103fa7bc, 0, (long)sub);
            Tuple *reg2 = Tuple::MakeReg(0x4fb, g_103fa7bc, eq, 0);
            reg2->next = oldSrc;
            divisor->next = reg2;
            reg2->field_1c |= 0x40;
            Tuple *tmp2 = LoMakeTmpVarReg(tt);
            tmp2->reg = RegGetSubReg((tagSYM *)(tls_0.regTable + 0x64), size * 8, 0);
            Tuple::MakeUnary(0x13b, tt, tmp2, oldSrc, &Tuple::InsertBefore, t);
            Tuple::ReplaceSrc(t, oldSrc, tmp2);
        }
    }
    *out = t;
    return 0;
}

