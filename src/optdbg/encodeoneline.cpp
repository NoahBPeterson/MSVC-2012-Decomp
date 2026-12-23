// Encodes the change of line and code offset since the previous line as binary annotations.
namespace CodeViewInfo {
unsigned __fastcall EncodeSignedInt32(int value);
class BinaryAnnotation {
private:
    void EncodeOneLine(bool contiguous);
    void Encode(unsigned long value);
public:
    unsigned state;
    unsigned long line;
    unsigned long offset;
    unsigned long end;
    int field_10;
    unsigned long prevLine;
    unsigned long prevOffset;
    unsigned long field_1c;
};
}
namespace CodeViewInfo {
// @ 0x101dbca0 exact
void BinaryAnnotation::EncodeOneLine(bool contiguous)
{
    unsigned lineDelta = EncodeSignedInt32(line - prevLine);
    unsigned codeDelta = offset - prevOffset;
    if (lineDelta < 8 && codeDelta < 0x10 && contiguous) {
        Encode(0xb);
        Encode(lineDelta << 4 | codeDelta);
        return;
    }
    if (lineDelta) {
        Encode(6);
        Encode(lineDelta);
    }
    if (!contiguous) {
        Encode(0xc);
        Encode(end - offset);
    } else
        Encode(3);
    Encode(codeDelta);
}
}
