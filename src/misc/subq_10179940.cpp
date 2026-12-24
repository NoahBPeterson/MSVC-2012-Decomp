// build: ltcg
// misc.obj: a load that reads a part of what a wider store has just written would stall; read the wide value instead
// and shift the part out of it.

enum TyBaseType { TY_UNSIGNED = 2 };
enum TyFEAlign { TYALIGN_NONE = 0 };

class TupleType {
public:
    unsigned bits;

    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size) { Init(base, size, TYALIGN_NONE); }
    static bool EquivType(const TupleType &a, const TupleType &b);
    __forceinline unsigned get_class() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short get_size() const { return (unsigned short)(bits & 0xfff); }

private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagSYM;

class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    unsigned long opcode;               // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d: 1: an instruction
    unsigned short field_e;
    TupleType type;                     // 0x10
    int field_14;
    unsigned index;                     // 0x18: of a destination: its instruction's number
    unsigned operandFlags;              // 0x1c
    unsigned short line, field_22;      // 0x20
    tagSYM *sym;                        // 0x24
    unsigned pas;                       // 0x28
    union { Tuple *label; Tuple *references; };     // 0x2c
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    char field_38[0x47 - 0x38];
    unsigned char labelFlags;           // 0x47

    unsigned char get_kind();
    tagSYM *get_sym();
    static Tuple *MakeSym(unsigned long opcode, TupleType type, tagSYM *sym);
    static Tuple *MakeReg(unsigned long opcode, TupleType type, tagSYM *sym, tagSYM *reg);
    static Tuple *MakeIntConst(TupleType type, __int64 value);
    static Tuple *MakeTmpBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *a,
                               void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void InsertBefore(Tuple *where, Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *src);
};

struct tagSYM {
    TupleType type;                     // 0x00
    int field_4;
    unsigned char kind;                 // 0x08
    char field_9[2];
    unsigned char flags;                // 0x0b
    tagSYM *equivHead;                  // 0x0c
    tagSYM *equivNext;                  // 0x10
    int field_14;
    Tuple *definition;                  // 0x18
    int field_1c[2];
    int size;                           // 0x24
    int offset;                         // 0x28
    int field_2c[4];
    Tuple *lastStore;                   // 0x3c
    char field_40[0x64 - 0x40];
};

struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    int field_8;
    tagSYM first;
};
struct SymPool {
    int field_0[4];
    SymChunk *chunks;                   // 0x10
};

struct FuncCode {
    int field_0[7];
    Tuple *first;                       // 0x1c
};
struct FuncBody { FuncCode *code; };
struct tagFUNC {
    int field_0[2];
    FuncBody *body;                     // 0x08
    char field_c[0x48 - 0xc];
    int firstLine;                      // 0x48
};

struct tagMOD {
    char field_0[0x398];
    unsigned char flags;                // 0x398
};

// The thread's state from offset 8 on.
struct ThreadState {
    char field_0[0x848];
    tagMOD *module;                     // 0x850
};

extern __declspec(thread) ThreadState tls_8;
extern __declspec(thread) SymPool *tls_11534;
extern __declspec(thread) int tls_dcb0;
extern __declspec(thread) int tls_dcbc;

extern TupleType g_103e8168;
extern TupleType g_103e8184;
extern TupleType g_103e8188;
extern TupleType g_103e818c;
extern const unsigned long SymExtractOpcode[];

__declspec(noreturn) void assert(const unsigned short *, int);
void MscAvoidBackArcStoreForwardStall(Tuple *label, unsigned index);
tagSYM *ItfSimplePasIndex(unsigned pas);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

enum { OPREG = 0x4fb, OPASSIGN = 0x510, OPCVT = 0x514, OPSHR = 0x537 };

