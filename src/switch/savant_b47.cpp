// Functions from switch.obj, lowerw.obj and lur.obj.
#include <string.h>

struct tagMOD;
struct tagBLOCK;

// A CORSIG: a byte length, then the signature data.
struct tagCORSIG {
    int length;
    unsigned char data[1];
};

// A symbol, as the functions here read it.
struct tagSYMBOL {
    char pad_0[0x20];
    unsigned flags_20;         // 0x20
    char pad_24[0x1b];
    unsigned char flags_3f;    // 0x3f
};

class Tuple {
public:
    void *vtable;              // 0x00
    Tuple *next;               // 0x04
    int opcode;                // 0x08
    unsigned char kind;        // 0x0c
    unsigned char flags;       // 0x0d
    unsigned char field_e;     // 0x0e
    unsigned char condition;   // 0x0f
    union {
        int field_10;          // 0x10
        struct {
            unsigned short typeBits;
            unsigned short field_12;
        };
    };
    int field_14;              // 0x14
    Tuple *prev;               // 0x18
    int field_1c;              // 0x1c
    int field_20;              // 0x20
    int field_24;              // 0x24
    int field_28;              // 0x28
    int field_2c;              // 0x2c
    Tuple *src;                // 0x30
    Tuple *dst;                // 0x34
    int field_38;              // 0x38
    int field_3c;              // 0x3c
    int field_40;              // 0x40
    int field_44;              // 0x44
    unsigned short field_48;   // 0x48
    unsigned short field_4a;   // 0x4a
    int field_4c;              // 0x4c
    int field_50;              // 0x50
    int field_54;              // 0x54

