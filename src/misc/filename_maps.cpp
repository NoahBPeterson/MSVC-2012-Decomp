struct tagFILENAMEMAP;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
typedef AccessControlled<tagFILENAMEMAP *, ValidateNoWorkerWrite> FileNameMap;

extern FileNameMap PchMap, PdbMap, WinmdMap;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8034;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e8030;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> g_103e801c;

// The parser receives both the option string and the map by address.
void __fastcall sub_101d61a0(unsigned short **option, tagFILENAMEMAP **map, int);

// @ 0x101d62e0 forced frame align pad; conv ?sub_101d61a0@@YIXPAPAGPAPAUtagFILENAMEMAP@@H@Z dead=2
void MscProcessPchMap()
{
    sub_101d61a0(&g_103e801c.value, &PchMap.value, 0);
}

// @ 0x101d6300 forced frame align pad; conv ?sub_101d61a0@@YIXPAPAGPAPAUtagFILENAMEMAP@@H@Z dead=2
void MscProcessPdbMap()
{
    sub_101d61a0(&g_103e8030.value, &PdbMap.value, 0);
}

// @ 0x101d6320 forced frame align pad; conv ?sub_101d61a0@@YIXPAPAGPAPAUtagFILENAMEMAP@@H@Z dead=2
void MscProcessWinmdMap()
{
    sub_101d61a0(&g_103e8034.value, &WinmdMap.value, 0);
}
