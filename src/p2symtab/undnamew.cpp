// p2symtab.obj: an undecorated name as wide characters.

struct tagSYMBOL;

extern "C" {
    __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned page, unsigned flags, const char *source,
                                                            int sourceLength, unsigned short *target,
                                                            int targetLength);
}
char *__fastcall und_name_aux(tagSYMBOL *sym, int flags, int wide);

extern __declspec(thread) unsigned short tls_3898[0x1020];     // the thread's buffer for wide names

// The name und_name_aux makes, in the thread's own buffer of wide characters, read as UTF-8.
// @ 0x100fa9c0 open 70% regalloc: the original keeps the thread's block in esi and forms the buffer's address
// twice (lea before the call, lea again for the return); this build forms it once, keeps it in esi over the call
// and returns it, and no register line takes
unsigned short *__fastcall und_namew(tagSYMBOL *sym, int flags)
{
    char *name = und_name_aux(sym, flags, 1);
    MultiByteToWideChar(0xfde9, 0, name, -1, tls_3898, 0x1020);
    return tls_3898;
}
