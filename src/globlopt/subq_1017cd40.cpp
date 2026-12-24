// Making the references to parts of an induction variable refer to the whole variable (globlopt.obj).
enum TyBaseType { TY_BASE_2 = 2 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class Tuple;
__forceinline unsigned char LoptCanonInductionVariableRef(Tuple *o, Tuple *instr);

class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    friend unsigned char LoptCanonInductionVariableRef(Tuple *o, Tuple *instr);
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

class Tuple;
typedef void (__fastcall *InsertFn)(Tuple *, Tuple *);
class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    unsigned char field_e;         // 0x0e
    unsigned char condition;       // 0x0f
    TupleType type;                // 0x10
    int field_14;                  // 0x14
    Tuple *prev;                   // 0x18
    void *block;                   // 0x1c
    unsigned short line;           // 0x20
    unsigned short field_22;       // 0x22
    union { void *field_24; struct tagSYM *sym; };   // 0x24
    union { int field_28; void *reg; };               // 0x28
    union { int field_2c; void *indirectSym; };       // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *MakeHshUnary(unsigned long opcode, TupleType type, Tuple *a, InsertFn fn, Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
};

struct tagSYM;
struct tagSBVNODE;
struct tagSBV { tagSBVNODE *head; };
#pragma pack(push, 4)
struct tagSBVNODE {
    unsigned base;                 // 0x00
    unsigned __int64 bits;         // 0x04
    tagSBVNODE *next;              // 0x0c
};
#pragma pack(pop)

extern const unsigned __int64 BIT_masks[];

struct tagSYM {
    TupleType ty;                  // 0x00
    char field_4[8];
    tagSYM *base;                  // 0x0c
    tagSYM *equivNext;             // 0x10
    char field_14[0xc];
    unsigned key;                  // 0x20
    int size;                      // 0x24
    int offset;                    // 0x28
};
struct tagBLOCK {
    tagBLOCK *next;                // 0x00
    char field_4[0x18];
    Tuple *first;                  // 0x1c
    Tuple *end;                    // 0x20
};
struct tagLOOP {
    char field_0[0x14];
    tagBLOCK *head;                // 0x14
    tagBLOCK *tail;                // 0x18
};
struct LoptState { char field_0[0xdd84]; tagSBV *inductionVariable; };
struct ThreadBlock { int field_0[2]; LoptState state; };
extern __declspec(thread) ThreadBlock tls_0;

void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char, unsigned char, unsigned char, unsigned char);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long a);

static __forceinline LoptState *CurrentState()
{
    LoptState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// The bit test is inline in the original (bitvect's SbvTestBit).
static __forceinline tagSBVNODE *SbvFindNode(tagSBV *bv, unsigned bit)
{
    unsigned base = bit & ~0x3f;
    for (tagSBVNODE *node = bv->head; node; node = node->next) {
        if (node->base >= base) {
            if (node->base != base)
                break;
            return node;
        }
    }
    return 0;
}

static __forceinline unsigned char SbvTestBitInl(tagSBV *bv, unsigned bit)
{
    tagSBVNODE *node = SbvFindNode(bv, bit);
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 0x3f]) != 0;
}

__forceinline unsigned char LoptCanonInductionVariableRef(Tuple *o, Tuple *instr)
{
    tagSYM *s = o->sym;
    for (tagSYM *m = s->base; m; m = m->equivNext) {
        if (m->offset <= s->offset && m->size + m->offset >= s->size + s->offset &&
            SbvTestBitInl(CurrentState()->inductionVariable, m->key) && s != m) {
            Tuple *c = Tuple::Copy(o, MEMPOOL_DEFAULT);
            TupleType mty = m->ty;
            Tuple::ChangeLeafType(c, mty);
            int size = m->size;
            if (s->size != size) {
                if (mty.BaseType() == 6 || mty.BaseType() == 7) {
                    TupleType nty;
                    unsigned narrow = (unsigned short)size;
                    nty.Init(TY_BASE_2, (unsigned short)narrow, (TyFEAlign)size);
                    mty = nty;
                    c->sym = SymMakeEquiv(c->sym, mty, size, 0);
                    Tuple::ChangeLeafType(c, mty);
                }
                Tuple *cv = Tuple::MakeHshUnary(0x514, o->type, c, Tuple::InsertBefore, instr);
                o->sym = cv->dst->sym;
                cv->line = instr->line;
            }
            return 1;
        }
    }
    return 0;
}

// Canonicalize every symbol operand in the loop body against the IVs; rehash changed instructions.
// @ 0x1017cd40 open 95% regalloc: with conv MakeHshUnary dead=3, frame align pad, reg __tls_array$1 edx, corder _blk$1 < _c$1, corder _o$1 < _c$1 and prio _size$1 last, everything but the block order agrees except the size, which c2 keeps in edi where the original has it in ecx and spills it over Init; reading c->sym before the call moves it to ecx but then the load stands before the stored argument
unsigned char __fastcall LoptCanonInductionVariables(tagLOOP *loop)
{
    unsigned char any = 0;
    for (tagBLOCK *blk = loop->head; blk != (tagBLOCK *)loop->tail->next; blk = blk->next) {
        for (Tuple *t = blk->first->next; t != blk->end; t = t->next) {
            unsigned char changed;
            if (!(t->flags & 1))
                continue;
            changed = 0;
            Tuple *o = t->src;
            if (!o)
                continue;
            do {
                if (o->kind == 2 && o->sym)
                    changed |= LoptCanonInductionVariableRef(o, t);
                o = o->next;
            } while (o);
            if (changed) {
                GoptRehashLexicalHelper(t, 0, 0, 0, 0);
                any = 1;
            }
        }
    }
    return any;
}
