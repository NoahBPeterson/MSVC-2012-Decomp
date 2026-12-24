// build: /GS /O2 ltcg
// EncProcessSymbols (encode.obj): marks every symbol that a function's code refers to as one that the object file needs.
#include <string.h>
#include <intrin.h>

class Tuple;
struct tagSYMBOL;
struct tagSYMTAB;
enum tagMEMPOOL { POOL_0 };
enum PutSymFlags { PUTSYM_0 };
class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

struct tagMOD {
    char pad_0[0x394];
    unsigned flags_394;                 // 0x1000: labels are written to the object file
};

#pragma pack(push, 1)

struct tagSYMBOL {
    char pad_0[4];
    char *name;                         // 0x04
    tagMOD *module;                     // 0x08
    char pad_c[0x14];
    unsigned flags_20;                  // 0x20
    char pad_24[0x10];
    unsigned char storage;              // 0x34: 1 data, 4 a function
    signed char kind;                   // 0x35
    unsigned char flags_36;             // 0x36: 1 was seen here, 0x20 was emitted
    union {
        Tuple *label;                   // 0x37
        struct {
            char pad_37[4];
            unsigned flags_3b;          // 0x3b
        };
        struct {
            char pad_37b[6];
            unsigned short flags_3d;    // 0x3d
            unsigned char flags_3f;     // 0x3f
        };
        struct {
            char pad_37c[0x10];
            unsigned short flags_47;    // 0x47
        };
    };
    char pad_49[0xb];
    tagSYMBOL **alias;                  // 0x54
    char pad_58[4];
    union { unsigned flags_5c; unsigned long key; };   // 0x5c
};
#pragma pack(pop)

struct SymbolUse {
    char pad_0[4];
    tagSYMBOL *symbol;                  // 0x04
};

struct SymbolRef {
    char pad_0[0xc];
    SymbolUse *use;                     // 0x0c
};

struct ExceptRecord {
    char pad_0[8];
    tagSYMBOL *symbol;                  // 0x08
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                        // 0x04
    unsigned long opcode;               // 0x08
    unsigned char kind;                 // 0x0c
    char pad_d[0x13];
    unsigned short line;                // 0x20
    char pad_22[2];
    union { tagSYMBOL *symbol; SymbolRef *ref; };          // 0x24
    union { tagSYMBOL *target; tagSYMBOL **function; };    // 0x28
    union { tagSYMBOL *label; SymbolRef *base; };          // 0x2c
    Tuple *src;                         // 0x30
    Tuple *dst;                         // 0x34
    char pad_38[4];
    ExceptRecord *record;               // 0x3c

    static Tuple *MakeLabel(tagSYMBOL *symbol);
    static void Remove(Tuple *t, int keep);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *FindNextLabelOrInstr(Tuple *t);
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;                       // 0x1c
};

struct tagSYMLIST;

struct FunctionSymbols {
    char pad_0[4];
    tagSYMLIST *emitted;                // 0x04
};

struct tagFUNC {
    tagSYMBOL *symbol;                  // 0x00
    char pad_4[4];
    tagBLOCK **blocks;                  // 0x08
    char pad_c[0xc];
    tagSYMTAB *symbols;                 // 0x18
    char pad_1c[0xc];
    FunctionSymbols *lists;             // 0x28
    char pad_2c[0x1c];
    int line;                           // 0x48
};

// A symbol whose emission waits until the function is written.
struct DeferredSymbol {
    DeferredSymbol *next;
    tagSYMBOL *symbol;
};

struct ThreadState {
    char pad_0[0x850];
    tagMOD *module;                     // 0x850
    char pad_854[0xdbd8 - 0x854];
    DeferredSymbol *firstDeferred;      // 0xdbd8
    DeferredSymbol *lastDeferred;       // 0xdbdc
    char pad_dbe0[0xdcb0 - 0xdbe0];
    int line;                           // 0xdcb0
    char pad_dcb4[0xdcbc - 0xdcb4];
    unsigned long lineOffset;           // 0xdcbc
    char pad_dcc0[0x123f4 - 0xdcc0];
    int managedHandlers;                // 0x123f4
};
__declspec(thread) ThreadState tls_0;

