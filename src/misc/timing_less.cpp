// Probably the comparator lambda of GenerateCodeGenSummary (it stands among that function's sort templates and
// compares the double at +8, larger first); it has no public name.
struct TimingInfo {
    __int64 cycles;
    double seconds;
};

// @ 0x101d5560 exact
extern "C" bool __stdcall sub_101d5560(const TimingInfo &left, const TimingInfo &right)
{
    return left.seconds > right.seconds;
}
