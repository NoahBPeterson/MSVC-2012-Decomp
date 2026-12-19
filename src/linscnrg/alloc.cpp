// Allocating a live interval for a symbol in the linear-scan allocator.
struct tagSYM;
struct tagLSRAINTERVAL {
    tagSYM *sym;            // 0x00
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    char pad_14[0x1c];      // to the 0x30 getmem size
};

char *getmem(unsigned int pool, unsigned int size);

// One interval, zeroed apart from the owning symbol.
// @ 0x1008fbc0 open 57% frame: the original keeps a frame with two 4-byte slots (push ecx) and stores the zero
// byte into one of them, reading it back as a dword into the fields; the build has no frame and keeps the zero in a register
tagLSRAINTERVAL *LsraAllocInterval(tagSYM *sym)
{
    unsigned char flag = 0;
    tagLSRAINTERVAL *iv = (tagLSRAINTERVAL *)getmem(8, sizeof(tagLSRAINTERVAL));
    iv->field_4 = flag;
    iv->field_c = flag;
    iv->field_10 = flag;
    iv->field_8 = flag;
    iv->sym = sym;
    return iv;
}
