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

static __forceinline void MarkUsed(unsigned long reg)
{
    __assume(reg != 0);
    tls_0.table[reg].used |= 0x10;
}

// The register is passed by value: a local of the loop turns the index into a pointer that steps through the array.
// @ 0x101aa4d0 forced 0,3,1,2
void __fastcall MdmRegArgInfoRestore(unsigned long *regs)
{
    MdmRegArgInfoClear();
    for (unsigned i = 0; regs[i]; ++i)
        MarkUsed(regs[i]);
}
