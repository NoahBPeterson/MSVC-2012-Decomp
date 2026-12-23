class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[12];
    tagSYMBOL *segment;
    int field_10[2];
    unsigned offset, size, flags;
    char field_24[16];
    unsigned char kind;
    char field_35[6];
    unsigned attributes;
    char field_3f[3];
    unsigned char flags42;
    int alignment;
};
#pragma pack(pop)
unsigned char MscDeleteUnrefSsr(tagSYMBOL *);
tagSYMBOL *MdmGetShortSegment(tagSYMBOL *, tagSYMBOL *);
int MdmDataAlignment(tagSYMBOL *);
void MscSetDeadSegment(tagSYMBOL *);

// @ 0x100648a0 forced 0,2,5,8,9,10,11,13,14,15,12,1,3,4/6,7; frame align pad
tagSYMBOL *allocateSortedSsr(tagSYMBOL *s)
{
    if (MscDeleteUnrefSsr(s))
        return 0;
    tagSYMBOL *segment = MdmGetShortSegment(s, s->segment);
    if (segment && !(s->flags & 0x20))
        s->segment = segment;
    else if (PogoMasterFlag.value == 2 && !(s->flags42 & 1))
        MscSetDeadSegment(s);
    if ((s->attributes & 0x1e0) != 0x60 && !(s->kind == 1 && (s->flags & 0x4000))) {
        int alignment = MdmDataAlignment(s);
        segment = s->segment;
        if (alignment > segment->alignment)
            segment->alignment = alignment;
        s->offset = (segment->offset + alignment - 1) & ~(alignment - 1);
        segment->offset = s->offset + s->size;
    }
    return s;
}
