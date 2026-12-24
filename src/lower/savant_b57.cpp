// Lowering: destination operands an instruction's form requires (lower.obj).
#include "tuple.h"

struct MdTls {
    char pad_0[0xdcf4];
    int dcf4;                                   // 0xdcf4
    char pad_dcf8[0x113f4 - 0xdcf8];
    tagSYM *regs;                               // 0x113f4, the machine register table
    char pad_113f8[0x116ac - 0x113f8];
    int field_116ac;                            // 0x116ac
    int field_116b0;                            // 0x116b0
    char pad_116b4[0x11964 - 0x116b4];
    int field_11964;                            // 0x11964
};
extern __declspec(thread) MdTls tls_0;
extern int FWvmSafe;
extern int g_1003f040[];
extern const unsigned long RegAttrib[];

void __fastcall LoMdHasDstInPos(int pos, Tuple *t, tagSYM *sym);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int lo8, int zero);
void __fastcall LoUseYMMXHRegsInCall(Tuple *t);
void __fastcall LoAddCallXMMXHRegs(Tuple *t);

static MdTls *tls() { return &tls_0; }
static __forceinline tagSYM *regAt(int off) { return (tagSYM *)((char *)tls()->regs + off); }

// @ 0x101445f0 open 84% layout: every case body is reconstructed, but the switch dispatch tree orders its case tests differently (the original case list reaches SwSplitList in another order), so the branches cannot line up
void __fastcall LoMdAddMissingDsts(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0x205:
        LoMdHasDstInPos(1, t, regAt(0x64));
        LoMdHasDstInPos(2, t, regAt(0x12c));
        break;
    case 0x76:
    case 0xf4:
    case 0xf3:
    case 0x163:
        if ((t->type.bits & 0xfff) == 1)
            LoMdHasDstInPos(2, t, regAt(0x1964));
        else
            LoMdHasDstInPos(2, t, RegGetSubReg(regAt(0x12c), (int)((t->type.bits & 0xfff) << 3), 0));
        break;
    case 0x18:
        if (tls()->dcf4 != 0 && FWvmSafe == 0) {
            if (tls()->field_116ac != 0)
                LoUseYMMXHRegsInCall(t);
            else if (tls()->field_116b0 != 0)
                LoUseYMMXHRegsInCall(t);
        }
        if (tls()->field_116ac != 0)
            LoAddCallXMMXHRegs(t);
        break;
    case 0x4f:
        LoMdHasDstInPos(1, t, regAt(0x320));
        LoMdHasDstInPos(2, t, regAt(0x2bc));
        break;
    case 0x54:
        LoMdHasDstInPos(2, t, RegGetSubReg(regAt(0x64), (int)((t->type.bits & 0xfff) << 3), 0));
        break;
    case 0x59:
        LoMdHasDstInPos(1, t, regAt(0x6a4));
        LoMdHasDstInPos(2, t, regAt(0x7d0));
        LoMdHasDstInPos(3, t, regAt(0x708));
        LoMdHasDstInPos(4, t, regAt(0x76c));
        break;
    case 0x121:
        LoMdHasDstInPos(2, t, RegGetSubReg(regAt(0x64), (int)((t->type.bits & 0xfff) << 3), 0));
        break;
    case 0x128:
        LoMdHasDstInPos(2, t, regAt(0x2bc));
        break;
    case 0x153:
        LoMdHasDstInPos(1, t, regAt(0x320));
        LoMdHasDstInPos(2, t, regAt(0x2bc));
        break;
    case 0x204:
        LoMdHasDstInPos(1, t, regAt(0x6a4));
        LoMdHasDstInPos(2, t, regAt(0x76c));
        break;
    case 0x20d:
        LoMdHasDstInPos(1, t, regAt(0x2bc));
        LoMdHasDstInPos(2, t, regAt(0xc8));
        break;
    case 0x206:
    case 0x207:
        LoMdHasDstInPos(1, t, regAt(0x6a4));
        LoMdHasDstInPos(2, t, regAt(0x76c));
        break;
    case 0x20c:
        LoMdHasDstInPos(1, t, regAt(0x320));
        LoMdHasDstInPos(2, t, regAt(0x2bc));
        LoMdHasDstInPos(3, t, regAt(0xc8));
        break;
    case 0x209:
        LoMdHasDstInPos(1, t, regAt(0x320));
        LoMdHasDstInPos(2, t, regAt(0x2bc));
        LoMdHasDstInPos(3, t, regAt(0xc8));
        break;
    case 0x20a:
        LoMdHasDstInPos(1, t, regAt(0x320));
        LoMdHasDstInPos(2, t, regAt(0xc8));
        break;
    case 0x20b:
        LoMdHasDstInPos(2, t, regAt(0x2bc));
        LoMdHasDstInPos(3, t, regAt(0xc8));
        break;
    case 0x20e:
    case 0x20f:
        LoMdHasDstInPos(1, t, regAt(0x320));
        LoMdHasDstInPos(2, t, regAt(0xc8));
        break;
    case 0x21c:
        LoMdHasDstInPos(1, t, regAt(0x320));
        break;
    case 0x29c:
        LoMdHasDstInPos(1, t, regAt(0x320));
        break;
    case 0x2c4:
        LoMdHasDstInPos(1, t, regAt(0x6a4));
        LoMdHasDstInPos(2, t, regAt(0x76c));
        LoMdHasDstInPos(3, t, regAt(0x708));
        break;
    case 0x2cb:
        LoMdHasDstInPos(1, t, regAt(0x6a4));
        LoMdHasDstInPos(2, t, regAt(0x76c));
        break;
    }
}

