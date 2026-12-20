// PointsToAnalysis::InitializeTags: clear the tag mark on all symbols, tag the used symbols of each block.
extern __declspec(thread) int tls_index;

struct tagSYM {
    char pad_0[0x50];
    unsigned char flags;                        // +0x50
};

struct TagSymEntry {                            // 0x64 bytes
    char pad_0[8];
    unsigned char kind;                         // +8
    char pad_9[0x50 - 9];
    unsigned char flags;                        // +0x50
    char pad_51[0x64 - 0x51];
};

struct SymBlock {
    SymBlock *next;                             // +0
    char *end;                                  // +4
    char pad_8[4];
    TagSymEntry first;                          // +0xc
};

struct TagState {
    char pad_0[0x1152c];
    struct TagList { char pad_0[0x10]; SymBlock *blocks; } *list;   // thread slot 8 + 0x1152c
};
extern __declspec(thread) TagState tls_8;

struct SymRef { char pad_0[0xc]; tagSYM *sym; };
struct ListNode {                               // inner list of one item
    char pad_0[4];
    ListNode *next;                             // +4
    char pad_8[4];
    unsigned char flags;                        // +0xc
};
struct Item {
    char pad_0[4];
    Item *next;                                 // +4
    char pad_8[4];
    unsigned char kind;                         // +0xc
    unsigned char bits;                         // +0xd
    char pad_e[0x30 - 0xe];
    struct Operand *ops;                        // +0x30
};
struct Operand {
    char pad_0[4];
    Operand *next;                              // +4
    char pad_8[4];
    unsigned char kind;                         // +0xc
    char pad_d[0x24 - 0xd];
    SymRef *ref;                                // +0x24
};
struct Root3 { char pad_0[0x1c]; Item *items; };
struct Root2 { Root3 *root; };
struct Root1 { char pad_0[8]; Root2 *r2; };

struct GlobalState {
    char pad_0[0x48];
    int field_48;
    char pad_4c[0x8c - 0x4c];
    tagSYM *field_8c;
};

extern "C" tagSYM *__fastcall sub_10230390();
extern "C" GlobalState *__fastcall sub_102342d0();

class PointsToAnalysis {
public:
    void InitializeTags();
private:
    Root1 *root;                                // +0
    char pad_4[0xc];
    int generation;                             // +0x10
    void AssignTagToSym(tagSYM *);
};

// @ 0x10234470 open 81% frame: original has the double-aligned frame (and esp,-8; push ecx pad) from the link and pushes edi in the prologue (loop entered by jmp to its test); this build delays that push behind an entry guard; body otherwise identical
void PointsToAnalysis::InitializeTags()
{
    TagState *state = &tls_8;
    __assume(state != 0);
    for (SymBlock *b = state->list->blocks; b; b = b->next) {
        for (TagSymEntry *s = &b->first; (char *)s < b->end; s++) {
            if (s->kind != 0x10)
                s->flags &= ~8;
        }
    }
    Item *it = root->r2->root->items;
    while (it) {
        if (it->bits & 1) {
            if (it->kind == 0xc || it->kind == 0x10) {
                for (Operand *op = it->ops; op; op = op->next) {
                    if (op->kind == 3) {
                        tagSYM *sym = op->ref->sym;
                        if (!(sym->flags & 0xa))
                            AssignTagToSym(sym);
                    }
                }
            }
        }
        it = it->next;
    }
    tagSYM *special = sub_10230390();
    sub_102342d0()->field_8c = special;
    AssignTagToSym(sub_102342d0()->field_8c);
    int next = generation + 1;
    sub_102342d0()->field_48 = next;
}
