// Gives the name of the checked wrapper of an intrinsic, or null.
extern char g_10027f64[], g_10027f74[], g_10027f84[], g_10027f94[], g_10027fa4[], g_10027fb4[], g_10027fc4[], g_10027fd4[];
extern char g_10027fe4[], g_10027ff4[], g_10028004[], g_10028014[], g_10028024[], g_10028034[], g_10028044[], g_10028054[];
// @ 0x101c85d0 exact
char *IntrinsicWrapperName(unsigned short intrinsic)
{
    switch (intrinsic) {
    case 0xac: return g_10027f64;
    case 0xad: return g_10027f74;
    case 0xa6: return g_10027f84;
    case 0xa3: return g_10027f94;
    case 0xa4: return g_10027fa4;
    case 0x34b: return g_10027fb4;
    case 0x34c: return g_10027fc4;
    case 0x34e: return g_10027fd4;
    case 0x341: return g_10027fe4;
    case 0x342: return g_10027ff4;
    case 0x343: return g_10028004;
    case 0x344: return g_10028014;
    case 0x5de: return g_10028024;
    case 0x5df: return g_10028034;
    case 0x5e0: return g_10028044;
    case 0x5e1: return g_10028054;
    }
    return 0;
}
