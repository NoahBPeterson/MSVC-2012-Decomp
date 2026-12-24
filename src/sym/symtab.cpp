// Symbol tables: the one installed for the current thread.
#include <cstring>

struct tagSYM;
struct tagSYMBOL;
struct tagSYMTAB;

// A symbol, 0x64 bytes.
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                                  // +4
    unsigned char kind;                                 // +8
    unsigned char field_9[3];
    tagSYM *be_sym;                                     // +0xc
    char rest[0x64 - 0x10];
};

// A run of symbols in one allocation.
struct SymChunk {
    SymChunk *next;                                     // +0
    tagSYM *end;                                        // +4
    int field_8;
    tagSYM first[1];                                    // +0xc
};

struct tagBESYMTAB {
    char field_0[0x10];
    SymChunk *chunks;                                   // +0x10
};

extern __declspec(thread) tagBESYMTAB *tls_11534;        // the current symbol table
void __fastcall SymInit();
void __fastcall SSSetBESym(tagSYMBOL *, tagSYM *);
tagBESYMTAB *__fastcall SymSwapSymtab(tagBESYMTAB *, tagBESYMTAB *);

// Install a new symbol table and return the old one. A null argument reinstalls the initial table.
// @ 0x101e6b80 exact
tagBESYMTAB *__fastcall sub_101e6b80(tagBESYMTAB *table, tagBESYMTAB *)
{
    tagBESYMTAB *old = tls_11534;
    if (!table)
        SymInit();
    else
        tls_11534 = table;
    return old;
}

// Reset the back-end symbol of every ordinary symbol in the current table.
// @ 0x101e6b30 exact
void __fastcall sub_101e6b30()
{
    tagBESYMTAB *tab = tls_11534;
    for (SymChunk *chunk = tab->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *s = chunk->first; s < chunk->end; ++s) {
            if (s->kind == 0x10)
                continue;
            if (s->symbol)
                SSSetBESym(s->symbol, s->be_sym);
        }
    }
}

struct TupleType { unsigned bits; };
unsigned __fastcall iltype(TupleType);
tagSYMBOL *__fastcall newnametab(tagSYMTAB *, unsigned, unsigned long, unsigned char, int, char, unsigned char, unsigned char);
void __fastcall SsrChangeAlignment(tagSYMBOL *, unsigned char);
void __fastcall SbvSetBit(void *, unsigned long);
const char *__fastcall namestring(tagSYMBOL *);

#define BE_FIELD(s, off, T) (*(T *)((char *)(s) + (off)))

// Turn a temporary variable's symbol into a full symbol in the given table.
// Return the printable name of a symbol, building compound names in a thread-local buffer.
// @ 0x101e6830 open other: the 620-byte name-formatting decision tree has not been reconstructed
const char *__fastcall sub_101e6830(tagSYM *sym)
{
    if (!sym->symbol)
        return "";
    return namestring(sym->symbol);
}
