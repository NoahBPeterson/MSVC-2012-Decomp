// Stack slot coloring: reset every symbol before a new allocation.
struct tagFUNC;
struct tagSYMBOL;
struct tagBV {
    void *bits;                                     // 0
    unsigned char cBit;                             // 4
};
enum tagMEMPOOL { MEMPOOL_GLOBAL = 9 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));

struct SymEntry {
    char field_0[8];
    unsigned char kind;                             // 0x8
    char field_9[0x2b];
    SymEntry *field_34;                             // 0x34
    char field_38[8];
    int field_40;                                   // 0x40
    unsigned char field_44;                         // 0x44
    char field_45[0x1f];
};                                                  // 0x64 bytes

struct SymBlock {
    SymBlock *next;                                 // 0x0
    char *end;                                      // 0x4: one past the last symbol
    char pad_8[4];
    SymEntry first[1];                              // 0xc
};

struct TlsRoot {
    char pad_0[0x10];
    SymBlock *blocks;                               // 0x10
};

struct ThreadState {
    char field_0[0x1152c];
    TlsRoot *volatile root;                                  // 0x1152c
};
extern __declspec(thread) ThreadState tls_8;

class StackPack {
    char field_0[0x10];
    SymEntry *field_10;
    char field_14[4];
    tagBV *field_18;
    static void unallocHelper(void *, tagSYMBOL *);
    void StkInitAllocation(tagFUNC *);
protected:
    void Init(tagFUNC *);
};

// @ 0x10091990 open 88% inline: the original calls StkInitAllocation without loading its unused this (no ecx reload; neither ltcg nor Ob1 removes it), and its loops sit in profiled block order (tests at the top, body after ret)
void StackPack::Init(tagFUNC *func)
{
    walk_syms_with_context(1, this, unallocHelper);
    StkInitAllocation(func);
    ThreadState *state = &tls_8;
    for (SymBlock *b = state->root->blocks; b; b = b->next) {
        for (SymEntry *s = b->first; (char *)s < b->end; s++) {
            if (s->kind != 0x10) {
                s->field_40 = -1;
                s->field_44 &= ~1;
                if (s->kind == 5) {
                    s->field_34 = field_10;
                    field_10 = s;
                }
            }
        }
    }
    tagBV *bv = BvAllocPbv(MEMPOOL_GLOBAL);
    bv->cBit = 9;
    field_18 = bv;
}
