// Reads a signature blob from the IL stream (or looks a known one up by key).
struct tagILMAP {
    char *cur;
};
struct tagCORSIG;
#pragma pack(push, 1) // the symbol's signature pointer sits at the unaligned offset 0x55
struct tagSYMBOL {
    char field_00[0x55];
    tagCORSIG *sig; // field_55
};
#pragma pack(pop)
struct tagSYMTAB;
struct tagCORSIG {
    unsigned size;
    char data[1];
};
extern tagSYMTAB Symtab0;
extern int g_103ea438;
extern int g_103ea44c;
long loread(tagILMAP *map);
unsigned long keyread(tagILMAP *map);
void nread(tagILMAP *map, int n, char *to);
char *getmem(unsigned pool, unsigned size);
tagSYMBOL *symtablook(tagSYMTAB *, unsigned long);

// @ 0x1012cf30 open 93% schedule: registers and instructions match; the original puts the keyread/symtablook block after the return and pushes ebx in the prologue, the build keeps it inline and pushes ebx late
tagCORSIG *ReadCorSig(tagILMAP *map, int pool, int byValue)
{
    tagCORSIG *sig;
    if (!byValue && g_103ea438) {
        sig = symtablook(&Symtab0, keyread(map))->sig;
    } else {
        int n;
        if (g_103ea44c) {
            n = loread(map);
        } else {
            char c = *map->cur++;
            n = c;
        }
        sig = (tagCORSIG *)getmem(pool, n + 4);
        sig->size = n;
        nread(map, n, sig->data);
    }
    return sig;
}
