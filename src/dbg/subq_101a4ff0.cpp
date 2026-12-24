// @ 0x101a4ff0 open 91% regalloc: hi ends in edx with an extra sign-extend (the original keeps it in ecx and compares hi/lo directly), and 44 bytes of extra hot code remain because the original's rare blocks were moved to a cold area by the profile
// DebugInfoClasses::DebugSSymbols::db_numeric(char *out, __int64 v): the CodeView "numeric
// leaf" encoding of v; returns its length (see the 2005 reference dbg.c).
typedef unsigned char u8;
typedef unsigned __int64 u64;

namespace DebugInfoClasses {
class DebugSSymbols {
private:
    int db_numeric(char *out, __int64 v);
};
} // namespace DebugInfoClasses

int DebugInfoClasses::DebugSSymbols::db_numeric(char *out, __int64 v)
{
    u8 *o = (u8 *)out;
    const u8 *bytes = (const u8 *)&v;
    if (v < 0) {
        if (u64(v) + 0x80 <= 0xff) { o[0] = 0; o[1] = 0x80; o[2] = bytes[0]; return 3; }
        if (u64(v) + 0x8000 <= 0xffff) { o[0] = 1; o[1] = 0x80; o[2] = bytes[0]; o[3] = bytes[1]; return 4; }
        if (u64(v) + 0x80000000 <= 0xffffffff) {
            o[0] = 3; o[1] = 0x80;
            o[2] = bytes[0]; o[3] = bytes[1]; o[4] = bytes[2]; o[5] = bytes[3];
            return 6;
        }
        o[0] = 9; o[1] = 0x80;
        o[2] = bytes[0]; o[3] = bytes[1]; o[4] = bytes[2]; o[5] = bytes[3]; o[6] = bytes[4]; o[7] = bytes[5]; o[8] = bytes[6]; o[9] = bytes[7];
        return 10;
    }
    if (v < 0x8000) { o[0] = bytes[0]; o[1] = bytes[1]; return 2; }
    if (v < 0x10000) { o[0] = 2; o[1] = 0x80; o[2] = bytes[0]; o[3] = bytes[1]; return 4; }
    if (v < 0x100000000LL) {
        o[0] = 4; o[1] = 0x80;
        o[2] = bytes[0]; o[3] = bytes[1]; o[4] = bytes[2]; o[5] = bytes[3];
        return 6;
    }
    o[0] = 10; o[1] = 0x80;
    o[2] = bytes[0]; o[3] = bytes[1]; o[4] = bytes[2]; o[5] = bytes[3]; o[6] = bytes[4]; o[7] = bytes[5]; o[8] = bytes[6]; o[9] = bytes[7];
    return 10;
}
