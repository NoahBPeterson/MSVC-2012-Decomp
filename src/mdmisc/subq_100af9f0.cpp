// build: ltcg
// The epilogue of a function: releases the frame, restores the saved registers and returns (mdmisc.obj).
extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
class ValidateNoWorkerWrite;
template <class T, class Check> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103fa804;        // the type of a 32-bit integer, it seems
extern TupleType g_103fa808;        // the type of an address
extern TupleType g_103fa80c;        // the type of a code address
extern TupleType g_103fa810;        // the type of the condition codes
extern TupleType g_103fa814;        // the type of a call without a result

struct tagSYMBOL;
struct tagSYM {
    unsigned char field_0[0x20];
    unsigned long number;           // 0x20
    unsigned char field_24[0x64 - 0x24];
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d: bit 0: an instruction
    unsigned char field_e[0x18 - 0xe];
    Tuple *prev;                    // 0x18
    unsigned long field_1c;         // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;
    unsigned char field_24[4];
    tagSYM *reg;                    // 0x28
    unsigned char field_2c[4];
    Tuple *src;                     // 0x30: of an address its base
    Tuple *dst;                     // 0x34
    long displacement;              // 0x38

    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakePhysReg(unsigned long reg, TupleType type);
    static Tuple *MakeUserVar(tagSYMBOL *symbol);
    static Tuple *MakeEa(unsigned long opcode, TupleType type, tagSYM *sym, long displacement, Tuple *base,
                         Tuple *index);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBinary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *left, Tuple *right,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeReturn(unsigned long opcode, TupleType type, Tuple *dst, Tuple *value,
                             void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeCall(unsigned long opcode, TupleType type, Tuple *dst, Tuple *address, unsigned char convention,
                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeCodeAddr(unsigned long opcode, tagSYMBOL *symbol);
    static Tuple *AppendSrc(Tuple *t, Tuple *src);
    static Tuple *AppendDst(Tuple *t, Tuple *dst);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *leaf, Tuple *by);
    static Tuple *Volatilize(Tuple *t, int flag);
    static Tuple *FindPrevOpcode(Tuple *t, unsigned long opcode);
    static void InsertAfter(Tuple *where, Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void Remove(Tuple *t, int flag);
    static void Unlink(Tuple *t);
};

struct tagBLOCK {
    unsigned char field_0[4];
    tagBLOCK *previous;             // 0x04: of the list's head the last block
    unsigned char field_8[0x20 - 8];
    Tuple *last;                    // 0x20
};
struct tagFUNC {
    unsigned char field_0[8];
    tagBLOCK *blocks;               // 0x08
    unsigned char field_c[0x2c - 0xc];
    unsigned long field_2c;         // 0x2c
    unsigned char field_30[0x48 - 0x30];
    unsigned long lineBase;         // 0x48
    unsigned char field_4c[0x5c - 0x4c];
    unsigned char field_5c;         // 0x5c: bit 0: the frame is addressed from field_78
    unsigned char field_5d[0x68 - 0x5d];
    tagSYMBOL *cookie;              // 0x68: the copy of the security cookie
    unsigned char field_6c[4];
    unsigned long frameSize;        // 0x70
    tagSYM *field_74;               // 0x74
    tagSYM *field_78;               // 0x78
    tagSYM *field_7c;               // 0x7c
    unsigned char field_80[0x9d - 0x80];
    unsigned char homeCount;        // 0x9d: how many registers are saved in the parameters' home slots
    unsigned char field_9e[0xac - 0x9e];
    unsigned long savedEarly;       // 0xac: registers the code saves with moves of its own
    unsigned char field_b0[8];
    long field_b8;                  // 0xb8
    unsigned char field_bc[0xe4 - 0xbc];
    unsigned long field_e4;         // 0xe4
    unsigned long field_e8;         // 0xe8
};

struct ModuleInfo {
    unsigned char field_0[0x394];
    unsigned long field_394 : 16;   // 0x394
    unsigned long securityCheck : 1; // the stack is checked with a cookie
    unsigned long field_394b : 15;
};
struct ThreadState {
    unsigned char field_1c0[0x850 - 0x1c0];
    ModuleInfo *module;             // 0x850
    unsigned char field_854[0xdcb0 - 0x854];
    unsigned long sourceLine;       // 0xdcb0
    unsigned char field_dcb4[0xdcbc - 0xdcb4];
    unsigned long line;             // 0xdcbc: in the function
    unsigned char field_dcc0[0xdcdc - 0xdcc0];
    int field_dcdc;                 // 0xdcdc: one of the run-time checks is on
    int field_dce0;                 // 0xdce0: another one
    unsigned char field_dce4[0xdcf4 - 0xdce4];
    int optimizing;                 // 0xdcf4
    unsigned char field_dcf8[0xdd08 - 0xdcf8];
    int field_dd08;                 // 0xdd08
    unsigned char field_dd0c[0x113f4 - 0xdd0c];
    tagSYM *registers;              // 0x113f4
    unsigned char field_113f8[0x11964 - 0x113f8];
    int savedCount;                 // 0x11964: one more than the saved registers, it seems
    unsigned char field_11968[0x123f4 - 0x11968];
    int field_123f4;                // 0x123f4
};
extern __declspec(thread) ThreadState tls_1c0;

tagSYMBOL *libentry(const char *name, int, unsigned long);
Tuple *RtcEmitFrameDescriptor(tagFUNC *func, Tuple *where);
Tuple *RestoreCallees(tagFUNC *func, Tuple *where, int homes);
int MdmWillSaveEpilogBytes(Tuple *t, unsigned long size);

enum { REG_CX = 2, REG_SP = 5, REG_BP = 6, REG_R11 = 0xc, REG_FLAGS = 0x161 };
// A macro: with a function the arguments of the call around it are all computed before the first is pushed.
#define ADDRESS(reg) Tuple::MakePhysReg(reg, g_103fa808)

enum { OP_ADD = 3, OP_LOAD = 0x7e, OP_LEA = 0x114, OP_MOVE = 0x13b, OP_LOAD_FLOAT = 0x141 };

static __forceinline void AppendFlags(Tuple *t) { Tuple::AppendDst(t, Tuple::MakePhysReg(REG_FLAGS, g_103fa810)); }
static __forceinline bool IsRestore(Tuple *t) { return t->opcode == OP_LOAD || t->opcode == OP_LOAD_FLOAT; }

// volatile: the original compares it in memory and reads it again.
static __forceinline int SavedCount() { return *(volatile int *)&tls_1c0.savedCount; }

// Points the stack pointer at the saved registers, from the register the frame is addressed from.
static __forceinline Tuple *SetStackPointer(tagSYM *const &base, long displacement, Tuple *where)
{
    Tuple *stack = ADDRESS(REG_SP);
    Tuple *frame = ADDRESS(base->number);
    if (displacement)
        return Tuple::MakeUnary(OP_LEA, g_103fa808, stack,
                                Tuple::MakeEa(0x4fe, g_103fa808, 0, displacement, frame, 0), Tuple::InsertAfter, where);
    return Tuple::MakeUnary(OP_MOVE, g_103fa808, stack, frame, Tuple::InsertAfter, where);
}

// @ 0x100af9f0 forced 0,1,13,2,3,4,15,16,6,17,18,7,8,10,22,23,26,27,28,29,30,31,39,40,34,32,33,37,38,50,51,52,53,68,81,70,71,72,74,75,76,11,12,46,24,25,5,54,55,62,63,69,48,41,42,43,59,60,61,78,79,77,73,83,44,45,14/19,20,21,64,65,80,66,67,9,56,57,58,47,35,36,49,82; frame align on; speed off; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z dead=2; conv ?MakeCodeAddr@Tuple@@SIPAV1@KPAUtagSYMBOL@@@Z align; spill k0x141; counts entry=1000 bi@5.0=0:0:0 fill; reg nonzero ecx; reg t1491 ecx
void MdmGenEpilog(tagFUNC *func, unsigned long)
{
    Tuple *where = func->blocks->previous->last->prev;
    while (where && where->kind != 0x18)
        where = where->prev;
    unsigned short line = where->line;
    tls_1c0.line = line;
    unsigned short nonzero = where->line;
    if (nonzero)
        tls_1c0.sourceLine = nonzero + func->lineBase;
    where = where->prev;
    Tuple *body = where;
    if (tls_1c0.field_dcdc || tls_1c0.field_dce0)
        where = RtcEmitFrameDescriptor(func, where);
    if (tls_1c0.module->securityCheck && func->cookie) {
        Tuple *cookie = ADDRESS(REG_CX);
        where = Tuple::MakeUnary(OP_MOVE, g_103fa808, cookie, Tuple::MakeUserVar(func->cookie), Tuple::InsertAfter,
                                 where);
        where->src->field_1c |= 0x100;
        Tuple::Volatilize(where, 1);
        where = Tuple::MakeBinary(0x2b5, g_103fa808, cookie, cookie, ADDRESS(func->field_7c->number),
                                  Tuple::InsertAfter, where);
        AppendFlags(where);
        tagSYMBOL *check = libentry("__security_check_cookie", 0, 0);
        where = Tuple::MakeCall(0x18, g_103fa814, 0, Tuple::MakeCodeAddr(0x505, check), 4, Tuple::InsertAfter, where);
        AppendFlags(where);
        Tuple::AppendSrc(where, ADDRESS(REG_CX));
    }

    unsigned long flags = func->field_e8;
    unsigned long size = func->frameSize;
    Tuple *release = 0;
    if ((flags & 0x4000000) && func->field_7c == &tls_1c0.registers[REG_BP] && !(func->field_e4 & 0x80000)) {
        int saved = 0;
        if (SavedCount() > 0) {
            saved = SavedCount() - 1;
            saved <<= 3;
        }
        Tuple *stack = ADDRESS(REG_SP);
        Tuple *frame = ADDRESS(func->field_7c->number);
        if (saved > 0)
            where = Tuple::MakeUnary(OP_LEA, g_103fa808, stack,
                                     Tuple::MakeEa(0x4fe, g_103fa808, 0, -saved, frame, 0), Tuple::InsertAfter, where);
        else
            where = Tuple::MakeUnary(OP_MOVE, g_103fa808, stack, frame, Tuple::InsertAfter, where);
    } else if (((func->field_5c & 1) && !(func->field_e4 & 0x1000) && !(flags & 0x100) && size) ||
               (func->field_74 == &tls_1c0.registers[REG_SP] && size)) {
        Tuple *bytes = Tuple::MakeIntConst(g_103fa80c, size);
        where = Tuple::MakeBinary(OP_ADD, g_103fa808, ADDRESS(REG_SP), ADDRESS(REG_SP), bytes, Tuple::InsertAfter,
                                  where);
        AppendFlags(where);
        release = where;
    } else if (func->field_74 != &(*(tagSYM *volatile *)&tls_1c0.registers)[REG_SP]) {
        where = SetStackPointer(func->field_78, size - func->field_b8, where);
    }

    where = RestoreCallees(func, where, func->homeCount);
    if ((func->field_e8 & 0x80) && !(func->field_e8 & 0x10000000)) {
        where = Tuple::MakeUnary(0x1d4, g_103fa804, ADDRESS(REG_CX), ADDRESS(REG_SP), Tuple::InsertAfter, where);
        Tuple::AppendDst(where, ADDRESS(REG_SP));
    }
    Tuple *zero = Tuple::MakeIntConst(g_103fa80c, 0);
    AppendFlags(Tuple::MakeReturn(0x82, g_103fa80c, 0, zero, Tuple::InsertAfter, where));

    // A large displacement in each restore costs more bytes than the address of the saved registers in r11.
    if (tls_1c0.optimizing && !FWvmSafe.value && release) {
        Tuple *before = release->prev;
        unsigned long base = 0;
        unsigned long displacement = size;
        int bytes = -4;
        while (IsRestore(before)) {
            if (!base)
                base = before->src->src->reg->number;
            bytes += MdmWillSaveEpilogBytes(before, size);
            before = before->prev;
        }
        if (base == REG_SP)
            displacement = size;
        else if (base == func->field_78->number)
            displacement = size - func->field_b8;
        if (bytes >= (tls_1c0.field_dd08 ? 4 : 1)) {
            Tuple::MakeUnary(OP_LEA, g_103fa808, ADDRESS(REG_R11),
                             Tuple::MakeEa(0x4fe, g_103fa808, 0, size, ADDRESS(REG_SP), 0), Tuple::InsertAfter, before);
            Tuple *t = release->prev;
            while (IsRestore(t)) {
                if (MdmWillSaveEpilogBytes(t, size) > 0) {
                    Tuple::ReplaceSrc(t, t->src->src, ADDRESS(REG_R11));
                    t->src->displacement -= displacement;
                    Tuple::AppendSrc(t, ADDRESS(REG_SP));
                }
                t = t->prev;
            }
            Tuple::MakeBinary(OP_MOVE, g_103fa808, ADDRESS(REG_SP), ADDRESS(REG_R11), ADDRESS(REG_SP),
                              Tuple::InsertBefore, release);
            Tuple::Remove(release, 0);
        }
    }

    for (Tuple *t = body->next; t; t = t->next) {
        if (t->kind == 0x1a || (t->flags & 1)) {
            // The value first, then the test: as a conditional expression it becomes a branch under a profile.
            unsigned long value = func->field_2c;
            if (tls_1c0.field_123f4)
                value = 0;
            t->field_1c = value;
        }
    }

    if (func->savedEarly) {
        Tuple *mark = Tuple::FindPrevOpcode(func->blocks->previous->last, 0x597);
        Tuple *t = mark->prev;
        if (t) {
            do {
                if (!IsRestore(t))
                    break;
                t = t->prev;
            } while (t);
            _ReadWriteBarrier();        // keeps the second test of t
            if (t) {
                Tuple *first = t->next;
                if (IsRestore(first)) {
                    Tuple::Unlink(mark);
                    Tuple::InsertBefore(first, mark);
                }
            }
        }
    }
}
