// The longest chain of symbols that share one equivalence-class root.
struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x10 = unused slot
    char field_9[3];
    tagSYM *root;                   // 0xc: the class root (points to itself for a root)
    tagSYM *next;                   // 0x10: next symbol in the class
    char field_14[0x64 - 0x14];
};

struct SymBlock {
    SymBlock *next;
    tagSYM *end;
    char field_8[4];
    tagSYM first[1];                // 0xc: symbols run up to `end`
};

struct SymRoot {
    char pad_0[0x10];
    SymBlock *blocks;
};

struct SymTls {
    char pad_0[0x11534];
    SymRoot *root;
};

extern "C" unsigned long __tls_index;
extern __declspec(thread) SymTls tls_0;

// @ 0x10169a00 open 76% regalloc: the original keeps the block end in a register (esi) and ebx for the block, with loop alignment padding (profiled build); ours re-reads b->end from memory
unsigned __fastcall SymGetMaxEquivClassCount()
{
    unsigned best = 0;
    SymBlock *b = tls_0.root->blocks;
    if (!b) return 0;
    do {
        tagSYM *s = b->first;
        tagSYM *end = b->end;
        if (s < end) {
            do {
                if (s->kind != 0x10 && s->root == s) {
                    unsigned n = 0;
                    for (tagSYM *p = s; p; p = p->next)
                        n++;
                    if (n > best)
                        best = n;
                }
                s++;
            } while (s < end);
        }
        b = b->next;
    } while (b);
    return best;
}
