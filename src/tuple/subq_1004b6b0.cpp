// build: /Zc:wchar_t-
// @ 0x1004b6b0 forced 0,2,4,5,6,7,8,9,20,21,24,34,26,27,35,36,37,38,19,12,13,3,10,16,17,18,29,30,31,32,46,47,48,11,22,23,25,1,56,33,54,57,55/43,44,45,52,53,41,40,42,39,49,50,51,14,15,28; frame align pad; speed off; counts entry=1000 bi@1.0=0:0:0 bi@2.0=0:0:0 fill
// Tuple::CopyOneUnique: copies one tuple and renames the single-definition temps it
// defines or uses (tuple.obj). 2005: MSVC-2005-Decomp/c2/tuple.c TupCopyOneUnique.

class Tuple;
enum tagMEMPOOL { MP_HEAP = 0 };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x37];
    Tuple *tuple;                                   // 0x37
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;                                 // 0x00
    char field_4[4];
    char kind;                                      // 0x08
    char field_9[3];
    tagSYM *base;                                   // 0x0c
    tagSYM *equivNext;                              // 0x10
    unsigned field_14;                              // 0x14
    Tuple *def;                                     // 0x18
    char field_1c[8];
    unsigned long size;                             // 0x24
    long offset;                                    // 0x28
    tagSYM *renamed;                                // 0x2c: the copy that stands for it
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    unsigned opcode;                                // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    char field_e[10];
    Tuple *prev;                                    // 0x18
    unsigned operandFlags;                          // 0x1c
    char field_20[4];
    tagSYM *sym;                                    // 0x24
    tagSYM *reg;                                    // 0x28
    tagSYMBOL *label;                                // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;
    int field_3c;
    static Tuple *CopyOneUnique(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeCondSetterList(Tuple *, Tuple *);
    static tagSYM *SetRenameTmpSym(tagSYM *);
    static tagSYM *GetRenameTmpSym(tagSYM *);
};

tagSYMBOL *newlabel();
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
void SymSetSyDef(tagSYM *, Tuple *);
void PogoTupCopy(Tuple *, Tuple *, int);
__declspec(noreturn) void assert(const unsigned short *, int);
struct ThreadState {
    char field_0[0x1073c];
    int field_1073c;
};
extern __declspec(thread) ThreadState tls_0;

static __forceinline unsigned char KindOf(Tuple *t) { __assume(t != 0); return t->kind; }

// A register, or a register's part of memory.
static __forceinline int isRegister(unsigned kind)
{
    int mask = (1u << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int HasHardReg(Tuple *t)
{
    return KindOf(t) == 1 && t->reg && t->reg->kind == 1;
}

static __forceinline void SetDef(tagSYM *sym, Tuple *def)
{
    if (!sym->base->equivNext)
        sym->def = def;
    else
        SymSetSyDef(sym, def);
}

static __forceinline tagSYM *RenamedSym(tagSYM *sym)
{
    unsigned long size = sym->size;
    if (!size)
        return sym->renamed;
    tagSYM *base = sym->base;
    return SymMakeEquiv(base->renamed, sym->type, size, sym->offset - base->offset);
}

Tuple *__fastcall Tuple::CopyOneUnique(Tuple *t, Tuple *)
{
    Tuple *n = Copy(t, MP_HEAP);
    if (t->kind == 0x1a) {
        tagSYMBOL *label = newlabel();
        n->label = label;
        label->tuple = n;
        n->src = 0;
    }
    if (!(n->flags & 1))
        return n;
    for (Tuple *l = n->dst; l; l = l->next) {
        if (!isRegister(l->kind))
            continue;
        tagSYM *old = l->sym;
        if (!old->def)
            continue;
        tagSYM *sym = SetRenameTmpSym(old);
        l->sym = sym;
        SetDef(sym, n);
        if (KindOf(l) == 1) {
            tagSYM *reg = l->reg;
            if (reg->kind == 3 && reg->def) {
                if (reg == old) {
                    l->reg = l->sym;
                } else {
                    reg = SetRenameTmpSym(reg);
                    l->reg = reg;
                    SetDef(reg, n);
                }
            } else if (!HasHardReg(l)) {
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\tuple.c", 0x9f0);
            }
        }
    }
    for (Tuple *l = n->src; l; l = l->next) {
        if (!isRegister(l->kind))
            continue;
        tagSYM *old = l->sym;
        if (!old->def)
            continue;
        tagSYM *sym = RenamedSym(old);
        l->prev = 0;
        l->sym = sym;
        if (KindOf(l) == 1) {
            tagSYM *reg = l->reg;
            if (reg->kind == 3 && reg->def) {
                if (reg == old)
                    l->reg = sym;
                else
                    l->reg = GetRenameTmpSym(reg);
            } else if (!HasHardReg(l)) {
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\tuple.c", 0xa1b);
            }
        }
    }
    if (n->kind == 0x11 && n->field_3c) {
        n->field_3c = 0;
        MakeCondSetterList(n, n->src->next->sym->def);
    }
    if (tls_0.field_1073c == 1 && (t->flags & 1))
        PogoTupCopy(t, n, 1);
    return n;
}
