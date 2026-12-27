// build: /O2
// SsrTryAddEntryPredefinedInfo from p2symtab.obj: ORs the predefined attribute bits of the
// matching entry into a symbol.

struct tagSYMBOL {
    char field_0[4];
    char *name;                 // 0x04
    char field_8[0x18];
    unsigned long field_20;     // 0x20
    char field_24[0x10];
    unsigned char kind;         // 0x34
    char field_35[0xa];
    unsigned char field_3f;     // 0x3f
};

#pragma pack(push, 1)
struct PredefInfo {
    char *name;                 // 0x00
    unsigned field_4;           // 0x04
    unsigned field_8;           // 0x08
    unsigned char field_c;      // 0x0c
    unsigned field_d;           // 0x0d
    unsigned field_11;          // 0x11
};
#pragma pack(pop)
extern const PredefInfo g_10001968[];

extern "C" {
int __cdecl strcmp(const char *, const char *);
unsigned __cdecl strlen(const char *);
__declspec(dllimport) int __cdecl _strcmpi(const char *, const char *);
__declspec(dllimport) int __cdecl strncmp(const char *, const char *, unsigned);
__declspec(dllimport) int __cdecl _strnicmp(const char *, const char *, unsigned);
}
#pragma intrinsic(strcmp, strlen)

// @ 0x10122890 forced 0,1,2,3,11,14,15,16,17,18,19,21,27,28,29,30,4,5,6,7,10,22,24,25,26~,20,23/8,9~,12,13; prio _name first; reg _name ebx; ftail L14#1 off; ftail L21#1 off; ftail L23#1 off; reg t401 edi
void __fastcall SsrTryAddEntryPredefinedInfo(tagSYMBOL *s)
{
    if (s->kind != 4)
        return;
    char *name = s->name;
    if (!name)
        return;
    for (unsigned i = 0; i < 9; i++) {
        const PredefInfo *entry = &g_10001968[i];
        switch (entry->field_4) {
        case 0:
            if (entry->field_d == 0) {
                if (_strcmpi(entry->name, name) != 0)
                    continue;
            } else if (strcmp(entry->name, name) != 0)
                continue;
            break;
        case 1:
            if (entry->field_d == 0) {
                if (_strnicmp(entry->name, name, strlen(entry->name)) != 0)
                    continue;
            } else if (strncmp(entry->name, name, strlen(entry->name)) != 0)
                continue;
            break;
        default:
            __assume(0);
        }
        unsigned long bits = s->field_20;
        __assume(s != 0);
        bits |= entry->field_8;
        unsigned char mask = entry->field_c;
        if (bits != s->field_20)
            s->field_20 = bits;
        unsigned char more = s->field_3f | mask;
        if (more != s->field_3f)
            s->field_3f = more;
        if (entry->field_11 != 0)
            return;
    }
}
