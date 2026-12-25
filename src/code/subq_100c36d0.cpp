// build: /O2 /Oy
// The last part of an instruction in the x64 code generator (code.obj): its displacement or its immediate.
#include "accessors.h"

struct tagSYMBOL {
    char field_0[0x18];
    unsigned offset;                                // 0x18
    char field_1c[4];
    unsigned flags;                                 // 0x20
    char field_24[0x10];
    unsigned char kind;                             // 0x34
    char field_35[0xa];
    unsigned char field_3f_0 : 1;                   // 0x3f
    unsigned char storage : 3;
    unsigned char field_3f_4 : 4;
    char field_40[2];
    unsigned char field_42_0 : 7;                   // 0x42
    unsigned char onParameterBase : 1;
};

struct tagSYM {
    void *field_0;
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    char field_9[3];
    tagSYM *root;                                   // 0x0c
    char field_10[0x18];
    int offset;                                     // 0x28
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    char field_d[0x17];
    union { tagSYM *sym; tagSYMBOL *symbol; };      // 0x24
    union {
        int intValue;                               // 0x28
        __int64 longValue;
        struct { int field_28; tagSYM *base; };     // base: 0x2c
    };
    char field_30[8];
    int displacement;                               // 0x38
};

struct tagFUNC {
    char field_0[0x50];
    int frameOffset;                                // 0x50
    char field_54[4];
    int field_58;                                   // 0x58
    unsigned char field_5c;                         // 0x5c
    char field_5d[0x17];
    char *localBase;                                // 0x74: the register that locals are addressed from
    char *parameterBase;                            // 0x78
    char field_7c[0x44];
    int field_c0;                                   // 0xc0
    char field_c4[0x20];
    unsigned flags_e4;                              // 0xe4
    unsigned flags_e8;                              // 0xe8
};

// The compiler's thread state.
struct ThreadState {
    char field_0[0xdccc];
    tagFUNC *func;                                  // 0xdccc
    char field_dcd0[0xdd24 - 0xdcd0];
    tagSYMBOL *field_dd24;                          // 0xdd24
    char field_dd28[0x113f4 - 0xdd28];
    char *registers;                                // 0x113f4
    char field_113f8[0x115bc - 0x113f8];
    char *next;                                     // 0x115bc: where the next byte goes
    char *start;                                    // 0x115c0: the instruction's first byte
    int fixups;                                     // 0x115c4
    unsigned offset;                                // 0x115c8: the instruction's offset in the section
};
extern __declspec(thread) ThreadState tls_0;

void code_fixrelative(unsigned long offset, tagSYMBOL *sym);
void code_fixoffset(unsigned long offset, tagSYMBOL *sym, unsigned short size, unsigned short);
void code_fixaddr32nb(unsigned long offset, tagSYMBOL *sym, unsigned short size, unsigned short);
__declspec(noreturn) void fatal(int, ...);
void value(__int64 number, int size);

// value() of output_fixups.cpp, inlined.
static __forceinline void PutValue(__int64 number, int size)
{
    switch (size) {
    case 0: return;
    case 1: *tls_0.next = (char)number; break;
    case 2: *(short *)tls_0.next = (short)number; break;
    case 4: *(long *)tls_0.next = (long)number; break;
    case 8: *(__int64 *)tls_0.next = number; break;
    default: __assume(0);
    }
    tls_0.next += size;
}

static __forceinline bool FitsByte(int number)
{
    return (unsigned)(number + 0x80) <= 0xff;
}

static __forceinline tagFUNC *Func()
{
    ThreadState *state = &tls_0;
    return state->func;
}

// The original reads the opcode again at each use: through a reference, c2 does not keep the first read.
static __forceinline int Read_opcode(Tuple *t)
{
    int &opcode = t->opcode;
    __assume(&opcode != 0);
    return opcode;
}
CHECKED_READ(root)

static __forceinline unsigned OnParameterBase(tagSYMBOL *symbol)
{
    unsigned bit = symbol->onParameterBase;
    return bit;
}

static __forceinline bool IsPlaced(tagSYMBOL *symbol)
{
    if (symbol->kind != 1)
        return false;
    unsigned storage = symbol->storage;
    return storage == 1 || storage == 3;
}

// The place of a symbol inside its root.
static __forceinline int OffsetInRoot(tagSYM *sym)
{
    int distance = sym->offset - Read_root(sym)->offset;
    return distance;
}

// A function of its own because the original adds the offset last; written as a member, c2 puts it first.
static __forceinline unsigned Offset(tagSYMBOL *symbol)
{
    return symbol->offset;
}
CHECKED_READ(symbol)

