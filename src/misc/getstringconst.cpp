// Reads a string constant tuple's byte count, optionally treating characters as UTF-16.
class Tuple;

bool __fastcall GetConstBytes(Tuple *t, const unsigned char **outBytes, unsigned int *outLen);
unsigned int __fastcall sub_1014f240(const char *text, unsigned int limit);

template <class T>
unsigned int __fastcall GetStringByteCount(const unsigned char *bytes, unsigned int len);

// @ 0x10150570 forced 0,1,9,2,4,5,6,7,8,3
bool __fastcall GetStringConst(Tuple *t, bool isWide, const unsigned char **outBytes, unsigned int *outLen)
{
    const unsigned char *bytes;
    unsigned int len;
    if (!GetConstBytes(t, &bytes, &len))
        return false;
    unsigned int count;
    if (isWide) {
        count = GetStringByteCount<unsigned short>(bytes, len);
    } else {
        count = sub_1014f240((const char *)bytes, len);
        if (count != len)
            count++;
    }
    if (outLen)
        *outLen = count;
    return true;
}
