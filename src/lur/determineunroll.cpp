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
// @ 0x10086ac0 open 87% regalloc: every branch and call is the original's; the original keeps the 2 of the loops' lower
// bounds in edi, the low half of tripCount in ebx and its high half in memory. An `int minimum = 2` with an __assume
// after it, set to 3 in the copy-loop branch, gives a register for the 2. With that, a guessed profile (counts, zero for
// the cold piece) and spill/reg lines for tripCount, tuples, minimum and amount, the hot and cold pieces come out in the
// original's places; what then differs is where tuples and minimum hand edi to each other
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

    if (stores == loads && !floats) {
        // A copy loop.
        if (tripCount < 25 && (averageTrips < 25 || entries * averageTrips < tls_ed68))
            return 0;
        if (tuples > 28)
            return 0;
        int factor = 2;
        if (tripCount >= 1000 && tripCount % 3 == 0)
            factor = 3;
        return factor;
    }

    *floatCount = floats;
    if (floats || tuples <= 50) {
        if (blocks >= 16)
            return 0;
        int n = 10;
        if (tripCount > 1) {
            for (int i = floats && !float53ds ? n : 6; i >= 2; --i)
                if (tripCount % i == 0)
                    return i;
        }
        if (floats > 0 && !loads && tuples <= 84 && !stores)
            return 8;
        if (averageTrips != 0) {
            if (!floats || float53ds)
                n = 6;
            for (; n >= 2; --n)
                if (averageTrips % n == 0)
                    return n;
        }
        if (tls_1073c != 2 || averageTrips >= 2)
            amount = tripCount != 0 ? 8 : 4;
    } else {
        if (tripCount > 0) {
            if (tripCount % 5 == 0)
                return 5;
            if (tripCount % 4 == 0)
                return 4;
            if (tripCount % 3 == 0)
                return 3;
            if (tripCount % 2 == 0)
                return 2;
        }
        if (averageTrips >= 75)
            amount = 2;
    }
    return amount;
}
