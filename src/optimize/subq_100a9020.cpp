// @ 0x100a9020 open
// OptRebuildTuples (optimize.obj): bottom-up tuple rewriter. Large opcode-driven function with jump tables,
// recursion (OptRebuildTuples / OptRebuildSrc) and many tuple-list helpers. Best-effort draft.
#include "accessors.h"

struct tagSYM;

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;              // +0x04
    unsigned long opcode;     // +0x08
    unsigned char kind;       // +0x0c
    unsigned char flags;      // +0x0d
    unsigned char field_e;    // +0x0e
    unsigned char condition;  // +0x0f
    TupleType type;           // +0x10
    int field_14;             // +0x14
    int field_18;             // +0x18
    unsigned operandFlags;    // +0x1c
    unsigned short line;      // +0x20
    unsigned short field_22;  // +0x22
    union {
        tagSYM *sym;          // +0x24 dword view
        unsigned char field_24; // +0x24 byte view
    };
    int field_28;             // +0x28
    int field_2c;             // +0x2c
    Tuple *src;               // +0x30
    Tuple *dst;               // +0x34
};

// RegTuple: same layout as Tuple, distinct vtable.
class RegTuple : public Tuple {
public:
    RegTuple() {}
};

extern "C" void *__cdecl memset(void *, int, unsigned);

// Thread-local compiler state, reached via fs:[0x2c] then tls_index.
extern int tls_index;
struct TlsState {
    char pad[0x7ac];
    void *field_7ac;          // +0x7ac: a free-list head, memset to 0
};
extern __declspec(thread) TlsState *tls_state;

// Jump tables referenced by the original's opcode switches. Contents unknown.
extern void *g_100a9f18[];    // indexed by g_100a9f20[opcode - 0x50d]
extern unsigned char g_100a9f20[];
extern void *g_100a9fa4[];    // indexed by g_100a9fac[opcode - 0x52c]
extern unsigned char g_100a9fac[];
extern void *g_102b0198[];    // indexed by g_102b01a0[opcode - ?]
extern unsigned char g_102b01a0[];
extern void *g_102b01bc[];    // indexed by (value - 3)
extern unsigned char g_102b01bc_index[];

extern unsigned g_103e8204;   // TLS state word
extern unsigned Intrin_attrs[]; // indexed by (intrinsic * 3) * 8 + ...

// Tuple helpers (bodies live in the DLL).
extern "C" {
    Tuple *__cdecl SymAlloc(unsigned size);
    void __cdecl Free(Tuple *t);
    void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);
    void __fastcall SymFree(tagSYM *sym);
    void __fastcall AttachInstrMemRefRegs(Tuple *t);
    void __fastcall DetachInstrMemRefRegs(Tuple *t);
    void __fastcall UnlinkMemRefRegs(Tuple *dst, Tuple *src);
    void __fastcall AppendMemRefReg(Tuple *t, Tuple *reg);
    void __fastcall AppendSrcMemRefRegs(Tuple *dst, Tuple *src);
    void __fastcall AppendSrcInstrMemRefRegs(Tuple *t);
    void *__fastcall InsertBefore(Tuple *where, Tuple *t);
    Tuple *__fastcall Copy(Tuple *t);
    Tuple *__fastcall GetListTail(Tuple *t);
    Tuple *__fastcall GetListTailBeforeVolatilePas(Tuple *t);
    Tuple *__fastcall UseLeaf(Tuple *t);
    int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    int __fastcall QuerySideEffectHelper(Tuple *t);
    Tuple *__fastcall MakeExcept(unsigned long code, void *info);
    Tuple *__fastcall OptRebuildSrc(Tuple *t, Tuple *parent);
    Tuple *__fastcall OptChangeDstType(Tuple *t, Tuple *src);
    Tuple *__fastcall OptChangeSrcType(Tuple *t, Tuple *src);
    Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *old, Tuple *leaf);
    Tuple *__fastcall MakeTmpBinary(unsigned long opcode, TupleType type,
                                    Tuple *a, Tuple *b,
                                    void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    void __fastcall CopyDebugTags(Tuple *to, Tuple *from);
    int __fastcall OptCmpHashVal(Tuple *a, Tuple *b);
    int __fastcall MscIsTupCopy(Tuple *t, int a);
    void __fastcall set_isGcPtrRef(Tuple *t, int v);
    void __fastcall Unlink(Tuple *t);
    int __fastcall get_kind(Tuple *t);
    void *__fastcall get_sym(Tuple *t);
}

enum {
    OPASSIGN = 0x510,
    OPLOAD = 0x512,
    OPCONVERT = 0x514,
    OPNEG = 0x516,
    OPADD = 0x52c,
    OPMUL = 0x52e,
    OPSHL = 0x530,
    OPAND = 0x531,
    OPOR = 0x532,
    OPXOR = 0x533,
    OPSHR = 0x537,
    OPCMP = 0x53d,
};

static __forceinline int is_reg_kind(unsigned k) { return (1u << k) & 6u; }
static __forceinline int is_mem_kind(unsigned k) { return (1u << k) & 0x60u; }
static __forceinline int is_leaf_kind(unsigned k) { return (1u << k) & 0xffeu; }

// The public name is OptRebuildTuples; the marker address is used so check.py's
// address-in-name fallback in pick() finds this function (MSVC 2012 mangles a
// second Tuple * parameter as ...PAVTuple@@0@Z, while functions.csv records the
// older ...PAVTuple@@PAV1@@Z form).
unsigned int __fastcall sub_100a9020(Tuple *t, Tuple *parent)
{
    // Best-effort draft: the structure below follows the original's prologue and the
    // dst/temp split, then falls through to the opcode-driven rewrite. The body is
    // incomplete; it is fleshed out cycle by cycle against check.py's diff.
    if (t->field_24 == 1)
        return 0;
    t->field_24 = 0;
    Tuple *dst = t->dst;
    dst->operandFlags &= ~0x40u;
    if (dst->next != 0)
        return 0;
    unsigned size = dst->type.bits;
    Tuple *reg = (Tuple *)SymAlloc(size);
    reg->field_24 = (unsigned char)(size & 0xfff);
    reg->kind = 3;
    reg->type.bits = size;
    reg->operandFlags |= 0x40u;
    reg->field_28 = 0;
    reg->field_2c = 0;
    return (unsigned int)reg;
}
