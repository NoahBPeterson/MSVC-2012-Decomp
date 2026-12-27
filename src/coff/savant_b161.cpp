// Functions of batch 161: coff_sectid (coff.obj) and SehGetScopeGotoLabel (except.obj).

#include "accessors.h"

CHECKED_READ(field_62)
CHECKED_READ(field_362)
CHECKED_READ(storageClass)

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

// The COFF symbol the section functions read. Many of its fields are not
// naturally aligned, so the record is packed as a whole.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];              // 0x00
    const char *name;            // 0x04
    char field_8[0x1c];          // 0x08
    unsigned long field_24;     // 0x24
    unsigned long key;          // 0x28
    char field_2c[0x17];        // 0x2c
    unsigned long alignment;    // 0x43
    char field_47[4];           // 0x47
    unsigned char storageClass; // 0x4b
    unsigned char sectionType;  // 0x4c
    unsigned char field_4d;     // 0x4d
    long section;               // 0x4e
    char field_52[0xc];         // 0x52
    tagSYMBOL *field_5e;        // 0x5e
    unsigned char field_62;     // 0x62
};
#pragma pack(pop)

struct tagMOD {
    char field_0[0x362];        // 0x000
    unsigned char field_362;    // 0x362
    char field_363[0x394 - 0x363]; // 0x363
    unsigned flags;             // 0x394
};

extern __declspec(thread) tagMOD *tls_850;

extern AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Drectve;

struct section_s {
    section_s *next;
    tagSYMBOL *symbol;
};
extern section_s *g_103e5f60[16];

// A virtual section of the COFF writer.
struct tagCOFF_VIRTSECT {
    void *physical;             // 0x00
    char *name;                 // 0x04
    unsigned long flags;        // 0x08
    char pad_c[4];              // 0x0c
    unsigned index;             // 0x10
    unsigned short flags_14;    // 0x14
    unsigned char byte_16;      // 0x16
    char pad_17;                // 0x17
    long field_18;              // 0x18
    unsigned field_1c;          // 0x1c
};

template<int Pool, class T> class BTree {
    void *root;                 // 0x00
    unsigned count;             // 0x04
    void Add(unsigned index, T *item);
public:
    __forceinline unsigned Append(T *item)
    {
        unsigned index = count++;
        Add(index, item);
        return index;
    }
};
extern AccessControlled<BTree<10, tagCOFF_VIRTSECT> *, ValidateNoWorkerWrite> g_103e6fdc;
extern AccessControlled<void *(__fastcall *)(unsigned), ValidateNoWorkerWrite> g_103e6fb4;

int __fastcall GetSegmentType(tagSYMBOL *);
int __fastcall SsrMapSectionAttributes(tagSYMBOL *, char **, unsigned long *);
long __fastcall CoffCreateSection(char *, unsigned long, int);
int __fastcall CoffOpenSection(long, unsigned long, tagSYMBOL *);
char *__fastcall getmem(unsigned, unsigned);

static __forceinline tagMOD *Module()
{
    tagMOD **module = &tls_850;
    __assume(module != 0);
    return *module;
}

// The section id of a symbol: the one it already has, else one made for its
// segment type, cached on the symbol.
// @ 0x10122350 forced 0,36,1,2,3,4,5,6,7,17,18,19,20,23,25,29,33,35,21,24,34,26,30,11,12,15,16,8,9,10,22,27,28,31,32/13,14; copyprop L53#2 off; copyprop L66#1 off
long coff_sectid(tagSYMBOL *sym)
{
    long sectid = sym->section;
    if (sectid == 0) {
        int type = GetSegmentType(sym);
        unsigned char kind = 2;
        if (!(sym->field_4d & 4)) {
            unsigned long alignment;
            switch (type) {
            case 0:
                if ((Module()->flags & 0x400000) && Read_field_362(Module()))
                    alignment = Seg_align.value;
                else
                    alignment = 4;
                break;
            case 0xa:
                alignment = Drectve.value->alignment;
                break;
            case 0x12:
                alignment = 1;
                break;
            case 0x1b:
                alignment = 0x10;
                break;
            case 0x20:
                alignment = 2;
                break;
            default:
                alignment = sym->alignment;
                break;
            }
            sym->alignment = alignment;
        }
        char *name;
        unsigned long attributes;
        SsrMapSectionAttributes(sym, &name, &attributes);
        int eight = 8;                               // one register for both uses, as in the original
        if (Read_storageClass(sym) == 7) {
            long field_18;
            if (Read_field_62(sym) == 5)
                field_18 = coff_sectid(sym->field_5e);
            else if (Read_field_62(sym) == 8)
                field_18 = sym->field_5e->field_24;
            else
                field_18 = 0;
            switch (sym->field_62) {
            case 1: kind = 1; break;
            case 2: break;
            case 3: kind = 3; break;
            case 4: kind = 4; break;
            case 5: kind = 5; break;
            case 6: kind = 6; break;
            case 7: kind = 7; break;
            case 8: kind = (unsigned char)eight; break;
            default: __assume(0);
            }
            tagCOFF_VIRTSECT *section = (tagCOFF_VIRTSECT *)g_103e6fb4.value(sizeof(tagCOFF_VIRTSECT));
            section->field_1c = 0;
            section->flags_14 |= 8;
            section->flags = attributes | 0x1000;
            section->field_18 = field_18;
            section->name = name;
            section->byte_16 = kind;
            sectid = g_103e6fdc.value->Append(section);
            section->index = sectid;
        } else {
            sectid = CoffCreateSection(name, attributes, eight);
        }
        sym->section = sectid;
        CoffOpenSection(sectid, attributes, sym);
        section_s *item = (section_s *)getmem(10, sizeof(section_s));
        item->symbol = sym;
        unsigned bucket = sym->key & 15;
        item->next = g_103e5f60[bucket];
        g_103e5f60[bucket] = item;
    }
    return sectid;
}

