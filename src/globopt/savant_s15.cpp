// Hash table initialisation for the global optimiser's expression hash, and the comparison of the
// operands of a compare in its special cases.
#include "globopt.h"

// A pooled bit vector: its bucket list, or the next free vector when it is free, and the pool it
// belongs to.
struct tagBV {
    void *head;                             // 0x00
    signed char pool;                       // 0x04
};

// A node of a bit vector's bucket list: the 64-bit-aligned key it stands for and the two mask words.
struct tagSBV {
    unsigned base;                          // 0x00
    unsigned bits1;                         // 0x04
    unsigned bits2;                         // 0x08
    tagSBV *next;                           // 0x0c
};

struct tagSBVNEXTPOS {
    int field_0;
};

// The indirect map the hash keeps for indirect operands.
class IndirMap {
public:
    void *head;
    int field_4;
};

// A symbol of the compiler's symbol table, as the hash walk reads it.
struct HshSym {
    char pad_0[0x8];
    unsigned short field_8;                 // 0x08
    char pad_a[0x2];
    void *field_c;                          // 0x0c
    void *field_10;                         // 0x10
    char pad_14[0xc];
    unsigned field_20;                      // 0x20
    char pad_24[0x14];
    void *field_38;                         // 0x38
};

// A node of one of the hash's symbol chains: the next node and the symbol it holds.
struct HshNode {
    HshNode *next;                          // 0x00
    HshSym *sym;                            // 0x04
};

enum tagMEMPOOL { MEMPOOL_HASH = 13 };

// Floating-point model operations, as fpmodel.obj numbers them.
enum FPMOperation { FPMOperationMul = 3 };

extern __declspec(thread) unsigned char tls_0[0x129c0];
extern int g_100013b0[];
extern int g_100013b4[];

void __fastcall freemem(tagMEMPOOL pool);
char *__fastcall getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *dst, int value, unsigned size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
unsigned long __fastcall SbvCount(tagBV *bv);
template <int Pool, class T> T *__fastcall Allocate();
unsigned char __fastcall FPMOperationIsAllowed(FPMOperation op);
unsigned char GoptGetCondCode(Tuple *t);
int __fastcall sub_1014e140(unsigned short mask, const void *a, const void *b);

// The floating-point model's state, reached through the compiler's thread block.
struct FpModelState {
    char pad_0[0x394];
    unsigned flags;                       // 0x394
};
struct TlsFpModel {
    char pad_0[0x848];
    FpModelState *state;                  // 0x848
};

// A symbol's definition chain, as the hash walk reads it.
struct HshDef {
    char pad_0[4];
    HshDef *field_4;                      // 0x04
    char pad_8[4];
    HshDef *field_c;                      // 0x0c
    char pad_10[0x10];
    unsigned field_20;                    // 0x20
};

// The fields of a symbol a compare's operands are compared by.
struct CmpSym {
    char pad_0[8];
    unsigned short field_8;               // 0x08
    char pad_a[2];
    CmpSym *field_c;                      // 0x0c
    void *field_10;                       // 0x10
    char pad_14[0x10];
    int field_24;                         // 0x24
    int field_28;                         // 0x28
};

