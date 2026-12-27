#include "p2dpc.h"

// @ 0x10226a00 forced frame align pad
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

template void __thiscall DPCCodeEmitter::TextBuffer::Append<char>(char v);
template void DPCCodeEmitter::TextBuffer::Append<unsigned char>(unsigned char v);     // the linker keeps one copy of the two