class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
    static void AppendToModuleEmitList(tagSYMBOL *symbol, tagMOD *module);
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

char *getmem(unsigned pool, unsigned size);
int to_be_emitted(tagSYMBOL *symbol, int emitted);
void db_to_be_emitted(tagSYMLIST **list, tagSYMBOL *symbol);
void consider_initializer(tagSYMBOL *symbol, tagMOD *module);
void CgMarkInstantiateAndPropagate(tagSYMBOL *symbol, int all);
tagSYMBOL *symlook(unsigned long key, tagMOD *module);
unsigned long SSMarkWasUsed(tagSYMBOL *symbol);
unsigned long SSSetKey(tagSYMBOL *symbol, unsigned long key);
unsigned long newkey();
tagSYMBOL *newlabel();
tagSYMBOL *dupsym(tagSYMBOL *symbol, tagMEMPOOL pool);
tagSYMBOL *putsym(tagSYMTAB *table, tagSYMBOL *symbol, PutSymFlags flags);
int our_ltoa(long value, char *text, int size, int radix);

enum { OP_CALL = 0x74, OP_ADDRESS = 0x506, OP_LABEL = 0x59e, OP_LABEL_HERE = 0x59f };
enum { KIND_EXCEPT = 0xe, KIND_LABEL_PRAGMA = 0x16, KIND_FUNCTION_START = 0x17, KIND_LABEL = 0x1a };
enum { OPERAND_REG = 2, OPERAND_SYM = 3, OPERAND_ADDRESS = 4, OPERAND_MEMORY = 5, OPERAND_INDIRECT = 6 };
enum { STORAGE_DATA = 1, STORAGE_LABEL = 3, STORAGE_FUNCTION = 4 };
enum { SYMBOL_LABEL_2 = 2, SYMBOL_LABEL_5A = 0x5a };

// The assumptions keep a flag's value apart from the test of it.
static __forceinline int WasEmitted(tagSYMBOL *symbol)
{
    int bit = symbol->flags_36 >> 5 & 1;
    __assume(symbol != 0);
    return bit;
}
static __forceinline int HasBit(unsigned flags, int shift)
{
    int bit = flags >> shift & 1;
    __assume(shift >= 0);
    return bit;
}

// Here so that the compiler knows that it leaves ecx alone.
__declspec(noinline) unsigned long SSMarkWasUsed(tagSYMBOL *symbol)
{
    return !_interlockedbittestandset((long *)&symbol->flags_36, 0);
}

// HasBit without a variable of its own: a variable that no code is left of still takes part in the stack layout.
static __forceinline int BitOf(unsigned flags, int shift)
{
    flags = flags >> shift & 1;
    __assume(shift >= 0);
    return flags;
}

// A label that is defined twice gets a copy of its symbol under the name _NAME with a number after it.
static __forceinline tagSYMBOL *CopyLabelSymbol(tagFUNC *func, tagSYMBOL *symbol, int &copies)
{
    char text[100];
    tagSYMBOL *copy = dupsym(symbol, POOL_0);
    copies++;
    copy->label = 0;
    text[0] = '_';
    int size = strlen(symbol->name);
    size += our_ltoa(copies, text + 1, 99, 10) + 2;
    copy->name = getmem(0, size);
    strcpy_s(copy->name, size, symbol->name);
    strcat_s(copy->name, size, text);
    SSSetKey(copy, newkey());
    putsym(func->symbols, copy, PUTSYM_0);
    return copy;
}

// volatile: it is read for the test and once more for the link.
static __forceinline DeferredSymbol *LastDeferred()
{
    return *(DeferredSymbol *volatile *)&tls_0.lastDeferred;
}

