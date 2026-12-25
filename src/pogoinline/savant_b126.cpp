// The four relocations of a pair of 48-bit far addresses (coff.obj).
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *segment;         // 0x0c
};
struct DATABUF {
    void Fixup(unsigned long offset, tagSYMBOL *sym, unsigned short type);
};

class ValidateNoWorkerWrite;
template <class T, class Validator> class AccessControlled {
public:
    T value;
};
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

struct ThreadState {
    char field_0[0x6e4];
    int deferred;               // 0x6e4
};
struct tagMOD;
extern __declspec(thread) tagMOD *tls_850;     // the current module
extern __declspec(thread) ThreadState tls_8;

long coff_sectid(tagSYMBOL *segment);
void coff_fixup(unsigned long offset, tagSYMBOL *sym, unsigned short type);

// Whether the symbol that is being written goes to a buffer of the thread.
static __forceinline bool HasBuffer(ThreadState *state)
{
    return state && state->deferred;
}

static __forceinline void DefineSection(tagSYMBOL *sym)
{
    if (sym->segment && !(HasBuffer(&tls_8) && SymbolEmission::DeferSymbolEmission.value))
        coff_sectid(sym->segment);
}

// The offset is worked out in the arm that uses it.
#define ADD_FIXUP(at, sym, type)                    \
    if (HasBuffer(state))                           \
        buffer->Fixup(at, sym, type);               \
    else                                            \
        coff_fixup(at, sym, type)

// @ 0x101b63a0 exact
void coff_fix2faroffsets48(unsigned long offset, tagSYMBOL *first, tagSYMBOL *second, DATABUF *buffer)
{
    DefineSection(first);
    DefineSection(second);
    // Both arms are the same, as in coff_fixfaroffset48: the test is gone from the code, its reads of the thread's block
    // and of the zero are not.
    if (tls_850) {
        ThreadState *state = &tls_8;
        ADD_FIXUP(offset, first, 0xb);
        ADD_FIXUP(offset + 4, second, 0xb);
        ADD_FIXUP(offset + 8, first, 0xa);
        ADD_FIXUP(offset + 0xa, second, 0xa);
    } else {
        ThreadState *state = &tls_8;
        ADD_FIXUP(offset, first, 0xb);
        ADD_FIXUP(offset + 4, second, 0xb);
        ADD_FIXUP(offset + 8, first, 0xa);
        ADD_FIXUP(offset + 0xa, second, 0xa);
    }
}
