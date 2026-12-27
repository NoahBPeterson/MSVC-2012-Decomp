// The state of the shim that finds the .NET runtime: mscoree.dll, the interfaces got from it, and holders that let go of
// them at the end.
#include "activation.h"

namespace LegacyActivationShim { namespace Util {
ICLRMetaHost *g_pCLRMetaHost;
ICLRMetaHostPolicy *g_pCLRMetaHostPolicy;
ICLRStrongName *g_pCLRStrongName;
HINSTANCE__ *g_hModMscoree;
long g_runtimeInfoIsInitialized;
RuntimeInfo g_runtimeInfo;
ZeroInitGlobalReleaseHolder<ICLRMetaHost *> g_hCLRMetaHost;
ZeroInitGlobalReleaseHolder<ICLRMetaHostPolicy *> g_hCLRMetaHostPolicy;
ZeroInitGlobalReleaseHolder<ICLRStrongName *> g_hCLRStrongName;
} }
