// build: ltcg
class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};
struct FunctionInfo {
    char field_0[0x50];
    BottomUpInformation bottomUp;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x1c];
    int size;
    unsigned flags;
    char field_24[0x10];
    unsigned char kind;
    char field_35[6];
    unsigned attributes;
    unsigned char storage;
    char field_40[0x18];
    FunctionInfo *info;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x64];
    tagSYMBOL *pad;
    char field_6c[0x78];
    unsigned flags;
};
struct tagMOD {
    char field_0[0x396];
    unsigned char flags;
};
struct ThreadState {
    char field_0[0x850];
    tagMOD *module;
    char field_854[0xdcd0 - 0x854];
    tagFUNC *func;
};
__declspec(thread) ThreadState tls_0;
// The linked caller keeps the function pointer in ECX across this test.
__declspec(noinline) int GSBufferCandidate(tagFUNC *func, tagSYMBOL *sym)
{
    if ((func->symbol->flags & 0x10000000) || !(sym->flags & 0x4000000))
        return 0;
    return (func->flags & 8) || sym->size > 4;
}
void GSMakeArrayPad(tagFUNC *);

// @ 0x1016e8d0 forced 0,1,2,3,4,13,5,6,7,8,9,10,11,12; shrinkwrap off; reg entry eax
void GSMakeArrayPadIfNeeded(tagFUNC *func, tagSYMBOL *sym)
{
    if (sym->kind != 1)
        return;
    switch ((sym->storage >> 1) & 7) {
    case 1:
    case 3:
        break;
    default:
        return;
    }
    if (!(tls_0.module->flags & 1) || func->pad)
        return;
    if (!(tls_0.func->flags & 0x80000)) {
        tagSYMBOL *entry = tls_0.func->symbol;
        if (entry->flags & 0x80)
            return;
        if (entry->kind == 4 && (entry->attributes & 0x8000)) {
            FunctionInfo *info = entry->info;
            if (info->bottomUp.get_ipIsNoReturn())
                return;
        }
    }
    if (!(tls_0.func->symbol->flags & 0x400) && GSBufferCandidate(func, sym))
        GSMakeArrayPad(func);
}
