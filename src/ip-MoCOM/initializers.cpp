// One-word global initialisers from ip-MoCOM.obj. The functions and the
// address-named globals carry their addresses; GlobalAIPInfo has a public name.
extern unsigned char g_103e78de;
extern volatile int g_103e7f30, g_103e7f28, g_103e7f24, g_103e7f20, g_103e7f1c, g_103e7f44,
    g_103e7f38, g_103e7f40, g_103e7f3c, g_103e7f2c, g_103e7f34;
extern const char *g_103e7f4c, *g_103e7f48;
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
namespace MoCOM {
class AIPTagInfo;
class MergedTagInformation;
extern AccessControlled<AIPTagInfo *, ValidateNoWorkerWrite> GlobalAIPInfo;
extern AccessControlled<MergedTagInformation *, ValidateNoWorkerWrite> MergedTagsForBuffers;
} // namespace MoCOM

// @ 0x10283dd0 exact
void sub_10283dd0()
{
    g_103e78de = 1;
}

// @ 0x10283de0 exact
void sub_10283de0()
{
    g_103e7f30 = 0;
}

// @ 0x10283df0 exact
void sub_10283df0()
{
    g_103e7f28 = 0;
}

// @ 0x10283e00 exact
void sub_10283e00()
{
    MoCOM::GlobalAIPInfo.value = 0;
}

// @ 0x10283e10 exact
void sub_10283e10()
{
    g_103e7f24 = 0;
}

// @ 0x10283e20 exact
void sub_10283e20()
{
    g_103e7f20 = 0;
}

// @ 0x10283e30 exact
void sub_10283e30()
{
    g_103e7f1c = 0;
}

// @ 0x10283e40 exact
void sub_10283e40()
{
    MoCOM::MergedTagsForBuffers.value = 0;
}

// @ 0x10283e50 exact
void sub_10283e50()
{
    g_103e7f4c = "__$MoCOMBufferFormal";
}

// @ 0x10283e60 exact
void sub_10283e60()
{
    g_103e7f48 = "__$MoCOMBuffer";
}

// @ 0x10283e70 exact
void sub_10283e70()
{
    g_103e7f44 = 8;
}

// @ 0x10283e80 exact
void sub_10283e80()
{
    g_103e7f38 = 0x1004;
}

// @ 0x10283e90 exact
void sub_10283e90()
{
    g_103e7f40 = 0x1008;
}

// @ 0x10283ea0 exact
void sub_10283ea0()
{
    g_103e7f3c = 0x8000;
}

// @ 0x10283eb0 exact
void sub_10283eb0()
{
    g_103e7f2c = 0;
}

// @ 0x10283ec0 exact
void sub_10283ec0()
{
    g_103e7f34 = 0;
}
