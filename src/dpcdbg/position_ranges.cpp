// build: ltcg
// Source positions (line, then column) against ranges of them.

// @ 0x1023faf0 exact
// Where a position lies: -1 before the range, 0 inside it, 1 behind it.
__declspec(noinline) int sub_1023faf0(unsigned line, unsigned column, unsigned firstLine, unsigned firstColumn,
                                      unsigned lastLine, unsigned lastColumn)
{
    if (line < firstLine || (line == firstLine && column < firstColumn))
        return -1;
    if (line > lastLine || (line == lastLine && column > lastColumn))
        return 1;
    return 0;
}

// @ 0x1023e560 exact
// Whether two ranges have a position in common.
int sub_1023e560(unsigned firstLine, unsigned firstColumn, unsigned lastLine, unsigned lastColumn,
                 unsigned otherFirstLine, unsigned otherFirstColumn, unsigned otherLastLine, unsigned otherLastColumn)
{
    if (sub_1023faf0(firstLine, firstColumn, otherFirstLine, otherFirstColumn, otherLastLine, otherLastColumn) == 0
        || sub_1023faf0(lastLine, lastColumn, otherFirstLine, otherFirstColumn, otherLastLine, otherLastColumn) == 0
        || sub_1023faf0(otherFirstLine, otherFirstColumn, firstLine, firstColumn, lastLine, lastColumn) == 0
        || sub_1023faf0(otherLastLine, otherLastColumn, firstLine, firstColumn, lastLine, lastColumn) == 0)
        return 1;
    return 0;
}
