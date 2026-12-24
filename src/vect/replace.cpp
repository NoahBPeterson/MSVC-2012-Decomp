// build: /EHs-c- /GS
// Parallelisation: replace symbols with their user-variable equivalents.
// Each symbol of the set gets a user variable named after it with "$p" added; the walk over the function then
// swaps every use of the symbol for that variable (PAR_ReplaceSymsCallback).
// The string is the compiler's pool string; its members are out of line in the original, so only declared here.
template <int Pool, class T> class UTCPoolAllocator;     // the compiler's pool allocator

namespace std {
template <class E> struct char_traits;
template <class E, class Tr, class A> class basic_string;

template <> class basic_string<char, char_traits<char>, UTCPoolAllocator<8, char> > {
public:
    basic_string(const char *ptr);
    __forceinline ~basic_string() { _Tidy(true); }
    basic_string &append(const char *ptr);
    __forceinline const char *c_str() const { return 16 <= _Myres ? _Bx._Ptr : _Bx._Buf; }
    void _Tidy(bool built = false, unsigned newsize = 0);
private:
    union {
        char _Buf[16];
        char *_Ptr;
    } _Bx;                                              // 0x00
    unsigned _Mysize;                                   // 0x10
    unsigned _Myres;                                    // 0x14
};
}

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> > PoolString;

enum tagMEMPOOL { };
struct tagBV {
    char field_0[4];
    unsigned char pool;                                 // 0x04
};
struct tagSYMTAB;
struct tagFUNC;
struct tagSYMWALKDATA;
struct tagSBVNEXTPOS {
    void *node;
    unsigned bits0;
    unsigned bits1;
};
struct tagSYMBOL {
    char field_0[4];
    char *name;                                         // 0x04
};
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};
struct tagSYM {
    TupleType type;                                     // 0x00
    tagSYMBOL *symbol;                                  // 0x04
    unsigned char field_8;                              // 0x08
    char pad_9[3];
    tagSYM *base;                                       // 0x0c
    tagSYM *field_10;                                   // 0x10
    char pad_14[0x0c];
    unsigned long number;                               // 0x20
    char pad_24[0x19];
    unsigned char field_3d;                             // 0x3d
    char pad_3e[2];
    tagSYM *replacement;                                // 0x40
};
struct TLSSTATE {
    char field_0[0xf5d0];
    tagBV *promoted;                                    // 0xf5d0
    char field_f5d4[0xf6fc - 0xf5d4];
    tagSYMTAB *symtab;                                  // 0xf6fc
};
extern __declspec(thread) TLSSTATE tls_8;

tagBV *BvAllocPbv(tagMEMPOOL);
void SbvSetBit(tagBV *, unsigned long);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
void SbvFree(tagBV *);
tagSYM *SymKeyToSym(unsigned long);
char *pstrdup(const char *, tagMEMPOOL);
tagSYMBOL *newnametabwithname(char *, tagSYMTAB *, unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long,
    unsigned char, int, int);
tagSYM *SymMakeUserVar(tagSYMBOL *);
int iltype(TupleType);
void SymWalkFunction(tagFUNC *, void (*)(tagSYMWALKDATA *), int);
void PAR_ReplaceSymsCallback(tagSYMWALKDATA *);

// @ 0x101e88c0 open 87% regalloc: with `frame align on; reg s320 esi; spill _il$1` only the register that addresses the TupleType argument of iltype differs (esi here, ecx in the original)
void PAR_ReplaceSyms(tagFUNC *func, tagBV *syms)
{
    tagSBVNEXTPOS pos;

    tagBV *promoted = BvAllocPbv((tagMEMPOOL)8);
    promoted->pool = 8;
    tls_8.promoted = promoted;
    for (unsigned long key = SbvNextEx(syms, &pos); key != (unsigned long)-1; key = SbvNextEx(0, &pos)) {
        tagSYM *sym = SymKeyToSym(key);
        tagSYM *var;
        {
            PoolString name(sym->symbol && sym->symbol->name ? sym->symbol->name : "$T");
            name.append("$p");
            long type = sym->type.bits & 0xfff;
            unsigned il = iltype(sym->type);
            tagSYMTAB *symtab = tls_8.symtab;
            char *text = pstrdup(name.c_str(), (tagMEMPOOL)0);
            var = SymMakeUserVar(newnametabwithname(text, symtab, il, type, 1, (tagMEMPOOL)0, 4, 0x100, 0, 1, 0));
            var->field_3d = 1;
            for (tagSYM *part = var->base; part; part = part->field_10)
                part->field_8 = 4;
        }
        sym->base->replacement = var;
        SbvSetBit(tls_8.promoted, sym->base->number);
    }
    SymWalkFunction(func, PAR_ReplaceSymsCallback, 0);
    SbvFree(tls_8.promoted);
}
