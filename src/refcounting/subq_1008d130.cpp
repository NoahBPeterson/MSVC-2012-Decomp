// refcounting.obj: finds the user variable a returned value is kept in.

struct Tuple;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) { }
};

struct BottomUpInformation {
    bool get_ipIsNoReturn();
};

struct CallGraphNode {
    char field_0[0x50];
    BottomUpInformation bui;                            // 0x50
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags;                                // 0x20
    char field_21[0x13];
    unsigned char storage;                              // 0x34
    char field_35[6];
    union {
        unsigned field_3b;                              // 0x3b
        struct {
            unsigned bits_0 : 15;
            unsigned bit_15 : 1;
            unsigned bits_16 : 16;
        };
    };
    char field_3f[0x11];
    unsigned field_50;                                  // 0x50
    char field_54[4];
    CallGraphNode *node;                                // 0x58
};
#pragma pack(pop)

#pragma pack(push, 1)
struct tagSYM {
    char field_0[4];
    int field_4;                                        // 0x04
    unsigned char kind, flags, flags_a, field_b;        // 0x08
    tagSYM *root;                                       // 0x0c
    int field_10;
    int lifetime;
    Tuple *definition;
    int field_1c;
    unsigned reg;
    char field_24[0xd];
    unsigned char flags_31;                             // 0x31
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;
    Tuple *next;                                        // 0x04
    unsigned long opcode;                               // 0x08
    unsigned char kind, flags, field_e, condition;       // 0x0c
    TupleType type;                                     // 0x10
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };              // 0x18
    union { void *block; unsigned operandFlags; void *region; };  // 0x1c
    unsigned short line, field_22;                       // 0x20
    union { int field_24; tagSYM *sym; };                // 0x24
    union { int field_28; tagSYM *reg; };                // 0x28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };  // 0x2c
    Tuple *src;                                         // 0x30
    Tuple *dst;                                         // 0x34
    unsigned char get_isRefPtr();
    static tagSYMBOL *__fastcall GetCallFeSym(Tuple *t);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall UnlinkSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall AppendSrc(Tuple *t, Tuple *a);
    static Tuple *__fastcall MakeTmpVar(TupleType type);
    static Tuple *__fastcall MakeUnary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                       void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
};

void __fastcall SymPromoteTmpvar(tagSYM *sym, int flag);

static __forceinline int KeepMask(int value, int mask)
{
    int masked = value & mask;
    if (!masked)
        return 0;
    return masked;
}

static __forceinline unsigned IsNoReturnCandidate(tagSYMBOL *s)
{
    unsigned bit = s->bit_15;
    __assume(s != 0);
    return bit;
}

static __forceinline BottomUpInformation *GetBottomUp(tagSYMBOL *s)
{
    CallGraphNode *node = s->node;
    __assume(node != 0);
    return &node->bui;
}

class RefCounting {
private:
    static Tuple *__fastcall FindReturnUserVar(Tuple *t, Tuple **out, bool n);
};

// @ 0x1008d130 forced 0,1,2,3,4,5,6,7,9,10,12,13,14,16,18,19,23,24,26,15,20,21,22,17,25/8,11~
Tuple *__fastcall RefCounting::FindReturnUserVar(Tuple *t, Tuple **out, bool n)
{
    tagSYMBOL *fe = Tuple::GetCallFeSym(t);
    *out = 0;
    Tuple *dst = t->dst;
    if (!dst || dst->kind == 0xb)
        return 0;
    if (fe) {
        if (fe->flags & 0x80)
            return 0;
        if (fe->storage == 4 && IsNoReturnCandidate(fe) && GetBottomUp(fe)->get_ipIsNoReturn())
            return 0;
    }
    Tuple *result = 0;
    bool found = false;
    if (dst->get_isRefPtr()) {
        found = true;
        result = dst;
        *out = t;
    }
    if (KeepMask(1 << dst->kind, 6) && !((dst->kind == 1 || dst->kind == 2) && dst->sym->root->field_4 != 0)) {
        Tuple *use = Tuple::FindUse(t, 0);
        if (!use)
            return 0;
        if (use->opcode == 0x510 || use->opcode == 0x511) {
            if (use->dst->get_isRefPtr() || found) {
                result = use->dst;
                found = true;
                *out = use;
            }
        }
        if (!found && fe && (fe->field_50 & 0x7f) == 4) {
            Tuple *src = use->src;
            Tuple::UnlinkSrc(use, src);
            result = Tuple::MakeTmpVar(t->type);
            SymPromoteTmpvar(result->sym, 0);
            *out = Tuple::MakeUnary(0x510, t->type, result, src, Tuple::InsertBefore, use);
            Tuple::AppendSrc(use, result);
            result->sym->flags_31 |= 1;
        }
    }
    return result;
}
