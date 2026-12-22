struct tagSYMBOL;
struct tagMOD;
struct ThreadState { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) ThreadState tls_8;
struct initil {
    char field_0[0x14];
    tagSYMBOL *symbol;
    unsigned char flags;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0[2];
    tagMOD *module;
    char field_c[0x14];
    unsigned flags;
    char field_24[16];
    unsigned char kind, field_35, flags_36;
    initil *initializer;
    unsigned attributes;
};
#pragma pack(pop)
tagSYMBOL *get_nonimport(tagSYMBOL *);
int initializers_available(tagSYMBOL *);
int to_be_emitted(tagSYMBOL *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// @ 0x1005efd0 forced 0,12,1,2,3,5,8,9,10,11,4~/6,7; frame align pad; reg module edx; reg state eax
void InitFindGlobalReadySymsHelper(tagSYMBOL *s)
{
    if (s->kind != 1 || !s->initializer)
        return;
    tagMOD *module = s->module;
    ThreadState *state = &tls_8;
    __assume(state != 0);
    state->module = module;
    initil *init = s->initializer;
    if (init->flags & 1)
        return;
    init->symbol = s;
    unsigned kind = s->kind;
    unsigned imported = 0;
    if (kind == 1 || kind == 4) {
        imported = (s->attributes >> 10) & 1;
        __assume(imported <= 1);
    }
    if (imported) {
        s = get_nonimport(s);
        if (!s->initializer) {
            s->flags &= ~0x80;
            return;
        }
    }
    if (!(s->flags_36 & 1) && (s->flags & 0x60) != 0x20 && initializers_available(s)) {
        to_be_emitted(s);
        _ReadWriteBarrier(); // Return via the common epilogue.
    }
}
