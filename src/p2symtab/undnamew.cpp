// p2symtab.obj: an undecorated name as wide characters.

struct tagSYMBOL;

extern "C" {
    __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned page, unsigned flags, const char *source,
                                                            int sourceLength, unsigned short *target,
                                                            int targetLength);
}
char *__fastcall und_name_aux(tagSYMBOL *sym, int flags, int wide);

// The thread's data, as far as it is used here.
struct ThreadState {
    char field_0[0x3898];
    unsigned short wideName[0x1020];                            // 0x3898: the buffer for wide names
};
extern __declspec(thread) ThreadState tls_0;

// The buffer, through a reference to the thread's data whose address is asserted. The assertion is always true and makes no
// code, but it gives each use a base of its own: the original forms the buffer's address again for the return value.
// Asserting the address of the buffer itself does not do it.
static __forceinline unsigned short *WideName()
{
    auto &state = tls_0;
    __assume(&state != 0);
    return state.wideName;
}

// The name und_name_aux makes, in the thread's own buffer of wide characters, read as UTF-8.
// @ 0x100fa9c0 exact
unsigned short *__fastcall und_namew(tagSYMBOL *sym, int flags)
{
    char *name = und_name_aux(sym, flags, 1);
    MultiByteToWideChar(0xfde9, 0, name, -1, WideName(), 0x1020);
    return WideName();
}
