// @ 0x100c60d0 forced 0,2,3,7,1,4,5/6; frame align pad; conv ?MakeCodeAddr@Tuple@@SIPAV1@KPAUtagSYMBOL@@@Z align
// build: ltcg
// WvmEhMakeCrtCall(Tuple *dst, int idx, TUPINSERTFN insert, Tuple *where) from sehgenw.obj,
// following the 2005 reference (MSVC-2005-Decomp/c2/sehgenw.c): call the CRT/EH helper
// ssrCxxEHTokens[idx], insert the call after `where`, and define `dst` when it is a register.
struct Tuple;
struct tagSYMBOL;
struct tagSYM;

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
extern TupleType g_103fa154;                    // the void type, 0x8000
typedef void (__fastcall *TUPINSERTFN)(Tuple *, Tuple *);

struct TLSSTATE {
    char field_0[0x12960];
    tagSYMBOL *ssrCxxEHTokens[1];
};
struct ThreadBlock { int field_0[2]; TLSSTATE state; };
// Defined here, so that the link puts it at the start of the thread block.
__declspec(thread) ThreadBlock tls_0;

struct tagSYM {
    char field_0[0xc];
    tagSYM *root;                  // 0x0c
    tagSYM *nextEquiv;             // 0x10
    int field_14;
    Tuple *def;                 // 0x18
    char field_1c[8];
    long size;                  // 0x24
    long offset;                // 0x28
};

class Tuple {
public:
    char field_0[0xc];
    unsigned char kind;         // 0x0c
    char field_d[3];
    TupleType type;             // 0x10
    char field_14[0x10];
    tagSYM *sym;                   // 0x24
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeCodeAddr(unsigned long, tagSYMBOL *);
    static Tuple *MakeCall(unsigned long, TupleType, Tuple *, Tuple *, unsigned char,
                           TUPINSERTFN, Tuple *);
};

// Its body stands in sym/setdef.cpp. It is here because the linked caller keeps the tuple in edx over the call.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->root; s; s = s->nextEquiv)
        if (s == sym || (s->offset < sym->size + sym->offset && sym->offset < s->size + s->offset))
            s->def = def;
}

Tuple *__fastcall WvmEhMakeCrtCall(Tuple *dst, int idx, TUPINSERTFN insert, Tuple *where)
{
    const TupleType &ty = dst ? dst->type : g_103fa154;
    TLSSTATE *state = &tls_0.state;
    __assume(state != 0);
    Tuple *call = Tuple::MakeCall(0x545, ty, dst, Tuple::MakeCodeAddr(0x505, state->ssrCxxEHTokens[idx]), 0, Tuple::InsertAfter, where);
    if (dst && dst->kind == 1) {
        tagSYM *s = dst->sym;
        if (s->root->nextEquiv == 0)
            s->def = call;
        else
            SymSetSyDef(s, call);
    }
    return call;
}
