// Recomputes alignment exponents for a symbol and its siblings relative to their parent.
struct tagSYM {
    char pad_00[0x0c];
    tagSYM *parent;       // 0x0c
    tagSYM *next;         // 0x10
    char pad_14[0x14];
    unsigned long offset; // 0x28
    int pad_2c;
    unsigned char align;  // 0x30
};

// @ 0x10117090 open 94% regalloc: whole body; forcing reg:_exp$1=ebx matches every instruction except push 0/pop ebx vs xor ebx, ebx
void __fastcall SymChangeAlignment(tagSYM *sym, unsigned char alignLog2)
{
    alignLog2--;
    unsigned long mask = (unsigned long)(1ULL << alignLog2);
    tagSYM *s = sym;
    do {
        unsigned long bits = (s->offset - s->parent->offset) | mask;
        unsigned long low = (~(bits - 1) >> 1) & (bits >> 1);
        unsigned int exp = 0;
        while (low) {
            exp++;
            low >>= 1;
        }
        s->align = (unsigned char)(exp + 1);
        s = s->next;
    } while (s);
}
