// The comparator lambda of GenerateCodeGenSummary: the slowest function comes first.
struct TimingInfo {
    __int64 cycles;
    double seconds;
};

// @ 0x101d5560 open
extern "C" bool __stdcall sub_101d5560(const TimingInfo &left, const TimingInfo &right)
{
    return left.seconds > right.seconds;
}