static __forceinline void DeferSymbol(tagSYMBOL *symbol)
{
    DeferredSymbol *entry = (DeferredSymbol *)getmem(0, sizeof(DeferredSymbol));
    entry->symbol = symbol;
    entry->next = 0;
    if (LastDeferred())
        LastDeferred()->next = entry;
    tls_0.lastDeferred = entry;
    if (!tls_0.firstDeferred)
        tls_0.firstDeferred = entry;
}

// What the first reference to a symbol in this module does.
static __forceinline void NoteFirstUse(tagSYMBOL *symbol, int emitted)
{
    if (symbol->storage == STORAGE_DATA && symbol->flags_20 & 0x480)
        consider_initializer(symbol, symbol->module);
    if (Ltcg.value == 0 && symbol->storage == STORAGE_FUNCTION && HasBit(symbol->flags_3d, 0)) {
        tagSYMBOL *real = symlook(symbol->key, symbol->module);
        SSMarkWasUsed(real);
        if (HasBit(real->flags_3b, 15))
            CgMarkInstantiateAndPropagate(real, 0);
    }
    int storage = symbol->storage;
    if (storage == STORAGE_DATA) {
        int scope = symbol->flags_3f >> 1 & 7;
        if (scope == 3 || scope == storage)
            return;
    }
    storage = symbol->storage;          // read again: what the test above says about it is not used below
    if (storage == 7 || storage == 11 || storage == 8)
        return;
    if (!SymbolEmission::DeferSymbolEmission.value)
        SymbolEmission::AppendToModuleEmitList(symbol, symbol->module);
    else if (!emitted)
        DeferSymbol(symbol);
}

static __forceinline void MarkFunction(tagSYMBOL *symbol)
{
    unsigned flags = symbol->flags_3b;
    if (BitOf(flags, 10))
        return;
    if (HasBit(flags, 15)) {
        if (!(symbol->flags_5c & 0x20))
            CgMarkInstantiateAndPropagate(symbol, 0);
    } else if (symbol->alias && !HasBit(flags, 17)) {
        tagSYMBOL *actual = *symbol->alias;
        if (actual && HasBit(actual->flags_3b, 15) && !(actual->flags_5c & 0x10000) && !HasBit(actual->flags_3b, 17)
            && !(actual->flags_5c & 0x20) && !(actual->flags_5c & 0x1000000))
            CgMarkInstantiateAndPropagate(actual, 0);
    }
}

// The assumption keeps the store of the 0.
static __forceinline tagSYMBOL *BaseSymbol(Tuple *leaf)
{
    tagSYMBOL *symbol = 0;
    SymbolRef *base = leaf->base;
    if (base)
        symbol = base->use->symbol;
    __assume(leaf != 0);
    return symbol;
}

// Notes a label for the debug information if it needs that; whether it is to be written at all.
static __forceinline int NoteLabel(tagFUNC *func, tagSYMBOL *label)
{
    int kind = label->kind;
    if (kind < 3 || kind >= SYMBOL_LABEL_5A) {
        switch (kind) {
        case 0:
            return 1;
        case SYMBOL_LABEL_2:
        case SYMBOL_LABEL_5A:
            db_to_be_emitted(&func->lists->emitted, label);
            return 1;
        }
    }
    if (!HasBit(label->flags_47, 0))
        return 0;
    db_to_be_emitted(&func->lists->emitted, label);
    return 1;
}

