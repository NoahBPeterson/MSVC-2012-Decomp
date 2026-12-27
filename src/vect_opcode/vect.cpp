// build: ltcg /O2
// The table of machine-specific vector intrinsics: how its known entries are filled.
class Tuple;

Tuple *VECT_CgMdTranslateSet64(Tuple *t);
Tuple *VECT_CgMdTranslateReduce(Tuple *t);

class VectorOpcodeTableMD {
    enum { INTRINSICS = 3085 };
    typedef Tuple *(__fastcall *Translate)(Tuple *);

    // Both by intrinsic number: the function that translates the intrinsic (0: it needs none), and an opcode.
    Translate translate[INTRINSICS];
    unsigned short opcode[INTRINSICS];

    __forceinline void Set(int intrinsic, unsigned short op, Translate function)
    {
        opcode[intrinsic] = op;
        translate[intrinsic] = function;
    }
public:
    VectorOpcodeTableMD();
};

// The object is static, so all of it is zero already; the entries are written all the same.
// @ 0x101eb430 exact
VectorOpcodeTableMD::VectorOpcodeTableMD()
{
    Set(696, 0, 0);
    Set(697, 0, 0);
    Set(698, 0, 0);
    Set(700, 0, 0);
    Set(439, 0, 0);
    Set(603, 0, 0);
    Set(1978, 0, 0);
    Set(1977, 0, 0);
    Set(718, 0, 0);
    Set(719, 0, 0);
    Set(720, 0, 0);
    Set(722, 0, 0);
    Set(441, 0, 0);
    Set(615, 0, 0);
    Set(2007, 0, 0);
    Set(2006, 0, 0);
    Set(1905, 0, 0);
    Set(443, 0, 0);
    Set(611, 0, 0);
    Set(2001, 0, 0);
    Set(2000, 0, 0);
    Set(445, 0, 0);
    Set(605, 0, 0);
    Set(1990, 0, 0);
    Set(1989, 0, 0);
    Set(728, 0, 0);
    Set(730, 0, 0);
    Set(729, 0, 0);
    Set(741, 0, 0);
    Set(746, 0, 0);
    Set(735, 0, 0);
    Set(680, 0, 0);
    Set(779, 0, 0);
    Set(778, 0, 0);
    Set(517, 0, 0);
    Set(679, 0, 0);
    Set(2054, 0, 0);
    Set(2052, 0, 0);
    Set(689, 0, 0);
    Set(796, 0, 0);
    Set(795, 0, 0);
    Set(522, 0, 0);
    Set(692, 0, 0);
    Set(2055, 0, 0);
    Set(2053, 0, 0);
    Set(787, 0, 0);
    Set(786, 0, 0);
    Set(785, 0, 0);
    Set(1351, 0, VECT_CgMdTranslateSet64);
    Set(509, 0, 0);
    Set(684, 0, 0);
    Set(2118, 0, 0);
    Set(2117, 0, 0);
    Set(783, 0, 0);
    Set(782, 0, 0);
    Set(1350, 0, VECT_CgMdTranslateSet64);
    Set(685, 0, 0);
    Set(2106, 0, 0);
    Set(2105, 0, 0);
    Set(668, 0, 0);
    Set(664, 0, 0);
    Set(666, 0, 0);
    Set(658, 0, 0);
    Set(657, 0, 0);
    Set(656, 0, 0);
    Set(2023, 0, 0);
    Set(2021, 0, 0);
    Set(2017, 0, 0);
    Set(2016, 0, 0);
    Set(2020, 0, 0);
    Set(2018, 0, 0);
    Set(447, 0, 0);
    Set(613, 0, 0);
    Set(451, 0, 0);
    Set(1898, 0, 0);
    Set(709, 0, 0);
    Set(708, 0, 0);
    Set(1900, 0, 0);
    Set(1902, 0, 0);
    Set(1904, 0, 0);
    Set(455, 0, 0);
    Set(607, 0, 0);
    Set(1897, 0, 0);
    Set(711, 0, 0);
    Set(710, 0, 0);
    Set(1899, 0, 0);
    Set(1901, 0, 0);
    Set(1903, 0, 0);
    Set(453, 0, 0);
    Set(609, 0, 0);
    Set(781, 0, 0);
    Set(510, 0, 0);
    Set(758, 0, 0);
    Set(3082, 0, 0);
    Set(3081, 0, VECT_CgMdTranslateReduce);
}

// The only object of the class (vectorOpcodeTableMD in the symbol list): defined here so that the whole-program link
// sees that the constructor is for it, as it did in the original.
// @ 0x102951c0 exact
const VectorOpcodeTableMD g_103f4fe0;
