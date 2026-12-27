// Three functions of different object files, worked on together (batch 110).
#include "tuple.h"

// The reader's stack of tuples (reader.obj).
struct tagTUPSTACK {
    tagTUPSTACK *next;      // 0x00
    void *held;             // 0x04
    Tuple *top;             // 0x08
    int field_c;            // 0x0c
    int field_10;           // 0x10
    tagTUPSTACK *prelist;   // 0x14
};

// A module of the linker's symbol table.
struct tagMOD;

// The symbol table entry (p2symtab.obj). Only the fields these functions read.
#pragma pack(push, 1)
union SymbolFlags3b {
    unsigned long dword;        // 0x3b
    struct Bits {
        unsigned long field_0 : 15;
        unsigned long isNoReturn : 1; // bit 15 (0x8000)
        unsigned long field_16 : 16;
    } bits;
    struct Bytes {
        unsigned char b0, b1;
        unsigned char field_3d; // 0x3d
        unsigned char b3;
    } bytes;
};
struct tagSYMBOL {
    char field_0[8];
    tagMOD *module;             // 0x08
    char field_c[0x14];
    unsigned flags;             // 0x20
    char field_24[0x10];
    unsigned char field_34;     // 0x34
    unsigned char field_35;     // 0x35
    unsigned char field_36[5];
    SymbolFlags3b flags_3b;     // 0x3b
    unsigned char storageFlags; // 0x3f
    char field_40[0x18];
    char *entry;                // 0x58
    unsigned long field_5c;     // 0x5c
};
#pragma pack(pop)

// The backend symbol (tagSYM).
struct tagSYM {
    char field_0[0x35];
    unsigned char field_35;     // 0x35
};

class BottomUpInformation {
public:
    bool get_ipIsNoReturn();    // ?get_ipIsNoReturn@BottomUpInformation@@QAE_NXZ
};

extern TupleType g_103ea4b8;


class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103ea430;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> Fcvtcil;

tagSYMBOL *symlook(unsigned long, tagMOD *);

// Whether an arm ends in a call that never returns.
static inline int IsNoReturnArm(Tuple *t)
{
    Tuple *src = t->src;
    if (src->kind != 4)
        return 0;
    tagSYMBOL *sym = (tagSYMBOL *)src->field_24;
    if (sym->flags & 0x80)
        return 1;
    if (sym->field_34 != 4)
        return 0;
    unsigned bit = sym->flags_3b.bits.isNoReturn;
    if (bit == 0)
        return 0;
    return ((BottomUpInformation *)(sym->entry + 0x50))->get_ipIsNoReturn();
}


// @ 0x10123280 forced 0,1,2,3,23,4,7,8,11,12,15,16,17,18,20,21,19,22,5,6~,13,14~/9,10; shrinkwrap off
void __fastcall SsrFixAaAddressed(tagSYMBOL *sym)
{
    if (sym->flags & 0x2000)
        return;
    if (!g_103ea430.value) {
        sym->flags |= 0x2000;
        return;
    }
    if (sym->field_34 != 1 && sym->field_34 != 4)
        return;
    if (sym->field_34 == 1) {
        if (sym->storageFlags & 0x20) {
            sym->flags |= 0x2000;
            return;
        }
        if (sym->flags & 0x400) {
            sym->flags |= 0x2000;
            return;
        }
    }
    if (sym->field_34 == 4) {
        if (sym->flags_3b.bytes.field_3d & 1) {
            tagSYMBOL *found = symlook(sym->field_5c, sym->module);
            if (found)
                found->flags |= 0x2000;
        }
        if (sym->flags & 0x200000) {
            sym->flags |= 0x2000;
            return;
        }
    } else if (sym->flags & 0x200000) {
        if (sym->flags & 0x1000000) {
            sym->flags |= 0x2000;
            return;
        }
    }
    if (sym->flags_3b.dword & 0x200) {
        sym->flags |= 0x2000;
        return;
    }
    if (Ltcg.value && !Fcvtcil.value)
        return;
    if (sym->field_34 == 1 && (sym->flags_3b.dword & 0x1e0) != 0x80) {
        sym->flags |= 0x2000;
        return;
    }
    if (sym->field_34 == 4 && (sym->flags_3b.dword & 0x1e0) != 0x60) {
        sym->flags |= 0x2000;
        return;
    }
}

// Partial inlining: walking the closure of a block (ptinl.obj).
struct tagARC;
struct tagBLOCK;
struct tagFLOWGRAPH;

struct tagARC {
    tagARC *nextOut;    // 0x00
    tagARC *nextIn;     // 0x04
    tagBLOCK *source;   // 0x08
    tagBLOCK *sink;     // 0x0c
};

struct tagBLOCK {
    tagBLOCK *next;     // 0x00
    tagBLOCK *prev;     // 0x04
    tagARC *incoming;   // 0x08
    tagARC *outgoing;   // 0x0c
    char field_10[8];   // 0x10
    unsigned flags;     // 0x18
    Tuple *first;       // 0x1c
    Tuple *last;        // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;    // 0x00
};

struct tagFUNC {
    char field_0[8];    // 0x00
    tagFLOWGRAPH *graph; // 0x08
    char field_c[0xd8];
    unsigned field_e4;  // 0xe4
};

// The compiler's thread block at offset 0: only what this function reads.
struct TlsState {
    char pad_0[0xdccc];
    tagFUNC *field_dccc;        // 0xdccc
    char pad_dd30[0xdd30 - 0xdd00];
    int field_dd30;             // 0xdd30
};
extern __declspec(thread) TlsState tls_0;

static inline int IsBranchOpcode(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}


