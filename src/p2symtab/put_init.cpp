// build: /Zc:wchar_t-
struct initil { int field_0[2]; initil *next; };
struct tagMOD { char field_0[0x28]; initil *initializers; };
extern __declspec(thread) tagMOD *tls_850;
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
class SymbolEmission {
public:
    static AccessControlled<tagMOD *, ValidateNoWorkerWrite> CompilerGeneratedModule;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0[2];
    tagMOD *module;
    tagSYMBOL *segment;
    char field_10[0x24];
    unsigned char kind;
    char field_35[2];
    initil *initializer;
    unsigned attributes;
    char field_3f[13];
    unsigned char segmentKind;
};
#pragma pack(pop)
void free_init(initil *);
void SsrAddInitializerSyms(tagSYMBOL *);
__declspec(noreturn) void assert(const unsigned short *, int);

// @ 0x1011e160 forced 0,6,7,10,14,15,17,19,8,9,18,16,11,12,13/1,2,3,4,5; reg kind cl; shrinkwrap off
initil *put_init(initil *init, tagSYMBOL *s)
{
    unsigned char kind = s->kind;
    if (kind == 9) {
        initil *p = tls_850->initializers;
        if (!p)
            tls_850->initializers = init;
        else {
            while (p->next)
                p = p->next;
            p->next = init;
        }
    } else {
        if (kind == 8 || (Ltcg.value && s->module != tls_850 && !(s->attributes & 0x2000))) {
            free_init(init);
            return 0;
        }
        s->initializer = init;
        if (s->module != tls_850 &&
            (!(s->attributes & 0x2000) || s->module != SymbolEmission::CompilerGeneratedModule.value))
            assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c", 0x1acf);
        if (s->segment && s->segment->segmentKind == 0x1d)
            SsrAddInitializerSyms(s);
    }
    return init;
}