// @ 0x1019e5d0 open 85% layout: the dispatch splits at 0x20a but the case order and the register used for the tuple differ
tagSYM *__fastcall LoMdGetDstRegConstraint(Tuple *t, int n)
{
    switch ((unsigned)t->opcode) {
    case 0x19:
        return regAt(0xce4);
    case 0x1a:
        if (((unsigned short)t->type.bits & 0xfff) == 4) {
            if (n == 0) return regAt(0x6a4);
            if (n == 1) return regAt(0x76c);
        } else {
            if (n == 0) return regAt(0x64);
            if (n == 1) return regAt(0x12c);
        }
        return 0;
    case 0x4f:
    case 0x153:
        if (n == 0) return regAt(0x320);
        if (n == 1) return regAt(0x2bc);
        return 0;
    case 0x54:
    case 0x121:
        if (n == 1) return RegGetSubReg(regAt(0x64), (int)(((unsigned short)t->type.bits & 0xfff) << 3), 0);
        return 0;
    case 0x59:
        return regAt(g_1003f040[n] * 0x64);
    case 0x70:
        if (n == 0) return regAt(0xce4);
        if (n == 1) return regAt(0xdac);
        return 0;
    case 0x76:
    case 0xf3:
    case 0xf4:
    case 0x163:
        if (((unsigned short)t->type.bits & 0xfff) == 1) {
            if (n == 0) return regAt(0x1324);
            if (n == 1) return regAt(0x1964);
        } else {
            if (n == 0) return RegGetSubReg(regAt(0x64), (int)(((unsigned short)t->type.bits & 0xfff) << 3), 0);
            if (n == 1) return RegGetSubReg(regAt(0x12c), (int)(((unsigned short)t->type.bits & 0xfff) << 3), 0);
        }
        return 0;
    case 0xf8:
        return RegGetSubReg(regAt(0x64), (int)(((unsigned short)t->type.bits & 0xfff) << 3), 0);
    case 0x128:
        if (n == 0) return regAt(0x64);
        if (n == 1) return regAt(0x2bc);
        return 0;
    case 0x204:
    case 0x206:
    case 0x207:
        if (n == 0) return regAt(0x6a4);
        if (n == 1) return regAt(0x76c);
        return 0;
    case 0x205:
        if (n == 0) return regAt(0x64);
        if (n == 1) return regAt(0x12c);
        return 0;
    case 0x209:
    case 0x20c:
        if (n == 0) return regAt(0x320);
        if (n == 1) return regAt(0x2bc);
        if (n == 2) return regAt(0xc8);
        return 0;
    case 0x20a:
    case 0x20e:
    case 0x20f:
        if (n == 0) return regAt(0x320);
        if (n == 1) return regAt(0xc8);
        return 0;
    case 0x20b:
        if (n == 0) return regAt(0x64);
        if (n == 1) return regAt(0x2bc);
        if (n == 2) return regAt(0xc8);
        return 0;
    case 0x20d:
        if (n == 0) return regAt(0x2bc);
        if (n == 1) return regAt(0xc8);
        return 0;
    case 0x275:
    case 0x273:
    case 0x369:
    case 0x36f:
        if (n == 0) return regAt(0x3840);
        return 0;
    case 0x272:
    case 0x274:
    case 0x368:
    case 0x36e:
        if (n == 0) return regAt(0x708);
        return 0;
    case 0x21c:
    case 0x29c:
        if (n == 0) return regAt(0x320);
        return 0;
    case 0x2c4:
        if (n == 0) return regAt(0x6a4);
        if (n == 1) return regAt(0x76c);
        if (n == 2) return regAt(0x708);
        return 0;
    case 0x2cb:
        if (n == 0) return regAt(0x6a4);
        if (n == 1) return regAt(0x76c);
        return 0;
    }
    return 0;
}

