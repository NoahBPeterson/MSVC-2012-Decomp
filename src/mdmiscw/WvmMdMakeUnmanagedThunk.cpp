// Local declarations; this file stands alone.
class Tuple;
struct tagSYM;
#pragma pack(push, 1)
struct tagSYMBOL {
    char gap[0x3b];
    unsigned flags;            // +0x3b
    char gap2[0x92 - 0x3f];
    tagSYM *field_92;          // +0x92
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *sym;            // +0
};
extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_12400;

Tuple *WvmGenIJWCookie(tagFUNC *fn, Tuple *t, int n);
void WvmChangeNativeToManagedThunkSegment(tagSYMBOL *sym);
void InsertAfter(Tuple *, Tuple *);

class Tuple {
public:
    static Tuple *__fastcall MakeUserVar(tagSYM *sym);
    static Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                                        void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
};

// @ 0x1014d160 open 78% frame: original has a dead push ecx / pop ecx pair, pushes the 3rd arg (ecx) before mov edi,ecx, and loads fn->sym via edx; ours pushes edi
void WvmMdMakeUnmanagedThunk(tagFUNC *fn, Tuple *t)
{
    Tuple *cookie = WvmGenIJWCookie(fn, t, (int)fn);
    Tuple *var = Tuple::MakeUserVar(fn->sym->field_92);
    Tuple::MakeBranch(0x103, 0, var, 0, 0, InsertAfter, cookie);
    WvmChangeNativeToManagedThunkSegment(fn->sym);
    fn->sym->flags |= 0x40000;
    tls_123f4 = 0;
    tls_12400 = 0;
}
