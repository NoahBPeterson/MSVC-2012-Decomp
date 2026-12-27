// LtcgCilToObj: puts the intermediate language of a module into an anonymous object file, with the options it was
// compiled with. From ltcg.obj.
// build: /GS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct tagMOD;
struct tagSYMBOL {
    char field_0[0x18];
    int field_18;           // 0x18
};

struct tagILMAP {
    char *cursor;           // 0x00
    char *start;            // 0x04
    int size;               // 0x08
};

// The header of the precompiled header's data: the sizes of its parts.
struct PchHeader {
    char field_0[0x28];
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    int field_38;
    int field_3c;
    int field_40;
    char field_44[0x14];
};

struct PchInfo {
    char field_0[0x14];
    unsigned short *name;   // 0x14
};

class ValidateNoWorkerWrite;
class NoValidation;
template <class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> Basename;
extern AccessControlled<int, ValidateNoWorkerWrite> ECoff;
extern AccessControlled<int, NoValidation> IsCorModule;
extern tagMOD MainMod;
extern int g_103e7760;                         // the option bits
struct ModuleFlags394;
extern ModuleFlags394 g_103e775c;
extern unsigned g_103e771c;
struct CilSection;
extern AccessControlled<CilSection *, ValidateNoWorkerWrite> g_103e7f90;                       // the section of the metadata
extern PchInfo *g_103e7678;

void *p2malloc(unsigned size);
unsigned short *p2wcsdup(const unsigned short *s);
void ilmap_open(unsigned short *base, unsigned short *suffix, tagILMAP *map);
void read_gloil_header(tagILMAP *map);
void ilmap_close(tagILMAP *map);
tagILMAP *ModGetPchData(tagMOD *mod);
void ModReleasePchs();
void nread(tagILMAP *map, int size, char *buffer);
int UncMaxStrLenInCodepage(const unsigned short *s, int codepage);
void obj_start();
void coff_directive(const char *prefix, const char *name, const char *extra, int quote);
void CilWriteFlags(unsigned count, char **flags);
_iobuf *il_file(unsigned short *base, unsigned short *suffix, unsigned short *mode);
tagSYMBOL *CilToObj(_iobuf *file, char *suffix, unsigned long extra);
void IfilePutNbytes(const char *data, unsigned size, int);

extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned codepage, unsigned long flags,
                                                                   const wchar_t *wide, int length, char *out,
                                                                   int size, const char *unknown, int *usedUnknown);

// il_file never reads its third argument; that it is the mode is a guess.
static __forceinline tagSYMBOL *PutFile(unsigned short *base, wchar_t *suffix, char *section, unsigned long extra)
{
    _iobuf *file = il_file(base, (unsigned short *)suffix, (unsigned short *)L"rb");
    tagSYMBOL *symbol = CilToObj(file, section, extra);
    fclose(file);
    return symbol;
}

static __forceinline void PutByte(char byte)
{
    IfilePutNbytes(&byte, 1, 0);
}

// @ 0x1012e490 forced 0,2,3,4,7,8,10,11,12,13,14,15,16,18,20,21,22,23,25,5,6,17,19,1,24,9; conv ?il_file@@YIPAU_iobuf@@PAG00@Z dead=2
void LtcgCilToObj(int count, unsigned short **names)
{
    char **flags = (char **)p2malloc(count * sizeof(char *));
    unsigned long pchSize = 0;
    unsigned short *pchName = 0;
    tagILMAP map;
    ECoff.value = 0;
    ilmap_open(Basename.value, (unsigned short *)L"gl", &map);
    read_gloil_header(&map);
    if (g_103e7760 & 0x10) {
        tagILMAP *pch = ModGetPchData(&MainMod);
        pch->cursor = pch->start;
        PchHeader header;
        nread(pch, sizeof(header), (char *)&header);
        pchSize = header.field_40 + header.field_30 + header.field_28 + header.field_34 + header.field_2c +
                  header.field_38;
        pchName = p2wcsdup(g_103e7678->name);
        ModReleasePchs();
    }
    ilmap_close(&map);

    for (int i = 0; i < count; i++) {
        // indexing the arrays directly gives the loop other pointers
        unsigned short **p = &names[i];
        char **flag = &flags[i];
        wchar_t *name = (wchar_t *)*p;
        wchar_t path[0x109];
        if (name[1] == L'F' && name[2] == L'o') {
            _wfullpath(path + 3, name + 3, 0x104);
            path[0] = L'-';
            path[1] = L'F';
            path[2] = L'o';
            name = path;
        }
        int size = __min(UncMaxStrLenInCodepage((unsigned short *)name, 65001), 0x31e);
        *flag = (char *)p2malloc(size);
        WideCharToMultiByte(65001, 0, name, -1, *flag, size, 0, 0);
    }

    obj_start();
    coff_directive("-compiler:", flags[0], 0, 0);
    CilWriteFlags(count, flags);
    for (int i = 0; i < count; i++)
        free(flags[i]);

    tagSYMBOL *symbol;
    PutFile(Basename.value, L"gl", "gl", 0);
    symbol = PutFile(Basename.value, L"in", "in", 0);
    PutByte(0xf);
    symbol->field_18++;
    PutFile(Basename.value, L"ex", "ex", 0);
    PutFile(Basename.value, L"sy", "sy", 0);
    g_103e7f90.value = 0;
    if (((g_103e7760 & 8) && (int)g_103e7760 >= 0) || IsCorModule.value) {
        _iobuf *file = il_file(Basename.value, (unsigned short *)L"md", (unsigned short *)L"rb");
        g_103e7f90.value = (CilSection *)(CilToObj(file, "md", 0));
        fclose(file);
    }
    if (((unsigned &)g_103e775c & 0x1000) || g_103e771c) {
        symbol = PutFile(Basename.value, L"db", "db", 0);
        PutByte(0xf);
        symbol->field_18++;
    }
    if (g_103e7760 & 0x10) {
        PutFile(pchName, L"", "pch", pchSize);
        ModReleasePchs();
        free(pchName);
    }
}
