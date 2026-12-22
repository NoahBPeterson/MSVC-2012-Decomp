// The type of a segment, told from its section name when it is plain data.
struct tagSYMBOL {
    int field_0;
    const char *name;
    char field_8[0x44];
    signed char sectionType;
};
tagSYMBOL *GetSymbolSegment(tagSYMBOL *);
int IsSegmentType(const char *, const char *);
// @ 0x101227b0 forced 0,1,18,2,3,4,5,7,9,11,13,17,6,8,10,12,14,15/16
int GetSegmentType(tagSYMBOL *seg)
{
    int type = seg->sectionType;
    if (type != 1 && type != 0x1d)
        return type;
    tagSYMBOL *base = GetSymbolSegment(seg);
    if (IsSegmentType(base->name, ".rdata") || IsSegmentType(base->name, ".xdata") || IsSegmentType(base->name, ".const"))
        type = 4;
    else if (IsSegmentType(base->name, ".text"))
        type = 0;
    else if (IsSegmentType(base->name, ".drectve"))
        type = 0xa;
    else if (IsSegmentType(base->name, ".sdata"))
        type = 7;
    else if (IsSegmentType(base->name, ".srdata"))
        type = 5;
    else if (IsSegmentType(base->name, ".pdata"))
        type = 0xe;
    return type;
}
