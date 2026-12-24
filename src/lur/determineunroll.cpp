// How often to unroll a do loop (lur.obj).

struct tagLUR {
    int field_0;                                     // 0: why the loop is not unrolled
};

struct tagLOOP {
    char field_0[0x40];
    tagLUR *lur;                                     // 0x40
};

extern __declspec(thread) __int64 tls_ed68;          // the count from which the profile calls code hot
extern __declspec(thread) int tls_1073c;             // 2: with a profile

int LurCountTuples(tagLOOP *loop, int *tupleCount, int *blockCount, int *loadCount, int *storeCount,
                   int *sourceCount, int *destinationCount, int *floatCount, int *multiplyCount,
                   int *divisionCount, int *float53dCount, int *doubleIndirCount, int *alwaysZero);
int LurCompletelyUnroll(tagLOOP *loop, __int64 tripCount);

// `tripCount` is 0 when it is not known; `averageTrips` comes from the profile.
// @ 0x10086ac0 open 87% regalloc: every branch and call is the original's. With counts entry=1000 fill L16#1=1000/10 L22#2=950/50 L27#1=500/0 L29#1=500/0 L35#1=700/200 L37#2=100/0 L47#2=0/500 L51#1=600/100 L56#1=300/300 L56#2=290/10 L58#1=700/0 L65#1=700/0 L66#1=100/600 L52#3=5/100 L53#1=95/5, speed off, reg _tripCount$1 ebx; _minimum$1 edi; _tuples$1 edi; _floats$1 ecx; _loads$1 eax; _amount$1 esi, spill _tripCount$2; _blocks$1 and prio _tuples$1 first the hot path has the original's registers but for blockCount (esi in the original, spilled here); left are where tuples and minimum hand edi to each other (the original loads the 2 into edi three times), the stack slots and the block order
int LurDetermineDoUnrollAmount(tagLOOP *loop, __int64 entries, __int64 averageTrips, __int64 tripCount,
                               int *blockCount, int *tupleCount, int *floatCount, int *completeAmount)
{
    int tuples, blocks, loads, stores, sources, destinations, floats, multiplies, divisions, float53ds, doubleIndirs;
    int unused;
    if (!LurCountTuples(loop, &tuples, &blocks, &loads, &stores, &sources, &destinations, &floats, &multiplies,
                        &divisions, &float53ds, &doubleIndirs, &unused)) {
        loop->lur->field_0 = 0x13;
        return 0;
    }
    int amount = 0;
    *tupleCount = tuples;
    *blockCount = blocks;
    *floatCount = floats;
    *completeAmount = 0;
    if (tripCount != 0) {
        int complete = LurCompletelyUnroll(loop, tripCount);
        if (complete) {
            *completeAmount = complete;
            return complete;
        }
    }

    if (tuples > (floats ? 0x80 : 0x18))
        return 0;
    if (stores && !loads)
        return 0;
    if (!floats) {
        if (!sources && !loads)
            return 0;
        if (!destinations && !stores)
            return 0;
    }

    int minimum = 2;
    __assume(minimum > 1);     // keeps the 2 in a register, as in the original
    if (stores == loads && !floats) {
        // A copy loop.
        if (tripCount < 25 && (averageTrips < 25 || entries * averageTrips < tls_ed68))
            return 0;
        if (tuples > 28)
            return 0;
        if (tripCount >= 1000 && tripCount % 3 == 0)
            minimum = 3;
        return minimum;
    }

    *floatCount = floats;
    if (floats || tuples <= 50) {
        if (blocks >= 16)
            return 0;
        int n = 10;
        if (tripCount > 1) {
            for (int i = floats && !float53ds ? n : 6; i >= minimum; --i)
                if (tripCount % i == 0)
                    return i;
        }
        if (floats > 0 && !loads && tuples <= 84 && !stores)
            return 8;
        if (averageTrips != 0) {
            if (!floats || float53ds)
                n = 6;
            for (; n >= minimum; --n)
                if (averageTrips % n == 0)
                    return n;
        }
        if (tls_1073c != minimum || averageTrips >= 2)
            amount = tripCount != 0 ? 8 : 4;
    } else {
        if (tripCount > 0) {
            if (tripCount % 5 == 0)
                return 5;
            if (tripCount % 4 == 0)
                return 4;
            if (tripCount % 3 == 0)
                return 3;
            if (tripCount % minimum == 0)
                return minimum;
        }
        if (averageTrips >= 75)
            amount = minimum;
    }
    return amount;
}
