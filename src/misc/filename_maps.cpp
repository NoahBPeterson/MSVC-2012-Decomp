struct tagFILENAMEMAP;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
typedef AccessControlled<tagFILENAMEMAP *, ValidateNoWorkerWrite> FileNameMap;

extern FileNameMap PchMap, PdbMap, WinmdMap;
extern unsigned short *g_103e801c, *g_103e8030, *g_103e8034;

// The parser receives both the option string and the map by address.
void __fastcall sub_101d61a0(unsigned short **option, tagFILENAMEMAP **map, int);

// @ 0x101d62e0 forced frame align pad; conv ?sub_101d61a0@@YIXPAPAGPAPAUtagFILENAMEMAP@@H@Z dead=2
void MscProcessPchMap()
{
    sub_101d61a0(&g_103e801c, &PchMap.value, 0);
}

// @ 0x101d6300 forced frame align pad; conv ?sub_101d61a0@@YIXPAPAGPAPAUtagFILENAMEMAP@@H@Z dead=2
void MscProcessPdbMap()
{
    sub_101d61a0(&g_103e8030, &PdbMap.value, 0);
}

// @ 0x101d6320 forced frame align pad; conv ?sub_101d61a0@@YIXPAPAGPAPAUtagFILENAMEMAP@@H@Z dead=2
void MscProcessWinmdMap()
{
    sub_101d61a0(&g_103e8034, &WinmdMap.value, 0);
}
