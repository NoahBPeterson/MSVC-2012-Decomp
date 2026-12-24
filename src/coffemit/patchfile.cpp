// build: ltcg
// Overwrites bytes of a section that was written already, in memory or in the temporary file.
struct tagIFILE;
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x4d];
    unsigned char field_4d;
    char field_4e[0x67 - 0x4e];
    tagIFILE *file;                                  // +0x67
};
#pragma pack(pop)
struct IfileSpill {
    unsigned position;                               // in the temporary file
    unsigned size;
};
struct DATABUF {
    DATABUF *next;                                   // a ring; the section points to the last one
    unsigned used;
    unsigned size;
    char *data;
    int field_10;
    unsigned char field_14_0 : 6;
    unsigned char spilled : 1;

    static DATABUF *FindByOffset(tagSYMBOL *symbol, unsigned offset, unsigned *start, unsigned *spillStart);
    void Patch(tagSYMBOL *symbol, const char *bytes, unsigned length, unsigned offset, unsigned base);
};
struct tagIFILE {
    DATABUF *last;
    unsigned size;                                   // of the buffers in memory
    IfileSpill *spill;
    tagIFILE *next;
    tagSYMBOL *symbol;
};

struct EmitState {
    char field_0[0x58e4];
    tagIFILE *file;                                  // the section's that is being written
    int hasChecksum;
};
// Defined here, so that the link of this file puts it at offset 0.
__declspec(thread) struct ThreadState {
    char field_0[8];
    EmitState emit;
} tls_0;

void CoffUpdateChecksum(const unsigned char *bytes, unsigned length);

// @ 0x101b68a0 forced reg t224 eax; reg t225 eax; reg t231 eax; reg last ecx
DATABUF *DATABUF::FindByOffset(tagSYMBOL *symbol, unsigned offset, unsigned *start, unsigned *spillStart)
{
    tagIFILE *file = symbol->file;
    DATABUF *tail = file->last;
    if (!tail->spilled) {
        unsigned position = file->size - tail->used + (file->spill ? file->spill->size : 0);
        if (position <= offset) {
            *start = position;
            *spillStart = 0;
            return tail;
        }
    }
    DATABUF *last = file->last;
    DATABUF *buffer = 0;
    unsigned position = 0, spilled = 0;
    if (last) {
        buffer = last;
        do {
            buffer = buffer->next;
            unsigned before = spilled;
            spilled += buffer->spilled ? buffer->used : 0;
            unsigned end = buffer->used + position;
            if (end > offset) {
                *start = position;
                *spillStart = buffer->spilled ? before : 0;
                break;
            }
            position = end;
        } while (buffer != last);
    }
    return buffer;
}

// @ 0x101b6930 exact
void IfilePatchNbytes(char *bytes, unsigned length, unsigned offset)
{
    EmitState *state = &tls_0.emit;
    __assume(state != 0); // Keeps the address of the state apart from its use, as in the original.
    unsigned done = 0;
    unsigned left = length;
    tagIFILE *file = state->file;
    if (file->symbol && (file->symbol->field_4d & 2)) {
        file->size += length;
        return;
    }
    unsigned start, spillStart;
    DATABUF *buffer = DATABUF::FindByOffset(file->symbol, offset, &start, &spillStart);
    do {
        unsigned skip = done + offset - start;
        unsigned part = buffer->used - skip;
        if (part >= left)
            part = left;
        buffer->Patch(file->symbol, bytes, part, skip, spillStart);
        if (buffer->spilled)
            spillStart += buffer->used;
        start += buffer->used;
        done += part;
        bytes += part;
        buffer = buffer->next;
        left -= part;
    } while (left);
}

// The body of src/coffemit/section.cpp and, reduced to its call, the only caller (0x10297ca5): it puts the mark of
// UTF-8 text in front of the linker directives. The link takes the length and the offset from there.
__declspec(noinline) void SectionPatchNbytes(char *bytes, unsigned length, unsigned offset)
{
    if (tls_0.emit.hasChecksum)
        CoffUpdateChecksum((const unsigned char *)bytes, length);
    IfilePatchNbytes(bytes, length, offset);
}
void MarkDirectivesAsUtf8()
{
    char mark[] = { '\xef', '\xbb', '\xbf' };
    SectionPatchNbytes(mark, 3, 0);
}
