// build: ltcg
// Which operands are candidates for global registers (globregs.obj).
struct tagFUNC;

class TupleType {
public:
    unsigned bits;                                  // 0x00
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    int GetIndex() const;
    int CanEnreg() const;
};

struct tagSYMINFO {
    char field_0[4];
    int field_4;                                    // 0x04
};

struct tagOPSYM {
    char field_0[8];
    unsigned char kind;                             // 0x08
    char field_9[3];
    tagSYMINFO *info;                               // 0x0c
    char field_10[8];
    int field_18;                                   // 0x18
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    char field_e[2];
    TupleType type;                                 // 0x10
    char field_14[8];
    unsigned flags2;                                // 0x1c
    Tuple *first;                                   // 0x20
    tagOPSYM *sym;                                  // 0x24
    void *field_28;                                 // 0x28
    char field_2c[4];
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    char field_38[4];
    unsigned flags3;                                // 0x3c

    static void __fastcall SetKind(Tuple *t, unsigned char kind);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
};

struct tagBLOCKS {
    tagBLOCK *head;
};

struct tagFUNC {
    char field_0[8];
    tagBLOCKS *blocks;                              // 0x08
};

// The thread's block of compiler state (only what this function reads).
struct tagTHREADSTATE {
    char pad_0[0xdcf4];
    int field_dcf4;                                 // 0xdcf4
    char pad_dcf8[0xdf34 - 0xdcf8];
    char noreg[0xc];                                // 0xdf34: the dummy global register
    void *field_df40;                               // 0xdf40: points at it
    char pad_df44[0x123f4 - 0xdf44];
    int field_123f4;                                // 0x123f4
};
__declspec(thread) tagTHREADSTATE tls_0;

unsigned char __fastcall TyMdCanEnReg(TupleType type);
extern const int g_10002820[42];
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    __forceinline operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// GetIndex does not touch ECX; the whole-program link lets callers reuse `this` after the call.
__declspec(noinline) int TupleType::GetIndex() const
{
    return bits;
}

__forceinline int TupleType::CanEnreg() const
{
    int index = GetIndex();
    if (TyMdCanEnReg(*this) == 1)
        return 1;
    return g_10002820[index];
}

// @ 0x100de7e0 forced 0,24,25,1,2,4,5,8,23,6,7~,9,11,12,15,16,17,18,19,20,21,22,13,14~,26,10,3; reg t361 ebx
void __fastcall GrgIdentifyCandidates(tagFUNC *func)
{
    tls_0.field_df40 = tls_0.noreg;
    for (Tuple *t = func->blocks->head->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x577 && (t->flags3 & 2))
            continue;
        int pass = 0;
        Tuple *op = t->src;
        for (;;) {
            if (!op) {
                if (pass++ != 0)
                    break;
                op = t->dst;
                if (!op)
                    break;
            }
            if (op->kind == 2 && !(t->kind == 0xe && op == t->src)) {
                tagOPSYM *sym = op->sym;
                if (!(op->flags2 & 0x100)
                    && (sym->info->field_4 != 0 || (sym->kind == 3 && sym->field_18 == 0))
                    && op->type.CanEnreg()
                    && sym->kind != 0xa && !tls_0.field_123f4 && tls_0.field_dcf4 && !FWvmSafe.value) {
                    Tuple::SetKind(op, 1);
                    op->opcode = 0x4fb;
                    op->field_28 = tls_0.noreg;
                }
            }
            op = op->next;
        }
    }
}
