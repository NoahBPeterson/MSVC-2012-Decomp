// msil.obj: MSIL branches, RVA mapping and stack copying.
struct tagLABELOFFSETLIST;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

class TupleType {
public:
    unsigned bits;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e, condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    char pad[0x20];

    static void Free(Tuple *);
    static void InsertBefore(Tuple *, Tuple *);
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *MakeBranch(unsigned long, unsigned char, Tuple *, Tuple *, Tuple *,
                             void (__fastcall *)(Tuple *, Tuple *), Tuple *);
};

struct tagCILMETASCOPE {
    void *field_0;
    struct _IMAGE_NT_HEADERS64 *field_4;
    struct _IMAGE_SECTION_HEADER *field_8;
};
struct tagLABELOFFSETLIST;
struct RVAMapStruct {
    int field_0;
    unsigned rva;
    char rest[0x18];
};
struct _IMAGE_SECTION_HEADER {
    int field_0[3];
    unsigned field_c;
    int field_10;
    unsigned virtAddr;
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<RVAMapStruct *, ValidateNoWorkerWrite> g_103fa16c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103fa170;
extern int tls_index;

Tuple *__fastcall MSILGetTargetLabel(tagLABELOFFSETLIST *, unsigned);
int __fastcall MSILRvaToSection(_IMAGE_SECTION_HEADER *, _IMAGE_NT_HEADERS64 *, void *, unsigned long, _IMAGE_SECTION_HEADER **);

typedef void (__fastcall *PFN)(Tuple *, Tuple *);

// @ 0x101fda40 forced 0,1,2,5,6,3,4; counts entry=1000 bi@1.0=0:0:0 fill; speed off; reg t163 edi; reg i esi; reg found edx; reg best ecx
RVAMapStruct *__fastcall MSILGetRvaMapElem(unsigned long rva)
{
    RVAMapStruct *base = g_103fa16c.value;
    unsigned best = 0;
    int found = -1, i = 0;
    for (; i < g_103fa170.value; ++i) {
        volatile RVAMapStruct &entry = base[i]; // Both comparisons read the table directly.
        if (entry.rva <= rva && entry.rva > best) {
            best = entry.rva;
            found = i;
        }
    }
    return base + found;
}

// @ 0x101fa400 exact
void __fastcall MSILBranch(Tuple *t, Tuple *where, unsigned off, tagLABELOFFSETLIST *list)
{
    unsigned saved = *(unsigned *)((char *)t + 0x28);
    Tuple::Free(t);
    Tuple *label = MSILGetTargetLabel(list, off + saved);
    Tuple::MakeBranch(0x547, 0, label, 0, 0, (PFN)&Tuple::InsertBefore, where);
}

// @ 0x102009a0 forced conv ?MSILRvaToSection@@YIHPAU_IMAGE_SECTION_HEADER@@PAU_IMAGE_NT_HEADERS64@@PAXKPAPAU1@@Z dead=2
void *__fastcall MSILRvaToVa(tagCILMETASCOPE *scope, unsigned long rva)
{
    _IMAGE_SECTION_HEADER *section;
    if (MSILRvaToSection(scope->field_8, scope->field_4, scope->field_0, rva, &section) < 0)
        return 0;
    return (char *)scope->field_0 + (section->virtAddr - section->field_c) + rva;
}

// @ 0x101fc760 exact
Tuple *__fastcall MSILCopyStack(Tuple *list)
{
    Tuple *first;
    if (list) {
        first = Tuple::Copy(list, MEMPOOL_DEFAULT);
        Tuple *cur = first;
        for (Tuple *p = list->prev; p; p = p->prev) {
            Tuple *c = Tuple::Copy(p, MEMPOOL_DEFAULT);
            cur->prev = c;
            cur = c;
        }
    } else {
        first = 0;
    }
    return first;
}