// The hash's part of the compiler's thread state.
struct HashState {
    char pad_0[0x450];
    tagSBV *poolFree[47];                  // 0x450: free nodes of each pool
    tagSBV *poolEnd[47];                   // 0x50c: the end of each pool's chunk
    char pad_5c8[0x34];
    tagBV *freeBvs;                        // 0x5fc: free bit vectors
    char pad_600[0xe0f0 - 0x600];
    tagSBV *buckets[0x65];                 // 0xe0f0: entries by bucket
    unsigned count;                        // 0xe284
    int field_e288;                        // 0xe288
    int field_e28c;                        // 0xe28c
    void *field_e290;                      // 0xe290
    tagBV **field_e294;                    // 0xe294
    tagBV **field_e298;                    // 0xe298
    tagBV **field_e29c;                    // 0xe29c
    tagBV **field_e2a0;                    // 0xe2a0
    tagBV *field_e2a4;                     // 0xe2a4
    tagBV *field_e2a8;                     // 0xe2a8
    tagBV *field_e2ac;                     // 0xe2ac
    tagBV *field_e2b0;                     // 0xe2b0
    char pad_e2b4[0xeabc - 0xe2b4];
    tagBV *field_eabc;                     // 0xeabc
    tagBV *field_eac0;                     // 0xeac0
    IndirMap *field_eac4;                  // 0xeac4
    char pad_eac8[0xebc4 - 0xeac8];
    unsigned field_ebc4;                   // 0xebc4
    char pad_ebc8[0xebf0 - 0xebc8];
    void **field_ebf0;                     // 0xebf0
    void *field_ebf4;                      // 0xebf4
    tagBV *field_ebf8;                     // 0xebf8
    tagBV *field_ebfc;                     // 0xebfc
    tagBV *field_ec00;                     // 0xec00
    char pad_ec04[0xec1c - 0xec04];
    void **field_ec1c;                     // 0xec1c
    char pad_ec20[0xec48 - 0xec20];
    unsigned field_ec48;                   // 0xec48
};

