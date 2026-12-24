// One-word global initialisers from ltcg.obj. Neither the functions nor the globals have public names.
extern volatile unsigned g_103e7f9c;    // bytes of mapped IL
extern volatile int g_103e7fa0, g_103e7fa4, g_103e7fa8;
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
extern AccessControlled<unsigned char, ValidateNoWorkerWrite> ModuleGeneratesCode;

// @ 0x10284030 exact
void sub_10284030()
{
    g_103e7f9c = 0;
}

// @ 0x10284040 exact
void sub_10284040()
{
    g_103e7fa0 = 0;
}

// @ 0x10284050 exact
void sub_10284050()
{
    g_103e7fa4 = 0;
}

// @ 0x10284060 exact
void sub_10284060()
{
    g_103e7fa8 = 0;
}

// @ 0x10283f80 exact
void sub_10283f80()
{
    ModuleGeneratesCode.value = 0;
}
