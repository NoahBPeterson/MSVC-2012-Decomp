// Marks a symbol in the set and keeps only the outermost of any overlapping symbols of its group.
struct tagBV;
struct tagSYM {
    char field_0[0xc];
    tagSYM *root;
    tagSYM *next;
    char field_14[0xc];
    unsigned long number;
    int size;
    int offset;
    int end() const { return offset + size; }
};
unsigned char SbvTestAndSetBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
// @ 0x10180c60 forced 0,16,1,15,2,14,3,4,6,7,8,9,5,10/11,12,13; frame align pad
void PtInlSetEnclosingSym(tagBV *bits, tagSYM *sym)
{
    if (SbvTestAndSetBit(bits, sym->number))
        return;
    for (tagSYM *p = sym->root; p; p = p->next) {
        if (sym == p)
            continue;
        int offset = sym->offset;
        if (offset <= p->offset && offset + sym->size >= p->end())
            SbvClrBit(bits, p->number);
        else if (SbvTestBit(bits, p->number)) {
            if (p->offset <= offset && p->end() >= offset + sym->size)
                SbvClrBit(bits, sym->number);
            else if (offset < p->end() && p->offset < offset + sym->size) {
                SbvClrBit(bits, sym->number);
                SbvClrBit(bits, p->number);
                SbvSetBit(bits, sym->root->number);
            }
        }
    }
}
