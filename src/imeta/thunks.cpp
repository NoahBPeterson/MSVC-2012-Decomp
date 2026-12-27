// What runs at the end for the holders of imeta.obj, registered in initializers.cpp. Each only jumps to the destructor of its
// holder, which has the address of the only object in it: nobody passes an object. The functions carry their addresses.
struct ICLRMetaHost;
struct ICLRMetaHostPolicy;
struct ICLRStrongName;
extern unsigned char g_103fba04;
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(void *);
namespace LegacyActivationShim {
namespace Util {
struct RuntimeInfo;
class ZeroInitGlobalHMODULEHolder {
public:
    operator void *() const { return value; }
    void *value;
};
extern ZeroInitGlobalHMODULEHolder g_hModMscoreeHolder;
template <class T> class ZeroInitGlobalReleaseHolder {
public:
    ~ZeroInitGlobalReleaseHolder();
};
} // namespace Util
} // namespace LegacyActivationShim
typedef LegacyActivationShim::Util::ZeroInitGlobalReleaseHolder<ICLRMetaHost *> MetaHostHolder;
typedef LegacyActivationShim::Util::ZeroInitGlobalReleaseHolder<ICLRMetaHostPolicy *> MetaHostPolicyHolder;
typedef LegacyActivationShim::Util::ZeroInitGlobalReleaseHolder<ICLRStrongName *> StrongNameHolder;
typedef LegacyActivationShim::Util::ZeroInitGlobalReleaseHolder<LegacyActivationShim::Util::RuntimeInfo *>
    RuntimeInfoHolder;

// @ 0x10297800 exact
void __fastcall sub_10297800(MetaHostHolder *self)
{
    self->MetaHostHolder::~MetaHostHolder();
}

// @ 0x10297810 exact
void __fastcall sub_10297810(MetaHostPolicyHolder *self)
{
    self->MetaHostPolicyHolder::~MetaHostPolicyHolder();
}

// @ 0x10297820 exact
void __fastcall sub_10297820(StrongNameHolder *self)
{
    self->StrongNameHolder::~StrongNameHolder();
}

// @ 0x10297830 exact
void sub_10297830()
{
    if (g_103fba04)
    {
        FreeLibrary(LegacyActivationShim::Util::g_hModMscoreeHolder);
        g_103fba04 = 0;
    }
}

// @ 0x10297850 exact
void __fastcall sub_10297850(RuntimeInfoHolder *self)
{
    self->RuntimeInfoHolder::~RuntimeInfoHolder();
}