// Fields read through accessors with an assertion: the original loads each into a register where it is used.
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline bool IsInstr(Tuple *t) { return (t->flags & 1) != 0; }
// The mask stays in a local: the original keeps it with an `and`.
static __forceinline int IsSymLeaf(Tuple *t)
{
    int mask = (1 << t->get_kind()) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline ThreadState *State() { ThreadState *state = &tls_8; __assume(state != 0); return state; }

static __forceinline bool IsPowerOfTwo(int size) { return size > 0 && !(size & (size - 1)); }

// The number of the instruction that stored last; 0 when it is not an instruction.
static __forceinline unsigned StoreIndex(Tuple *store) { return IsInstr(store) ? store->dst->index : 0; }

static __forceinline int OffsetOf(tagSYM *s) { __assume(s != 0); return s->offset; }
static __forceinline int SizeOf(tagSYM *s) { __assume(s != 0); return s->size; }
static __forceinline unsigned short LineOf(Tuple *t) { __assume(t != 0); return t->line; }
static __forceinline bool Overlap(tagSYM *a, tagSYM *b)
{
    return a == b || (OffsetOf(a) < SizeOf(b) + OffsetOf(b) && OffsetOf(b) < SizeOf(a) + OffsetOf(a));
}

// The vector classes, when they are wider than 16 bytes.
static __forceinline bool IsWide(unsigned size) { unsigned short n = (unsigned short)size; return n > 0x10; }


// The link sees that both read nothing else and leave the type alone.
__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign)
{
    bits = (size & 0xfff) | ((base & 0x1f) << 12);
}
__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    return ((a.bits ^ b.bits) & 0x1ffff) == 0;
}
// Read from memory for the test, and again after it, as in the original.
static __forceinline bool HasStore(tagSYM *s) { return *(Tuple *volatile *)&s->lastStore != 0; }
static __forceinline Tuple *StoreOf(tagSYM *s) { Tuple *t = s->lastStore; __assume(s != 0); return t; }
// @ 0x10179940 open 89% regalloc: whole body. The whole-program build with EquivType and Init in the file lets the type stay in a register across the calls, as in the original. Left: ours merges the ends of the two calls of SymMakeEquiv and Init, keeps the constant 8 and `changed` in registers, and has another block order; the thread-local offsets are those of the one-file link (state is at 8, below where the link starts, so no struct gives it). fit gets no closer than about 200 differing lines
bool MscAvoidStoreForwardStalls(tagFUNC *func)
{
    bool changed = false;
    unsigned barrier = 0;               // stores before this one are too far away
    unsigned index = 0;

    for (Tuple *t = func->body->code->first; t; t = t->next) {
        if (IsInstr(t)) {
            index++;
            if (KindOf(t) == 0xe)
                barrier = index;
            Tuple *dst = t->dst;
            if (dst) {
                if (KindOf(dst) == 2) {
                    dst->sym->lastStore = t;
                    dst->index = index;
                } else if (KindOf(dst) == 6) {
                    tagSYM *pas = ItfSimplePasIndex(dst->pas);
                    if (pas)
                        for (tagSYM *s = pas->equivHead; s; s = s->equivNext)
                            s->lastStore = 0;
                }
            }
            for (Tuple *src = t->src; src; src = src->next) {
                if (KindOf(src) != 2 || src->type.get_class() == 5 || (src->operandFlags & 0x100))
                    continue;
                tagSYM *sym = src->sym;
                Tuple *use = t;
                if (t->opcode == OPCVT && IsSymLeaf(t->dst) && t->dst->get_sym()->definition)
                    use = t->next;
                if (use->opcode == OPSHR) {
                    if (sym->lastStore && StoreIndex(sym->lastStore) >= barrier)
                        sym->flags |= 4;
                }
                int size = src->type.get_size();
                if (size >= 8 || !IsPowerOfTwo(size))
                    continue;
                tagSYM *head = sym->equivHead;
                if (!head->equivNext)
                    continue;
                int offset = sym->offset;
                if (!offset)
                    continue;

                unsigned storeIndex = 0;
                tagSYM *store = 0;
                for (tagSYM *s = head; s; s = s->equivNext) {
                    if (Overlap(s, sym) && HasStore(s)) {
                        if (!IsInstr(StoreOf(s))) {
                            storeIndex = 0;
                            store = s;
                            break;
                        }
                        if (StoreOf(s)->dst->index > storeIndex) {
                            storeIndex = StoreOf(s)->dst->index;
                            store = s;
                        }
                    }
                }
                if (storeIndex < barrier || !store)
                    continue;
                int symSize = sym->size;
                if (store->size <= symSize)
                    continue;
                int storeOffset = store->offset;
                if (offset <= storeOffset || symSize + offset > store->size + storeOffset)
                    continue;

                int distance = offset - storeOffset;
                TupleType type = store->type;
                if (type.get_class() == 6 || type.get_class() == 7) {
                    int part = type.get_size();
                    int skip = 0;
                    if (part > 8) {
                        if (distance > 0x20 || !(distance & 7))
                            continue;
                        while (distance > 8) {
                            distance -= 8;
                            skip += 8;
                            part -= 8;
                        }
                        if (part >= 8) {
                            if (symSize + distance > 8)
                                continue;
                            part = 8;
                        } else if (part >= 4) {
                            if (symSize == 4)
                                continue;
                            if (distance > 4) {
                                distance -= 4;
                                if (distance == 0 || symSize == 2)
                                    continue;
                                skip += 4;
                                part -= 4;
                                if (part < 2 || distance != 1 || symSize != distance)
                                    continue;
                                part = 2;
                            } else {
                                if (symSize + distance > 4)
                                    continue;
                                part = 4;
                            }
                        } else if (part >= 2) {
                            if (distance != 1 || symSize != distance)
                                continue;
                            part = 2;
                        } else {
                            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x471a);
                        }
                    } else if (!IsPowerOfTwo(part)) {
                        continue;
                    }
                    type = TupleType(TY_UNSIGNED, part);
                    store = SymMakeEquiv(store, type, part, skip);
                } else if (type.get_class() == 5) {
                    if (State()->module->flags & 0x40)
                        continue;
                    type = TupleType(TY_UNSIGNED, type.get_size());
                    store = SymMakeEquiv(store, type, type.get_size(), 0);
                }

                // A later store to a part of it?
                tagSYM *other;
                for (other = head; other; other = other->equivNext) {
                    if (Overlap(other, store) && other->lastStore && IsInstr(other->lastStore)
                        && other->lastStore->dst->index > storeIndex)
                        break;
                }
                if (other)
                    continue;
                if (TupleType::EquivType(type, g_103e8184) || TupleType::EquivType(type, g_103e8188)
                    || TupleType::EquivType(type, g_103e818c))
                    continue;
                if ((type.get_class() == 0xc && !IsWide(type.get_size()))
                    || (type.get_class() == 0xd && !IsWide(type.get_size()))
                    || (type.get_class() == 0xe && !IsWide(type.get_size())))
                    continue;

                store->flags |= 4;
                Tuple *wide = Tuple::MakeSym(SymExtractOpcode[store->kind], type, store);
                tls_dcbc = t->line;
                if (LineOf(t))
                    tls_dcb0 = LineOf(t) + func->firstLine;
                Tuple *value;
                if (distance)
                    value = Tuple::MakeTmpBinary(OPSHR, type, wide,
                                                 Tuple::MakeIntConst(g_103e8168, (__int64)distance * 8),
                                                 Tuple::InsertBefore, t);
                else
                    value = Tuple::MakeTmpUnary(OPASSIGN, type, wide, Tuple::InsertBefore, t);
                src = Tuple::ReplaceSrc(t, src,
                                        Tuple::MakeReg(OPREG, src->type,
                                                       SymMakeEquiv(value->dst->sym, src->type, src->type.get_size(), 0),
                                                       value->dst->sym));
                changed = true;
            }
        } else if (KindOf(t) == 0x17) {
            for (Tuple *reference = t->references; reference; reference = reference->next)
                reference->sym->lastStore = t;
        } else if (KindOf(t) == 0x1a) {
            if (t->label->labelFlags & 4) {
                barrier = index;
                MscAvoidBackArcStoreForwardStall(t, index);
            }
        }
    }

    for (SymChunk *chunk = tls_11534->chunks; chunk; chunk = chunk->next)
        for (tagSYM *s = &chunk->first; s < chunk->end; s++)
            if (s->kind != 0x10)
                s->lastStore = 0;
    return changed;
}
