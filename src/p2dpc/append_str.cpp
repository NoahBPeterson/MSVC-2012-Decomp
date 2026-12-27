#include "p2dpc.h"

// @ 0x10226ad0 forced frame align on
template <class T>
void __thiscall DPCCodeEmitter::TextBuffer::Append(T v)
{
    std::streampos oldPos = streamObj.tellp();
    streamObj << v;
    int delta = (int)(streamObj.tellp() - oldPos);
    field_b4 = field_b0;
    field_b8 += delta;
    field_bc = field_b8 - 1;
}

template void __thiscall DPCCodeEmitter::TextBuffer::Append<char *>(char *v);
template void DPCCodeEmitter::TextBuffer::Append<const char *>(const char *v);        // the linker keeps one copy of the two
