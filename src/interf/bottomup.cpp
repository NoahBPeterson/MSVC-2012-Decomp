// Bottom-up interface information: guarded reads and writes of stored flags.
#include "internal.h"

class BottomUpInformation {
    unsigned char field_0[0x39];
    union {
        unsigned char byte_39;
        struct {
            unsigned char : 6;
            unsigned char ipPogoWillReturn : 1;             // bit 6 of byte 0x39
            unsigned char : 1;
        };
    };
    unsigned char byte_3a;
    unsigned char byte_3b;
    bool CanWriteRealValue();                           // private: mangling is AAE, not QAE
    bool CanReadRealValue();
public:
    void set_hasInfiniteLoop(bool value);
    void set_ipIsDeadStoreable(bool value);
    void set_ipPogoWillReturn(bool value);
    bool get_ipPogoWillReturn();
};

// @ 0x101ccff0 exact
void BottomUpInformation::set_hasInfiniteLoop(bool value)
{
    if (CanWriteRealValue())
        byte_3b |= 2;
}

// @ 0x101cd010 exact
void BottomUpInformation::set_ipIsDeadStoreable(bool value)
{
    if (CanWriteRealValue())
        byte_3a |= 4;
}

// @ 0x101cd030 exact
void BottomUpInformation::set_ipPogoWillReturn(bool value)
{
    if (CanWriteRealValue())
        byte_39 |= 0x40;
}

// @ 0x101ccfd0 exact
bool BottomUpInformation::get_ipPogoWillReturn()
{
    if (CanReadRealValue())
        return ipPogoWillReturn;
    return 0;
}
