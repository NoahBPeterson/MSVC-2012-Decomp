struct tagSYMBOL;
struct tagVirtualCalleeMapEntry {
    unsigned typeId, field_4;
    tagSYMBOL *function;
    tagSYMBOL *target;
    tagSYMBOL *alternate;
    unsigned flags;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0xb3];
    unsigned char flags;
    char field_b4[0x1b];
    int field_cf;
    char field_d3[0x21];
    unsigned short firstSite, endSite;
    tagVirtualCalleeMapEntry *sites;
};
#pragma pack(pop)
int ECGCanDevirtualizeFunction(tagCALLGRAPHNODE *const, unsigned, tagVirtualCalleeMapEntry &,
                              unsigned &, tagSYMBOL *&, int &, tagSYMBOL *&, tagSYMBOL *&);

// @ 0x1013a960 forced 0,12,1,3,11,4,5,10,6,8,9,2,7; frame align pad; shrinkwrap off; slot target -12; slot primary -16; slot alternate -20
void ECGDecideDevirtualization(tagCALLGRAPHNODE *node)
{
    if (!(node->flags & 2))
        return;
    int skip = 0;
    if (node->field_cf > 27000)
        skip = 1;
    for (unsigned short i = node->firstSite; i != node->endSite; ++i) {
        tagVirtualCalleeMapEntry &site = node->sites[i - node->firstSite];
        if (!skip) {
            unsigned type;
            tagSYMBOL *target;
            int indirect;
            tagSYMBOL *primary, *alternate;
            int ok = ECGCanDevirtualizeFunction(node, i, site, type, target, indirect, primary, alternate);
            site.alternate = 0;
            if (ok) {
                if (indirect) {
                    site.target = primary;
                    site.alternate = alternate;
                } else {
                    site.target = target;
                    site.alternate = 0;
                }
            }
        } else
            site.alternate = 0;
    }
}
