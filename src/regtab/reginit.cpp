// Initializes the thread-local register table for a symbol, creating one if absent.
struct tagSYM {
    char pad_00[0x30];
    tagSYM *regTable; // 0x30
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_00[0xb2];
    tagSYM *regInfo; // 0xb2
};
#pragma pack(pop)

tagSYM *__fastcall RegCreateRegTable();
extern __declspec(thread) tagSYM *tls_113f4;

// @ 0x10093bb0 open 56% frame: whole body; original reserves a dead push ecx/pop ecx frame slot and moves the info->regTable read to a cold block
void __fastcall RegInit(tagSYMBOL *sym)
{
    tagSYM *info = sym->regInfo;
    if (info)
        tls_113f4 = info->regTable;
    else
        tls_113f4 = RegCreateRegTable();
}
