// GSReplaceVulnerableAppearances (gs.obj): rewrite parameter leaves of one tuple to their protected copies.
// 2005 skeleton: MSVC-2005-Decomp/c2/misc.c, MscGSReplaceVulnerableAppearances (10b9bed0).

#include "accessors.h"
struct tagSYMBOL;
struct tagFUNC;

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(unsigned b) : bits(b) {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}   // makes c2 build the arguments in place
    int IsCompatibleWith(TupleType other) const;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x4
    unsigned long opcode;                           // 0x8
    unsigned char kind;                             // 0xc
    unsigned char flags;                            // 0xd
    unsigned char allocationFlags;                  // 0xe
    unsigned char field_f;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;
    struct tagSYM *sym;                             // 0x24
    union {
        __int64 value;
        struct {
            int offset;
            union { int field_2c; struct tagSYM *valueSym; };
        };
    };
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;

    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static void ChangeToAddress(Tuple *leaf);
    static Tuple *FindMemRef(Tuple *instr, Tuple *leaf, Tuple **out);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
    static Tuple *ReplaceDst(Tuple *t, Tuple *oldDst, Tuple *newDst);
};

struct tagSYM {
    TupleType type;                                 // 0
    tagSYMBOL *field_4;                              // 4
    unsigned char kind;                             // 0x8
    char pad_9[3];
    tagSYM *equiv;                                  // 0xc
    char pad_10[0x14];
    unsigned size;                                  // 0x24
    long offset;                                    // 0x28
    char pad_2c[0xc];
    tagSYM *field_38;                               // 0x38
};

struct tagSYMBOL {
    char pad_0[0x20];
    unsigned char flags_20;
};

struct SymEntry {
    SymEntry *next;                                 // 0
    tagSYMBOL *symbol;                              // 4
    tagSYM *backend;                                // 8
};

// The size bits of the type, computed in 16 bits.
static __forceinline unsigned short SizeOf(Tuple *t)
{
    unsigned short size = (unsigned short)t->type.bits & 0xfff;
    return size;
}

// The assertion after the read keeps the value in a register of its own.
static __forceinline Tuple *SrcOf(Tuple *t)
{
    Tuple *src = t->src;
    __assume(src != (Tuple *)1);
    return src;
}

CHECKED_READ(field_38)
extern __declspec(thread) char tls_8[];
extern const unsigned long SymExtractOpcode[];
tagSYM *__fastcall SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);

// @ 0x10051840 forced 0,1,2,3,4,5,8,10,11,32,33,6,9,7,12,13,14,16,17,31,18,19,21,22,23,30,24,25,27,28,15,26,29/20
void __fastcall GSReplaceVulnerableAppearances(tagFUNC *, Tuple *, Tuple *t)
{
    int inDst = 0;                                  // declared before cur: decides which one gets the home of t
    Tuple *cur = t->src;
    for (;;) {
        if (cur == 0) {
            if (inDst++) return;
            cur = t->dst;
            if (cur == 0) return;
        }
        Tuple *next = cur->next;
        tagSYM *sym;
        switch (cur->kind) {
        case 1: case 2: case 3: sym = cur->sym; break;
        case 5: case 6: sym = cur->valueSym; break;
        default: sym = 0; break;
        }
        if (sym != 0) {
            tagSYM *base = sym->equiv;
            if (base->kind == 5 && Read_field_38(base) != 0) {
                tagSYM *eq = SymMakeEquiv(Read_field_38(base), sym->type, sym->size, sym->offset);
                if (eq != 0) {
                    if (cur->kind > 3)
                        cur->valueSym = eq;
                    else
                        cur->sym = eq;
                    tagSYMBOL *ssr = base->field_4;
                    if (ssr->flags_20 & 8) {
                        char *state = tls_8;
                        __assume(state != 0);
                        SymEntry *e = *(SymEntry **)(state + 0x10728);   // tls_10730
                        while (e && e->symbol != ssr)
                            e = e->next;
                        if (e && cur->kind != 3) {
                            if (cur->operandFlags & 0x80) {
                                Tuple *ref;
                                Tuple *owner = 0;
                                ref = Tuple::FindMemRef(t, cur, &owner);
                                if (!eq->type.IsCompatibleWith(ref->type))
                                    eq = SymMakeEquiv(eq, ref->type, SizeOf(ref), 0);
                                Tuple *nw = Tuple::MakeSym(SymExtractOpcode[eq->kind], ref->type, eq);
                                if (owner == SrcOf(t))
                                    Tuple::ReplaceSrc(t, ref, nw);
                                else
                                    Tuple::ReplaceDst(t, ref, nw);
                            } else {
                                Tuple::ChangeToAddress(cur);
                            }
                        }
                    }
                }
            }
        }
        cur = next;
    }
}
