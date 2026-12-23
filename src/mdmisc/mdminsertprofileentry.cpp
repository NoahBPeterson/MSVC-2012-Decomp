// Inserts the profiling entry probe list after the function's entry tuple and gives it the entry's line.
struct tagSYM;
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
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static void InsertListAfter(Tuple *, Tuple *, Tuple *);
};
struct EntryBlock {
    char field_0[0x1c];
    Tuple *first;
};
struct BlockList {
    EntryBlock *first;
};
struct tagFUNC {
    char field_0[8];
    BlockList *blocks;
    char field_c[0x48 - 0xc];
    int lineBase;
};
struct TLSSTATE {
    char field_0[0xdcb0];
    int profileLine;
    char field_dcb4[0xdcbc - 0xdcb4];
    int entryLine;
};
extern __declspec(thread) TLSSTATE tls_0;
static __forceinline unsigned short &Line(Tuple *t)
{
    return *(unsigned short *)&t->line;
}
// @ 0x10253420 exact
void MdmInsertProfileEntry(tagFUNC *func, Tuple *list)
{
    Tuple *entry;
    for (entry = func->blocks->first->first; entry; entry = entry->next)
        if (entry->opcode == 0x595)
            break;
    tls_0.entryLine = Line(entry);
    if (Line(entry))
        tls_0.profileLine = Line(entry) + func->lineBase;
    for (Tuple *t = list; t; t = t->next)
        Line(t) = (unsigned short)tls_0.entryLine;
    Tuple::InsertListAfter(entry, list, 0);
}
