// Whether the machine has the activation functions of .NET 4: 1 or 0, or ~0 before anybody has asked.
namespace LegacyActivationShim { namespace Util {
extern unsigned long g_fHasNewActivationAPIs;

// @ 0x10304010 data
unsigned long g_fHasNewActivationAPIs = ~0UL;
} }
