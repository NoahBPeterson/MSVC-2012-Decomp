// Tuple layout as used by the SSA peepholes. Offsets are read off 17.00.61030.
#pragma once

struct tagSYM;
struct tagBV;
struct TupleType;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

struct SsaRegister {
    char field_0[8];
    unsigned char kind;
    char field_9[0x17];
    unsigned number;
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    volatile unsigned char kind;    // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    unsigned short type;            // 0x10
    unsigned short field_12;        // 0x12
    unsigned field_14;              // 0x14
    union { Tuple *prev; Tuple *udLink; }; // 0x18
    void *block;                    // 0x1c
    unsigned field_20;              // 0x20
    unsigned char field_24;         // 0x24
    unsigned char secondary_opcode; // 0x25
    unsigned char field_26;         // 0x26
    unsigned char field_27;         // 0x27
    union { volatile int field_28; SsaRegister *reg; }; // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    union { Tuple *field_34; Tuple *dst; }; // 0x34
    int field_38;                   // 0x38
    Tuple *field_3c;                // 0x3c
    void *field_40;                 // 0x40
    void *field_44;                 // 0x44
    void *field_48;                 // 0x48
    unsigned char field_4c;         // 0x4c

    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static int CmpLeafs(Tuple *, Tuple *);
    static unsigned char QuerySideEffectHelper(Tuple *, unsigned char);
    static Tuple *UseLeaf(Tuple *);
    static Tuple *PrependSrc(Tuple *, Tuple *);
    static Tuple *AppendSrc(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static void SwapSrcs(Tuple *);
    static Tuple *__fastcall FindDstRegInterf(Tuple *, tagSYM *);
    static Tuple *__fastcall MakePhysReg(unsigned long, TupleType);
    void __fastcall set_ssa_DefNo(unsigned);
};

unsigned char FbvTestBit(tagBV *, unsigned long);
int __fastcall MscIsTupCopy(Tuple *, int);
int __fastcall ItfPartialInterf(Tuple *, Tuple *);
int __fastcall ItfTotalInterf(Tuple *, Tuple *);
int __fastcall PpCcLiveAtTuple(Tuple *);
