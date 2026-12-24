// WpaBUEnterFunc (wpabu.obj): enter a function into the bottom-up walk.
class Tuple;
struct Entry {
    char field_0[0x1c];
    Tuple *first;                      // +0x1c
};
struct tagFUNC {
    char field_0[8];
    Entry **entry;                     // +8
};
enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

void __fastcall WpaInitialOptsAndSetup(tagFUNC *, WPA_PHASE, int, int);
void __fastcall WpaBUEnterTupList(Tuple *, WPA_PHASE);
int __fastcall WpaSymCanBeRestrict(struct tagSYM *);
int __fastcall WpaSymCanBeGlobConst(struct tagSYM *);
char *__fastcall getmem(unsigned, unsigned);

// A back-end symbol record, 0x64 bytes. Only the fields this pass touches are named.
struct tagSYM {
    char field_0[8];
    unsigned char field_8;             // 0x08
    char field_9[3];
    struct SymUse *field_c;            // 0x0c
    char field_10[0x28];
    unsigned long field_38;            // 0x38
    unsigned long field_3c;            // 0x3c
    unsigned long field_40;            // 0x40
    unsigned char field_44;            // 0x44
    char field_45[0x1f];
};

// The symbol a use record points to.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned long field_20;            // 0x20
    char field_24[4];
    unsigned long field_28;            // 0x28
    char field_2c[8];
    unsigned char field_34;            // 0x34
    unsigned char field_35;
    unsigned char field_36;            // 0x36
    char field_37[4];
    unsigned long : 5;                 // 0x3b: not aligned
    unsigned long ssrKind : 4;         // bits 5..8
    unsigned long : 23;
    unsigned char field_3f;
    unsigned char field_40;            // 0x40
};
#pragma pack(pop)
struct SymUse {
    void *field_0;
    tagSYMBOL *sym;                    // +4
};

// A chunk of symbol records; the records start 0xc bytes in.
struct SymChunk {
    SymChunk *next;                    // +0
    tagSYM *end;                       // +4
    char field_8[4];
    tagSYM symbols[1];                 // +0xc
};
struct SymTable {
    char field_0[0x10];
    SymChunk *head;                    // +0x10
};

// An entry of the restrict-alias table.
struct WpaAliasNode {
    WpaAliasNode *next;                // +0
    tagSYMBOL *sym;                    // +4
    char field_8[8];
    unsigned char flags;               // +0x10
    char field_11[7];
};

// The compiler thread state at TLS offset 8, as far as this pass reads it.
struct WpaThreadState {
    char field_0[0x6e4];
    int field_6e4;                     // 0x6e4
    char field_6e8[0x850 - 0x6e8];
    WpaAliasNode *aliasTable[0x400];   // 0x850
    char field_1850[0x1152c - 0x1850];
    SymTable *syms;                   // 0x1152c
};
extern __declspec(thread) WpaThreadState tls_8;


// The alias table's entry of a symbol, made when there is none yet.
static __forceinline WpaAliasNode *WpaAliasEntry(WpaThreadState *state, tagSYMBOL *sym)
{
    unsigned index = sym->field_28 & 0x3ff;
    WpaAliasNode *node = state->aliasTable[index];
    while (node && node->sym != sym)
        node = node->next;
    if (!node) {
        node = (WpaAliasNode *)getmem(0, sizeof(WpaAliasNode));
        node->sym = sym;
        node->next = state->aliasTable[index];
        state->aliasTable[index] = node;
    }
    return node;
}

static __forceinline unsigned SsrKind(tagSYMBOL *sym)
{
    unsigned kind = sym->ssrKind;
    __assume(kind < 16);
    return kind;
}

static __forceinline tagSYMBOL *SymOf(tagSYM *entry)
{
    tagSYMBOL *sym = entry->field_c->sym;
    __assume(entry != 0);
    return sym;
}

static __forceinline int IsLocalStatic(tagSYMBOL *sym)
{
    return sym && sym->field_34 == 1 && SsrKind(sym) != 2 && !(sym->field_20 & 0x2000) && (sym->field_36 & 0x20);
}

static __forceinline void WpaMarkNotRestrict(tagSYMBOL *sym)
{
    if (sym && sym->field_34 == 1) {
        WpaThreadState *state = &tls_8;
        if (state && state->field_6e4)
            WpaAliasEntry(state, sym)->flags |= 1;
        else
            sym->field_40 |= 4;
    }
}

static __forceinline void WpaMarkNotConst(tagSYMBOL *sym)
{
    if (sym && sym->field_34 == 1) {
        WpaThreadState *state = &tls_8;
        if (state && state->field_6e4)
            WpaAliasEntry(state, sym)->flags |= 2;
        else
            sym->field_40 |= 8;
    }
}

// @ 0x1010e1e0 forced 0,1,2,37,38,39,3,36,4,5,35,6,7,8,9,10,11,13,15,17,18,19,20,23,24,25,26,27,28,30,32,34,21,22~,33,16,29,12/14,31; frame align pad
void __fastcall WpaBUEnterFunc(tagFUNC *func, WPA_PHASE phase)
{
    if (phase != WPAP_BOTTOMUP)
        WpaInitialOptsAndSetup(func, phase, 1, 1);
    WpaThreadState *state = &tls_8;
    for (SymChunk *chunk = state->syms->head; chunk; chunk = chunk->next) {
        for (tagSYM *entry = chunk->symbols; entry < chunk->end; entry++) {
            if (entry->field_8 == 0x10)
                continue;
            SymUse *use = entry->field_c;
            entry->field_38 = 0;
            entry->field_3c = 0;
            entry->field_44 &= 0xfc;
            entry->field_40 = 0;
            tagSYMBOL *sym = use->sym;
            if (!sym)
                continue;
            if (!WpaSymCanBeRestrict(entry))
                WpaMarkNotRestrict(sym);
            // Two reads, as two inlined calls made them: with one, the second test for null goes away.
            tagSYMBOL *tested = SymOf(entry);
            tagSYMBOL *marked = SymOf(entry);
            if (IsLocalStatic(tested) && WpaSymCanBeGlobConst(entry))
                continue;
            WpaMarkNotConst(marked);
        }
    }
    WpaBUEnterTupList((*func->entry)->first, phase);
}
