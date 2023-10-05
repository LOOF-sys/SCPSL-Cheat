#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

namespace GameAssemblySymbols
{
	// structures
	typedef struct
	{
		char Unk1[0x1E8];
		PVOID Function1;
	} LOCALPLAYER, *PLOCALPLAYER;

	// function pointers
	using GetWalkSpeed_t = float(*)(PLOCALPLAYER This);
}