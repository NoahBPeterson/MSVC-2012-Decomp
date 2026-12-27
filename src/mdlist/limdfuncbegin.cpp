// Starts a function in the listing: its segment, local variables, symbol and decorated name.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; Tuple *indirectLeaf; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *FindNext(Tuple *, unsigned char);
};
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagSYMBOL;
extern const char szNewline[];
int __cdecl LiPrint(const char *, ...);
void LiSetColumn(int);
int LiNextComment(int);
void LiPrintFeSym(tagSYMBOL *);
tagSYMBOL *LiPrintSegDef(tagSYMBOL *, int);
int LiUndnameComment(tagSYMBOL *, int);
void MdPrintLocal(tagSYM *);
void MdPrintLocals();
struct tagSYMLINK { char field_0[9]; unsigned char bits0_4 : 5; unsigned char isMemory : 1; unsigned char bit6_7 : 2; };
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[3];
    tagSYMLINK *owner;
    char field_10[0x54];
};
struct SymChunk { SymChunk *next; tagSYM *end; int field_8; tagSYM syms[1]; };
struct SymTable { char field_0[0x10]; SymChunk *chunks; };
struct tagBLOCK { char field_0[0x1c]; Tuple *first; };
struct BlockList { tagBLOCK *head; };
struct tagFUNC { tagSYMBOL *sym; int field_4; BlockList *blocks; };
struct TLSBLOCK {
    char field_0[0x989c];
    tagSYMBOL *segment;
    int column;
    char field_98a4[0x11534 - 0x98a4];
    SymTable *symtab;
    char field_11538[0x123f0 - 0x11538];
    int field_123f0;
};
extern __declspec(thread) TLSBLOCK tls_0;
// @ 0x102516b0 forced conv ?LiPrintSegDef@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1
void LiMdFuncBegin(tagFUNC *func)
{
    tagSYMBOL *sym = func->sym;
    tls_0.segment = LiPrintSegDef(sym->segment, 0);
    for (Tuple *t = Tuple::FindNext(func->blocks->head->first, 0x17)->indirectLeaf; t; t = t->next)
        t->sym->owner->isMemory = t->kind != 1;
    tls_0.field_123f0 = 0;
    for (SymChunk *chunk = tls_0.symtab->chunks; chunk; chunk = chunk->next)
        for (tagSYM *s = chunk->syms; s < chunk->end; s++)
            if (s->kind != 0x10)
                MdPrintLocal(s);
    MdPrintLocals();
    LiPrintFeSym(sym);
    LiSetColumn(8);
    tls_0.column += LiPrint("PROC");
    int column = *(char *)sym->field_4 == '?' ? LiUndnameComment(sym, 1) : 1;
    if (sym->flags & 0x20) {
        LiNextComment(column);
        tls_0.column += LiPrint("COMDAT");
    }
    tls_0.column = 0;
    LiPrint(szNewline);
}
