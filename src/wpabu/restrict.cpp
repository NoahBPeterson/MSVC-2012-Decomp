// Restrict qualifiers and side effects seen by whole-program analysis: the
// bottom-up mark that a symbol may not be restrict, and whether a call tuple
// has a side effect the analysis knows.
// build: ltcg

struct tagBV;
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                             // 0x34
    unsigned char field_35;
    unsigned char flags;                            // 0x36
    char field_37[8];
    unsigned char functionFlags;                    // 0x3f
    tagBV *unaliasedGlobalsAccessed;                // 0x40: cached bit vector
    tagBV *unaliasedGlobalsAccessedAfter;           // 0x44
};

// The WPA symbol: type at 0, the full symbol at +4 through the root link.
struct tagSYM {
    int type;
    tagSYMBOL *symbol;                              // 0x04
    int field_8;
    tagSYM *root;                                   // 0x0c
};

class Tuple {
public:
    static tagSYMBOL *GetCallFeSym(Tuple *t);
};

enum WPA_PHASE { WPAP_BEGIN, WPAP_BOTTOMUP = 2 };

int WpaSymCanBeRestrict(tagSYM *sym);
unsigned SSGetIsWpaNoRestrict(tagSYMBOL *symbol);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *symbol, unsigned);
int WpaSymIsRestrict(tagSYM *sym, int user);
int WpaCallHasUnknownUnaliasedSideEffect(Tuple *t);

// Bodies of the wpautl callees, so the whole-program link knows which
// arguments they read and which registers the calls keep.
void WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE)
{
    tagSYMBOL *symbol = sym->root->symbol;
    if (symbol->kind == 1)
        SSSetIsWpaNoRestrict(symbol, 1);
}

int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->root->symbol;
    return symbol && (symbol->flags & 0x20);
}

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    tagBV *unaliasedGlobals[2];                     // 0x96: before, after
};
#pragma pack(pop)
tagCALLGRAPHNODE *WpaChkEntryCG(tagSYMBOL *entry);

tagBV *WpaGetEntryUnaliasedGlobalsAccessed(tagSYMBOL *entry, int after)
{
    tagCALLGRAPHNODE *node = WpaChkEntryCG(entry);
    if (!node)
        return 0;
    return node->unaliasedGlobals[after];
}

// Bottom-up phase: clear the no-restrict mark of a symbol, first asking
// whether the symbol is global and, if so, whether it is restrict at all.
// @ 0x100ceaf0 forced 0,1,3,2
void WpaBottomUpSetSymNoRestrict(tagSYM *sym, Tuple *t, WPA_PHASE phase)
{
    if (phase == WPAP_BOTTOMUP && WpaSymIsGlobal(sym))
        WpaSymIsRestrict(sym, 0);
    WpaSetSymNoRestrict(sym, phase);
}

// 1 when nothing is known about the callee's stores to unaliased globals.
// @ 0x1016a550 open 95% regalloc: the original keeps the entry in ecx across both calls (whole-program knowledge
// that the callee keeps it); this build keeps it in esi, reloads ecx before each call and splits the shared zero
// return. Forcing ecx is refused: the call's fixed ecx covers its range
int WpaSideEffectOfCalleeKnown(Tuple *t)
{
    tagSYMBOL *entry = Tuple::GetCallFeSym(t);
    if (!WpaGetEntryUnaliasedGlobalsAccessed(entry, 1))
        return 0;
    if (!WpaGetEntryUnaliasedGlobalsAccessed(entry, 0))
        return 0;
    return WpaCallHasUnknownUnaliasedSideEffect(t) == 0;
}
