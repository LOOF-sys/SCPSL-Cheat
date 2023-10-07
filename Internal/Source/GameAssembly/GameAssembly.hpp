#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

namespace GameAssembly
{
	// structures
	typedef struct
	{
		char Unk1[0x1E8];
		PVOID Function1;
	} LOCALPLAYER, *PLOCALPLAYER;

	typedef struct
	{
		char Unk1[8];
	} FPCMOUSELOOK, *PFPCMOUSELOOK;

	// function pointers (fpc = First Person Character)
	using GetWalkSpeed_t = float(*)(PLOCALPLAYER This);
	using SetMouseLock_t = void(*)(PLOCALPLAYER This, PFPCMOUSELOOK MouseLockData);
	using FPCConstructor_t = void(*)(PLOCALPLAYER This);

	PVOID RtGetClassFields(PVOID This, uint64_t* FieldNumber);
	PVOID RtGetClassFieldFromName(PVOID This, LPCSTR Name);
	void InitalizeGameAssembly(HMODULE GameAssembly);
}