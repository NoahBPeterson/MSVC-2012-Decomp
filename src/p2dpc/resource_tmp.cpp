// build: ltcg
struct SymInfo { char pad[0x20]; unsigned flags; };
struct tagSYM {
    unsigned type;
    SymInfo *info;
    unsigned field_8;
    tagSYM *base;
    char field_10[0x10];
    unsigned key;
    char field_24[0x2c];
    unsigned char flags;
};
struct ptrInfo {
    int buffer, writable;
    unsigned index;
    char pad[0x14];
    tagSYM *sym;
};
struct callStubInfo {
    char pad[0x20];
    int numberedBuffers;
};
callStubInfo *sub_102342d0();

// Keep the predicate visible to LTCG: it preserves the symbol in ecx for UseArray.
__declspec(noinline) int sub_102348a0(tagSYM *s)
{
    SymInfo *info = s->base->info;
    return info ? info->flags & 0x10000000 : 0;
}

class DPCCodeEmitter {
    char pad[0xd8];
    unsigned limit;
    char field_dc[0x10];
    int tagged, useBufferCall;
protected:
    int GenMemResourceNameToTmp(unsigned, const ptrInfo &);
    void __cdecl SprintfToTmpBuffer(const char *, ...);
    static int UseArray(tagSYM *);
};

// @ 0x10231410 forced frame align pad
int DPCCodeEmitter::GenMemResourceNameToTmp(unsigned id, const ptrInfo &p)
{
    int array = 0;
    tagged = 0;
    useBufferCall = 0;
    if (id <= limit) {
        if (p.buffer) {
            if (sub_102342d0()->numberedBuffers)
                SprintfToTmpBuffer("%s%d", "Buffer_", id - 1);
            else
                SprintfToTmpBuffer("%s%d", p.writable ? "_GV_buffer_rw_" : "_GV_buffer_ro_", p.index);
            useBufferCall = array = 1;
        } else {
            SprintfToTmpBuffer("%s%d", p.writable ? "_GV_texture_rw_" : "_GV_texture_ro_", p.index);
        }
    } else {
        tagSYM *s = p.sym;
        SprintfToTmpBuffer("%s%d", "v", s->key);
        if (!sub_102348a0(s) && (s->flags & 5))
            tagged = 1;
        array = UseArray(s);
    }
    return array;
}
