// Turns the pseudo instructions that save registers in the prolog into real moves.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagSYMBOL;
struct tagFUNCLOC {
    Tuple *tuple;
    int field_4;
    int field_8;
    int segment;
    int field_10;
};
struct tagSEGDSCR {
    tagSYMBOL **primary;
    tagSYMBOL *symbol;
    tagFUNCLOC *base;
};
struct tagWRAPRGN;
struct tagWRAPLST {
    tagWRAPLST *next;
    tagWRAPRGN *region;
};
struct tagUWLIST {
    int slots;
    unsigned char offset;
    unsigned char operation : 4;
    unsigned char info : 4;
    unsigned short operand[2];
    unsigned short field_a;
    tagUWLIST *next;
};
struct tagWRAPRGN {
    tagSYMBOL *sym;
    tagSYMBOL *unwindSym;
    tagSEGDSCR *segment;            // 0x08
    int id;
    tagWRAPRGN *parent;             // 0x10
    tagWRAPLST *children;
    tagSYMBOL *field_18;
    tagFUNCLOC *start;              // 0x1c
    tagFUNCLOC *end;                // 0x20
    long saved;
    long mask;                      // 0x28
    unsigned char version : 3;      // 0x2c
    unsigned char flags2 : 5;
    unsigned char prologSize;
    unsigned char slots;
    unsigned char frameRegister : 4;
    unsigned char frameOffset : 4;
    int field_30;
    tagUWLIST *codes;               // 0x34
    unsigned short *flatCodes;
    char field_3c[0x1c];
    unsigned char flags;            // 0x58
};
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    void *incoming;
    void *outgoing;
    char field_10[12];
    Tuple *first;
    Tuple *last;
    long generated;
    long killed;
    long liveIn;
    long liveOut;
};
struct tagGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagGRAPH *graph;
    char field_c[0xa0];
    long savedRegs;                 // 0xac
    char field_b0[0xc];
    tagWRAPLST *regions;            // 0xbc
};
struct tagMOD {
    char field_0[0x364];
    unsigned char vex;
};
struct TLSSTATE {
    char field_0[0x848];
    tagMOD *module;
};
extern __declspec(thread) TLSSTATE tls_8;
extern const int Vex_Opcodes[];
static __forceinline int MapOpcode(int opcode)
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    if (state->module->vex && (unsigned)(opcode - 1) <= 0x4f3)
        return Vex_Opcodes[opcode];
    return opcode;
}
// @ 0x10113bb0 forced 0,1,2,3,4,5,6,7,8,20,21,22,12,16,19,14,13,9,15,11,10/17,18
void UWCleanup(tagFUNC *func)
{
    for (Tuple *t = func->graph->first->first; t; t = t->next) {
        int opcode;
        switch (t->opcode) {
        case 0x82:
            opcode = 0x212;
            break;
        case 0x80:
            opcode = 0x1d4;
            break;
        case 0x81:
            opcode = 0x1fd;
            break;
        case 0x16b:
            opcode = 0x16a;
            break;
        case 0x7e:
            opcode = 0x13b;
            break;
        case 0xfb:
            opcode = 0xfa;
            break;
        case 0x141:
            opcode = 0x13d;
            break;
        default:
            continue;
        }
        t->opcode = MapOpcode(opcode);
    }
}
