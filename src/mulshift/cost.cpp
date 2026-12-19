// Costs the strength-reduction and multiply-shift code gives a candidate.
class Tuple;

// What a tuple with the given value is estimated to cost: always 2.
// @ 0x10195960 exact
unsigned MsEstimateCost(Tuple *t, __int64 value)
{
    return 2;
}