// @ 0x10061da0 open 76% regalloc: the original keeps the comparison results in registers where this build spills them to nine extra stack slots, and it tests the condition chain with dec where this build compares
unsigned char __fastcall GoptCompareSpecialCase(Tuple *t, __int64 *sa, __int64 *sb,
                                                unsigned __int64 *ua, unsigned __int64 *ub,
                                                unsigned char *isUnsigned)
{
    Tuple *a = t->src;
    Tuple *b = a->next;
    unsigned base = t->type.bits & 0x1f000;
    __int64 s = 0;
    unsigned __int64 u1 = 0, u2 = 0;
    unsigned char uns = 0;
    unsigned char ret = 0;
    for (;;) {
        // A float operation the model does not allow is not compared by its leaves.
        if (base != 0x5000 || !(((TlsFpModel *)((char *)tls_0 + 8))->state->flags & 0x80000000)
            || FPMOperationIsAllowed(FPMOperationMul)) {
            // Equal operands: the comparison is known, and only its signedness is interesting.
            if (Tuple::CmpLeafs(a, b) == 0) {
                unsigned bt = (t->type.bits >> 12) & 0x1f;
                s = 1;
                u1 = 1;
                u2 = 1;
                uns = bt == 5 ? 1 : bt == 1;
                ret = 1;
                break;
            }
        }

        // Two floating constants: compare their real values for the condition code.
        if (a->kind == 8 && b->kind == 8) {
            if (sub_1014e140(1, &a->field_24, &a->field_24)
                && sub_1014e140(1, &b->field_24, &b->field_24)) {
                unsigned char cc = GoptGetCondCode(t);
                if (cc == 1 || cc == 2) {
                    __int64 r = (__int64)sub_1014e140(1, &a->field_24, &b->field_24);
                    s = 1;
                    u2 = 1;
                    u1 = (unsigned __int64)r;
                    ret = 1;
                    break;
                }
                if (cc == 3) {
                    __int64 r = (__int64)sub_1014e140(4, &a->field_24, &b->field_24);
                    u1 = (unsigned __int64)(r == 0);
                    u2 = (unsigned __int64)r;
                    s = r;
                    ret = 1;
                    break;
                }
                if (cc == 5) {
                    __int64 r = (__int64)sub_1014e140(5, &a->field_24, &b->field_24);
                    u1 = (unsigned __int64)(r == 0);
                    u2 = (unsigned __int64)r;
                    s = r;
                    ret = 1;
                    break;
                }
                if (cc == 4) {
                    __int64 r = (__int64)sub_1014e140(2, &a->field_24, &b->field_24);
                    u1 = (unsigned __int64)r;
                    u2 = (unsigned __int64)(r == 0);
                    s = (__int64)(r == 0);
                    ret = 1;
                    break;
                }
                if (cc == 6) {
                    __int64 r = (__int64)sub_1014e140(3, &a->field_24, &b->field_24);
                    u1 = (unsigned __int64)r;
                    u2 = (unsigned __int64)(r == 0);
                    s = (__int64)(r == 0);
                    ret = 1;
                    break;
                }
            }
        }

        // One operand is a plain symbol with a value: order the two by their symbol numbers.
        if (a->kind == 3) {
            if (b->kind == 7 && (b->field_28 | b->field_2c) == 0 && base == 0x2000) {
                GoptGetCondCode(t);
                s = 0;
                u1 = 1;
                u2 = 0;
                ret = 1;
                break;
            }
        }

        // Both operands are register-like: compare the definitions they stand for.
        if (b->kind == 3) {
            CmpSym *asym = (CmpSym *)a->field_24;
            CmpSym *bsym = (CmpSym *)b->field_24;
            if (asym->field_c == bsym->field_c) {
                GoptGetCondCode(t);
                s = 0;
                u2 = 0;
                u1 = (unsigned __int64)(__int64)asym->field_28;
                ret = 1;
                break;
            }
            if (asym->field_8 == 4 || asym->field_8 == 3 || asym->field_8 == 5 || asym->field_8 == 6
                || bsym->field_8 == 4 || bsym->field_8 == 3 || bsym->field_8 == 5
                || bsym->field_8 == 6) {
                CmpSym *ac = asym->field_c;
                CmpSym *bc = bsym->field_c;
                if (ac->field_28 <= asym->field_28
                    && ac->field_28 + ac->field_24 >= asym->field_24 + asym->field_28
                    && asym->field_28 != asym->field_c->field_24
                    && bc->field_28 <= bsym->field_28
                    && bc->field_28 + bc->field_24 >= bsym->field_24 + bsym->field_28
                    && bsym->field_28 != bsym->field_c->field_24) {
                    unsigned char cc = GoptGetCondCode(t);
                    if (cc == 1 || cc == 2) {
                        s = 1;
                        u1 = 0;
                        u2 = 1;
                        ret = 1;
                        break;
                    }
                }
            }
        }

        // Finally the condition the compare sets: only a plain symbol without a value helps.
        if ((t->type.bits & 0x1f000) != 0x2000)
            break;
        Tuple *pos = 0;
        Tuple *u = Tuple::FindUseSym(t, (tagSYM *)t->dst->field_24, &pos);
        unsigned char code = u->kind == 0x10 ? u->field_3c : (u->condition & 0x1f);
        if (code == 3 || code == 6) {
            if (b->kind == 7 && (b->field_28 | b->field_2c) == 0) {
                s = 0;
                u1 = 1;
                u2 = 0;
                ret = 1;
            }
        } else if (code == 4 || code == 5) {
            if (a->kind == 7 && (a->field_28 | a->field_2c) == 0) {
                s = 1;
                u1 = 0;
                u2 = 1;
                ret = 1;
            }
        }
        break;
    }
    *ua = u1;
    *ub = u2;
    *sa = s;
    *isUnsigned = uns;
    return ret;
}

// The global optimiser's thread state, as the cleanup pass reads it.
struct GoptTls {
    char pad_0[0xdcb0];
    int lineStart;                       // 0xdcb0
    char pad_dcb4[0xdcbc - 0xdcb4];
    unsigned short line;                 // 0xdcbc
    char pad_dcbe[0xdd00 - 0xdcbe];
    int field_dd00;                      // 0xdd00
    char pad_dd04[0xde6c - 0xdd04];
    int field_de6c;                      // 0xde6c
    char pad_de70[0x1073c - 0xde70];
    int field_1073c;                     // 0x1073c
    char pad_10740[0x123f4 - 0x10740];
    int field_123f4;                     // 0x123f4
};

