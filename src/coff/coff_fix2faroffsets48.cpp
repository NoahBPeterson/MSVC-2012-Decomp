// build: /Ob1
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *field_c;
};
struct ThreadState {
    char field_0[0x6e4];
    int field_6e4;
};
extern __declspec(thread) ThreadState tls_8;
extern unsigned char DeferSymbolEmission;
long coff_sectid(tagSYMBOL *);
void coff_fixup(unsigned long, tagSYMBOL *, unsigned short);
struct DATABUF {
    void Fixup(unsigned long, tagSYMBOL *, unsigned short);
};

// @ 0x101b63a0 open 88% regalloc: code identical but tls_index and offset swap esi/edi (the original keeps offset in esi, tls_index in edi, and loads tls_index after the arg moves; the third block zeroes ecx and rebuilds t with lea edi)
void __fastcall coff_fix2faroffsets48(unsigned long offset, tagSYMBOL *sym1, tagSYMBOL *sym2, DATABUF *buf)
{
    tagSYMBOL *c1 = sym1->field_c;
    if (c1) {
        ThreadState *t = &tls_8;
        if (!t || !t->field_6e4 || !DeferSymbolEmission)
            coff_sectid(c1);
    }
    tagSYMBOL *c2 = sym2->field_c;
    if (c2) {
        ThreadState *t = &tls_8;
        if (!t || !t->field_6e4 || !DeferSymbolEmission)
            coff_sectid(c2);
    }
    ThreadState *t = &tls_8;
    if (t && t->field_6e4)
        buf->Fixup(offset, sym1, 0xb);
    else
        coff_fixup(offset, sym1, 0xb);
    if (t && t->field_6e4)
        buf->Fixup(offset + 4, sym2, 0xb);
    else
        coff_fixup(offset + 4, sym2, 0xb);
    if (t && t->field_6e4)
        buf->Fixup(offset + 8, sym1, 0xa);
    else
        coff_fixup(offset + 8, sym1, 0xa);
    if (t && t->field_6e4)
        buf->Fixup(offset + 10, sym2, 0xa);
    else
        coff_fixup(offset + 10, sym2, 0xa);
}