// An entry of the physical-register table, 0x64 bytes each.
struct RegEntry {
    char pad_0[9];
    unsigned char flags;     // 0x09
    char pad_a[0x2c - 0xa];
    int field_2c;            // 0x2c: register encoding
};

// A register or stack symbol of the current function.
struct tagSYM {
    char pad_0[0x20];
    unsigned long field_20;  // 0x20: register number
    char pad_24[0x34];
};

// The tuple list of a function hangs off its body record.
struct tagFUNCBody {
    char pad_0[0x1c];
    Tuple *first;            // 0x1c
};

struct tagFUNC {
    char pad_0[8];
    void *body;              // 0x08: tagFUNCBody **
    char pad_c[0x58 - 0xc];    int field_58;            // 0x58
    char pad_5c[0x74 - 0x5c];
    tagSYM *field_74;        // 0x74
    tagSYM *field_78;        // 0x78
    char pad_7c[4];
    tagSYM *field_80;        // 0x80
    char pad_84[0x98 - 0x84];
    int field_98;            // 0x98
    char pad_9c[0xac - 0x9c];
    unsigned field_ac;       // 0xac
    char pad_b0[0xe4 - 0xb0];
    unsigned field_e4;       // 0xe4
    unsigned field_e8;       // 0xe8
};

extern TupleType g_103fa808, g_103fa804, g_103fa810, g_103fa814;

Tuple *__fastcall MdmMakePushReg(int reg, Tuple *where);
Tuple *__fastcall LoMakePushReg(int reg, Tuple *where);
unsigned long __fastcall MapOpcode(unsigned long opcode);
int __fastcall MdmIsOneOfFrameRegs(tagFUNC *func, unsigned long reg);
Tuple *__fastcall MakePhysReg(unsigned long reg, TupleType type);
void __fastcall SsaRemoveAllUses(Tuple *t);

