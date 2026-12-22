// build: /GS /EHs-c-
// @ 0x10229a00 exact
#include "fleet/p2dpc_s016.h"
#include <sstream>

// The pool string's cleanup is out of line in the original (0x101018d0).
template <> __declspec(noinline) void std::basic_string<char, std::char_traits<char>,
    UTCPoolAllocator<8, char> >::_Tidy(bool, unsigned);

struct RealTextBuffer {
    char pad[0x18];
    std::basic_stringbuf<char, std::char_traits<char>, UTCPoolAllocator<8, char> > buf;
};

// @ 0x10233c70 exact
const char *DPCCodeEmitter::TextBuffer::GetCString()
{
    RealTextBuffer *self = (RealTextBuffer *)this;
    // The original destroys the temporary string before returning its pointer.
    const auto value = self->buf.str();
    return value.c_str();
}
