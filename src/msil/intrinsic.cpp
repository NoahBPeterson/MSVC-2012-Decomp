// MSIL intrinsic operators: lower an opcode into an intrinsic tuple and copy it.
#include "msil.h"

// The operand type for these intrinsics is held in the TLS block at 0xdca0.
// The checker resolves the name tls_0 with a 0xdca0 displacement to that TLS slot.
struct TlsType { unsigned bits; };
struct TlsPad { char pad[0xdca0]; TlsType type; };
extern __declspec(thread) TlsPad tls_0;
#define TLS_TYPE (*(TupleType *)&tls_0.type)

struct SrcInfo { char pad[0x18]; int field_18; };

// The same TLS type seen through the state block that starts 8 bytes into the
// thread block (materialising that pointer keeps the add of 8 separate).
struct TlsState { char pad[0xdc98]; unsigned typeBits; };

// @ 0x101fa090 open
// regalloc: original leaves arg1 of MakeIntrinsic in ecx without setting it; ours emits `xor ecx,ecx` (2 bytes).
Tuple *__fastcall MSILArglist(Tuple *t, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg(TLS_TYPE);
    Tuple *r = Tuple::MakeIntrinsic(0, TLS_TYPE, tmp, 0, 0, 0, 0, 0xba9, Tuple::InsertBefore, where);
    ((SrcInfo *)tmp->field_24)->field_18 = (int)r;
    Tuple *result = Tuple::Copy(tmp, (tagMEMPOOL)0);
    ((SrcInfo *)result)->field_18 = (int)t;
    return result;
}

// @ 0x10200ac0 exact
Tuple *__fastcall MSILSizeof(Tuple *t, Tuple *a, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg(g_103fa1a4.type);
    Tuple *u = Tuple::MakeTmpUnary(0x50d, a->type, a, Tuple::InsertBefore, where);
    Tuple *r = Tuple::MakeIntrinsic(0, g_103fa1a4.type, tmp, u->dst, 0, 0, 0, 0x535, Tuple::InsertBefore, where);
    ((SrcInfo *)tmp->field_24)->field_18 = (int)r;
    Tuple *result = Tuple::Copy(tmp, (tagMEMPOOL)0);
    ((SrcInfo *)result)->field_18 = (int)t;
    return result;
}

// @ 0x101feae0 open
// regalloc: only the choice of ebx/esi/edi for the three live temporaries differs.
Tuple *__fastcall MSILLoadLen(Tuple *t, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg(g_103fa1a4.type);
    int saved = ((SrcInfo *)t)->field_18;
    Tuple *u = Tuple::MakeTmpUnary(0x50d, t->type, t, Tuple::InsertBefore, where);
    Tuple *r = Tuple::MakeIntrinsic(0, g_103fa1a4.type, tmp, u->dst, 0, 0, 0, 0x17e, Tuple::InsertBefore, where);
    ((SrcInfo *)tmp->field_24)->field_18 = (int)r;
    Tuple *result = Tuple::Copy(tmp, (tagMEMPOOL)0);
    ((SrcInfo *)result)->field_18 = saved;
    return result;
}

// @ 0x101feed0 open
// regalloc: original has MakeTmpUnary between MakeTmpReg and MakeIntrinsic; ours compiles a shorter body.
Tuple *__fastcall MSILLoadToken(Tuple *t, Tuple *a, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg(TLS_TYPE);
    Tuple *u = Tuple::MakeTmpUnary(0x50d, a->type, a, Tuple::InsertBefore, where);
    Tuple *r = Tuple::MakeIntrinsic(0, TLS_TYPE, tmp, u->dst, 0, 0, 0, 0x340, Tuple::InsertBefore, where);
    ((SrcInfo *)tmp->field_24)->field_18 = (int)r;
    Tuple *result = Tuple::Copy(tmp, (tagMEMPOOL)0);
    ((SrcInfo *)result)->field_18 = (int)t;
    return result;
}

// @ 0x101ff020 open
// frame: original uses two stack locals and sub esp,0xc; ours uses one.
Tuple *__fastcall MSILLocAlloc(Tuple *t, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg(TLS_TYPE);
    int saved = ((SrcInfo *)t)->field_18;
    Tuple *u = Tuple::MakeTmpUnary(0x50d, t->type, t, Tuple::InsertBefore, where);
    Tuple *r = Tuple::MakeIntrinsic(0, TLS_TYPE, tmp, u->dst, 0, 0, 0, 0xd8, Tuple::InsertBefore, where);
    ((SrcInfo *)tmp->field_24)->field_18 = (int)r;
    Tuple *result = Tuple::Copy(tmp, (tagMEMPOOL)0);
    ((SrcInfo *)result)->field_18 = saved;
    return result;
}

// @ 0x101fed80 open
// frame: original is larger because it sets isGcPtrRef and keeps both temporaries live.
Tuple *__fastcall MSILLoadStr(Tuple *t, Tuple *a, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg(TLS_TYPE);
    Tuple *u = Tuple::MakeTmpUnary(0x50d, a->type, a, Tuple::InsertBefore, where);
    Tuple *r = Tuple::MakeIntrinsic(0, TLS_TYPE, tmp, u->dst, 0, 0, 0, 0x17a, Tuple::InsertBefore, where);
    ((SrcInfo *)tmp->field_24)->field_18 = (int)r;
    tmp->set_isGcPtrRef(1);
    *((unsigned char *)&tmp->prev + 0xa) |= 0x40;
    Tuple *result = Tuple::Copy(tmp, (tagMEMPOOL)0);
    ((SrcInfo *)result)->field_18 = (int)t;
    return result;
}

// @ 0x101fe2d0 open
// other: original calls MakeTmpUnary twice and MSILUntangleExprs; the TLS type source differs.
Tuple *__fastcall MSILInitObj(Tuple *t, Tuple *a, Tuple *where)
{
    int saved = ((SrcInfo *)t)->field_18;
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, t->type, t, Tuple::InsertBefore, where);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, a->type, a, Tuple::InsertBefore, where);
    Tuple *r = Tuple::MakeIntrinsic(0, TLS_TYPE, t, u1->dst, 0, 0, 0, 0x21a, Tuple::InsertBefore, where);
    ((SrcInfo *)t->field_24)->field_18 = (int)r;
    return MSILUntangleExprs(t, u2);
}

// @ 0x101fe530 open
// other: original uses g_103fa184 plus the operand's own type; TLS/type source differs.
Tuple *__fastcall MSILIsInst(Tuple *t, Tuple *a, Tuple *where)
{
    Tuple *tmp = Tuple::MakeTmpReg(g_103fa184.type);
    int saved = ((SrcInfo *)t)->field_18;
    Tuple *u1 = Tuple::MakeTmpUnary(0x50d, t->type, t, Tuple::InsertBefore, where);
    Tuple *u2 = Tuple::MakeTmpUnary(0x50d, a->type, a, Tuple::InsertBefore, where);
    Tuple *r = Tuple::MakeIntrinsic(0, g_103fa184.type, tmp, u1->dst, 0, 0, 0, 0xba8, Tuple::InsertBefore, where);
    ((SrcInfo *)tmp->field_24)->field_18 = (int)r;
    Tuple *result = Tuple::Copy(tmp, (tagMEMPOOL)0);
    ((SrcInfo *)result)->field_18 = saved;
    return result;
}