// @ 0x1011ccc0 forced 0,1,2,3,4,5,30,33,34,35,89,90,91,36,37,88,38,39,40,46,47,48,49,50,73,74,75,76,77,87,6,12,13,17,18,27,28,41,42,43,44,45,51,52,54,55,60,61,62,63,64,65,66,68,69,70,71,72,29,78,79,80,56,57,58,59,19,20,24,25,26,53,31,32,67,14,15,16/7,8,9,10,11,21,22,23,81,82,83,84,85,86; frame align on; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?our_ltoa@@YIHJPADHH@Z dead=3 align; reg t edi; reg leaf esi; reg used ecx; reg pass ebx; reg func$GSCopy edx; reg storage edx; reg entry edx; reg noted esi; reg line ecx; reg scope eax; prio pass first; prio leaf first; prio t first; reg base eax; reg ref eax; reg actual#1 edx; reg actual#2 ecx; reg real ecx; prio entry first; recalcload actual off; order 40 3 < 2; order 45 6 < 7; reg t964 eax; reg t997 eax; reg t998 eax; reg t1004 ecx; prio t1004 first
void EncProcessSymbols(tagFUNC *func)
{
    tagSYMBOL *symbol = func->symbol;
    int copies = 0;
    for (Tuple *t = (*func->blocks)->first; t; t = t->next) {
        tls_0.lineOffset = t->line;
        unsigned short line = t->line;
        if (line)
            tls_0.line = line + func->line;
        switch (t->kind) {
        case KIND_LABEL_PRAGMA:
            if (t->opcode == OP_LABEL_HERE) {
                Tuple *label = Tuple::FindNextLabelOrInstr(t);
                if (!label || label->kind != KIND_LABEL) {
                    label = Tuple::MakeLabel(newlabel());
                    Tuple::InsertAfter(t, label);
                }
                if (symbol->module->flags_394 & 0x1000)
                    to_be_emitted(label->label, WasEmitted(label->label));
                break;
            }
            if (t->opcode != OP_LABEL)
                break;
            {
                tagSYMBOL *target = t->target;
                Tuple *label;
                if (target->label)
                    label = Tuple::MakeLabel(CopyLabelSymbol(func, target, copies));
                else
                    label = Tuple::MakeLabel(target);
                Tuple::InsertAfter(t, label);
                Tuple::Remove(t, 0);
                t = label;
            }
            // fall through
        case KIND_LABEL:
            if (tls_0.module->flags_394 & 0x1000) {
                tagSYMBOL *noted = t->label;
                if (NoteLabel(func, noted))
                    to_be_emitted(t->label, WasEmitted(t->label));
            } else if (HasBit(t->label->flags_47, 0))
                to_be_emitted(t->label, WasEmitted(t->label));
            break;
        case KIND_FUNCTION_START:
            to_be_emitted(*t->function, WasEmitted(*t->function));
            break;
        case 0xc: case 0xd: case 0xe: case 0xf: case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15:
        case 0x1f: {
            if (tls_0.managedHandlers && t->kind == KIND_EXCEPT)
                to_be_emitted(t->record->symbol, WasEmitted(t->record->symbol));
            int pass = 0;
            for (Tuple *leaf = t->dst; leaf || (!pass++ && (leaf = t->src) != 0); leaf = leaf->next) {
                tagSYMBOL *used;
                SymbolRef *base, *ref;
                int kind = leaf->kind;
                if (kind < OPERAND_REG)     // the profile says that these are the most frequent
                    continue;
                kind -= OPERAND_REG;
                __assume(leaf != 0);        // keeps the subtraction apart from the switch
                switch (kind) {
                case OPERAND_REG - OPERAND_REG:
                case OPERAND_SYM - OPERAND_REG:
                    ref = leaf->ref;
                    used = ref->use->symbol;
                    break;
                case OPERAND_MEMORY - OPERAND_REG:
                case OPERAND_INDIRECT - OPERAND_REG:
                    used = BaseSymbol(leaf);
                    break;
                case OPERAND_ADDRESS - OPERAND_REG:
                    used = leaf->symbol;
                    if (t->opcode != OP_CALL && used->storage == STORAGE_LABEL && leaf->opcode == OP_ADDRESS)
                        continue;
                    break;
                default:
                    continue;
                }
                if (!used)
                    continue;
                int emitted = WasEmitted(used);
                if (!NoCodeGenPass.value && !(used->storage == STORAGE_DATA && used->flags_20 & 0x4000)
                    && !_interlockedbittestandset((long *)&used->flags_36, 0))
                    NoteFirstUse(used, emitted);
                if (used->storage == STORAGE_FUNCTION)
                    MarkFunction(used);
            }
            break;
        }
        }
    }
}
