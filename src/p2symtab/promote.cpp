struct tagSYMTAB;
struct tagFUNC;
struct KeyList {
    unsigned long key;
    int field_4;
    KeyList *next;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *next;
    char *name;
    char field_8[8];
    unsigned field_10;
    char field_14[0x14];
    unsigned long key;
    char field_2c[0x17];
    unsigned id;
    char field_47[3];
    tagSYMBOL *owner;
    KeyList *keys;
};
#pragma pack(pop)
struct tagFUNC { tagSYMBOL *symbol; };
struct SymbolState {
    char field_0[0xf700];
    unsigned nextId;
};
extern __declspec(thread) char tls_0[];
class ValidateNoWorkerWrite {};
template<class T, class Policy> class AccessControlled { public: T value; };
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};
enum tagMEMPOOL { SymbolPool = 4 };
enum PutSymFlags { DefaultFlags = 0 };
extern tagSYMTAB Symtab0;
tagSYMBOL *dupsym(tagSYMBOL *, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
char *pstrdup(const char *, tagMEMPOOL);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
int to_be_emitted(tagSYMBOL *);

// @ 0x10115ab0 forced 0,2,3,4,5,7,8,9,10,11,6,1; shrinkwrap off
tagSYMBOL *SsrPromote(tagSYMBOL *sym, tagFUNC *func)
{
    if (!SymbolEmission::DeferSymbolEmission.value)
        return sym;
    if (sym->owner)
        return sym->owner;
    sym->field_10 = 0;
    tagSYMBOL *copy = dupsym(sym, SymbolPool);
    SSSetKey(copy, newkey());
    if (sym->name)
        copy->name = pstrdup(sym->name, SymbolPool);
    copy->owner = func->symbol;
    if (!copy->id) {
        SymbolState *state = (SymbolState *)(tls_0 + 8);
        unsigned id = state->nextId;
        state->nextId = id + 1;
        copy->id = id;
    }
    putsym(&Symtab0, copy, DefaultFlags);
    for (KeyList *p = copy->keys; p; p = p->next)
        p->key = copy->key;
    sym->owner = copy;
    to_be_emitted(copy);
    return copy;
}
