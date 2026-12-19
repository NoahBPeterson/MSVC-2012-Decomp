// Returns the store cost estimate for a symbol in the machine-dependent colorer.
struct tagSYM {
    char pad_00[0x08];
    unsigned char kind; // 0x08
};

extern __declspec(thread) int tls_dd08;

// @ 0x10055e70 forced 0,1,8/2,3,4,5,6,7
int __fastcall CmdStoreCost(tagSYM *sym)
{
    if (tls_dd08)
        return 2;
    unsigned char k = sym->kind;
    if (k == 3 || k == 4 || k == 5 || k == 6)
        return 3;
    return 6;
}
