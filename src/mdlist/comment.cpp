// The comment at the end of an instruction's line in the listing.
struct tagBLOCK;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagSYMBOL {
    char field_0[4];
    char *name;                 // 0x04
    char field_8[0x2c];
    unsigned char field_34;
    unsigned char field_35;
};

struct SymRef {
    char field_0[4];
    tagSYMBOL *sym;             // 0x04
};

class Tuple {
public:
    void *vtable;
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
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYMBOL *sym;         // 0x24
        SymRef *ref;
    };
    union {
        __int64 value;          // 0x28
        struct {
            int field_28;
            SymRef *ref2;       // 0x2c
        };
    };
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34

    static __int64 __fastcall FixIval(__int64 v, TupleType type);
};

int __cdecl LiPrint(const char *fmt, ...);
int __fastcall LiNextComment(int n);
int __fastcall LiUndnameComment(tagSYMBOL *s, int n);

extern const __int64 Opcode_dope[];
extern const char Opcode_oprnum[];
extern TupleType g_103fa7f4;
extern const char g_1003af5c[];     // "bytes=%d"
extern const char g_1003f1a8[];
extern const char g_1003f1b4[];

struct Options {
    char field_0[0x394];
    unsigned char field_394;
};

// The thread's block.
#pragma pack(push, 1)
struct TlsState {
    char pad0[0x850];
    Options *options;           // 0x850
    char pad1[0x98a0 - 0x854];
    int column;                 // 0x98a0
};
#pragma pack(pop)
extern __declspec(thread) TlsState tls_0;

// A mangled public name gets its undecorated form as a comment.
#define UNDNAME_COMMENT(s) {                                                     \
        tagSYMBOL *sym = (s);                                                   \
        if (sym && (sym->field_34 == 4 || sym->field_34 == 1) && sym->field_35 == 0 && *sym->name == '?') \
            col = LiUndnameComment(sym, col);                                   \
    }

// @ 0x10251a30 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,37,38,25,26,27,28,29,30,31,32,33,35,34,36,39; speed off; counts entry=0 bi@17.0=0:0:0 fill; reg _col$1 ecx
void __fastcall MdPrintComment(Tuple *t, char *s, int n)
{
    int col = 1;
    Tuple *op = 0;
    if ((tls_0.options->field_394 & 8) && n > 0) {
        col = LiNextComment(col);
        tls_0.column += LiPrint(g_1003af5c, n);
    }
    for (n = 0; n < Opcode_oprnum[t->opcode]; n++) {
        if (op == 0) {
            if (Opcode_dope[t->opcode] & 0x800)
                op = t->dst;
            else if (Opcode_dope[t->opcode] & 0x4000000)
                op = t->dst;
            else
                op = t->src;
        } else if (op == t->dst) {
            op = t->src;
        } else {
            op = op->next;
        }
        switch (op->opcode) {
        case 0x4f7: {
            __int64 v = op->value;
            if (v >= 0x20 || v <= -0x20) {
                col = LiNextComment(col);
                if (Tuple::FixIval(v, g_103fa7f4) == v)
                    tls_0.column += LiPrint(g_1003f1b4, v);
                else
                    tls_0.column += LiPrint(g_1003f1a8, v);
            }
            break;
        }
        case 0x4fc:
        case 0x4fe:
        case 0x4ff:
        case 0x500:
        case 0x501:
            break;
        case 0x505:
        case 0x506:
            UNDNAME_COMMENT(op->sym);
            break;
        case 0x502:
            UNDNAME_COMMENT(op->ref2->sym);
            break;
        case 0x4fd:
            UNDNAME_COMMENT(op->ref->sym);
            break;
        default:
            continue;
        }
    }
}
