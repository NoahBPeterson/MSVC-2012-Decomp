// Emits a COFF WVM offset fixup for a symbol.
struct tagSYMBOL {
    char pad_00[0x34];
    unsigned char cls;     // 0x34
};

struct Tls850 {
    char pad_00[0x398];
    unsigned char flags;   // 0x398
};

extern __declspec(thread) Tls850 *tls_850;

void __fastcall coff_fixup(unsigned long off, tagSYMBOL *sym, unsigned short type);

// @ 0x100c4ad0 open 57% frame: whole body; original drops unused param under LTCG, uses branchless neg/sbb for type (1 or 13), and reserves a push ecx slot
void __fastcall coff_fixWvmoffset(unsigned long off, tagSYMBOL *sym, tagSYMBOL *sym2, tagSYMBOL *sym3, int flag)
{
    unsigned short type = 1;
    (void)off;
    (void)sym2;
    (void)flag;
    if (!sym3 && sym->cls == 4 && (tls_850->flags & 1))
        type = 13;
    coff_fixup(0, sym, type);
}
