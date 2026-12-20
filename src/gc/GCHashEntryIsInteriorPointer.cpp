// Scalar-replacement hash entry test: does a chain of entries reach a tuple whose symbol has flag 0x40.

struct tagSYM;
struct tagHASHENTRY;

// The symbol: only the flag byte at 0xa and the hash entry at 0x1c are read here.
struct tagSYM {
    char pad_0[0xa];
    unsigned char flags_a;
    char pad_b[0x11];
    // volatile only to make the build load the field twice (test, then call argument) as the original does;
    // the original member is not volatile, so the source differs from the original here
    union { int field_1c; tagHASHENTRY *volatile entry_1c; };
};

// The tuple the entry points at; field_4 is the neighbouring tuple.
struct HashTuple {
    void *vtable;
    HashTuple *field_4;
    int opcode;
    unsigned char kind;
    char pad_d[0x17];
    tagSYM *sym;
};

struct tagHASHENTRY {
    int field_0;
    unsigned field_4;
    int field_8;
    HashTuple *field_c;
};

// @ 0x10111620 layout
unsigned char __fastcall GCHashEntryIsInteriorPointer(tagHASHENTRY *e)
{
    if (e->field_4 != 0x52c)
        return 0;
    HashTuple *a = e->field_c;
    HashTuple *b = a->field_4;
    unsigned ra = (1 << a->kind) & 6;
    if (ra && (a->sym->flags_a & 0x40))
        return 1;
    if (((1 << b->kind) & 6) && (b->sym->flags_a & 0x40))
        return 1;
    if (ra && a->sym->field_1c && GCHashEntryIsInteriorPointer(a->sym->entry_1c))
        return 1;
    if (((1 << b->kind) & 6) && b->sym->field_1c && GCHashEntryIsInteriorPointer(b->sym->entry_1c))
        return 1;
    return 0;
}
