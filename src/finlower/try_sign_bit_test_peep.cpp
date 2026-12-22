// Sign-bit test peephole (finlower.obj).
enum TyBaseType { TY_BASE_2 = 2 };
enum TyFEAlign { TY_ALIGN_FFF = 0xfff };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;                                     // 0x0
    TupleType() : bits(0) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

struct tagSYM;

class Tuple {
public:
    void *vtable;                                      // 0x00
    Tuple *next;                                       // 0x04
    int opcode;                                        // 0x08
    unsigned char kind;                                // 0x0c
    unsigned char flags;                               // 0x0d
    unsigned char field_e;                             // 0x0e
    unsigned char condition;                           // 0x0f
    TupleType type;                                    // 0x10
    int field_14;                                      // 0x14
    int field_18;                                      // 0x18
    int field_1c;                                      // 0x1c
    unsigned short line;                               // 0x20
    unsigned short field_22;                           // 0x22
    int field_24;                                      // 0x24
    union {
        __int64 ival;                                  // 0x28
        struct { int field_28; int field_2c; };        // 0x28
    };
    Tuple *src;                                        // 0x30
    Tuple *dst;                                        // 0x34

    static __int64 FixIval(__int64 value, TupleType type);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *sym);
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *sym);
};

struct PeepSym {
    char pad_0[0xc];
    int field_c;
    char pad_10[0xc];
    int field_18;
    char pad_1c[8];
    int field_24;
    int field_28;
};
extern __declspec(thread) char *tls_113f4;

void __fastcall CCPChangeCC(Tuple *t, unsigned char cc);

// @ 0x101a3b10 open 73%
void __fastcall TrySignBitTestPeep(Tuple *t)
{
    if (t->src->kind != 1)
        return;
    if (t->src->next->kind != 7)
        return;
    TupleType ty((TyBaseType)2, (unsigned short)(t->src->type.bits & 0xfff), (TyFEAlign)0xfff);
    __int64 a = Tuple::FixIval(t->src->next->ival, ty);
    __int64 b = Tuple::FixIval((__int64)0x80 << ((unsigned short)(t->src->type.bits & 0xfff) * 8 - 8), ty);
    if (a != b)
        return;
    Tuple *cond = t->next;
    while (cond) {
        if (cond->kind == 0x11 || cond->kind == 0x1a) {
            if (cond->kind != 0x11)
                return;
            if (cond->opcode != 0xff)
                return;
            unsigned char cc = cond->condition & 0x1f;
            if (cc == 1 || cc == 2) {
                Tuple::ReplaceSrc(t, t->src->next, t->src);
                CCPChangeCC(cond, cc == 1 ? 12 : 11);
            }
            return;
        }
        if ((cond->flags & 1) != 0) {
            tagSYM *sym = (tagSYM *)((char *)tls_113f4 + 0x89e4);
            if (Tuple::FindDstRegInterf(cond, sym))
                return;
            if (Tuple::FindSrcRegInterf(cond, sym))
                return;
        }
        cond = cond->next;
    }
}