    static Tuple *__fastcall FindNextInstr(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
};

// A case node of a switch's case list.
struct casenode_st {
    casenode_st *next;         // 0x0
    casenode_st *prev;         // 0x4
    __int64 value;             // 0x8
    int field_10;              // 0x10
    int field_14;              // 0x14
    Tuple *t;                  // 0x18
};

// A symbol of a label tuple, as the switch code reads it.
struct tagSYM {
    int field_0;
    int field_4;
};

extern __declspec(thread) int tls_index;            // 0x10304a04
extern __declspec(thread) tagMOD *tls_850;
extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_1073c;
extern int FWvmSafe;                                // 0x103f99a4

char *__fastcall getmem(unsigned pool, unsigned size);                       // 0x10128440
tagCORSIG *__fastcall WvmGetTypeSigSrc(Tuple *t);                            // 0x100f1a50
tagCORSIG *__fastcall WvmGetTypeSigSymSrc(Tuple *t);                         // 0x101b4350
tagCORSIG *__fastcall WvmGetTypeSigCallSrc(Tuple *t);                        // 0x101b0e40
tagCORSIG *__fastcall WvmGetTypeSigIntrinsic(Tuple *t, int flag);            // 0x101b4550
unsigned char *__fastcall WvmCorsigSkipCMod(tagCORSIG *sig);                 // 0x101b0f00
tagCORSIG *__fastcall ModGetCorSig(tagSYMBOL *sym, int flag);                // 0x100efbc0
tagCORSIG *__fastcall WvmGetAddrOfSig(tagCORSIG *sig, int flag);             // 0x101f2f60
tagCORSIG *__fastcall IMetaGetTypeSigFromToken(tagMOD *mod, unsigned token, int a, int b); // 0x1013e740

// What an operand's field_24 points at: a symbol whose definition tuple is at 0x18.
struct OperandSym {
    char pad_0[8];
    unsigned char field_8;     // 0x8
    char pad_9[0xf];
    Tuple *definition;         // 0x18
};

// What an operand's field_24 points at for a function symbol.
struct FuncSym {
    char pad_0[4];
    tagSYMBOL *symbol;         // 0x4
    tagSYMBOL *field_8;        // 0x8
    tagSYMBOL *field_c;        // 0xc
};

// @ 0x100f1c70 open 86% regalloc: several cold blocks assign registers differently and share their tails differently, and the original pads its frame by 4
tagCORSIG *__fastcall WvmGetTypeSigOperand(Tuple *t)
{
    tagCORSIG *sig = 0;
    if (((1 << t->kind) & 6) != 0) {
        OperandSym *op = (OperandSym *)t->field_24;
        if (op->definition) {
            Tuple *p = op->definition;
            unsigned opc = p->opcode;
            if (opc == 0x545)
                sig = WvmGetTypeSigCallSrc(p);
            else if (opc == 0x553)
                sig = WvmGetTypeSigIntrinsic(p, 1);
            else if (opc == 0x52c || opc == 0x52d || opc == 0x510 || opc == 0x525)
                return WvmGetTypeSigSrc(p);
            return sig;
        }
    }
    if (t->kind == 6) {
        Tuple *a = t->src;
        if (a && ((1 << a->kind) & 6) != 0 && ((OperandSym *)a->field_24)->definition) {
            Tuple *b = t->dst;
            if (b && ((1 << b->kind) & 6) != 0 && ((OperandSym *)b->field_24)->definition) {
                Tuple *intrin = ((OperandSym *)a->field_24)->definition;
                if (intrin->opcode == 0x553 &&
                    (intrin->field_48 == 0xba7 || intrin->field_48 == 0xba5))
                    return WvmGetTypeSigIntrinsic(intrin, 0);
                return 0;
            }
        }
    }
    if (t->kind == 2) {
        return sig = WvmGetTypeSigSymSrc(t);
    }
    if (t->kind == 6 && (t->flags & 0x80)) {
        tagCORSIG *inner = WvmGetTypeSigSymSrc(t->src);
        if (!inner)
            return 0;
        unsigned char *p = WvmCorsigSkipCMod(inner);
        int n = (int)((unsigned char *)inner + inner->length + 3 - p);
        tagCORSIG *out = (tagCORSIG *)getmem(0, n + 4);
        memcpy(out->data, p + 1, n);
        out->length = n;
        return out;
    }
    if (t->kind == 4 || t->kind == 6) {
        char *holder = *(char **)((char *)t->field_24 + 0x54);
        unsigned token = *(unsigned *)(holder + 0x10);
        return IMetaGetTypeSigFromToken(tls_850, token, 1, 0x1b);
    }
    if (t->kind == 3) {
        FuncSym *fs = (FuncSym *)t->field_24;
        tagSYMBOL *sym = fs->symbol;
        if (sym && (((sym->flags_3f >> 5) & 1) != 0)) {
            tagCORSIG *modSig = ModGetCorSig(sym, 1);
            if (modSig->length != 1)
                return WvmGetAddrOfSig(modSig, sym->flags_20 & 0x1000000);
            if ((tagSYMBOL *)fs != fs->field_c)
                return 0;
        }
        sig = WvmGetTypeSigSymSrc(t);
        if (!sig)
            return 0;
        return WvmGetAddrOfSig(sig, fs->symbol->flags_20 & 0x1000000);
    }
    if (t->kind == 7 && (t->flags & 0x80)) {
        if (!(t->field_28 | t->field_2c))
            return 0;
    }
    return sig;
}

void __fastcall PogoSwCombineCase(casenode_st *a, casenode_st *b, int mode); // 0x1021c190

static __forceinline bool IsBranchOpcode(unsigned op)
{
    if (op == 0x54d)
        return false;
    if (op <= 0x5bb)
        return true;
    if (op >= 0x71d)
        return true;
    if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
        return true;
    return false;
}

// @ 0x10165660 open 89% layout: the profile moved the cold blocks; the merge tails are shared and the registers differ
long __fastcall SwTidyCases(casenode_st *node, int flag)
{
    Tuple *t = node->t;
    Tuple *instr = Tuple::FindNextInstr(t);
    if (instr && instr->opcode == 0x54e)
        instr = Tuple::FindNextInstr(instr);
    int saved;
    if (instr && instr->kind == 0x11 && !instr->field_3c && IsBranchOpcode(instr->opcode))
        saved = ((Tuple *)instr->src)->field_24;
    else
        saved = 0;

    long n = -1;
    casenode_st *q;
    do {
        q = node->next;
        ++n;
        if (q) {
            Tuple *ti = Tuple::FindNextInstr(q->t);
            if (ti && ti->kind == 0x14 && ti->opcode == 0x58f && ((tagSYM *)ti->field_28)->field_4 == 5)
                ti = ti->next;
            if (tls_dcf4 != 0 && FWvmSafe == 0 && ti && ti->opcode == 0x58d) {
                Tuple *c;
                for (c = (Tuple *)ti->field_3c; c; c = c->next) {
                    if (c->opcode == 0x58e) {
                        Tuple *v = (Tuple *)c->src;
                        if (v->kind == 7 && !(v->field_28 | v->field_2c))
                            break;
                    }
                }
                if (c) {
                    if (tls_1073c == 2)
                        PogoSwCombineCase(q, node, 2);
                    node->next = q->next;
                    --n;
                    continue;
                }
                ti = Tuple::FindNextInstr(ti);
                while (ti && ti->opcode == 0x58d && ti->next)
                    ti = Tuple::FindNextInstr(ti);
                if (ti->opcode == 0x54e)
                    ti = Tuple::FindNextInstr(ti);
                if (ti && ti->kind == 0x11 && !ti->field_3c && IsBranchOpcode(ti->opcode)) {
                    while (ti && ti->opcode == 0x58d) {
                        Tuple *next = Tuple::FindNextInstr(ti);
                        Tuple::Remove(ti, 0);
                        ti = next;
                    }
                }
            }
            if (q->t == t || (ti && ti->kind == 0x11 && !ti->field_3c && IsBranchOpcode(ti->opcode) &&
                             (((Tuple *)ti->src)->field_24 == t->field_2c ||
                              (saved != 0 && ((Tuple *)ti->src)->field_24 == saved)))) {
                if (tls_1073c == 2)
                    PogoSwCombineCase(q, node, 1);
                node->next = q->next;
                --n;
                continue;
            }
        }
        if (flag && q && node->t == q->t) {
            __int64 v = q->value - 1;
            if (node->field_10 == (int)v && node->field_14 == (int)(v >> 32)) {
                if (tls_1073c == 2)
                    PogoSwCombineCase(q, node, 0);
                node->field_10 = q->field_10;
                node->field_14 = q->field_14;
                node->next = q->next;
                --n;
                continue;
            }
        }
        if (q)
            q->prev = node;
        node = q;
    } while (node);
    return n;
}

struct tagLOOP;

int __fastcall LurHasUnknownLeaf(Tuple *t, tagLOOP *loop);                             // 0x1008a4f0
Tuple *__fastcall DisamCalcBinary(Tuple *a, Tuple *b, unsigned long c, tagLOOP *loop);  // 0x1008b100
Tuple *__fastcall DisamLinearizedLevelZero(Tuple *t, unsigned mask);                    // 0x101b1860
unsigned __fastcall ItfGetRealIndex(unsigned pas);                                      // 0x10050e60
unsigned __fastcall ItfNewPAS(unsigned pas, long delta, unsigned index);   // 0x101724a0
unsigned __fastcall ItfNewValuePas(unsigned pas);                                       // 0x10172510
void __fastcall ItfUpdatePasIndex(Tuple *t, unsigned pas);                              // 0x10172440

static __forceinline unsigned LurKindMask(Tuple *leaf)
{
    __assume(leaf != 0);
    return 1u << leaf->kind;
}

// @ 0x1008a6f0 open 85% frame: the build keeps one spill slot instead of three and inlines both previous-instruction tests into the hot walk
void __fastcall LurProcessIndirInterf(unsigned a1, Tuple *a2, Tuple *a3, Tuple *a4, Tuple *a5,
                                      tagLOOP *a6)
{
    Tuple *t2 = a3->src;
    Tuple *t1 = a2->src;
    Tuple *saved = a4;
    Tuple *r;

    (void)a1;
    if (!((LurKindMask(t1) & 6) != 0 && ((OperandSym *)t1->field_24)->definition)) {
        if ((LurKindMask(t1) & 6) != 0 && ((OperandSym *)t1->field_24)->field_8 == 3 &&
            !((OperandSym *)t1->field_24)->definition) {
            if ((LurKindMask(t2) & 6) != 0 && ((OperandSym *)t2->field_24)->field_8 == 3 &&
                !((OperandSym *)t2->field_24)->definition && t1->field_24 == t2->field_24)
                return;
            Tuple *y = saved->prev;
            saved = y;
            if (!(y->flags & 1) || y->opcode != 0x510 ||
                !((LurKindMask(y->src) & 6) != 0 && ((OperandSym *)y->src->field_24)->definition) ||
                Tuple::CmpLeafs(t1, y->dst) != 0) {
                a2->field_28 = ItfGetRealIndex((unsigned)a2->field_28);
                return;
            }
            t1 = y->src;
        }
    }
    if (!((LurKindMask(t2) & 6) != 0 && ((OperandSym *)t2->field_24)->definition)) {
        if ((LurKindMask(t2) & 6) != 0 && ((OperandSym *)t2->field_24)->field_8 == 3 &&
            !((OperandSym *)t2->field_24)->definition) {
            Tuple *y = (Tuple *)a5;
            y = y->prev;
            saved = y;
            if (!(y->flags & 1) || y->opcode != 0x510 ||
                !((LurKindMask(y->src) & 6) != 0 && ((OperandSym *)y->src->field_24)->definition) ||
                Tuple::CmpLeafs(t2, y->dst) != 0) {
                a2->field_28 = ItfGetRealIndex((unsigned)a2->field_28);
                return;
            }
            t2 = y->src;
        }
        if (t2->kind == 2 && t1->kind == 2 && t2->field_24 == t1->field_24)
            return;
    }
    if (LurHasUnknownLeaf(t2, a6)) {
        a2->field_28 = ItfGetRealIndex((unsigned)a2->field_28);
        return;
    }
    if ((LurKindMask(t1) & 6) != 0 && ((OperandSym *)t1->field_24)->definition) {
        Tuple *d = ((OperandSym *)t1->field_24)->definition;
        saved = (Tuple *)d->field_2c;
        d->field_2c = 0;
    } else {
        saved = (Tuple *)a6;
    }
    r = DisamCalcBinary(t1, t2, 0x52d, a6);
    if (r->opcode != 0x510 || !(LurKindMask(r->src) & 0x180))
        r = DisamLinearizedLevelZero(r, 0);
    if (r != 0 && (LurKindMask(r) & 0xffe) != 0 && (LurKindMask(r) & 0x180) != 0) {
        a2->field_28 = ItfNewPAS((unsigned)a2->field_28, r->field_28, a2->typeBits & 0xfff);
        if ((LurKindMask(t1) & 6) != 0 && ((OperandSym *)t1->field_24)->definition)
            ((OperandSym *)t1->field_24)->definition->field_2c = (int)saved;
        return;
    }
    if (r && (LurKindMask(r->src) & 0x180) != 0 && (r->src->field_28 | r->src->field_2c) != 0) {
        a2->field_28 = ItfNewPAS((unsigned)a2->field_28, r->src->field_28, a2->typeBits & 0xfff);
        if ((LurKindMask(t1) & 6) != 0 && ((OperandSym *)t1->field_24)->definition)
            ((OperandSym *)t1->field_24)->definition->field_2c = (int)saved;
        return;
    }
    if (r && (LurKindMask(r->src) & 0x180) != 0 && (r->src->field_28 | r->src->field_2c) == 0) {
        if ((LurKindMask(t1) & 6) != 0 && ((OperandSym *)t1->field_24)->definition)
            ((OperandSym *)t1->field_24)->definition->field_2c = (int)saved;
        return;
    }
    ItfUpdatePasIndex(a2, ItfNewValuePas((unsigned)a2->field_28));
    if ((LurKindMask(t1) & 6) != 0 && ((OperandSym *)t1->field_24)->definition)
        ((OperandSym *)t1->field_24)->definition->field_2c = (int)saved;
}
