// Bottom-up: a function whose every pointer return is restrict is itself marked restrict.
// build: ltcg

struct tagCALLGRAPHNODE;
struct Tuple;

class BottomUpInformation {
public:
    bool get_ipIsRestrict();
    void set_ipIsRestrict(bool value);
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                                 // 0x20
    char field_24[0x10];
    unsigned char kind;                             // 0x34
    char field_35[6];
    unsigned storage : 5;                           // 0x3b
    unsigned : 10;
    unsigned inWpaScope : 1;                        // bit 15
    char field_3f[0x19];
    struct tagCALLGRAPHNODE *entry;                 // 0x58
};
#pragma pack(pop)

struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation summary;                    // 0x50
};

#pragma pack(push, 1)
struct Tuple {
    char field_0[4];
    Tuple *next;                                    // 0x04
    char field_8[4];
    unsigned char op;                               // 0x0c
    unsigned char flags;                            // 0x0d
    char field_e[0x22];
    int field_30;                                   // 0x30
};
#pragma pack(pop)

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                   // 0x1c
};
struct tagBLOCKLIST {
    tagBLOCK *block;                                // 0x00
};
struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    char field_4[4];
    tagBLOCKLIST *blocks;                           // 0x08
};

bool __fastcall WpaReturnIsRestrict(Tuple *t);

// @ 0x101035a0 open 90% frame: original has ebp frame with unused slot, esi=func edi=sym, lea for summary and and-eax-1 bit test (bool cast gives shr+test al,1)
void __fastcall WpaBUTryMakeFuncRestrict(tagFUNC *func)
{
    tagSYMBOL *sym = func->symbol;
    if (sym->flags & 0x4000000)
        return;
    if (sym->kind == 4 && bool(sym->inWpaScope)) {
        if (sym->entry->summary.get_ipIsRestrict())
            return;
    }
    unsigned storage = sym->storage;
    if (storage != 3 && storage != 4 && storage != 0xc)
        return;
    bool sawReturn = false;
    for (Tuple *t = func->blocks->block->first; t; t = t->next) {
        if ((t->flags & 1) && t->op == 0xf && t->field_30) {
            sawReturn = true;
            if (!WpaReturnIsRestrict(t))
                return;
        }
    }
    if (!sawReturn)
        return;
    sym->entry->summary.set_ipIsRestrict(true);
}
