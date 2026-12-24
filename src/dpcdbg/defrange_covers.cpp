// Asks whether a variable's S_DEFRANGE_HLSL record covers a range of code.
struct CodeGap {                                     // CV_LVAR_ADDR_GAP
    unsigned short start;                            // from the start of the record's range
    unsigned short size;
};
struct DefRangeHLSL {                                // DEFRANGESYMHLSL
    unsigned short length;                           // of the record, without this field
    unsigned short kind;
    unsigned short registerType;
    unsigned short registerIndices : 2;              // that many 4-byte indices follow the gaps
    unsigned short flags : 14;
    unsigned short offsetInParent;
    unsigned short sizeInParent;
    unsigned start;                                  // CV_LVAR_ADDR_RANGE
    unsigned short section;
    unsigned short size;
    CodeGap gaps[1];
};

// @ 0x1023e500 exact
bool sub_1023e500(DefRangeHLSL *range, unsigned end, unsigned start)
{
    if (range->start > start || end > range->start + range->size)
        return false;
    CodeGap *gaps = range->gaps;
    unsigned count = (range->length + sizeof(range->length) - 20 - range->registerIndices * 4) / sizeof(CodeGap);
    for (unsigned i = 0; i < count; ++i) {
        unsigned gap = range->start + gaps[i].start;
        if (end > gap && start < gap + gaps[i].size)
            return false;
    }
    return true;
}
