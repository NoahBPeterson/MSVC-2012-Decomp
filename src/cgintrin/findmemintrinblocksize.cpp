// Computes the block size in bytes for a memory intrinsic tuple.
class Tuple {
public:
    char pad_00[0x0c];
    unsigned char kind;    // 0x0c
    char pad_0d[0x1b];
    __int64 imm;           // 0x28
    char pad_30[0x10];
    unsigned short elem;   // 0x40
};

// @ 0x101537b0 open 65% layout: whole body; original duplicates the kind==7 check across both op<=0x97 branches and keeps ebx/edi saves
unsigned __int64 __fastcall CgiFindMemIntrinBlockSizeInBytes(unsigned short op, Tuple *t, Tuple **const args)
{
    Tuple *count = args[2];
    if (count->kind != 7)
        return 0;
    if (op <= 0x97)
        return (unsigned __int64)(count->imm * (__int64)(short)t->elem);
    return (unsigned __int64)count->imm;
}
