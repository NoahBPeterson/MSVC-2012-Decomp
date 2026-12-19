// Runs the MIV data-dependence test by deriving required vector size, sorting loop levels, and calling DD_Try.
class Tuple;
struct tagDDReference;
struct Subscript;
struct DVLIST;

class DataDependence {
    static int __fastcall DD_DeriveRequiredVectorSize(int n, char *const dirs);
    static void __fastcall DD_SortLoopLevels(int n, char *const dirs);
    static void __fastcall DD_Try(int k, int n, char *const dirs, unsigned int vecSize, DVLIST *dvs, int c, Tuple **const tups, tagDDReference *r1, Subscript *s1, tagDDReference *r2, Subscript *s2);
    static bool __fastcall DD_Test_MIV(int n, char *const dirs, int c, Tuple **const tups, tagDDReference *r1, Subscript *s1, tagDDReference *r2, Subscript *s2, DVLIST *dvs, int *out);
};

// @ 0x100e9050 open 93% other: whole body; original relies on LTCG dropping an unused parameter in DD_Test_MIV so out sits at [ebp+0x20] instead of [ebp+0x24]
bool __fastcall DataDependence::DD_Test_MIV(int n, char *const dirs, int c, Tuple **const tups, tagDDReference *r1, Subscript *s1, tagDDReference *r2, Subscript *s2, DVLIST *dvs, int *out)
{
    *out = 0;
    unsigned int vecSize = (unsigned int)(DD_DeriveRequiredVectorSize(n, dirs) & 7) << 28;
    DD_SortLoopLevels(n, dirs);
    DD_Try(0, n, dirs, vecSize, dvs, c, tups, r1, s1, r2, s2);
    return *out != 0;
}