// ---- except.obj ----

enum tagMEMPOOL { MEMPOOL_0 = 0 };
struct ScopeExit;
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;              // 0x04
    int opcode;               // 0x08
    unsigned char kind;       // 0x0c
    char field_d[0x17];
    tagSYM *sym;              // 0x24
    char field_28[8];
    Tuple *src;               // 0x30
    char field_34[0xc];
    ScopeExit *exits;         // 0x40: of a scope-exit switch
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static void InsertBefore(Tuple *where, Tuple *t);
};
#pragma pack(push, 1)
struct tagSYM {
    char field_0[0x37];
    Tuple *target;            // 0x37: of a label
};
#pragma pack(pop)

// One scope exit of a scope-exit switch (opcode 0x551): the level it belongs
// to, the level enclosing it, and the label the walk goes on from.
struct ScopeExit {
    int field_0;              // 0x00
    ScopeExit *next;          // 0x04
    char field_8[8];          // 0x08
    int level;                // 0x10
    int enclosingLevel;       // 0x14
    Tuple *label;             // 0x18
};

extern __declspec(thread) int tls_dd48;             // the current scope level

// Whether a tuple is a branch. The mask goes through a local, which keeps the original's `and`.
static __forceinline int BranchKindMask(Tuple *t)
{
    int mask = (1 << t->kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

// The label a scope exit goes to, for a goto branch at a given scope level: walks the instructions after the branch's
// label to the scope-exit switch, copies those it passes before the branch, and follows the switch's exits while they
// enclose the current level.
// @ 0x10183390 forced 0,1,2,6,7,3,8,10,11,12,13,14,15,16,17,20,21,22,23,24,25,26,27,28,29,30,31,33,34,36,32,35,4,18,19,9/5; frame align on; reg _label$2 edi
Tuple *SehGetScopeGotoLabel(Tuple *branch, Tuple *label, int level, void (__fastcall *visit)(Tuple *))
{
    for (;;) {
        Tuple *t;
        for (t = label->next; t; t = t->next) {
            if (BranchKindMask(t)) {
                if (t->opcode == 0x551)
                    break;
                if (t->opcode != 0x54d)
                    t = t->src->sym->target;
            }
        }
        if (visit)
            visit(t);
        for (label = label->next; label != t; label = label->next) {
            if (label->kind == 0x19 || label->kind == 0x1a)
                continue;
            if (label->kind == 0x16 && (label->opcode == 0x599 || label->opcode == 0x598))
                continue;
            if (BranchKindMask(label)) {
                if (label->opcode != 0x54d)
                    label = label->src->sym->target;
                continue;
            }
            unsigned opcode = label->opcode;            // tested in the original's order
            if (opcode >= 0x56e &&
                (opcode == 0x57f || opcode <= 0x570 || opcode == 0x572 ||
                 (opcode > 0x585 && (opcode == 0x589 || opcode <= 0x587))))
                continue;
            if (branch)
                Tuple::InsertBefore(branch, Tuple::Copy(label, MEMPOOL_0));
        }
        ScopeExit *exit = t->exits;
        while (exit->level != level)
            exit = exit->next;
        level = exit->enclosingLevel;
        if (level == tls_dd48)
            return exit->label;
        label = exit->label;
    }
}
