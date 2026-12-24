// p2symtab.obj: adding the import alias of a symbol to the alias list.
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;            // 0x00
    char *name;                 // 0x04
    tagSYMBOL *module;          // 0x08
    unsigned field_c;           // 0x0c
    char field_10[0x10];         // 0x10
    unsigned flags;             // 0x20
    char field_24[4];           // 0x24
    unsigned hash;              // 0x28
    char field_2c[8];           // 0x2c
    unsigned char kind;         // 0x34
    char field_35[2];           // 0x35
    unsigned long field_37;     // 0x37
    unsigned int flags_3b;      // 0x3b
    unsigned char storageFlags; // 0x3f
    unsigned char field_40;     // 0x40
    unsigned char field_41;     // 0x41
    unsigned char flags42;      // 0x42
    char field_43;              // 0x43
    void *field_44;             // 0x44
    char field_48[4];           // 0x48
    unsigned char field_4c;     // 0x4c
    char field_4d[7];           // 0x4d
    void *field_54;             // 0x54
    int field_58;               // 0x58
    union {
        unsigned long field_5c;     // 0x5c
        struct {
            unsigned char field_5c_byte;
            unsigned short field_5d;    // 0x5d
        } split;
    };
    char field_60[0x20];         // 0x60
    int field_80;               // 0x80
    int field_84;               // 0x84
    char field_88[0xa];         // 0x88
    tagSYMBOL *field_92;        // 0x92
};
#pragma pack(pop)

struct tagSYMTAB {
    tagSYMBOL *buckets[0x400];
};

struct tagGLOBALSTATE {
    char field_0[0x398];
    unsigned char flags_398;    // 0x398
};

// The thread block: the compiler's global state hangs at offset 0x850.
struct ThreadBlock {
    char field_0[0x850];
    tagGLOBALSTATE *state;      // 0x850
};

// An entry of the import alias list.
struct import_st {
    import_st *next;            // 0x00
    tagSYMBOL *importsym;       // 0x04
    tagSYMBOL *sym;             // 0x08
};

enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

tagSYMBOL *__fastcall dupsym(tagSYMBOL *, tagMEMPOOL);
unsigned long __fastcall newkey();
unsigned long __fastcall SSSetKey(tagSYMBOL *, unsigned long);
tagSYMBOL *__fastcall putsym(tagSYMTAB *, tagSYMBOL *);
void __fastcall SsrChangeAlignment(tagSYMBOL *, unsigned char);
template <class T> T *__fastcall MscListNew(int, T **);

extern tagSYMTAB Symtab0;
extern __declspec(thread) ThreadBlock tls_0;
extern import_st *g_103ea490;
extern import_st *g_103ea494;


// ---------------------------------------------------------------------------
// encode.obj: re-encoding the condition codes of a flow graph's instructions.
#include "tuple.h"
#include "sym.h"

struct tagBLOCK {
    tagBLOCK *next;             // 0x00
    tagBLOCK *prev;             // 0x04
    char field_8[0x14];         // 0x08
    Tuple *marker;              // 0x1c
    Tuple *last;                // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;            // 0x00
    tagBLOCK *last;             // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;        // 0x08
};

// The thread state starts 8 bytes into the thread block.
struct GoptThreadState {
    char field_0[0x123ec];
    int stubProcessing;         // tls_123f4
};

// A symbol's flags word, 0x47 bytes into it.
#pragma pack(push, 1)
struct tagSYMFlags {
    char field_0[0x47];
    unsigned short flags_47;    // 0x47
};
#pragma pack(pop)

extern const int TupCCEncode[];
extern __declspec(thread) GoptThreadState tls_8;
tagSYMBOL *__fastcall newlabel();

// An opcode that ends a block: a branch of the 0x5bc..0x71c range, less the
// non-branch ones.
static __forceinline int Opcode(Tuple *t)
{
    __assume(t != 0);
    return t->opcode;
}

static __forceinline int EndsBlock(Tuple *t)
{
    unsigned op = Opcode(t);
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb)
        return 0;
    if (op == 0x627)
        return 0;
    if (op == 0x6ae)
        return 0;
    if (op >= 0x71d)
        return 0;
    if (op == 0x63f)
        return 0;
    if (op == 0x6af)
        return 0;
    return 1;
}

// The assertion after the read gives the kind a register of its own while registers are chosen, although the
// comparison ends up in memory: that is what keeps `last` out of eax from here on.
static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// @ 0x1011b890 forced 0,1,2,6,7,18,19,20,22,8,16,17,9,10,11,12,13,14,15~,3,4,21/5; frame align pad
void __fastcall EncCondCodes(tagFUNC *func)
{
    Tuple *last = func->graph->last->last;
    Tuple *t = func->graph->first->marker->next;
    Tuple *target = 0;
    if (t == last)
        return;
    do {
        Tuple *next = t->next;
        int opcode = t->opcode;
        if (opcode == 0x54e) {
            target = t->src->sym->label.target;
            Tuple *prev = Tuple::FindPrevInstr(next);
            if (prev && Tuple::HasFallThrough(prev)) {
                Tuple *label = Tuple::MakeLabel(newlabel());
                Tuple::InsertBefore(next, label);
                ((tagSYMFlags *)label->field_2c)->flags_47 |= 2;
                ((tagSYMFlags *)label->field_2c)->flags_47 |= 1;
            }
        } else if (opcode != 0x54d && Kind(t) == 0x11) {
            if (t->field_3c || EndsBlock(t)) {
                GoptThreadState *state = &tls_8;
                __assume(state != 0);
                if (!state->stubProcessing) {
                    unsigned char cond = t->condition;
                    t->condition = (unsigned char)(((cond ^ TupCCEncode[cond & 0x1f]) & 0x1f) ^ cond);
                }
            }
        }
        t = next;
    } while (t != last);
    if (target) {
        ((tagSYMFlags *)target->field_2c)->flags_47 |= 2;
        ((tagSYMFlags *)target->field_2c)->flags_47 |= 1;
    }
}

// ---------------------------------------------------------------------------
// mod.obj: merging a level-2 symbol into the symbol it resolves to.
unsigned short __fastcall InterlockedSaturatedAdd16(volatile unsigned short *, unsigned short);
void __fastcall ModAddCorSig(tagSYMBOL *);
char *__fastcall getmem(unsigned pool, unsigned size);
