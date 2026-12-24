// Printing one emitted instruction in the listing.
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
// _FMrt_r8, __cdecl by its name: the whole-program link passes its arguments in registers, so it is named by address.
int __fastcall sub_100f7170(void *real, double *result);

extern const char *const g_1001f514[];              // the names of the opcodes
extern const int g_10003e7c[];
extern const char g_10028320[], g_1002d620[], g_1003a660[], g_1003af08[], g_10028750[], g_1003aefc[], g_1003aef0[],
    g_1003aee4[], g_1003af18[], g_1003af70[], g_1003af3c[], g_1003af30[], g_1003af24[], g_1003aee0[];

struct ThreadState { char pad_0[0x98a0]; int column; };
extern __declspec(thread) ThreadState tls_0;

// @ 0x101f55e0 forced 0,1,2,3,4,23,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,24,25,26,27,28,29,30,31,32,33,34,35,36,37; frame align pad
int WvmMdPrintInstr(Tuple *instr, long *state)
{
    LiSetColumn(8);
    tls_0.column += LiPrint(g_10028320, g_1001f514[instr->opcode]);
    LiSetColumn(0x18);
    Tuple *src = instr->src;
    if (src) {
        switch (src->kind) {
        default: {
            double real;
            sub_100f7170(src->real, &real);
            tls_0.column += LiPrint(g_1002d620, real);
            break;
        }
        case 7: {
            IntValue value;
            switch (src->type.bits) {
            case 0x1001:
                value = src->value;
                tls_0.column += LiPrint(g_10028750, value.i1);
                LiSetColumn(0x28);
                value = src->value;
                tls_0.column += LiPrint(g_1003aee4, value.i1);
                break;
            case 0x1002:
                value = src->value;
                tls_0.column += LiPrint(g_10028750, value.i2);
                LiSetColumn(0x28);
                value = src->value;
                tls_0.column += LiPrint(g_1003aef0, value.i2);
                break;
            case 0x1004:
                value = src->value;
                tls_0.column += LiPrint(g_10028750, value.i4);
                LiSetColumn(0x28);
                value = src->value;
                tls_0.column += LiPrint(g_1003aefc, value.i4);
                break;
            case 0x1008:
                tls_0.column += LiPrint(g_1003a660, src->value.i8);
                LiSetColumn(0x28);
                tls_0.column += LiPrint(g_1003af08, src->value.i8);
                break;
            case 0x2001:
                value = src->value;
                tls_0.column += LiPrint(g_10028750, value.u1);
                LiSetColumn(0x28);
                tls_0.column += LiPrint(g_1003af18, src->value.i8);
                break;
            case 0x2002:
                value = src->value;
                tls_0.column += LiPrint(g_10028750, value.u2);
                LiSetColumn(0x28);
                tls_0.column += LiPrint(g_1003af24, src->value.i8);
                break;
            case 0x2004:
                value = src->value;
                tls_0.column += LiPrint(g_10028750, value.u4);
                LiSetColumn(0x28);
                tls_0.column += LiPrint(g_1003af30, src->value.i8);
                break;
            case 0x2008:
                tls_0.column += LiPrint(g_1003af70, src->value.i8);
                LiSetColumn(0x28);
                tls_0.column += LiPrint(g_1003af3c, src->value.i8);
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
                if (g_10003e7c[instr->opcode] != 1)
                    tls_0.column += LiPrint(g_10028750, sym->number);
                LiSetColumn(0x28);
                if (symbol)
                    tls_0.column += LiPrint(g_1003aee0);
            }
            if (symbol)
                LiPrintFeSym(symbol);
            break;
        }
        }
    }
    return 1;
}