// Pushes the callee-saved registers that the prolog has to save before a call.
// @ 0x100933b0 open 79% regalloc: tls_index is reloaded instead of kept in ebx, func and the tls base swap registers, and one local is missing (frame 0xc, the original 0x10)
Tuple *__fastcall SavePushCallees(tagFUNC *func, Tuple *where, int count)
{
    int saved = 0;
    func->field_98 = (unsigned char)func->field_e8 >> 7;

    int idx = 0x64;
    for (unsigned reg = 1; reg <= 0x10; reg++, idx += 0x64) {
        if ((RegAttrib[reg] & 3) != 1)
            continue;
        RegEntry *e = (RegEntry *)((char *)tls_0.regs + idx);
        if (!(e->flags & 0x10))
            continue;
        unsigned bit = 1u << (e->field_2c + (reg > 0x10 ? 0x10 : 0));
        if (!(func->field_ac & bit))
            continue;
        if (MdmIsOneOfFrameRegs(func, reg))
            continue;
        ++saved;
    }
    count -= saved;

    if (func->field_e8 & 0x4000000) {
        where = MdmMakePushReg(6, where);
        tls_0.field_11964++;
        func->field_98++;
        if (!(func->field_e4 & 0x80000)) {
            Tuple *a = MakePhysReg(5, g_103fa808);
            Tuple *b = MakePhysReg(5, g_103fa808);
            Tuple *u = Tuple::MakeUnary(0x1fe, g_103fa804, b, a, Tuple::InsertAfter, where);
            Tuple::AppendSrc(u, MakePhysReg(0x161, g_103fa810));
            tls_0.field_11964++;
        }
        if (func->field_e8 & 0x10000000) {
            Tuple *a = MakePhysReg(5, g_103fa808);
            Tuple *b = MakePhysReg(6, g_103fa808);
            Tuple *u = Tuple::MakeUnary(0x1fe, g_103fa804, b, a, Tuple::InsertAfter, where);
            Tuple::AppendSrc(u, MakePhysReg(0x161, g_103fa810));
            Tuple *p = (*(tagFUNCBody **)func->body)->first;
            while (p->opcode != 0x595)
                p = Tuple::FindNext(p, 0x16);
            Tuple *ex = Tuple::MakeExcept(0x577, g_103fa814);
            ex->line = p->line;
            Tuple::AppendSrc(ex, MakePhysReg(6, g_103fa808));
            Tuple::InsertAfter(p, ex);
            tls_0.field_11964++;
        }
        unsigned long r = func->field_78->field_20;
        if (r != 6 && r != 5) {
            where = MdmMakePushReg(r, where);
            tls_0.field_11964++;
            func->field_98++;
        }
        r = func->field_74->field_20;
        if (r != 6 && r != 5 && func->field_74 != func->field_78) {
            where = MdmMakePushReg(r, where);
            tls_0.field_11964++;
            func->field_98++;
        }
    } else {
        if (func->field_58) {
            where = MdmMakePushReg(func->field_58, where);
            tls_0.field_11964++;
            func->field_98++;
        }
        unsigned long r = func->field_78->field_20;
        if (r != 5) {
            where = MdmMakePushReg(r, where);
            tls_0.field_11964++;
            func->field_98++;
        }
        if (func->field_e8 & 0x10000000) {
            Tuple *a = MakePhysReg(5, g_103fa808);
            Tuple *b = MakePhysReg(5, g_103fa808);
            Tuple *u = Tuple::MakeUnary(0x1fe, g_103fa804, b, a, Tuple::InsertAfter, where);
            Tuple::AppendSrc(u, MakePhysReg(0x161, g_103fa810));
            tls_0.field_11964++;
        }
        r = func->field_74->field_20;
        if (r != 5 && func->field_74 != func->field_78)
            where = MdmMakePushReg(r, where);
    }

    idx = 0x64;
    for (unsigned reg = 1; reg <= 0x10; reg++, idx += 0x64) {
        if ((RegAttrib[reg] & 3) != 1)
            continue;
        RegEntry *e = (RegEntry *)((char *)tls_0.regs + idx);
        if (!(e->flags & 0x10))
            continue;
        unsigned bit = 1u << (e->field_2c + (reg > 0x10 ? 0x10 : 0));
        if (func->field_ac & bit)
            continue;
        if (MdmIsOneOfFrameRegs(func, reg))
            continue;
        if (count > 0) {
            --count;
            continue;
        }
        Tuple *p = LoMakePushReg(reg, where);
        p->opcode = MapOpcode(0x81);
        tls_0.field_11964++;
        func->field_98++;
        where = p;
    }

    if (func->field_e4 & 0x80000) {
        tagSYM *r = *(tagSYM **)((char *)func->field_80 + 0x20);
        if (!(((RegEntry *)((char *)tls_0.regs + r->field_20 * 0x64))->flags & 0x10))
            where = MdmMakePushReg(r->field_20, where);
    }
    return where;
}
