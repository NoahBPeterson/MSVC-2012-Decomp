// Collecting the back-end symbols a function no longer uses.

struct tagSYMBOL;
struct tagBV;
struct tagSYMWALKDATA;

// A back-end symbol, 0x64 bytes (the fields the collector reads).
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;           // 0x04
    unsigned char kind;          // 0x08
    unsigned char field_9;
    unsigned char flags;         // 0x0a: 2 = visited by the walk
    unsigned char field_b;
    tagSYM *base;                // 0x0c
    tagSYM *overlaps;            // 0x10
    char field_14[0xc];
    unsigned long key;           // 0x20
    char field_24[8];
    tagSYM *nextFree;            // 0x2c
    char field_30[0x34];
};

// A run of symbols in one allocation.
struct tagSYMCHUNK {
    tagSYMCHUNK *next;           // 0x00
    tagSYM *end;                 // 0x04
    int field_8;
    tagSYM first[1];             // 0x0c
};

// The function's symbol table: its chunks and the free lists.
struct tagBESYMTAB {
    char field_0[0x10];
    tagSYMCHUNK *chunks;         // 0x10
    char field_14[0x18];
    tagSYM *freeTemps;           // 0x2c
    tagSYM *freeFrame;           // 0x30
    tagSYM *freeGlobals;         // 0x34
    tagSYM *freeOther;           // 0x38
    int field_3c;
    tagBV *frameKeys;            // 0x40
    tagBV *globalKeys;           // 0x44
    tagBV *field_48;             // 0x48
};

struct tagFUNC {
    char field_0[0xe4];
    unsigned long flags;         // 0xe4
};

struct ThreadState {
    char field_0[0x123ec];
    int field_123ec;             // 0x123f4 of the thread's block
};
extern __declspec(thread) ThreadState tls_8;
struct ThreadBlock {
    char field_0[0x11534];
    tagBESYMTAB *symtab;         // 0x11534
};
extern __declspec(thread) ThreadBlock tls_0;

void SymWalkFunction(tagFUNC *, void (__fastcall *)(tagSYMWALKDATA *), int);
void SymMarkVisited(tagSYMWALKDATA *);
void SSSetBESym(tagSYMBOL *, tagSYM *);
void SbvClrBit(tagBV *, unsigned long);

static __forceinline int ManagedMode()
{
    ThreadState *state = &tls_8;
    __assume(state != 0);
    return state->field_123ec;
}

// Marks the symbols the function reaches, then puts the variables that were not reached on the free lists.
// @ 0x10090610 open 86% regalloc: with `tls_11534` named directly (no pointer to the block), the class-3 test written out before the switch, counts (entry=100000 fill, L3 1/0, L22 1/0, L30 0/1, the switch's cases 0) and eight reg lines everything matches but the switch: the original has `sub ecx, 3` and reloads the class at the loop's end, ours `lea eax, [ecx - 3]`, or `add ecx, -3` with that value forced to ecx. The profile pulled case 3 out of the switch (value probe v@1), which c2force cannot replay: c2 drops the profile
int SymGarbageCollection(tagFUNC *func)
{
    int freed = 0;
    if ((func->flags & 0x80000) && !ManagedMode())
        return 0;
    SymWalkFunction(func, SymMarkVisited, 0);
    ThreadBlock *block = &tls_0;
    __assume(block != 0);
    for (tagSYMCHUNK *chunk = block->symtab->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *sym = chunk->first; sym < chunk->end; ++sym) {
            if (sym->kind == 0x10 || sym->kind != 3 || sym->base != sym)
                continue;
            int visited = 0;
            for (tagSYM *s = sym; s; s = s->overlaps) {
                if (s->flags & 2) {
                    s->flags &= ~2;
                    visited = 1;
                }
            }
            if (visited)
                continue;
            ++freed;
            tagSYM *dead = sym;
            unsigned char kind = sym->kind;
            if (sym->symbol)
                SSSetBESym(sym->symbol, 0);
            int cls = kind;
            tagSYM *next;
            for (; dead; dead = next) {
                next = dead->overlaps;
                unsigned long key = dead->key;
                dead->kind = 0x10;
                switch (cls) {
                case 3:
                    dead->nextFree = block->symtab->freeTemps;
                    block->symtab->freeTemps = dead;
                    break;
                case 4:
                case 5:
                    SbvClrBit(block->symtab->frameKeys, key);
                    dead->nextFree = block->symtab->freeFrame;
                    block->symtab->freeFrame = dead;
                    break;
                case 7:
                case 8:
                    SbvClrBit(block->symtab->globalKeys, key);
                    SbvClrBit(block->symtab->field_48, key);
                    dead->nextFree = block->symtab->freeGlobals;
                    block->symtab->freeGlobals = dead;
                    break;
                case 9:
                case 10:
                case 11:
                    dead->nextFree = block->symtab->freeOther;
                    block->symtab->freeOther = dead;
                    break;
                default:
                    __assume(0);
                }
            }
        }
    }
    return freed;
}