struct CleanBlock {
    CleanBlock *next;                    // 0x00
    CleanBlock *prev;                    // 0x04
    char pad_8[0x1c - 8];
    Tuple *marker;                       // 0x1c
    Tuple *last;                         // 0x20
};

struct tagFG {
    CleanBlock *first;                   // 0x00
    CleanBlock *last;                    // 0x04
};

struct tagFUNC {
    char pad_0[8];
    tagFG *graph;                        // 0x08
    char pad_c[0x48 - 0xc];
    int lineBase;                        // 0x48
    char pad_4c[0xe4 - 0x4c];
    unsigned flags;                      // 0xe4
};

extern int g_103e5f30;
extern int tls_index;

int InDPStubProcessing();
int MdmPutShorteningConverts();
unsigned long MapOpcode(unsigned long op);
void GoptRemove(Tuple *t);
void PogoTupRemoveBranch(Tuple *t);
void MscHandleBlockIntrinsic(Tuple *t, TupleType type);
TupleType LoptRemoveBlockMoveInitType(Tuple *t, unsigned char *flag);
tagSYM *SymMakeEquiv(tagSYM *a, tagSYM *b, TupleType type, unsigned long n, long off);
__int64 __fastcall sub_100ae740(__int64 value, TupleType type);

// @ 0x100a3260 open 80% layout: the original's profile-ordered blocks and its cold piece run in a different order than this build's, and the source chain keeps more values in registers
void __fastcall GoptCleanUp(tagFUNC *func)
{
    GoptTls *state = (GoptTls *)(void *)tls_0;
    tagFG *graph = func->graph;
    Tuple *end = graph->last->last;
    unsigned char changed = 0;
    state->field_de6c = 0;
    for (Tuple *t = graph->first->marker->next; t != end; t = t->next) {
        Tuple *next = t->next;
        state->line = t->line;
        if (t->line)
            state->lineStart = t->line + func->lineBase;

        unsigned op = t->opcode;
        if (op == 0x510 || op == 0x511) {
            // A copy: drop it when the two ends are the same leaf, else retype it.
            if (Tuple::CmpLeafs(t->src, t->dst) == 0 && !Tuple::QuerySideEffectHelper(t, 1)) {
                GoptRemove(t);
                continue;
            }
            unsigned bt = (t->type.bits >> 12) & 0x1f;
            if (bt == 6 || bt == 7) {
                Tuple::SetKind(t, 0xd);
                if (Tuple::HasVolatile(t))
                    t->opcode = MapOpcode(0x527);
                else
                    t->opcode = MapOpcode(0x525);
                continue;
            }
            if (state->field_1073c && t->reg && *(unsigned *)((char *)t->reg + 4) == 0x13)
                PogoTupRemoveBranch(t);
        }

        if (t->flags & 1) {
            // ---- the source operands ----
            Tuple *src = t->src;
            while (src) {
                Tuple *srcNext = src->next;
                unsigned type = 0;
                src->operandFlags &= 0xfffdffff;
                unsigned char k = src->kind;
                if (k == 7) {
                    if (t->get_kind() == 0xc && t->opcode != 0x514 && !Tuple::IsShiftOp(t)) {
                        type = t->type.bits;
                        __int64 v = sub_100ae740(*(__int64 *)&src->field_28, t->type);
                        src->field_28 = (int)v;
                        src->field_2c = (int)(v >> 32);
                        type ^= src->type.bits;
                        type &= 0x1ffff;
                        src->type.bits ^= type;
                    } else {
                        type = src->type.bits;
                        __int64 v = sub_100ae740(*(__int64 *)&src->field_28, src->type);
                        src->field_28 = (int)v;
                        src->field_2c = (int)(v >> 32);
                        type ^= src->type.bits;
                        type &= 0x1ffff;
                        src->type.bits ^= type;
                    }
                    src = srcNext;
                    continue;
                }
                if (((1u << k) & 6) != 0) {
                    if (t->get_kind() == 0xc && !(src->operandFlags & 0x80) && t->opcode != 0x514
                        && t->opcode != 0x51d && !Tuple::IsShiftOp(t)) {
                        type = t->type.bits;
                        type ^= src->type.bits;
                        type &= 0x1ffff;
                        src->type.bits ^= type;
                    } else {
                        type = src->type.bits;
                    }
                } else {
                    if (((1u << k) & 0x60) != 0 && t->get_kind() == 0xc && t->opcode != 0x514
                        && !Tuple::IsShiftOp(t)) {
                        if (t->src->next == src)
                            type = t->type.bits;
                        else
                            type = src->type.bits;
                        unsigned char bt = (t->type.bits >> 12) & 0x1f;
                        unsigned ntype = bt << 12;
                        type ^= src->type.bits;
                        type &= 0x1f000;
                        src->type.bits ^= type;
                        (void)ntype;
                    }
                }

                // A register operand whose symbol has a definition: the type has to fit.
                Tuple *reg = (Tuple *)src->reg;
                if (src->kind == 1 && reg && src->sym->field_8 == 3 && *(void **)((char *)src->sym + 0x18)) {
                    if (*(unsigned short *)((char *)reg + 8) != src->kind) {
                        if ((src->type.bits & 0xfff) < *(unsigned *)((char *)reg + 0x24)) {
                            if (MdmPutShorteningConverts()) {
                                Tuple *def = *(Tuple **)((char *)src->sym + 0x18);
                                Tuple *made = Tuple::MakeTmpUnary(0x514, src->type, def->dst,
                                                                  Tuple::InsertBefore, t);
                                Tuple::ReplaceSrc(t, src, made->dst);
                                src = srcNext;
                                continue;
                            }
                        }
                    }
                }

                if (!((TupleType *)&src->field_24)->IsCompatibleWith(src->type)) {
                    src->field_24 = (int)SymMakeEquiv((tagSYM *)src->field_24, (tagSYM *)src->field_24,
                                                     *(TupleType *)&type, type & 0xfff, 0);
                }
                src = srcNext;
            }

            // ---- the destination operands ----
            Tuple *dst = t->dst;
            while (dst) {
                dst->operandFlags &= 0xfffdffff;
                if (dst->kind == 2) {
                    TupleType *sym = (TupleType *)dst->field_24;
                    if (*(int *)((char *)sym + 0x1c) && !sym->IsCompatibleWith(dst->type)) {
                        dst->field_24 = (int)SymMakeEquiv((tagSYM *)dst->field_24, (tagSYM *)dst->field_24,
                                                         dst->type, dst->type.bits & 0xfff, 0);
                    }
                }
                dst = dst->next;
            }
        }

        if (t->opcode == 0x577 && (t->type.bits & 0x1f000) == 0x5000 && t->src) {
            // A float conversion of a defined operand: rebuild it from the definition's source.
            Tuple *s = t->src;
            unsigned char k = s->kind;
            Tuple *sym = (Tuple *)s->field_24;
            if (((1u << k) & 6) && *(void **)((char *)sym + 0x18)) {
                Tuple *def = (Tuple *)*(void **)((char *)sym + 0x18);
                if (def->opcode == 0x510) {
                    Tuple *v = def->src;
                    unsigned bits = (v->type.bits & 0xfffe2fff) | 0x2000;
                    if (v->kind == 2)
                        v->field_24 = (int)SymMakeEquiv((tagSYM *)v->field_24, (tagSYM *)v->field_24,
                                                       *(TupleType *)&bits, bits & 0xfff, 0);
                    v->type.bits = bits;
                    Tuple *made = Tuple::MakeTmpUnary(0x510, *(TupleType *)&bits, v,
                                                      Tuple::InsertBefore, t);
                    Tuple::ReplaceSrc(t, t->src, made->dst);
                    t->type.bits = bits;
                    GoptRemove(def);
                }
            }
        }

        if (g_103e5f30 && !state->field_dd00 && t->kind == 0x12) {
            if (t->intrinNum == 0xba4) {
                Tuple::SetKind(t, 0xe);
                t->opcode = MapOpcode(0x545);
            }
        }

        if (t->kind == 0x10) {
            Tuple *dst = t->dst;
            if (dst && (((1u << dst->kind) & 6) == 0 || !*(void **)((char *)dst->sym + 0x18))) {
                TupleType type = dst->type;
                Tuple *tmp = Tuple::MakeTmpReg(type);
                Tuple *un = Tuple::MakeUnary(0x510, type, dst, tmp, Tuple::InsertAfter, t);
                Tuple::ReplaceDst(t, dst, un);
                *(Tuple **)((char *)tmp->sym + 0x18) = t;
                if (t->flags & 0x80)
                    *(unsigned char *)((char *)tmp->sym + 0xa) |= 0x40;
            }
        } else if (t->kind == 0x12) {
            unsigned num = t->intrinNum;
            if (num <= 0xd8) {
                if (num == 0xac) {
                    unsigned char flag = 0;
                    TupleType ty = LoptRemoveBlockMoveInitType(t, &flag);
                    if (!flag) {
                        t->intrinNum = 0x96;
                        MscHandleBlockIntrinsic(t, ty);
                    }
                } else if (num == 0xad) {
                    unsigned char flag = 0;
                    TupleType ty = LoptRemoveBlockMoveInitType(t, &flag);
                    if (!flag) {
                        *(unsigned char *)((char *)t + 0x4b) = 1;
                        t->intrinNum = 0x97;
                        MscHandleBlockIntrinsic(t, ty);
                    }
                } else if (num == 0xd8) {
                    changed = 1;
                }
            }
        }

        if (state->field_123f4 != 0 || InDPStubProcessing())
            continue;
        unsigned op2 = t->opcode;
        if (op2 == 0x535) {
            Tuple *n = t->next;
            if (n->opcode != 0x534)
                continue;
        } else if (op2 == 0x534) {
            Tuple *n = t->next;
            if (n->opcode != 0x535)
                continue;
        } else {
            continue;
        }
        Tuple *n = t->next;
        if (!TupleType::EquivType(t->type, n->type))
            continue;
        if (Tuple::CmpLeafs(t->src, n->src))
            continue;
        if (Tuple::CmpLeafs(t->src->next, n->src->next))
            continue;
        Tuple *d2;
        Tuple *d1;
        if (t->opcode != 0x535) {
            d1 = t->dst;
            d2 = n->dst;
        } else {
            d1 = n->dst;
            d2 = t->dst;
        }
        if (((1u << d2->kind) & 6) && *(void **)((char *)d2->sym + 0x18)) {
            Tuple::ChangeSDSUtoSDMU(*(Tuple **)((char *)d2->sym + 0x18));
        } else {
            *(unsigned char *)((char *)d2->sym + 0xb) |= 4;
        }
        if (((1u << d1->kind) & 6) && *(void **)((char *)d1->sym + 0x18)) {
            Tuple::ChangeSDSUtoSDMU(*(Tuple **)((char *)d1->sym + 0x18));
        } else {
            *(unsigned char *)((char *)d1->sym + 0xb) |= 4;
        }
        t->opcode = MapOpcode(0x536);
        t->dst = d2;
        d2->next = d1;
        d1->next = 0;
        Tuple *tn = t->next;
        next = tn->next;
        tn->dst = 0;
        Tuple::Remove(tn, 0);
    }
    if (!changed)
        func->flags &= 0xffffefff;
}

