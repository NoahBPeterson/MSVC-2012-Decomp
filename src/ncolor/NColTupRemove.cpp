// Replacing a tup by a placeholder that keeps its place: the placeholder is linked in before it, takes its place in
// the table of tuples and in the lists that name it, and the tup itself goes.

// A type with a copy constructor is passed by building the copy on the stack, as the original does.
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

struct tagBLOCK;
class Tuple {
public:
    void *vtable;
    Tuple *next;                                    // 0x4
    int opcode;
    unsigned char kind;                             // 0xc
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    tagBLOCK *block;
    unsigned short line;                            // 0x20
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;
    static void __fastcall Remove(Tuple *);
};
enum { KIND_REG = 1 };

class TupSym2 {
public:
    char pad_0[0xc];
    struct TupSym3 *field_c;
};
struct TupSym3 {
    char pad_0[0x38];
    unsigned index;                                 // 0x38, the lifetime of the register
};
// A leaf of a tup's source list: the same layout as Tuple (next 0x4, kind 0xc).
struct TupLeaf {
    void *vtable;
    TupLeaf *next;
    int field_8;
    unsigned char kind;
    char pad_d[0x17];
    TupSym2 *sym;                                   // 0x24
    int field_28;
};
struct TupRef {
    TupRef *next;
    char pad_4[4];
    Tuple *c8;                                      // 0x8
    Tuple *c0c;                                     // 0xc
    Tuple *c10;                                     // 0x10
};
struct tagNCOLLIFETIME;

struct LifeTable {
    char pad_0[0xf638];
    char *lifetimes;                                // 0xf640 of the thread's block, 0x5c bytes each
};
extern __declspec(thread) LifeTable tls_8;
extern __declspec(thread) Tuple **tls_f654;         // the tuple at a position
extern __declspec(thread) TupRef *tls_f6d4;         // the lists that name a tup
extern const TupleType g_103fa320;

Tuple *__fastcall MakeExcept(unsigned long, TupleType);
void NColRemoveRegionUse(tagNCOLLIFETIME *, unsigned);

// @ 0x100b98f0 open 87% schedule: block order only; the original keeps the use-removal loop and the three-way list search out of line (cold) and the build puts them inline
void __fastcall NColTupRemove(Tuple *t, unsigned position, int removeUses)
{
    if (removeUses) {
        for (TupLeaf *leaf = (TupLeaf *)t->src; leaf; leaf = leaf->next) {
            if (leaf->kind == KIND_REG && !leaf->field_28)
                NColRemoveRegionUse((tagNCOLLIFETIME *)(tls_8.lifetimes + leaf->sym->field_c->index * 0x5c), position);
        }
    }
    Tuple *e = MakeExcept(0x577, g_103fa320);
    for (TupRef *r = tls_f6d4; r; r = r->next) {
        if (r->c0c == t) { r->c0c = e; break; }
        if (r->c10 == t) { r->c10 = e; break; }
        if (r->c8 == t) { r->c8 = e; break; }
    }
    unsigned line = t->line;                        // widened first: the original loads it with movzx
    e->line = line;
    e->prev = t->prev;
    t->prev = e;
    e->next = t;
    e->prev->next = e;
    Tuple::Remove(t);
    tls_f654[position] = e;
}
