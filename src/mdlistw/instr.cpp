// build: ltcg
// Printing one emitted instruction in the listing.
#include "wvm_opcodes.h"
#include "context.h"
#include "real_constant.h"
struct tagSYMBOL;
struct tagCALLSIGNATURE;
struct SignatureRef { int field_0; tagCALLSIGNATURE *signature; };
struct tagSYMLINK { int field_0; tagSYMBOL *symbol; };
struct tagSYM {
    char field_0[8];
    unsigned char kind;                             // 0x08
    tagSYMLINK *owner;                              // 0x0c
    char field_10[0x18];
    int number;                                     // 0x28
};
class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type, below them the size
};
// The value of an integer constant.
union IntValue {
    signed char i1;
    short i2;
    int i4;
    unsigned char u1;
    unsigned short u2;
    unsigned u4;
    __int64 i8;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    char field_d[3];
    TupleType type;                                 // 0x10
    char field_14[0x10];
    union { tagSYM *sym; tagSYMBOL *symbol; int real[1]; }; // 0x24
    IntValue value;                                 // 0x28
    Tuple *src;                                     // 0x30
    int field_34;
    int field_38;
    SignatureRef *signature;                        // 0x3c
};

int __cdecl LiPrint(const char *format, ...);
void LiSetColumn(int column);
void LiPrintFeSym(tagSYMBOL *symbol);
void WvmMdPrintCallsig(tagCALLSIGNATURE *signature);
// The conversion of fmath.obj: the link lets it take its arguments in registers.
extern "C" __declspec(noinline) int __cdecl _FMrt_r8(const s_realt *src, double *out)
{
    *out = src->value;
    return 0;
}

// @ 0x101f55e0 forced 0,1,2,3,4,23,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,24,25,26,27,28,29,30,31,32,33,34,35,36,37; frame align pad
int WvmMdPrintInstr(Tuple *instr, long *state)
{
    LiSetColumn(8);
    tlsContext.column += LiPrint("%s", WvmInstrEncodeName[instr->opcode - WVM_FIRSTWVM]);
    LiSetColumn(0x18);
    Tuple *src = instr->src;
    if (src) {
        switch (src->kind) {
        default: {
            double real;
            _FMrt_r8((const s_realt *)src->real, &real);
            tlsContext.column += LiPrint("%f", real);
            break;
        }
        case 7: {
            IntValue value;
            switch (src->type.bits) {
            case 0x1001:
                value = src->value;
                tlsContext.column += LiPrint("%d", value.i1);
                LiSetColumn(0x28);
                value = src->value;
                tlsContext.column += LiPrint("; i8 0x%x", value.i1);
                break;
            case 0x1002:
                value = src->value;
                tlsContext.column += LiPrint("%d", value.i2);
                LiSetColumn(0x28);
                value = src->value;
                tlsContext.column += LiPrint("; i16 0x%x", value.i2);
                break;
            case 0x1004:
                value = src->value;
                tlsContext.column += LiPrint("%d", value.i4);
                LiSetColumn(0x28);
                value = src->value;
                tlsContext.column += LiPrint("; i32 0x%x", value.i4);
                break;
            case 0x1008:
                tlsContext.column += LiPrint("%I64d", src->value.i8);
                LiSetColumn(0x28);
                tlsContext.column += LiPrint("; i64 0x%I64x", src->value.i8);
                break;
            case 0x2001:
                value = src->value;
                tlsContext.column += LiPrint("%d", value.u1);
                LiSetColumn(0x28);
                tlsContext.column += LiPrint("; u8 0x%x", src->value.i8);
                break;
            case 0x2002:
                value = src->value;
                tlsContext.column += LiPrint("%d", value.u2);
                LiSetColumn(0x28);
                tlsContext.column += LiPrint("; u16 0x%x", src->value.i8);
                break;
            case 0x2004:
                value = src->value;
                tlsContext.column += LiPrint("%d", value.u4);
                LiSetColumn(0x28);
                tlsContext.column += LiPrint("; u32 0x%x", src->value.i8);
                break;
            case 0x2008:
                tlsContext.column += LiPrint("%I64u", src->value.i8);
                LiSetColumn(0x28);
                tlsContext.column += LiPrint("; u64 0x%I64x", src->value.i8);
                break;
            default:
                __assume(0);
            }
            break;
        }
        case 6:
            WvmMdPrintCallsig(instr->signature->signature);
            break;
        case 4:
            LiPrintFeSym(src->symbol);
            break;
        case 0:
        case 1:
        case 2:
        case 3: {
            tagSYM *sym = src->sym;
            tagSYMBOL *symbol = sym->owner->symbol;
            if (sym->kind == 3 || sym->kind == 4 || sym->kind == 5 || sym->kind == 6) {
                if (WvmInstrForm[instr->opcode - WVM_FIRSTWVM] != FORM_NONE)
                    tlsContext.column += LiPrint("%d", sym->number);
                LiSetColumn(0x28);
                if (symbol)
                    tlsContext.column += LiPrint("; ");
            }
            if (symbol)
                LiPrintFeSym(symbol);
            break;
        }
        }
    }
    return 1;
}