// Writes the displacement or immediate that `u` stands for, `size` bytes long. Returns 2 when a constant was shortened
// to a sign-extended byte.
// @ 0x100c36d0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,33,34,35,36,86,87,37,38,39,40,41,44,45,46,47,48,49,31,81,82,53,54,93,94,105,96,52,55,56,57,58,59,42,43,64,65,66,60,61,62,63,74,100,75,101,32,67,68,69,79,80,71,103,72,76,50,51,83,88,89,90,91,92,70,97,98,99,84,85,102~,95,77,78/118,104,115,116,117,106,107,108,109,110,111,112,73,113,114,119,120,121,122,123,124,125,126,127,128,129,130,131,132; lines docs/forced/100c36d0.txt
int immed(unsigned char opcode, Tuple *t, Tuple *u, int size, int extend, int, char trailing)
{
    int written = (int)(tls_0.next - tls_0.start);
    int op = Read_opcode(u);
    __int64 number = 0;
    int resolved = 0;                               // no relative fixup is needed
    int imageRelative = 0;
    tagSYMBOL *symbol;

    switch (op) {
    case 0x4f7:
        symbol = 0;
        resolved = 1;
        if (size > 4)
            number = u->longValue;
        else
            number = u->intValue;
        break;

    case 0x4fc:
    case 0x500: {
        tagSYM *sym;
        int offset;
        if (op == 0x4fc) {
            sym = u->sym;
            offset = 0;
        } else {
            sym = u->base;
            offset = u->displacement;
        }
        offset += sym->offset;
        char *base;
        if (sym->kind == 5 || (sym->root->symbol && OnParameterBase(sym->root->symbol)))
            base = Func()->parameterBase;
        else
            base = Func()->localBase;
        if (Func()->field_58) {
            int other = offset - Func()->frameOffset;
            if (!FitsByte(offset) || FitsByte(other))
                offset = other;
        } else if (!(Func()->flags_e4 & 0x80000) && (Func()->flags_e8 & 0x4000000) &&
                   !(Func()->field_5c & 1) && base != tls_0.registers + 0x258) {
            int other = offset - Func()->field_c0;
            if ((offset < -0x80 || offset > 0x7f) && FitsByte(other))
                offset = other;
        }
        if (size == 8)
            value(offset, 4);
        else
            PutValue(offset, size);
        return 0;
    }

    case 0x4fd:
        number = OffsetInRoot(u->sym);
        symbol = u->sym->root->symbol;
        if (u->kind == 3 && t->opcode == 0x13b)
            resolved = 1;
        break;

    case 0x505:
        symbol = u->symbol;
        resolved = 1;
        if (symbol->kind == 4) {
            number = 0;
        } else {
            number = symbol->offset - tls_0.offset - (trailing != 0) - written - size;
            symbol = 0;
        }
        break;

    case 0x506:
        symbol = u->symbol;
        resolved = 1;
        if (symbol->kind == 4 || t->opcode == 0x114) {
            number = 0;
        } else {
            number = symbol->offset - tls_0.offset - (trailing ? 1 : 0) - written - size;
            symbol = 0;
        }
        break;

    case 0x507:
        if (u->base->symbol->kind == 4) {
            symbol = Read_symbol(u->base);
            number = u->displacement;
        } else {
            symbol = 0;
            number = u->displacement - tls_0.offset - (trailing != 0) - written - size + Offset(Read_symbol(u->base));
            resolved = 1;
        }
        break;

    case 0x508:
        symbol = 0;
        resolved = 1;
        number = (unsigned)(u->displacement - written - size);
        break;

    case 0x502:
        if (!u->base)
            number = tls_0.offset - tls_0.field_dd24->offset;
        // and then as for the others
    default:
        number += u->displacement;
        if (u->base) {
            number += OffsetInRoot(u->base);
            imageRelative = 1;
            symbol = u->base->root->symbol;
        } else {
            symbol = 0;
        }
        resolved = 1;
        if (symbol && symbol->kind == 1) {
            unsigned storage = symbol->storage;
            if (storage == 1)
                number += symbol->offset;
            else if (storage == 3)
                number += symbol->offset;
        }
        break;
    }

    if (tls_0.fixups) {
        if (!symbol || IsPlaced(symbol) || size <= 1) {
            if (Read_opcode(u) == 0x502 && !u->base)
                code_fixoffset(written, tls_0.field_dd24, size, 0);
            else if (symbol && (symbol->flags & 0x1000) && size == 1)
                code_fixoffset(written, symbol, size, 0);
        } else {
            switch (Read_opcode(u)) {
            case 0x4fd:
            case 0x502:
                if (resolved)
                    code_fixoffset(written, symbol, size, 0);
                else
                    code_fixrelative(written, symbol);
                break;
            case 0x506:
            case 0x507:
                code_fixrelative(written, symbol);
                break;
            case 0x505:
                if (opcode != 0x13b) {              // always, as `opcode` is a byte
                    code_fixrelative(written, symbol);
                    break;
                }
            default:
                if (imageRelative)
                    code_fixaddr32nb(written, symbol, size, 0);
                else
                    code_fixoffset(written, symbol, size, 0);
            }
        }
    }

    int shortened = 0;
    if (extend && size > 1 && Read_opcode(u) == 0x4f7 && (char)number == (int)number) {
        size = 1;
        shortened = 2;
    }

    if (tls_0.fixups && extend == -1 && size == 1 && ((int)number < -0x80 || (int)number > 0x7f)) {
        fatal(0x25b, number > 0x7f ? number - 0x7f : -0x80 - number);
        __assume(0);
    }

    if (size == 6) {
        value(0, 2);
        value(number, 4);
        return shortened;
    }
    if (size == 8) {
        if (t->opcode == 0x13b && resolved && (opcode == 0xb0 || opcode == 0xa0)) {
            value(number, 8);
            return shortened;
        }
        value(number, 4);
        return shortened;
    }
    PutValue(number, size);
    return shortened;
}
