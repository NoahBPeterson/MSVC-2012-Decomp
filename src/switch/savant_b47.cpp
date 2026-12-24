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
