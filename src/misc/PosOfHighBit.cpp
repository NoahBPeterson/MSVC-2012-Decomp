// Position of the highest set bit of a 64-bit value (binary search).

// @ 0x10042540 layout
int __fastcall PosOfHighBit(unsigned __int64 v)
{
    int pos = 0;
    if (v > 0xFFFFFFFFui64) { v >>= 32; pos += 32; }
    if (v > 0xFFFF) { v >>= 16; pos += 16; }
    if (v > 0xFF) { v >>= 8; pos += 8; }
    if (v > 0xF) { v >>= 4; pos += 4; }
    if (v > 3) { v >>= 2; pos += 2; }
    if (v > 1) pos += 1;
    return pos;
}
