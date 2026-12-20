// build: ltcg /Ob1 /Oi
// Local declarations; this file stands alone.
#include <string.h>
#pragma pack(push, 1)
struct tagSYMBOL {
    void *field_0;
    char *name;                // +4
    char gap[0x1c];
    int field_24;              // +0x24
    char gap2[0xe];
    unsigned char field_36;    // +0x36
    char gap3[4];
    unsigned flags;            // +0x3b
    char gap4[0x9a - 0x3f];
    tagSYMBOL *nativeEntry;    // +0x9a
};
#pragma pack(pop)

tagSYMBOL *__fastcall dupsym(tagSYMBOL *sym, int pool);
void __fastcall SsrSegmap(tagSYMBOL *sym, int seg);
unsigned __fastcall newkey();
void __fastcall SSSetKey(tagSYMBOL *sym, unsigned key);
char *getmem(unsigned, unsigned);
// As in emit/section_suffix.cpp: the last argument is unused in the linked image (hence the bare push ecx).
__declspec(noinline) char *pstrconcatdup(const char *left, const char *right, int)
{
    unsigned a = strlen(left);
    unsigned b = strlen(right);
    char *result = getmem(4, a + b + 1);
    memcpy(result, left, a);
    memcpy(result + a, right, b + 1);
    return result;
}
tagSYMBOL *__fastcall putsym(void *tab, tagSYMBOL *sym, int flags);
void __fastcall to_be_emitted(tagSYMBOL *sym);
extern char g_100163b1[];
extern char Symtab0[];

// @ 0x101b24d0 open 88% frame: original saves ecx/esi/edi at entry (no shrink-wrap) and calls to_be_emitted from a cold block that jumps back; ours shrink-wraps and tail-calls
void __fastcall WvmMdMakeUnmanagedThunkNativeEntry(tagSYMBOL *sym)
{
    if (!sym->nativeEntry) {
        tagSYMBOL *entry = dupsym(sym, 4);
        entry->field_36 &= 0xfc;
        entry->field_24 = 0;
        entry->flags = (entry->flags & 0xfffd7e9f) | 0x80;
        SsrSegmap(entry, 0);
        SSSetKey(entry, newkey());
        entry->name = pstrconcatdup(g_100163b1, entry->name + 6, 4);
        sym->nativeEntry = putsym(Symtab0, entry, 0);
        if (sym->field_36 & 1)
            to_be_emitted(sym->nativeEntry);
    }
}

// Second caller of the stand-in above, so its first argument is not a constant at every call (keeps the
// `mov ecx, g_100163b1` of the original).
char *WvmMdNativeEntryNameStandIn(const char *s)
{
    return pstrconcatdup(s, s, 4);
}
