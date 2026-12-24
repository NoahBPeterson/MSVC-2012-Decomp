// Remaining mdmisc lowering routines, reconstructed from their disassembly.
#include "internal.h"
#include "accessors.h"

CHECKED_READ(src)

CHECKED_READ(kind)

CHECKED_READ(opcode)

struct tagSYMBOL;
struct tagFUNC { char pad[8]; };

extern int tls_index;
extern void *g_103fa80c;
extern void *g_103fa814;
extern int AlignmentInfo[];
extern void *g_103fa808;
extern void *g_103fa818;
extern void *g_103fa824;

void __fastcall Remove(Tuple *t);
unsigned __fastcall MapOpcode(unsigned op);
void __fastcall ReplaceSrc(Tuple *t, Tuple *a, Tuple *b);
Tuple *__fastcall FindNextOpcode(Tuple *t, unsigned op);
Tuple *__fastcall FindPrevOpcode(Tuple *t, unsigned op);
Tuple *__fastcall FindPrevInstrBB(Tuple *t);
void __fastcall MdmEnsureSegNotIllegalEnd(tagFUNC *, Tuple *, Tuple *);
void __fastcall set_region(Tuple *t, void *region);
unsigned __fastcall MdmOprEncodeCost(Tuple *t);
int __fastcall csize(Tuple *t);
int __fastcall decode(void *op, int, int, int, int, void *);
Tuple *__fastcall MakeInstr(unsigned op, TupleType type, Tuple *a, void *, void *extra);
Tuple *__fastcall FindReg(tagBLOCK *b, unsigned reg);
Tuple *__fastcall MakeEa(TupleType type, Tuple *a, Tuple *b, void *, void *);
Tuple *__fastcall MakeUnary(unsigned op, TupleType type, Tuple *a, void *, void *extra);
Tuple *__fastcall FindNextOpcodeBB(Tuple *t, unsigned op);
Tuple *__fastcall MscGetCorrespondingXMMRegister(int, int);
Tuple *__fastcall MakePhysReg(unsigned reg, TupleType type, void *, void *);
Tuple *__fastcall MakeTmpVar(TupleType type, void *);
int __fastcall alloalign(int);
int __fastcall align_from_coff_scn_align(int);
void __fastcall to_be_emitted(tagSYMBOL *sym);

// Offset into the thread block where the read-mostly compiler state lives.
struct Tls4 { char pad[8]; char state[0x123ec]; int flag; int spare[0x200]; };
extern __declspec(thread) Tls4 tls_4;

void __fastcall MdmPatchSetJmps(tagFUNC *func);

unsigned __fastcall MdmDefCost(Tuple *t);

// @ 0x101046e0 open 56% layout: the cold repair path and the 0x59f search were moved away by the profile
void __fastcall MdmEnsureNotIllegalEnd(tagFUNC *func)
{
    Tuple *t = *(Tuple **)((char *)func + 8);
    Tuple *b = *(Tuple **)((char *)t + 0);
    Tuple *found = FindNextOpcode(*(Tuple **)((char *)b + 0x1c), 0x54e);
    if (!found) {
        Tuple *last = *(Tuple **)(*(char **)(*(Tuple **)((char *)t + 4) + 0x20) + 0x18);
        MdmEnsureSegNotIllegalEnd(func, last, found);
        return;
    }
    Tuple *p = FindPrevInstrBB(found);
    if (!p || Read_kind(p) != 0xe)
        return;
    Tuple *c = Tuple::MakeIntConst(*(TupleType *)&g_103fa80c, 3);
    Tuple *u = Tuple::MakeUnaryNoDst(0xfb, *(TupleType *)&g_103fa814, c, Tuple::InsertBefore, found);
    set_region(u, *(void **)((char *)p + 0x1c));
    u->field_2c = p->field_2c;
}

int __fastcall MdmDataAlignment(tagSYMBOL *sym);

// @ 0x10141850 open 64% schedule: the 64-bit range test and the reg-class checks use different branch shapes
int __fastcall MdmCanShortenLoadImmedWithReg(Tuple *t, Tuple *other, tagSYM *sym)
{
    __int64 a = *(int *)((char *)Read_src(t) + 0x28) + ((__int64)*(int *)((char *)Read_src(t) + 0x2c) << 32);
    __int64 b = *(int *)((char *)other + 0x28) + ((__int64)*(int *)((char *)other + 0x2c) << 32);
    __int64 d = a - b + 0x80;
    if ((unsigned)(d >> 32) > 0 || (unsigned)d > 0xff)
        return 0;
    Tuple *dst = t->dst;
    unsigned type = *(unsigned short *)((char *)dst + 0x10) & 0xfff;
    if (type > (unsigned)(sym->field_24 >> 3))
        return 0;
    int c = 0;
    if (*(int *)((char *)*(Tuple **)((char *)sym + 0xc) + 0x20) < 9)
        c = 1;
    if (*(int *)((char *)*(Tuple **)((char *)Read_src(dst) + 0xc) + 0x20) >= 9)
        c = 0;
    if ((unsigned)d < 0x80)
        return 2 - c;
    return 0;
}
