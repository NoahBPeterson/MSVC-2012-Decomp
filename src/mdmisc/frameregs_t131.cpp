// The register slots and used bit are the same as in MdmRegArgInfoSave.
struct RegTableEntry {
    unsigned char field_0[9];
    unsigned char used;
    unsigned char field_a[90];
};
struct MdmTlsState {
    char field_0[0x113f4];
    RegTableEntry *table;
};
extern __declspec(thread) MdmTlsState tls_0;

void __fastcall MdmRegArgInfoClear();

// @ 0x101aa4d0 open 72% other: the build advances regs by four bytes. The original increments ecx and reloads regs[ecx]. A profile moves the loop behind the return but still advances the pointer.
void __fastcall MdmRegArgInfoRestore(unsigned long *regs)
{
    MdmRegArgInfoClear();
    unsigned i = 0;
    unsigned long reg;
    while ((reg = regs[i]) != 0) {
        tls_0.table[reg].used |= 0x10;
        ++i;
    }
}
