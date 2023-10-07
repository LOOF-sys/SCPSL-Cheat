#include <iostream>
#include <string>
#include <windows.h>
#include <TlHelp32.h>
#include <Psapi.h>
#include <thread>

namespace Offsets
{
	/* GameAssembly.dll + Offset */
	uint64_t GetWalkSpeed = 0x4D9690; // float return value
	uint64_t SetMouseLock = 0x3F5850;
	uint64_t SetPosition = 0x4D9860;
	uint64_t FPCConstructor = 0x36D920;
}