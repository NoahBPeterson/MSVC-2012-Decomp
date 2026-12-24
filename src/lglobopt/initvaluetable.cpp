// build: /O2
// The value table of the late global optimizer: counts the uses of each value and notes the instruction that defines it.

struct tagSYMBOL {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    char field_0[8];
    unsigned char storage;                  // +8
    unsigned char flags_9;
    unsigned char flags_a;
    char field_b;
    tagSYMBOL *symbol;                      // +0xc
    char field_10[0x10];
    unsigned long number;                   // +0x20: of the register
    char field_24[0x20];
    unsigned char flags_44;                 // +0x44
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                            // +4
    unsigned long opcode;                   // +8
    unsigned char kind;                     // +0xc
    unsigned char flags;                    // +0xd
    unsigned char field_e, condition;
    unsigned type;                          // +0x10
    union {                                 // +0x14
        unsigned value;                     // the number of its value, times 4, and two flags
        unsigned char valueFlags;
    };
    Tuple *definition;                      // +0x18
    char field_1c[8];
    union {                                 // +0x24
        tagSYM *sym;
        struct { unsigned char visited, intrinsic; };
    };
    tagSYM *reg;                            // +0x28
    Tuple *labelDst;                        // +0x2c
    Tuple *src;                             // +0x30
    Tuple *dst;                             // +0x34
};

struct tagBODY { char field_0[0x1c]; Tuple *first; };
struct tagFUNC { char field_0[8]; tagBODY **body; };
struct tagVALTABLEENTRY {
    int field_0;
    int useCount;                           // +4
    Tuple *definition;                      // +8
};

void VtInit(tagVALTABLEENTRY **table);

class ValidateNoWorkerWrite;
template<class T, class Validator> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern const unsigned long RegAttrib[];
struct ThreadState {                                // the compiler's own data of a thread
    char field_0[0xed0c];
    tagVALTABLEENTRY *valueTable;                   // field_ed0c
    char field_ed10[0x114c8 - 0xed10];
    int field_114c8;
};
extern __declspec(thread) ThreadState tls_0;

static __forceinline ThreadState *State() { ThreadState *state = &tls_0; __assume(state != 0); return state; }
static __forceinline bool IsMarker(Tuple *t) { return t->kind == 0x15 && t->opcode == 0x555; }

// The instructions that compute something.
static __forceinline bool IsCandidate(Tuple *t)
{
    if (!(t->flags & 1))
        return false;
    if (IsMarker(t))
        return false;
    if (t->opcode != 0x577) {
        if (t->opcode == 0x54e || t->opcode == 0x54d || t->opcode == 0x54c || t->opcode == 0x547)
            return false;
        if (t->kind == 0x14 && !(t->opcode == 0x574 || t->opcode == 0x58f || t->opcode == 0x583
                || t->opcode == 0x571 || t->opcode == 0x56f || t->opcode == 0x573))
            return false;
    }
    if (State()->field_114c8 && t->intrinsic == 0x12)
        return false;
    return true;
}

// The three lists that are walked. The helpers have one copy for each, because each has its own profile.
enum List { LABELS, SOURCES, RESULTS };

// Whether a leaf stands for a value: the kinds 1 (a register), 2 (a symbol), 5 and 6 do, except for the registers that
// have bit 4 in RegAttrib.
template<List list> static __forceinline bool HasValue(Tuple *leaf)
{
    int kind = (1 << leaf->kind) & 6;
    if (!kind) {
        kind = (1 << leaf->kind) & 0x60;
        if (!kind)
            return false;
    }
    if (leaf->kind == 1 && leaf->reg && leaf->reg->storage == 1 && (RegAttrib[leaf->reg->number] & 4))
        return false;
    return true;
}

// Whether the table notes the instruction that sets this leaf: it does for a register, and for a symbol that is not
// tracked elsewhere.
template<List list> static __forceinline bool NotesDefinition(Tuple *leaf)
{
    if (NoCodeGenPass.value) {
        if (leaf->kind == 1)
            return true;
        if (leaf->kind == 2 && (leaf->sym->flags_44 & 4))
            return true;
        return false;
    }
    if (leaf->kind == 1)
        return true;
    if (leaf->kind == 2) {
        tagSYM *sym = leaf->sym;
        if (sym->symbol->field_10 == 0
                && (sym->storage == 3 || sym->storage == 4 || sym->storage == 5 || sym->storage == 6)
                && !((sym->flags_9 & 2) && (sym->flags_a & 0x80)))
            return true;
    }
    return false;
}

template<List list> static __forceinline void AddDefinitions(Tuple *leaf, Tuple *t)
{
    for (; leaf; leaf = leaf->next)
        if (HasValue<list>(leaf) && NotesDefinition<list>(leaf))
            State()->valueTable[leaf->value >> 2].definition = t;
}

// @ 0x1007c220 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,36,30,31,32,33,34,35~,37,38,52,53,65,66,67,58,59,60,61,62,63,64,39,40,41,42,43,44,45,46,47,49,50,51,48~,54,55,56,57/68,69,70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,87,88,89; lines docs/forced/1007c220.txt
void LgoInitValueTable(tagFUNC *func)
{
    VtInit(&State()->valueTable);
    for (Tuple *t = (*func->body)->first; t; t = t->next) {
        if (t->kind == 0x17) {
            AddDefinitions<LABELS>(t->labelDst, t);
            continue;
        }
        if (!IsCandidate(t))
            continue;
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next)
            if (HasValue<SOURCES>(leaf) && !(leaf->valueFlags & 3) && leaf->definition) {
                unsigned number = leaf->definition->value & ~3;
                leaf->value = (leaf->value & 3) | number;
                ++State()->valueTable[leaf->value >> 2].useCount;
            }
        AddDefinitions<RESULTS>(t->dst, t);
    }
}
