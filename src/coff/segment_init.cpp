#include "fesymbol.h"
void coff_setsection(tagSYMBOL *);
void IfilePutNbytes(const char *, unsigned, int);

// @ 0x101b61e0 forced frame align pad
void CoffWriteSegmentInit(tagSYMBOL *segment, long length, char *buffer)
{
    coff_setsection(segment);
    IfilePutNbytes(buffer, length, 0);
    segment->size_18 += length;
}
