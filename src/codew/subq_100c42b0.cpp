// build: ltcg
// Encodes one instruction of the managed code generator: opcode bytes, then the operand that its form asks for.
#include "accessors.h"

struct tagSYMBOL;
struct DATABUF;

struct tagSYM {
    char field_0[0xc];
    tagSYM *root;                                   // 0x0c
    char field_10[0x18];
    int offset;                                     // 0x28
};

#pragma pack(push, 4)
struct s_realt {
    double value;
    short precision;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    char field_d[0xb];
    long labelOffset;                               // 0x18
    char field_1c[8];
    union {
        tagSYM *sym;                                // 0x24
        Tuple *label;
        s_realt real;
        struct {
            int field_24;
            union {
                char byteValue;                     // 0x28
                short shortValue;
                int intValue;
                __int64 longValue;
                int caseCount;
                struct { int lowValue; Tuple *regionLabel; };
            };
        };
    };
    Tuple *src;                                     // 0x30
};
#pragma pack(pop)

// How an instruction's operand is written.
enum tagIFORMW {
    FORM_NONE = 1,
    FORM_I1, FORM_I2, FORM_I4, FORM_I8,
    FORM_ARG1, FORM_VAR2, FORM_VAR1, FORM_ARG2,
    FORM_TOKEN,
    FORM_BRANCH1, FORM_BRANCH4,
    FORM_R4, FORM_R8,
    FORM_CALL, FORM_CALLI, FORM_CALLVIRT,
    FORM_FIELD, FORM_ADDRESS,
    FORM_SWITCH_ENTRY,
    FORM_22 = 22
};

struct tagENCODEW {
    unsigned char size;                             // 2: the first byte is 0xfe
    unsigned char first;
    unsigned char last;
};

struct tagMOD {
    char field_0[0x398];
    unsigned char field_398;
};

// The compiler's thread state. Defined here, not extern, so that this file's own link leaves it at offset 0.
struct ThreadState {
    char field_8[0x848];
    tagMOD *module;                                 // 0x850
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_block;

static __forceinline tagMOD *CurrentModule()
{
    ThreadState *state = &tls_block.state;
    __assume(state != 0);
    return state->module;
}

extern const tagIFORMW WvmInstrForm[];
extern tagENCODEW WvmInstrEncodeStd[];

void WvmCoGenCallFixup(Tuple *call, long offset, DATABUF *buf);
void WvmCoApplyFixup(Tuple *t, long offset, DATABUF *buf);
extern "C" int __fastcall _FMrt_r4(const s_realt *src, float *out);
void assert(const unsigned short *file, int line);

// The compiler's assertion: it does not come back.
#define FAIL(line) \
    { \
        assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\codew.c", line); \
        __assume(0); \
    }

CHECKED_READ(next)
CHECKED_READ(src)
CHECKED_READ(kind)
CHECKED_READ(intValue)

static __forceinline bool HasKind(Tuple *t, int kind)
{
    return *(volatile unsigned char *)&t->kind == kind;     // the original reads it again for the second test
}

// As in labeloffset.cpp: the caller relies on edx being kept.
__declspec(noinline) long WvmCoGetLabelOffset(Tuple *tuple)
{
    Tuple *label;
    if (tuple->kind == 0x1a)
        label = tuple->regionLabel;
    else
        label = tuple->label;
    return label->labelOffset;
}

// Returns the number of bytes written. `base` is the instruction's offset in the code; without `emit` no fixups are made.
// @ 0x100c42b0 open 92% frame: the block order, a fourth stack slot that nothing uses (sub esp, 0x10; `frame align pad` puts it at the top, the original has it at the bottom), and the last case, where the original moves the label's offset to ecx and loads the count into eax; tried: named locals for both, long long and unsigned counts, other uses of the float's slot, slot and corder lines
int WvmDecode(Tuple *t, char *out, long base, int emit, DATABUF *buf)
{
    Tuple *src = t->src;
    int index = t->opcode - 0x5bb;
    if (t->opcode == 0x6c1 || t->opcode == 0x6c2)
        return 0;
    const tagIFORMW *form = &WvmInstrForm[index];
    int n;
    if (*form == FORM_SWITCH_ENTRY || *form == FORM_22) {
        n = 0;
    } else {
        tagENCODEW code = WvmInstrEncodeStd[index];
        if (code.size == 2)
            *out++ = (char)0xfe;
        *out++ = code.last;
        n = code.size;
    }

    switch (*form) {
    case FORM_NONE:
        n += 0;                                     // keeps the case in the jump table
        break;
    case FORM_I1:
        *out = src->byteValue;
        n += 1;
        break;
    case FORM_I2:
        *(short *)out = src->shortValue;
        n += 2;
        break;
    case FORM_I4:
    case FORM_ADDRESS:
        if (!(CurrentModule()->field_398 & 1)) {
            if (HasKind(src, 4)) {
                if (emit)
                    WvmCoGenCallFixup(t, n, buf);
                *(int *)out = 0;
                n += 4;
                break;
            }
            if (HasKind(src, 7)) {
                *(int *)out = src->intValue;
                n += 4;
                break;
            }
        }
        if (emit)
            WvmCoApplyFixup(src, n, buf);
        *(int *)out = src->sym->offset - src->sym->root->offset;
        n += 4;
        break;
    case FORM_I8:
        *(__int64 *)out = src->longValue;
        n += 8;
        break;
    case FORM_ARG1:
        *out = (char)src->sym->offset;
        n += 1;
        break;
    case FORM_VAR2:
        *(short *)out = (short)src->sym->offset;
        n += 2;
        break;
    case FORM_VAR1:
        if (src->sym->offset > 0xff)
            FAIL(0xd9)
        *out = (char)src->sym->offset;
        n += 1;
        break;
    case FORM_ARG2:
        if (src->sym->offset > 0xffff)
            FAIL(0xe8)
        *(short *)out = (short)src->sym->offset;
        n += 2;
        break;
    case FORM_TOKEN:
    case FORM_FIELD:
        if (emit)
            WvmCoApplyFixup(src, n, buf);
        *(int *)out = 0;
        n += 4;
        break;
    case FORM_BRANCH1:
        n += 1;
        *out = (char)(WvmCoGetLabelOffset(src) - base - n);
        break;
    case FORM_BRANCH4:
        n += 4;
        *(int *)out = WvmCoGetLabelOffset(src) - n - base;
        break;
    case FORM_R4:
        // The number goes through the slot of `emit`, as in the original.
        _FMrt_r4(&t->src->real, (float *)&emit);
        *(int *)out = emit;
        n += 4;
        break;
    case FORM_R8:
        *(double *)out = t->src->real.value;
        n += 8;
        break;
    case FORM_CALL:
    case FORM_CALLI:
    case FORM_CALLVIRT:
        if (emit)
            WvmCoGenCallFixup(t, n, buf);
        *(int *)out = 0;
        n += 4;
        break;
    case FORM_SWITCH_ENTRY: {
        if (Read_kind(Read_next(Read_src(t))) != 7)
            FAIL(0x151)
        Tuple *count = Read_next(Read_src(t));
        int offset = WvmCoGetLabelOffset(Read_src(t));
        int size = count->intValue * 4;
        *(int *)out = offset - size - base;
        n += 4;
        break;
    }
    default:
        __assume(0);
    }
    return n;
}
