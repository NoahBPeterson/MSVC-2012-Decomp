// Allocates and constructs a VectorizerDiagnosticManager from pool 0x21.
struct tagFUNC;

class VectorizerDiagnosticManager {
public:
    char pad_00[0x14];
    VectorizerDiagnosticManager(tagFUNC *fn, unsigned int a, unsigned int b);
};

char *__fastcall getmem(unsigned int pool, unsigned int size);

inline void *operator new(unsigned int, void *p) throw() { return p; }

template <unsigned int Pool, class T, class A1, class A2, class A3>
T *__fastcall Allocate(A1 a1, A2 &&a2, A3 &&a3)
{
    void *mem = getmem(Pool, sizeof(T));
    if (mem)
        return new (mem) T(a1, a2, a3);
    return 0;
}

// @ 0x10164da0 open 92% frame: whole body; every instruction matches except a dead push ecx/pop ecx frame slot and block order (xor eax, eax/jmp at end)
template VectorizerDiagnosticManager *__fastcall Allocate<0x21, VectorizerDiagnosticManager, tagFUNC *&, unsigned int, unsigned int>(
    tagFUNC *&fn, unsigned int &&a, unsigned int &&b);
