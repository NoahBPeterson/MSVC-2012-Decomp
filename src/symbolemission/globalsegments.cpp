#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x36];
    unsigned char flags_36;
    tagSYMBOL *next;
};
#pragma pack(pop)
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> GlobalSegments;
extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> pob_outputsymbol;
class SymbolEmission {
    static void EmitGlobalSegments();
};

// Writes out every global segment that was used.
// @ 0x100f5380 forced 0,4,1,3,5,2
void SymbolEmission::EmitGlobalSegments()
{
    for (tagSYMBOL *s = GlobalSegments.value; s; s = s->next)
        if (s->flags_36 & 1)
            pob_outputsymbol.value(s);
}
