// Batch 126: pogoinline.obj (PogoInlineEntryBlockFromBranchNum, PogoInlineFindPartialInlinee)
// and coff.obj (coff_fix2faroffsets48).
#include "fleet/pogoinline_s056.h"

// ---- coff.obj ----

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

// The fields of a symbol coff.obj reads: at +0xc the symbol of its section.
struct CoffSymbolView {
    char pad_0[0xc];
    tagSYMBOL *field_c;
};

// The thread block at offset 8, as coff.obj sees it.
struct CoffTls {
    char pad_0[0x6e4];
    int field_6e4;
};

struct DATABUF {
    void Fixup(unsigned long, tagSYMBOL *, unsigned short);
};

extern "C" int __tls_index;
extern "C" unsigned long __readfsdword(unsigned long);
#pragma intrinsic(__readfsdword)

// The thread's block, reached the way the original does: fs:[0x2c] -> slot -> +8.
#define TLS8 ((CoffTls *)(*(char **)(__readfsdword(0x2c) + __tls_index * 4) + 8))

long __fastcall coff_sectid(tagSYMBOL *);
void __fastcall coff_fixup(unsigned long, tagSYMBOL *, unsigned short);

// The original clears ecx before it reads the state for the third test, and compares with it: probably the first value of a
// local, not the constant of the compare. Tried and not kept: `DATABUF *target = 0;` set to `buf` by one test of the state and
// used after a second, which c2 folds into the first. It gives the clear where the original has it, but leaves a test the
// original does not have (317 bytes; the original has 310, this body 312). A flag, or `target` tested or set inside the
// branch, loses the clear.
// Nearer under forcing, but lower in the figure (it counts fs:[0x2c] as different there): the state read as `&tls_0.state`
// (`state` at offset 8 of `tls_0`, a member of PogoInlineTls below) in all tests, with that `target`. With `reg off esi;
// reg state#1 edi` every register and the clear are then right, the size is the original's, and three places are left
// (18 bytes): how the third state address is formed (lea or add), its field read into eax and tested instead of compared
// with ecx, and the last lea one place early. That form needs `class AccessControlled` and `class ValidateNoWorkerWrite`,
// which the header declares struct.
// @ 0x101b63a0 open 93% regalloc: off and the TLS index take each other's registers (original: off esi, index/state edi); also the original compares the third test with a cleared ecx, which is probably the first value of a local
void __fastcall coff_fix2faroffsets48(unsigned long off, tagSYMBOL *sym1, tagSYMBOL *sym2, DATABUF *buf)
{
    CoffSymbolView *s1 = (CoffSymbolView *)sym1;
    CoffSymbolView *s2 = (CoffSymbolView *)sym2;
    if (s1->field_c) {
        CoffTls *state = TLS8;
        if (!state || !state->field_6e4 || !SymbolEmission::DeferSymbolEmission.value)
            coff_sectid(s1->field_c);
    }
    if (s2->field_c) {
        CoffTls *state = TLS8;
        if (!state || !state->field_6e4 || !SymbolEmission::DeferSymbolEmission.value)
            coff_sectid(s2->field_c);
    }
    CoffTls *state = TLS8;
    if (state && state->field_6e4)
        buf->Fixup(off, sym1, 0xb);
    else
        coff_fixup(off, sym1, 0xb);
    if (state && state->field_6e4)
        buf->Fixup(off + 4, sym2, 0xb);
    else
        coff_fixup(off + 4, sym2, 0xb);
    if (state && state->field_6e4)
        buf->Fixup(off + 8, sym1, 0xa);
    else
        coff_fixup(off + 8, sym1, 0xa);
    if (state && state->field_6e4)
        buf->Fixup(off + 0xa, sym2, 0xa);
    else
        coff_fixup(off + 0xa, sym2, 0xa);
}

// ---- pogoinline.obj ----

// A tuple as pogoinline.obj reads it: the instruction kind, the branch probe at
// +0x28, and the extra branch field at +0x3c.
struct PogoTupleView {
    char pad_0[8];
    unsigned long opcode;      // 0x8
    unsigned char kind;         // 0xc
    char pad_d[0xb];
    PogoTupleView *prev;        // 0x18
    char pad_1c[0xc];
    tagPROBEINFO *field_28;     // 0x28
    char pad_2c[0x10];
    int field_3c;               // 0x3c
};

// The branch probe fields PogoGetBranchStatus and the bit-number expression read.
struct tagPROBEINFO {
    char pad_0[8];
    unsigned field_8;           // 0x8
    char pad_c[8];
    unsigned char field_14;     // 0x14
};

// A flow-graph arc: at +0xc the block it leads to.
struct tagARC {
    char pad_0[0xc];
    tagBLOCK *destination;      // 0xc
};

int __fastcall PogoGetBranchStatus(tagPROBEINFO *);
int __fastcall PogoBranchInverted(Tuple *);
void __fastcall FgTakenNotTaken(tagBLOCK *, tagARC **, tagARC **);

// Whether an opcode of a branch tuple is one of the real branch opcodes.
static __forceinline bool IsBranchOpcode(unsigned op)
{
    if (op == 0x54d)
        return true;
    if (op <= 0x5bb)
        return false;
    return op < 0x71d && op != 0x627 && op != 0x63f && op != 0x6ae && op != 0x6af;
}

tagBLOCK *__fastcall PogoInlineEntryBlockFromBranchNum(tagBLOCK *block, unsigned int branchNum);

// The object at the head of a tagFUNC: its call graph node at +0x58, a flags byte at +0xae.
struct FuncHead {
    char pad_0[0x58];
    tagCALLGRAPHNODE *node;     // 0x58
    char pad_5c[0xae - 0x5c];
    unsigned char flags_ae;     // 0xae
};

// The thread block at offset 0: the block count at +0xdc50.
struct PogoInlineTls {
    char pad_0[0xdc50];
    int field_dc50;
};
extern __declspec(thread) PogoInlineTls tls_0;

struct tagGRAPH;
void __fastcall GrInitUnvisited(tagGRAPH *);
void __fastcall GrInitUnvisited2(tagGRAPH *);
// FbvCreate's public name takes a count too (bitvect.obj); pogoinline.h knows the one-argument form only.
extern tagBV *__fastcall FbvCreate(tagMEMPOOL n, unsigned long count);
int PogoInlineMarkPtInlBlocks(tagFLOWGRAPH *, tagBLOCK *, __int64, int, tagBV *, int *);

int __fastcall PogoInlineFindPartialInlinee(tagFUNC *f, tagPOGODATASET *ds);

